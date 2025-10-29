#include "VideoEncoder.h"

#include "../test/debug.h"

extern "C" {
#include <libavutil/opt.h>
}

namespace av {

IVideoEncoder* IVideoEncoder::Create() {
    return new VideoEncoder();
}

VideoEncoder::VideoEncoder() {
    m_thread = std::thread(&VideoEncoder::ThreadLoop, this);
    LogDebug("VideoEncoder thread create success, threadId = ", m_thread.get_id());
}

VideoEncoder::~VideoEncoder() {
    m_stoped = true;
    m_notifier.Notify();
    if (m_thread.joinable()) {
        LogDebug("[thread] VideoEncoder thread join begin");
        m_thread.join();
        LogDebug("[thread] VideoEncoder thread join end");
    }
    Destroy();
}

bool VideoEncoder::Init(const VideoStreamInfo& videoStreamInfo) {
    // 编码器 & 编码器上下文
    AVCodec* codec = avcodec_find_encoder(AV_CODEC_ID_H264);
    if (codec == nullptr) {
        LogDebug("VideoEncoder find encoder fail");
        return false;
    }
    m_codecContext = avcodec_alloc_context3(codec);
    if (m_codecContext == nullptr) {
        LogDebug("VideoEncoder alloc codec context fail");
        return false;
    }
    // 编码器上下文参数信息
    m_codecContext->width = videoStreamInfo.width;
    m_codecContext->height = videoStreamInfo.height;
    m_codecContext->pix_fmt = AV_PIX_FMT_YUV420P;
    av_opt_set(m_codecContext->priv_data, "preset", "medium", 0);
    av_opt_set(m_codecContext->priv_data, "crf", "23", 0);
    int fps = static_cast<int>(videoStreamInfo.fps);
    m_codecContext->time_base = {1, fps};
    m_codecContext->framerate = {fps, 1};
    m_codecContext->gop_size = fps;
    m_codecContext->max_b_frames = 1;
    // 开启编码器
    if (avcodec_open2(m_codecContext, codec, nullptr) < 0) {
        LogDebug("VideoEncoder open codec fail");
        Destroy();
        return false;
    }
    // 预分配 AVPacket、AVFrame
    m_avPacket = av_packet_alloc();
    if (m_avPacket == nullptr) {
        LogDebug("video encoder alloc packet fail");
        Destroy();
        return false;
    }
    m_avFrame = av_frame_alloc();
    if (m_avFrame == nullptr) {
        LogDebug("video encoder alloc frame fail");
        Destroy();
        return false;
    }
    m_avFrame->width = m_codecContext->width;
    m_avFrame->height = m_codecContext->height;
    m_avFrame->format = m_codecContext->pix_fmt;
    m_avFrame->pts = 0;

    if (av_frame_get_buffer(m_avFrame, 0) < 0) {
        LogDebug("video encoder frame get buffer fail");
        Destroy();
        return false;
    }
    // 格式转换
    m_swsContext = sws_getContext(m_codecContext->width, m_codecContext->height, AV_PIX_FMT_RGBA,
        m_codecContext->width, m_codecContext->height,AV_PIX_FMT_YUV420P,
        SWS_BILINEAR, nullptr, nullptr, nullptr);
    if (m_swsContext == nullptr) {
        LogDebug("video encoder get sws context fail");
        Destroy();
        return false;
    }
    return true;
}

void VideoEncoder::SetListener(IVideoEncoder::Listener* listener) {
    std::lock_guard<std::mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void VideoEncoder::NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    if (!videoFrame) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        m_videoQueue.push_back(videoFrame);
    }
    m_notifier.Notify();
}

void VideoEncoder::ThreadLoop() {
    while (true) {
        m_notifier.Wait();
        if (m_stoped) {
            break;
        }
        std::shared_ptr<IVideoFrame> frame;
        {
            std::lock_guard<std::mutex> lock(m_queueMutex);
            if (!m_videoQueue.empty()) {
                frame = m_videoQueue.front();
                m_videoQueue.pop_front();
            }
        }
        if (frame) {
            frame->flags & AVFrameFlag::kEos ? EncodeVideoFinish() : EncodeVideoFrame(frame);
        }
    }
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        m_videoQueue.clear();
    }
}

void VideoEncoder::EncodeVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    // 格式转换
    if (!m_avPacket || !m_avFrame) {
        return;
    }
    if (av_frame_make_writable(m_avFrame) < 0) {
        return;
    }
    uint8_t* srcSlice[1] = {videoFrame->data.data()};
    int srcStride[1] = {4 * m_codecContext->width};
    int res = sws_scale(m_swsContext, srcSlice, srcStride, 0, videoFrame->height, m_avFrame->data, m_avFrame->linesize);
    if (res < 0) {
        LogDebug("video encoder sws scale fail");
        return;
    }
    m_avFrame->pts = m_pts++;
    // 编码
    res = avcodec_send_frame(m_codecContext, m_avFrame);
    if (res < 0) {
        LogDebug("video encoder send frame fail");
        return;
    }
    while (true) {
        res = avcodec_receive_packet(m_codecContext, m_avPacket);
        if (res == AVERROR(EAGAIN) || res == AVERROR_EOF) {
            return;
        }
        if (res < 0) {
            LogDebug("video encoder receive packet fail");
            return;
        }
        auto avPacket = std::make_shared<IAVPacket>(av_packet_clone(m_avPacket));
        avPacket->timeBase = m_codecContext->time_base;
        std::lock_guard<std::mutex> lock(m_listenerMutex);
        if (m_listener) {
            m_listener->OnVideoEncoderNotifyPacket(avPacket);
        }
        av_packet_unref(m_avPacket);
    }
}

void VideoEncoder::EncodeVideoFinish() {
    int res = avcodec_send_frame(m_codecContext, nullptr);
    if (res < 0) {
        LogDebug("video encoder send frame fail");
        return;
    }
    while (true) {
        res = avcodec_receive_packet(m_codecContext, m_avPacket);
        if (res == AVERROR(EAGAIN) || res == AVERROR_EOF) {
            return;
        }
        if (res < 0) {
            LogDebug("video encoder receive packet fail");
            return;
        }
        auto avPacket = std::make_shared<IAVPacket>(av_packet_clone(m_avPacket));
        avPacket->timeBase = m_codecContext->time_base;
        std::lock_guard<std::mutex> lock(m_listenerMutex);
        if (m_listener) {
            m_listener->OnVideoEncoderNotifyPacket(avPacket);
        }
        av_packet_unref(m_avPacket);
    }
    std::lock_guard<std::mutex> lock(m_listenerMutex);
    m_listener->OnVideoEncoderNotifyFinish();
}

void VideoEncoder::Destroy() {
    if (m_codecContext) {
        avcodec_free_context(&m_codecContext);
        m_codecContext = nullptr;
    }
    if (m_avPacket) {
        av_packet_free(&m_avPacket);
        m_avPacket = nullptr;
    }
    if (m_avFrame) {
        av_frame_free(&m_avFrame);
        m_avFrame = nullptr;
    }
    if (m_swsContext) {
        sws_freeContext(m_swsContext);
        m_swsContext = nullptr;
    }
}
}

