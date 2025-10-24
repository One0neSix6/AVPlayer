#pragma once

namespace av {

struct IPlaybackListener {
    virtual ~IPlaybackListener() = default;
    virtual void NotifyPlaybackTimeChange(double timestamp, double duration) = 0; // 更新播放器进度条位置
};

}