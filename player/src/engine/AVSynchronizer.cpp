#include "AVSynchronizer.h"

namespace av {

AVSynchronizer::AVSynchronizer() {
}

AVSynchronizer::~AVSynchronizer() {
}

void AVSynchronizer::SetListener(AVSynchronizer::Listener* listener) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void AVSynchronizer::NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
}

void AVSynchronizer::NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
}

}
