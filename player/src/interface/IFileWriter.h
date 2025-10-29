#pragma once

#include <string>

#include "GLContext.h"
#include "../define/RecordFileParam.h"
#include "../define/IAudioSamples.h"
#include "../define/IVideoFrame.h"

namespace av {

struct IFileWriter {
    static IFileWriter* Create();
    virtual ~IFileWriter() = default;

    virtual bool Start(const std::string& filePath, const RecordFileParam& param) = 0;
    virtual void Stop() = 0;

    virtual void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) = 0;
    virtual void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) = 0;

    virtual void NotifyAudioFinish() = 0;
    virtual void NotifyVideoFinish() = 0;
};

}