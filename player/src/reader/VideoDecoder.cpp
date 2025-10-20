#include "VideoDecoder.h"

#include "test/debug.h"

namespace av {

IVideoDecoder* IVideoDecoder::Create() {
    return new VideoDecoder();
}

VideoDecoder::VideoDecoder() {
}

VideoDecoder::~VideoDecoder() {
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

int VideoDecoder::GetVideoWidth() {
    std::lock_guard<std::mutex> lock(m_contextMutex);
    return m_codecContext ? m_codecContext->width : 0;
}

int VideoDecoder::GetVideoHeight() {
    std::lock_guard<std::mutex> lock(m_contextMutex);
    return m_codecContext ? m_codecContext->height : 0;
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