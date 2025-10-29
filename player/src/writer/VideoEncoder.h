#pragma once

#include <memory>
#include <thread>
#include <mutex>
#include <deque>
#include <atomic>

#include "interface/IVideoEncoder.h"
#include "../utils/SyncNotifier.h"

extern "C" {
#include "libavcodec/avcodec.h"
#include "libswscale/swscale.h"
}

namespace av {

class VideoEncoder : public IVideoEncoder {
public:
    explicit VideoEncoder();
    ~VideoEncoder() override;

    bool Init(const VideoStreamInfo& videoStreamInfo) override;
    void SetListener(IVideoEncoder::Listener* listener) override;
    void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;
private:
    void ThreadLoop();
    void EncodeVideoFrame(std::shared_ptr<IVideoFrame> videoFrame);
    void EncodeVideoFinish();
    void Destroy();
private:
    IVideoEncoder::Listener* m_listener{nullptr};
    std::mutex m_listenerMutex;

    AVCodecContext* m_codecContext{nullptr};
    AVPacket* m_avPacket{nullptr};
    AVFrame* m_avFrame{nullptr};
    SwsContext* m_swsContext{nullptr};

    std::deque<std::shared_ptr<IVideoFrame>> m_videoQueue;
    std::mutex m_queueMutex;

    std::thread m_thread;
    SyncNotifier m_notifier;
    std::atomic<bool> m_stoped{false};
    int64_t m_pts{0};
};

}