#pragma once

#include "interface/IDeMuxer.h"
#include "../utils/SyncNotifier.h"

#include <mutex>
#include <atomic>
#include <functional>
#include <thread>

extern "C" {
#include "libavformat/avformat.h"
}

namespace av {

class DeMuxer final : public IDeMuxer {
public:
    DeMuxer();
    ~DeMuxer() override;
    void SetListener(IDeMuxer::Listener* listener) override;
    bool Open(const std::string& url) override;
    void Start() override;
    void Pause() override;
    void Stop() override;

    double GetDuration() override;
private:
    struct StreamInfo {
        int index{-1};
        std::atomic<int> pipelineResourceCount{3}; // 数据缓冲区大小
        std::shared_ptr<std::function<void()>> pipelineReleaseCallback; // 用于恢复缓冲区大小的回调
    };

    void ThreadLoop();
    bool ReadAndSendPacket();

    void ReleaseAudioPiplineResource();
    void ReleaseVideoPiplineResource();
private:
    AVFormatContext* m_formatCtx{nullptr};
    std::mutex m_formatMutex;
    StreamInfo m_audioStream;
    StreamInfo m_videoStream;

    std::recursive_mutex m_listenerMutex;
    IDeMuxer::Listener* m_listener;

    // 暂停、停止标志位
    std::atomic<bool> m_paused{true};
    std::atomic<bool> m_stoped{false};

    SyncNotifier m_notifier;
    std::thread m_thread;
};

}
