#pragma once

#include "GLContext.h"

namespace av {

struct GLUtils {
    static unsigned int CompileAndLinkProgram(const char* vertexShaderSource, const char* fragmentShaderSource);
};

}