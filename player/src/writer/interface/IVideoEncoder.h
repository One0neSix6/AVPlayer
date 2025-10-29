#pragma once

#include "GLContext.h"
#include "../define/RecordFileParam.h"
#include "../define/IAVPacket.h"
#include "../define/IVideoFrame.h"

namespace av {

struct IVideoEncoder {
    static IVideoEncoder* Create();
    virtual ~IVideoEncoder() = default;

    struct Listener {
        virtual ~Listener() = default;
        virtual void OnVideoEncoderNotifyPacket(std::shared_ptr<IAVPacket> packet) = 0;
        virtual void OnVideoEncoderNotifyFinish() = 0;
    };

    virtual bool Init(const RecordFileParam& param) = 0;
    virtual void SetListener(IVideoEncoder::Listener* listener) = 0;
    virtual void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) = 0;
};

}