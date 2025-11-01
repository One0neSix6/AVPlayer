#pragma once

#include <mutex>
#include <fstream>
#include <filesystem>

#include "../interface/IAudioPipeline.h"

namespace av {

class AudioPipeline final : public IAudioPipeline {
public:
    AudioPipeline();
    ~AudioPipeline() override;

    void SetListener(IAudioPipeline::Listener* listener) override;
    void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
private:
    IAudioPipeline::Listener* m_listener{nullptr};
    std::mutex m_listenerMutex;

    std::ofstream m_pcmFile;
};

}