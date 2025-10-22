#pragma once

#include <mutex>

#include "interface/IAudioPipeline.h"

namespace av {

class AudioPipeline : public IAudioPipeline {
public:
    AudioPipeline();
    ~AudioPipeline() override;

    void SetListener(IAudioPipeline::Listener* listener) override;
    void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
private:
    IAudioPipeline::Listener* m_listener{nullptr};
    std::recursive_mutex m_listenerMutex;
};

}