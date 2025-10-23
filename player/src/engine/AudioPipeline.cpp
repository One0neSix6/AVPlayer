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
    std::lock_guard<std::mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void AudioPipeline::NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    // 这里可以加音频处理逻辑、回声消除、自动增益、混音等
    std::lock_guard<std::mutex> lock(m_listenerMutex);
    if (m_listener) {
        m_listener->OnAudioPipelineNotifyAudioSamples(audioSamples);
    }
}

}
