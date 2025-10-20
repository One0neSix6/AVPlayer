#include "AudioDecoder.h"

namespace av {

IAudioDecoder* IAudioDecoder::Create(unsigned int channels, unsigned int sampleRate) {
    return new AudioDecoder(channels, sampleRate);
}

AudioDecoder::AudioDecoder(unsigned int channels, unsigned int sampleRate)
    : m_targetChannels(channels), m_targetSampleRate(sampleRate) {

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

}

void AudioDecoder::Decode(std::shared_ptr<IAVPacket>) {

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
