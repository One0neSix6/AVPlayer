#pragma once

namespace av {

struct IAudioEncoder {
    static IAudioEncoder* Create();
    virtual ~IAudioEncoder() = default;
};

}