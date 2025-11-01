#pragma once

#include <memory>

#include "../define/IAudioSamples.h"

namespace av {

struct IAudioSpeaker {
    static IAudioSpeaker* Create(int channels, int sampleRate);

    virtual ~IAudioSpeaker() = default;

    virtual void PlayAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) = 0;
    virtual void Stop() = 0;
};

}