#pragma once

#include <memory>
#include <string>

#include <define/IAudioSamples.h>
#include <define/IVideoFrame.h>

namespace av {

struct IFileReader {

    virtual ~IFileReader() = default;

    static IFileReader* Create();

    struct Listener {
        virtual ~Listener() = default;

        virtual void OnFileReaderNotifyAudioSamples(std::shared_ptr<IAudioSamples>) = 0;
        virtual void OnFileReaderNotifyVideoFrame(std::shared_ptr<IVideoFrame>) = 0;

        virtual void OnFileReaderNotifyAudioFinished() = 0;
        virtual void OnFileReaderNotifyVideoFinished() = 0;
    };

    virtual void SetListener(Listener* listener) = 0;

    virtual bool Open(const std::string& url) = 0;
};

}