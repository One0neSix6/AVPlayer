#pragma once

#include "interface/IAudioEncoder.h"

namespace av {

class AudioEncoder : public IAudioEncoder {
public:
    AudioEncoder();
    ~AudioEncoder() override;
};

}