#pragma once

#include "GLContext.h"

namespace av {

struct IVideoEncoder {
    static IVideoEncoder* Create(GLContext& glContext);
    virtual ~IVideoEncoder() = default;
};

}