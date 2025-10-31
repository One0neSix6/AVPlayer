#include "AudioEncoder.h"

#include "../utils/log.h"

namespace av {

IAudioEncoder* IAudioEncoder::Create() {
    return new AudioEncoder();
}

AudioEncoder::AudioEncoder() {
    m_thread = std::thread(&AudioEncoder::ThreadLoop, this);
    LogDebug("AudioEncoder thread create success, threadId = ", m_thread.get_id());
}

AudioEncoder::~AudioEncoder() {
    m_stoped = true;
    m_notifier.Notify();
    if (m_thread.joinable()) {
        LogDebug("[thread] AudioEncoder thread join begin");
        m_thread.join();
        LogDebug("[thread] AudioEncoder thread join end");
    }
    Destroy();
}

bool AudioEncoder::Init(const AudioStreamInfo& audioStreamInfo) {
    // 获取编码器上下文、启动编码器
    AVCodec* codec = avcodec_find_encoder(AV_CODEC_ID_AAC);
    if (codec == nullptr) {
        LogDebug("find codec fail");
        return false;
    }
    m_codecContext = avcodec_alloc_context3(codec);
    if (m_codecContext == nullptr) {
        LogDebug("alloc codec context fail");
        return false;
    }
    // 编码器上下文参数设置
    m_codecContext->sample_rate = 44100;
    m_codecContext->sample_fmt = AV_SAMPLE_FMT_FLTP;
    m_codecContext->channels = 2;
    m_codecContext->channel_layout = av_get_default_channel_layout(m_codecContext->channels);
    m_codecContext->bit_rate = 128000;
    m_codecContext->frame_size = 1024;
    m_codecContext->time_base = {1, m_codecContext->sample_rate};
    // 开启编码器
    if (avcodec_open2(m_codecContext, codec, nullptr) < 0) {
        LogDebug("open audio encoder fail");
        Destroy();
        return false;
    }
    // 预分配 AVPacket、AVFrame
    // 编码流程：将播放的 IAudioSamples 数据重采样为 AVFrame，然后压缩编码为 AVPacket，将这部分数据封装为 IAVPacket 送到 Muxer
    m_avPacket = av_packet_alloc();
    if (m_avPacket == nullptr) {
        LogDebug("audio encoder alloc packet fail");
        Destroy();
        return false;
    }
    m_avFrame = av_frame_alloc();
    if (m_avFrame == nullptr) {
        LogDebug("audio encoder alloc frame fail");
        Destroy();
        return false;
    }
    m_avFrame->sample_rate = m_codecContext->sample_rate;
    m_avFrame->channels = m_codecContext->channels;
    m_avFrame->channel_layout = m_codecContext->channel_layout;
    m_avFrame->format = m_codecContext->sample_fmt;
    m_avFrame->nb_samples = m_codecContext->frame_size;
    if (av_frame_get_buffer(m_avFrame, 0) < 0) {
        LogDebug("audio encoder frame get buffer fail");
        Destroy();
        return false;
    }
    // 重采样
    m_swrContext = swr_alloc_set_opts(nullptr,
        m_codecContext->channel_layout, m_codecContext->sample_fmt, m_codecContext->sample_rate, // 输出格式
        av_get_default_channel_layout(audioStreamInfo.channels), audioStreamInfo.sampleFormat, audioStreamInfo.sampleRate, // 输入格式
        0, nullptr
    );
    if (m_swrContext == nullptr || swr_init(m_swrContext) < 0) {
        LogDebug("swr context is null or init swr fail");
        Destroy();
        return false;
    }
    return true;
}

void AudioEncoder::SetListener(IAudioEncoder::Listener* listener) {
    std::lock_guard<std::mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void AudioEncoder::NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    if (audioSamples == nullptr) {
        return;
    }
    std::lock_guard<std::mutex> lock(m_queueMutex);
    m_audioQueue.push_back(audioSamples);
    m_notifier.Notify();
}

void AudioEncoder::ThreadLoop() {
    while (true) {
        m_notifier.Wait();
        if (m_stoped) {
            break;
        }
        std::shared_ptr<IAudioSamples> audioSamples;
        {
            std::lock_guard<std::mutex> lock(m_queueMutex);
            if (!m_audioQueue.empty()) {
                audioSamples = m_audioQueue.front();
                m_audioQueue.pop_front();
            }
        }
        if (audioSamples) {
            audioSamples->flags & AVFrameFlag::kEos ? EncodeFinish() : EncodeAudioSamples(audioSamples);
        }
    }
    std::lock_guard<std::mutex> lock(m_queueMutex);
    m_audioQueue.clear();
}

void AudioEncoder::EncodeAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    // 预处理，将 audioSamples 中的 data 数据重采样，将数据放到 AVFrame 中
    if (!m_avPacket || !m_avFrame) {
        return;
    }
    if (av_frame_make_writable(m_avFrame) < 0) {
        return;
    }
    // 转为 FLTP 需要将左右声道的数据分开存放
    const uint8_t* inData[1] = {reinterpret_cast<const uint8_t*>(audioSamples->pcmData.data())};
    uint8_t* outData[2] = {m_avFrame->data[0], m_avFrame->data[1]};
    int inSamples = audioSamples->pcmData.size() / audioSamples->channels;
    // 重采样，将 S16 转为 FLTP
    int outSamples = swr_convert(m_swrContext, outData, m_avFrame->nb_samples, inData, inSamples);
    if (outSamples < 0) {
        LogDebug("audio encoder swr convert fail");
        return;
    }
    m_avFrame->pts = m_pts;
    m_pts += m_avFrame->nb_samples;
    // 预处理结束，开始编码
    int res = avcodec_send_frame(m_codecContext, m_avFrame);
    if (res < 0) {
        return;
    }
    while (true) {
        res = avcodec_receive_packet(m_codecContext, m_avPacket);
        if (res == AVERROR(EAGAIN) || res == AVERROR_EOF) {
            return;
        }
        if (res < 0) {
            LogDebug("EncodeAudioSamples receive packet fail");
            return;
        }
        auto avPacket = std::make_shared<IAVPacket>(av_packet_clone(m_avPacket));
        avPacket->timeBase = m_codecContext->time_base;

        {
            std::lock_guard<std::mutex> lock(m_listenerMutex);
            if (m_listener) {
                m_listener->OnAudioEncoderNotifyPacket(avPacket);
            }
        }
        av_packet_unref(m_avPacket);
    }
}

void AudioEncoder::EncodeFinish() {
    int res = avcodec_send_frame(m_codecContext, nullptr);
    if (res < 0) {
        return;
    }
    while (true) {
        res = avcodec_receive_packet(m_codecContext, m_avPacket);
        if (res == AVERROR(EAGAIN) || res == AVERROR_EOF) {
            return;
        }
        if (res < 0) {
            LogDebug("EncodeAudioSamples receive packet fail");
            return;
        }
        auto avPacket = std::make_shared<IAVPacket>(av_packet_clone(m_avPacket));
        avPacket->timeBase = m_codecContext->time_base;

        {
            std::lock_guard<std::mutex> lock(m_listenerMutex);
            if (m_listener) {
                m_listener->OnAudioEncoderNotifyPacket(avPacket);
            }
        }
        av_packet_unref(m_avPacket);
    }
    std::lock_guard<std::mutex> lock(m_listenerMutex);
    m_listener->OnAudioEncoderNotifyFinish();
}

void AudioEncoder::Destroy() {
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
    if (m_swrContext) {
        swr_free(&m_swrContext);
        m_swrContext = nullptr;
    }
}
}
