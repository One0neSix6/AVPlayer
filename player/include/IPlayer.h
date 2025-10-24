#pragma once

#include <string>
#include <memory>

#include "IPlaybackListener.h"

namespace av {

struct IPlayer {
    static IPlayer* Create();

    virtual ~IPlayer() = default;

    virtual void SetPlaybackListener(std::shared_ptr<IPlaybackListener> listener) = 0;

    virtual bool Open(const std::string& url) = 0;
    virtual void Play() = 0;
    virtual void Pause() = 0;

    virtual bool IsPlaying() = 0;
};

}