#include "AudioDecoder.h"
#include "../utils/log.h"

namespace av {

IAudioDecoder* IAudioDecoder::Create(const int targetChannels, const int targetSampleRate) {
    return new AudioDecoder(targetChannels, targetSampleRate);
}

AudioDecoder::AudioDecoder(const int targetChannels, const int targetSampleRate)
    : m_targetChannels(targetChannels), m_targetSampleRate(targetSampleRate) {
    m_pipelineReleaseCallback = std::make_shared<std::function<void()>>([&]() -> void {
        ReleasePipelineAudioResource();
    });
    m_thread = std::thread(&AudioDecoder::ThreadLoop, this);
    LogDebug("AudioDecoder thread create success, threadId = ", m_thread.get_id());
}

AudioDecoder::~AudioDecoder() {
    Stop();
    if (m_thread.joinable()) {
        LogDebug("[thread] AudioDecoder thread join begin");
        m_thread.join();
        LogDebug("[thread] AudioDecoder thread join end");
    }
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
    // 将音频流信息回调上层
    m_audioStreamInfo.sampleRate = m_targetSampleRate;
    m_audioStreamInfo.channels = m_targetChannels;
    m_audioStreamInfo.sampleFormat = AV_SAMPLE_FMT_S16;
    {
        std::lock_guard<std::recursive_mutex> listenerLock(m_listenerMutex);
        if (m_listener) {
            m_listener->OnNotifySetAudioStreamSuccess(m_audioStreamInfo);
        }
    }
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
    m_notifier.Notify();
}

void AudioDecoder::Start() {
    m_playing = true;
    m_notifier.Notify();
}

void AudioDecoder::Pause() {
    m_playing = false;
    m_notifier.Notify();
}

void AudioDecoder::Stop() {
    m_stoped = true;
    m_notifier.Notify();
}

void AudioDecoder::ThreadLoop() {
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
    std::lock_guard<std::mutex> lock(m_packetQueueMutex);
    m_packetQueue.clear();
}

void AudioDecoder::CheckFlushPacket() {
    std::lock_guard<std::mutex> lock(m_packetQueueMutex);
    if (m_packetQueue.empty()) {
        return;
    }
    auto packet = m_packetQueue.front();
    if (packet->flags & AVFrameFlag::kFlush) {
        m_packetQueue.pop_front();
        avcodec_flush_buffers(m_codecContext);

        auto audioSamples = std::make_shared<IAudioSamples>();
        audioSamples->flags |= AVFrameFlag::kFlush;
        std::lock_guard<std::recursive_mutex> listenerMutex(m_listenerMutex);
        if (m_listener) {
            m_listener->OnNotifyAudioSamples(audioSamples);
        }
    }
}

void AudioDecoder::DecodeAVPacket() {
    std::shared_ptr<IAVPacket> packet;
    {
        std::lock_guard<std::mutex> lock(m_packetQueueMutex);
        if (m_packetQueue.empty()) {
            return;
        }
        packet = m_packetQueue.front();
        m_packetQueue.pop_front();
    }
    if (packet->avPacket && avcodec_send_packet(m_codecContext, packet->avPacket) < 0) {
        LogDebug("audio AVPacket is null or send packet fail");
        return;
    }
    AVFrame* frame = av_frame_alloc();
    if (frame == nullptr) {
        LogDebug("audio frame is null");
        return;
    }
    while (avcodec_receive_frame(m_codecContext, frame) >= 0) {
        // 重采样逻辑
        // 计算重采样后的样点数：样点数 = (原样点数 + 重采样器延迟) * 目标采样率 / 原采样率
        int dst_nb_samples = av_rescale_rnd(
            swr_get_delay(m_swrContext, m_codecContext->sample_rate) + frame->nb_samples,
            m_targetSampleRate,
            m_codecContext->sample_rate,
            AV_ROUND_UP);
        // 根据样点数计算分配的内存大小
        int buffer_size = av_samples_get_buffer_size(nullptr, m_targetChannels, dst_nb_samples, AV_SAMPLE_FMT_S16, 1);
        uint8_t* buffer = (uint8_t*)av_malloc(buffer_size);
        // 执行重采样，成功才返回实际样点数
        int res = swr_convert(m_swrContext, &buffer, dst_nb_samples, (const uint8_t**)frame->data, frame->nb_samples);
        if (res < 0) {
            LogDebug("swr convert fail, res = ", res);
            av_free(buffer);
            av_frame_free(&frame);
            return;
        }
        // 转为自定义格式
        std::shared_ptr<IAudioSamples> samples = std::make_shared<IAudioSamples>();
        samples->sampleRate = m_targetSampleRate;
        samples->channels = m_targetChannels;
        samples->pts = frame->pts;
        samples->duration = frame->pkt_duration;
        samples->timeBaseNum = m_timeBase.num;
        samples->timeBaseDen = m_timeBase.den;
        samples->pcmData.assign((int16_t*)buffer, (int16_t*)(buffer + buffer_size));
        samples->releaseCallback = m_pipelineReleaseCallback;

        av_free(buffer);
        --m_pipelineResourceCount;
        // LogDebug("AudioDecoder audio count = ", m_pipelineResourceCount);
        std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
        if (m_listener) {
            m_listener->OnNotifyAudioSamples(samples);
        }
    }
    av_frame_free(&frame);
}

void AudioDecoder::ReleasePipelineAudioResource() {
    ++m_pipelineResourceCount;
    m_notifier.Notify();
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
