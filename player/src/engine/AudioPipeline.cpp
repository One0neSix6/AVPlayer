#include "AudioPipeline.h"

namespace av {

IAudioPipeline* IAudioPipeline::Create() {
    return new AudioPipeline();
}

AudioPipeline::AudioPipeline() {
}

AudioPipeline::~AudioPipeline() {
}

void AudioPipeline::SetListener(IAudioPipeline::Listener* listener) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void AudioPipeline::NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {

}

}
