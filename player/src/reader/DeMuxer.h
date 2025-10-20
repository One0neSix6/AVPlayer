#pragma once

#include "interface/IDeMuxer.h"

#include <mutex>

extern "C" {
#include "libavformat/avformat.h"
}

namespace av {

class DeMuxer final : public IDeMuxer {
public:
    DeMuxer();
    ~DeMuxer() override;

    bool Open(const std::string& url) override;
private:
    struct StreamInfo {
        int index{-1};
    };
private:
    AVFormatContext* m_formatCtx{nullptr};
    std::mutex m_formatMutex;
    StreamInfo m_audioStream;
    StreamInfo m_videoStream;
};

}
