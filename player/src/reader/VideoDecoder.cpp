#include "VideoDecoder.h"

#include "../utils/log.h"

extern "C" {
#include "libavutil/imgutils.h"
}

namespace av {

IVideoDecoder* IVideoDecoder::Create() {
    return new VideoDecoder();
}

VideoDecoder::VideoDecoder() {
    m_pipelineReleaseCallback = std::make_shared<std::function<void()>>([&]() -> void {
        ReleasePipelineVideoResource();
    });
    m_thread = std::thread(&VideoDecoder::ThreadLoop, this);
    LogDebug("VideoDecoder thread create success, threadId = ", m_thread.get_id());
}

VideoDecoder::~VideoDecoder() {
    Stop();
    if (m_thread.joinable()) {
        LogDebug("[thread] VideoDecoder thread join begin");
        m_thread.join();
        LogDebug("[thread] VideoDecoder thread join end");
    }
    std::lock_guard<std::mutex> lock(m_contextMutex);
    CleanUpContext();
}

void VideoDecoder::SetListener(IVideoDecoder::Listener* listener) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void VideoDecoder::SetStream(AVStream* stream) {
    if (stream == nullptr) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(m_packetQueueMutex);
        m_packetQueue.clear();
    }
    std::lock_guard<std::mutex> lock(m_contextMutex);
    CleanUpContext();
    // 解码器相关
    AVCodec* codec = avcodec_find_decoder(stream->codecpar->codec_id);
    if (codec == nullptr) {
        LogDebug("find video decoder fail");
        return;
    }
    m_codecContext = avcodec_alloc_context3(codec);
    if (m_codecContext == nullptr) {
        LogDebug("video codec context is null");
        return;
    }
    if (avcodec_parameters_to_context(m_codecContext, stream->codecpar) < 0) {
        LogDebug("video codec param to context fail");
        return;
    }
    if (avcodec_open2(m_codecContext, codec, nullptr) < 0) {
        LogDebug("open video decoder fail");
        return;
    }
    m_timeBase = stream->time_base;
    // 格式转换相关
    m_swsContext = sws_getContext(m_codecContext->width, m_codecContext->height, m_codecContext->pix_fmt,
        m_codecContext->width, m_codecContext->height, AV_PIX_FMT_RGBA,
        SWS_BILINEAR, nullptr, nullptr, nullptr
    );
    if (m_swsContext == nullptr) {
        LogDebug("sws context is null");
        return;
    }
    // 将视频流信息回调上层
    m_videoStreamInfo.width = m_codecContext->width;
    m_videoStreamInfo.height = m_codecContext->height;
    m_videoStreamInfo.fps = av_q2d(stream->avg_frame_rate);
    {
        std::lock_guard<std::recursive_mutex> listenerLock(m_listenerMutex);
        if (m_listener) {
            m_listener->OnNotifySetVideoStreamSuccess(m_videoStreamInfo);
        }
    }
    LogDebug("Set video stream success");
}

void VideoDecoder::Decode(const std::shared_ptr<IAVPacket> packet) {
    if (packet == nullptr) {
        return;
    }
    std::lock_guard<std::mutex> lock(m_packetQueueMutex);
    if (packet->flags & AVFrameFlag::kFlush) {
        m_packetQueue.clear();
    }
    m_packetQueue.push_back(packet);
}

void VideoDecoder::Start() {
    m_playing = true;
    m_notifier.Notify();
}

void VideoDecoder::Pause() {
    m_playing = false;
    m_notifier.Notify();
}

void VideoDecoder::Stop() {
    m_stoped = true;
    m_notifier.Notify();
}

void VideoDecoder::ThreadLoop() {
    while (true) {
        m_notifier.Wait(100);
        if (m_stoped) {
            break;
        }
        CheckFlushPacket();
        if (m_playing && m_pipelineResourceCount > 0) {
            DecodeAVPacket();
        }
    }
    {
        std::lock_guard<std::mutex> lock(m_packetQueueMutex);
        m_packetQueue.clear();
    }
}

void VideoDecoder::CheckFlushPacket() {
    std::lock_guard<std::mutex> lock(m_packetQueueMutex);
    if (m_packetQueue.empty()) {
        return;
    }
    auto packet = m_packetQueue.front();
    if (packet->flags & AVFrameFlag::kFlush) {
        m_packetQueue.pop_front();
        avcodec_flush_buffers(m_codecContext);

        auto videoFrame = std::make_shared<IVideoFrame>();
        videoFrame->flags |= AVFrameFlag::kFlush;
        std::lock_guard<std::recursive_mutex> listenerMutex(m_listenerMutex);
        if (m_listener) {
            m_listener->OnNotifyVideoFrame(videoFrame);
        }
    }
}

void VideoDecoder::DecodeAVPacket() {
    std::shared_ptr<IAVPacket> packet;
    {
        std::lock_guard<std::mutex> lock(m_packetQueueMutex);
        if (m_packetQueue.empty()) {
            return;
        }
        packet = m_packetQueue.front();
        m_packetQueue.pop_front();
    }
    std::lock_guard<std::mutex> lock(m_contextMutex);
    // 发送到解码器
    if (packet->avPacket && avcodec_send_packet(m_codecContext, packet->avPacket) < 0) {
        LogDebug("video AVPacket is null or send packet fail");
        return;
    }
    // 解码器解码及格式转换
    AVFrame* frame = av_frame_alloc();
    if (frame == nullptr) {
        LogDebug("video frame alloc fail");
        return;
    }
    while (true) {
        int res = avcodec_receive_frame(m_codecContext, frame);
        if (res == AVERROR(EAGAIN) || res == AVERROR_EOF) {
            break;
        }
        if (res < 0) {
            LogDebug("codec receive video frame error, res = ", res);
            av_frame_free(&frame);
            return;
        }
        // 开始格式转换
        AVFrame* convert_frame = av_frame_alloc();
        if (convert_frame == nullptr) {
            LogDebug("convert video frame alloc fail");
            av_frame_free(&frame);
            return;
        }
        int bufferSize = av_image_get_buffer_size(AV_PIX_FMT_RGBA, frame->width, frame->height, 1);
        std::vector<uint8_t> buffer(bufferSize);
        if (av_image_fill_arrays(convert_frame->data, convert_frame->linesize, buffer.data(), AV_PIX_FMT_RGBA, frame->width, frame->height, 1) < 0) {
            av_frame_free(&frame);
            av_frame_free(&convert_frame);
            LogDebug("av image fill arrays fail");
            return;
        }
        sws_scale(m_swsContext, frame->data, frame->linesize, 0, frame->height, convert_frame->data, convert_frame->linesize);

        // 数据封装
        auto videoFrame = std::make_shared<IVideoFrame>();
        videoFrame->width = frame->width;
        videoFrame->height = frame->height;
        videoFrame->pts = frame->pts;
        videoFrame->duration = frame->pkt_duration;
        videoFrame->data = std::move(buffer);
        videoFrame->timeBaseNum = m_timeBase.num;
        videoFrame->timeBaseDen = m_timeBase.den;
        videoFrame->releaseCallBack = m_pipelineReleaseCallback;
        av_frame_free(&convert_frame);
        --m_pipelineResourceCount;
        {
            std::lock_guard<std::recursive_mutex> listenerLock(m_listenerMutex);
            if (m_listener) {
                m_listener->OnNotifyVideoFrame(videoFrame);
            }
        }
    }
    av_frame_free(&frame);
}

void VideoDecoder::ReleasePipelineVideoResource() {
    ++m_pipelineResourceCount;
    m_notifier.Notify();
}

void VideoDecoder::CleanUpContext() {
    if (m_codecContext) {
        avcodec_free_context(&m_codecContext);
    }
    if (m_swsContext) {
        sws_freeContext(m_swsContext);
    }
}

}