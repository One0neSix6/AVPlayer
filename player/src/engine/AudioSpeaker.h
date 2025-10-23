#pragma once

#include <list>
#include <memory>
#include <mutex>

#include "interface/IAudioSpeaker.h"

namespace av {

class AudioSpeaker final : public IAudioSpeaker {
public:
    AudioSpeaker(int channels, int sampleRate);
    ~AudioSpeaker() override;

    void PlayAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
    void Stop() override;
private:
    int m_channels;
    int m_sampleRate;

    std::list<std::shared_ptr<IAudioSamples>> m_audioQueue;
    std::mutex m_audioQueueMutex;
};

}