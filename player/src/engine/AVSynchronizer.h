#pragma once

#include <memory>
#include <mutex>

#include "define/IAudioSamples.h"
#include "define/IVideoFrame.h"

namespace av {

class AVSynchronizer {
public:
    AVSynchronizer();
    ~AVSynchronizer();

    struct Listener {
        virtual ~Listener() = default;
        virtual void OnAVSynchronizerNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) = 0;
        virtual void OnAVSynchronizerNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) = 0;
    };

    void SetListener(AVSynchronizer::Listener* listener);

    void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples);
    void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame);
private:
    std::recursive_mutex m_listenerMutex;
    AVSynchronizer::Listener* m_listener{nullptr};
};

}