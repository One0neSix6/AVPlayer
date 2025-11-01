#include "AudioPipeline.h"

namespace av {

IAudioPipeline* IAudioPipeline::Create() {
    return new AudioPipeline();
}

AudioPipeline::AudioPipeline() {
#ifdef DEBUG
    const std::string filePath = "Debug/audio.pcm";
    if (std::filesystem::exists(filePath)) {
        std::filesystem::remove(filePath);
    }
    m_pcmFile.open(filePath, std::ios::out | std::ios::binary | std::ios::app);
#endif
}

AudioPipeline::~AudioPipeline() {
#ifdef DEBUG
    m_pcmFile.close();
#endif
}

void AudioPipeline::SetListener(IAudioPipeline::Listener* listener) {
    std::lock_guard<std::mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void AudioPipeline::NotifyAudioSamples(const std::shared_ptr<IAudioSamples> audioSamples) {
    if (!audioSamples) {
        return;
    }
    // 这里可以加音频处理逻辑、回声消除、自动增益、混音等
    std::lock_guard<std::mutex> lock(m_listenerMutex);
    if (m_listener) {
        m_listener->OnAudioPipelineNotifyAudioSamples(audioSamples);
    }
#ifdef DEBUG
    m_pcmFile.write(reinterpret_cast<const char*>(audioSamples->pcmData.data()), audioSamples->pcmData.size() * sizeof(int16_t));
#endif
}

}
