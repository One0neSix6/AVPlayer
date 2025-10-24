#pragma once

#include <memory>

#include "../define/IVideoFrame.h"
#include "../define/IAVPacket.h"

extern "C" {
#include "libavformat/avformat.h"
}

namespace av {

struct IVideoDecoder {
    static IVideoDecoder* Create();

    virtual ~IVideoDecoder() = default;

    struct Listener {
        virtual ~Listener() = default;
        virtual void OnNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) = 0;
    };

    virtual void SetListener(IVideoDecoder::Listener* listener) = 0;
    virtual void SetStream(AVStream* stream) = 0;
    virtual void Decode(std::shared_ptr<IAVPacket> packet) = 0;

    virtual void Start() = 0;
    virtual void Pause() = 0;
    virtual void Stop() = 0;

    virtual int GetVideoWidth() = 0;
    virtual int GetVideoHeight() = 0;
};

}