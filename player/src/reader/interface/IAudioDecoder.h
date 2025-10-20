#pragma once

#include <memory>

#include "define/IAudioSamples.h"
#include "define/IAVPacket.h"

extern "C" {
#include "libavformat/avformat.h"
}

namespace av {

struct IAudioDecoder {

    static IAudioDecoder* Create(unsigned int channels, unsigned int sampleRate);

    virtual ~IAudioDecoder() = default;

    struct Listener {
        virtual ~Listener() = default;
        virtual void onNotifyAudioSamples(std::shared_ptr<IAudioSamples>) = 0;
    };

    virtual void SetListener(IAudioDecoder::Listener* listener) = 0;
    virtual void SetStream(AVStream* stream) = 0;
    virtual void Decode(std::shared_ptr<IAVPacket>) = 0;
};

}
