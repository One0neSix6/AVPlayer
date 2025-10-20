#pragma once

#include <string>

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
        };
        virtual void SetListener(IDeMuxer::Listener* listener) = 0;
        virtual bool Open(const std::string& url) = 0;
    };
}