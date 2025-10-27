#pragma once

#include "interface/IAudioEncoder.h"

namespace av {

class AudioEncoder : public IAudioEncoder {
public:
    AudioEncoder();
    ~AudioEncoder() override;

    bool Init(const RecordFileParam& param) override;
    void SetListener(IAudioEncoder::Listener* listener) override;
    void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
};

}