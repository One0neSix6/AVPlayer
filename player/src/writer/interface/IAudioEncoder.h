#pragma once

#include <memory>

#include "../define/FileParam.h"
#include "../define/IAVPacket.h"
#include "../define/IAudioSamples.h"

namespace av {

struct IAudioEncoder {
    static IAudioEncoder* Create();
    virtual ~IAudioEncoder() = default;

    struct Listener {
        virtual ~Listener() = default;
        virtual void OnAudioEncoderNotifyPacket(std::shared_ptr<IAVPacket> packet) = 0;
        virtual void OnAudioEncoderNotifyFinish() = 0;
    };

    virtual bool Init(const AudioStreamInfo& audioStreamInfo) = 0;
    virtual void SetListener(IAudioEncoder::Listener* listener) = 0;
    virtual void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) = 0;
};

}