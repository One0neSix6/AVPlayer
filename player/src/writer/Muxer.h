#pragma once

#include "interface/IMuxer.h"

namespace av {

class Muxer : public IMuxer {
public:
    Muxer();
    ~Muxer() override;

    bool Init(const std::string& filePath, const RecordFileParam& param) override;
    void NotifyAudioPacket(std::shared_ptr<IAVPacket> packet) override;
    void NotifyVideoPacket(std::shared_ptr<IAVPacket> packet) override;
};

}


