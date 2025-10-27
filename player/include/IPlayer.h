#pragma once

#include <string>
#include <memory>

#include "IPlaybackListener.h"
#include "GLContext.h"
#include "IVideoDisplayView.h"
#include "IVideoFilter.h"
#include "IOpenFileListener.h"

namespace av {

struct IPlayer {
    static IPlayer* Create(std::shared_ptr<GLContext> glContext);

    virtual ~IPlayer() = default;

    virtual void SetPlaybackListener(std::shared_ptr<IPlaybackListener> listener) = 0;
    virtual void SetOpenFileListener(std::shared_ptr<IOpenFileListener> listener) = 0;
    virtual void SetVideoDisplayView(std::shared_ptr<IVideoDisplayView> view) = 0;

    virtual bool Open(const std::string& url) = 0;
    virtual void Play() = 0;
    virtual void Pause() = 0;
    virtual void Seek(double progress) = 0;

    virtual void AddVideoFilter(VideoFilterType type) = 0;
    virtual void RemoveVideoFilter(VideoFilterType type) = 0;

    virtual bool IsPlaying() = 0;
    virtual bool IsRecording() = 0;

    virtual void StartRecording(const std::string& path) = 0;
    virtual void StopRecording() = 0;
};

}