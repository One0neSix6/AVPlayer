#pragma once

#include <memory>

#include "../define/IAudioSamples.h"

namespace av {

struct IAudioSpeaker {
    static IAudioSpeaker* Create(unsigned int channels, unsigned int sampleRate);

    virtual ~IAudioSpeaker() = default;

    virtual void PlayAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) = 0;
    virtual void Play() = 0;
    virtual void Pause() = 0;
    virtual void Stop() = 0;
};

}