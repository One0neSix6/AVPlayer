#pragma once

#include <memory>

#include "../define/IAudioSamples.h"
#include "../define/IAVPacket.h"
#include "../define/FileParam.h"

extern "C" {
#include "libavformat/avformat.h"
#include "libavutil/opt.h"
}

namespace av {

struct IAudioDecoder {

    static IAudioDecoder* Create(unsigned int targetChannels, unsigned int targetSampleRate);

    virtual ~IAudioDecoder() = default;

    struct Listener {
        virtual ~Listener() = default;
        virtual void OnNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) = 0;
        virtual void OnNotifySetAudioStreamSuccess(const AudioStreamInfo& info) = 0;
    };

    virtual void SetListener(IAudioDecoder::Listener* listener) = 0;
    virtual void SetStream(AVStream* stream) = 0;
    virtual void Decode(std::shared_ptr<IAVPacket> packet) = 0;

    virtual void Start() = 0;
    virtual void Pause() = 0;
    virtual void Stop() = 0;
};

}
