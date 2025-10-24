#pragma once

#include <memory>

#include "../define/IAudioSamples.h"

namespace av {

struct IAudioPipeline {
    static IAudioPipeline* Create();

    virtual ~IAudioPipeline() = default;

    struct Listener {
        virtual ~Listener() = default;
        virtual void OnAudioPipelineNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) = 0;
    };

    virtual void SetListener(IAudioPipeline::Listener* listener) = 0;
    virtual void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) = 0;
};

}