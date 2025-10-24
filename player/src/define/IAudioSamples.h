#pragma once

#include <cstdint>
#include <vector>
#include <memory>
#include <functional>

#include "BaseDef.h"

namespace av {
    struct IAudioSamples {
        int flags{0}; // 标志位
        unsigned int sampleRate{0}; // 采样率
        unsigned int channels{0}; // 通道数

        int64_t pts; // 显示时间戳
        int64_t duration; // 持续时间
        int32_t timeBaseNum; // 时间基数分子
        int32_t timeBaseDen; // 时间基数分母

        std::vector<int16_t> pcmData; // 存储 pcm 数据
        size_t offset{0}; // 当前 pcm 数据的偏移量

        std::weak_ptr<std::function<void()>> releaseCallback;

        virtual ~IAudioSamples() {
            if (auto lockedPtr = releaseCallback.lock()) {
                (*lockedPtr)();
            }
        }

        double getTimeStamp() const {
            return pts * 1.0 * timeBaseNum / timeBaseDen;
        }
    };
}