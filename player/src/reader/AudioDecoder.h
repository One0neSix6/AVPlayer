#pragma once

#include <mutex>

#include "interface/IAudioDecoder.h"

extern "C" {
#include "libavcodec/avcodec.h"
#include "libswresample/swresample.h"
}

namespace av {

class AudioDecoder final : public IAudioDecoder {
public:
    AudioDecoder(unsigned int channels, unsigned int sampleRate);
    ~AudioDecoder() override;

    void SetListener(IAudioDecoder::Listener* listener) override;
    void SetStream(AVStream* stream) override;
    void Decode(std::shared_ptr<IAVPacket>) override;
private:
    void CleanUpContext();
private:
    unsigned int m_targetChannels;
    unsigned int m_targetSampleRate;
    // 数据回调
    IAudioDecoder::Listener* m_listener{nullptr};
    std::recursive_mutex m_listenerMutex;
    // 解码 & 重采样
    std::mutex m_contextMutex;
    AVCodecContext* m_codecContext{nullptr}; // 解码器上下文
    SwrContext* m_swrContext{nullptr}; // 重采样上下文
};

}

