#pragma once

#include <string>

namespace av {

struct IPlayer {
    static IPlayer* Create();

    virtual ~IPlayer() = default;

    virtual bool Open(const std::string& url) = 0;
    virtual void Play() = 0;
    virtual void Pause() = 0;

    virtual bool IsPlaying() = 0;
};

}