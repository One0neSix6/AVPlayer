#pragma once

#include <cstdint>
#include <memory>
#include <functional>

#include "IGLContext.h"
#include "BaseDef.h"

namespace av {
    struct IVideoFrame {
        int flags{0}; // 标志位
        unsigned int width{0};
        unsigned int height{0};
        int64_t pts{0}; // 显示时间戳
        int64_t duration{0}; // 持续时间
        int32_t timeBaseNum{1}; // 时间基数分子
        int32_t timeBaseDen{1}; // 时间基数分母
        std::shared_ptr<uint8_t> data; // RGBA 数据
        unsigned int textureId{0}; // OpenGL 纹理 ID

        std::weak_ptr<std::function<void()>> releaseCallBack;

        virtual ~IVideoFrame() {
            if (textureId) {
                glDeleteTextures(1, &textureId);
            }
            if (auto lockedPtr = releaseCallBack.lock()) {
                (*lockedPtr)();
            }
        }

        float getTimeStamp() const {
            return pts * 1.0f * timeBaseNum / timeBaseDen;
        }
    };
}
