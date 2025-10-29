#pragma once

#include <string>
#include <memory>

#include "../define/RecordFileParam.h"
#include "../define/IAVPacket.h"

namespace av {

struct IMuxer {
    static IMuxer* Create();
    virtual ~IMuxer() = default;

    virtual bool Init(const std::string& filePath, const RecordFileParam& param) = 0;
    virtual void NotifyAudioPacket(std::shared_ptr<IAVPacket> packet) = 0;
    virtual void NotifyVideoPacket(std::shared_ptr<IAVPacket> packet) = 0;

    virtual void NotifyAudioFinish() = 0;
    virtual void NotifyVideoFinish() = 0;
};

}


