#include "AudioDecoder.h"
#include "test/debug.h"

namespace av {

IAudioDecoder* IAudioDecoder::Create(unsigned int targetChannels, unsigned int targetSampleRate) {
    return new AudioDecoder(targetChannels, targetSampleRate);
}

AudioDecoder::AudioDecoder(unsigned int targetChannels, unsigned int targetSampleRate)
    : m_targetChannels(targetChannels), m_targetSampleRate(targetSampleRate) {

}

AudioDecoder::~AudioDecoder() {
    std::lock_guard<std::mutex> lock(m_contextMutex);
    CleanUpContext();
}

void AudioDecoder::SetListener(IAudioDecoder::Listener* listener) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void AudioDecoder::SetStream(AVStream* stream) {
    if (stream == nullptr) {
        LogDebug("stream is null");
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
        LogDebug("find audio decoder fail");
        return;
    }
    m_codecContext = avcodec_alloc_context3(codec);
    if (m_codecContext == nullptr) {
        LogDebug("audio codec context is null");
        return;
    }
    if (avcodec_parameters_to_context(m_codecContext, stream->codecpar) < 0) {
        LogDebug("audio codec param to context fail");
        return;
    }
    if (avcodec_open2(m_codecContext, codec, nullptr) < 0) {
        LogDebug("open audio decoder fail");
        return;
    }
    // 重采样器相关
    m_swrContext = swr_alloc_set_opts(nullptr,
        av_get_default_channel_layout(m_targetChannels), AV_SAMPLE_FMT_S16, m_targetSampleRate, // 输出格式
        m_codecContext->channel_layout, m_codecContext->sample_fmt, m_codecContext->sample_rate, // 输入格式
        0, nullptr
    );
    if (m_swrContext == nullptr || swr_init(m_swrContext) < 0) {
        LogDebug("swr context is null or init swr fail");
        return;
    }
    m_timeBase = stream->time_base;
    LogDebug("Set audio stream success");
}

void AudioDecoder::Decode(const std::shared_ptr<IAVPacket> packet) {
    if (packet == nullptr) {
        return;
    }
    std::lock_guard<std::mutex> lock(m_packetQueueMutex);
    if (packet->flags & AVFrameFlag::kFlush) {
        m_packetQueue.clear();
    }
    m_packetQueue.push_back(packet);
}

void AudioDecoder::CleanUpContext() {
    if (m_codecContext) {
        avcodec_free_context(&m_codecContext);
    }
    if (m_swrContext) {
        swr_free(&m_swrContext);
    }
}
}
