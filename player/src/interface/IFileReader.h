#pragma once

#include <memory>
#include <string>

#include "../define/IAudioSamples.h"
#include "../define/IVideoFrame.h"
#include "../define/FileParam.h"

namespace av {

struct IFileReader {

    virtual ~IFileReader() = default;

    static IFileReader* Create();

    struct Listener {
        virtual ~Listener() = default;

        virtual void OnFileReaderNotifyAudioSamples(std::shared_ptr<IAudioSamples>) = 0;
        virtual void OnFileReaderNotifyVideoFrame(std::shared_ptr<IVideoFrame>) = 0;

        virtual void OnFileReaderNotifyOpenFileSuccess(const FileParam& param) = 0;
    };

    virtual void SetListener(Listener* listener) = 0;

    virtual bool Open(const std::string& url) = 0;
    virtual void Start() = 0;
    virtual void Pause() = 0;
    virtual void Stop() = 0;
    virtual void Seek(double progress, bool isPlay) = 0;

    virtual double GetDuration() = 0;
};

}