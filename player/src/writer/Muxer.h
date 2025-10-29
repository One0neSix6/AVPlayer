#pragma once

#include <mutex>
#include <memory>

#include "interface/IMuxer.h"

extern "C" {
#include "libavformat/avformat.h"
}

namespace av {

class Muxer : public IMuxer {
public:
    Muxer();
    ~Muxer() override;

    bool Init(const std::string& filePath, const RecordFileParam& param) override;
    void NotifyAudioPacket(std::shared_ptr<IAVPacket> packet) override;
    void NotifyVideoPacket(std::shared_ptr<IAVPacket> packet) override;

    void NotifyAudioFinish() override;
    void NotifyVideoFinish() override;
private:
    struct StreamInfo {
        AVStream* stream{nullptr};
        bool isFinish{nullptr};
    };
private:
    AVFormatContext* m_formatContext{nullptr};
    std::mutex m_formatContextMutex;

    StreamInfo m_audioInfo;
    StreamInfo m_videoInfo;

    std::mutex m_muxerMutex;
};

}


