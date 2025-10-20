#pragma once

#include <memory>
#include <functional>

extern "C" {
#include "libavcodec/packet.h"
#include "libavutil/rational.h"
}

#include "BaseDef.h"

namespace av {
    struct IAVPacket {
        int flags{0}; // 标志位
        AVPacket* avPacket{nullptr}; // 指向 ffmpeg 的 AVPacket*
        AVRational timeBase{AVRational{0, 0}}; // 时间基数
        std::weak_ptr<std::function<void()>> releaseCallback; // 释放的回调函数

        explicit IAVPacket(AVPacket* packet) : avPacket(packet) {}

        virtual ~IAVPacket() {
            if (avPacket) {
                av_packet_free(&avPacket);
            }
            if (auto lockedPtr = releaseCallback.lock()) {
                (*lockedPtr)();
            }
        }

        float getTimeStamp() const {
            return avPacket ? avPacket->pts * 1.0f * timeBase.num / timeBase.den : -1.0f;
        }
    };
}