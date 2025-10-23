#include "AudioSpeaker.h"

namespace av {

IAudioSpeaker* IAudioSpeaker::Create(const int channels, const int sampleRate) {
    return new AudioSpeaker(channels, sampleRate);
}

AudioSpeaker::AudioSpeaker(const int channels, const int sampleRate) : m_channels(channels), m_sampleRate(sampleRate) {

}

AudioSpeaker::~AudioSpeaker() {
}

void AudioSpeaker::PlayAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    std::lock_guard<std::mutex> lock(m_audioQueueMutex);
    m_audioQueue.push_back(audioSamples);
}

void AudioSpeaker::Stop() {

}

}
