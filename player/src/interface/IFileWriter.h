#pragma once

#include <string>

#include "GLContext.h"
#include "../define/RecordFileParam.h"

namespace av {

struct IFileWriter {
    static IFileWriter* Create(GLContext& glContext);
    virtual ~IFileWriter() = default;

    virtual bool Start(const std::string& filePath, const RecodeFileParam& param) = 0;
    virtual void Stop() = 0;
};

}