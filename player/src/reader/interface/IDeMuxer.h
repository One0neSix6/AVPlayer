#pragma once

#include <string>

#include "../define/IAVPacket.h"

extern "C" {
#include "libavformat/avformat.h"
}

namespace av {
    struct IDeMuxer {
        static IDeMuxer* Create();

        virtual ~IDeMuxer() = default;

        struct Listener {
            virtual ~Listener() = default;
            virtual void OnNotifyAudioStream(AVStream* audioStream) = 0;
            virtual void OnNotifyVideoStream(AVStream* videoStream) = 0;

            virtual void OnNotifyAudioPacket(std::shared_ptr<IAVPacket> packet) = 0;
            virtual void OnNotifyVideoPacket(std::shared_ptr<IAVPacket> packet) = 0;
        };

        virtual void SetListener(IDeMuxer::Listener* listener) = 0;
        virtual bool Open(const std::string& url) = 0;
        virtual void Start() = 0;
        virtual void Pause() = 0;
        virtual void Stop() = 0;
        virtual void Seek(double progress, bool isPlay) = 0;

        virtual double GetDuration() = 0;
    };
}