#include "Muxer.h"

namespace av {

IMuxer* IMuxer::Create() {
    return new Muxer();
}

Muxer::Muxer() {

}

Muxer::~Muxer() {

}

bool Muxer::Init(const std::string& filePath, const RecordFileParam& param) {
    return true;
}

void Muxer::NotifyAudioPacket(std::shared_ptr<IAVPacket> packet) {
}

void Muxer::NotifyVideoPacket(std::shared_ptr<IAVPacket> packet) {
}
}
