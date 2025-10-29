#pragma once

#include <memory>
#include <mutex>
#include <deque>
#include <thread>
#include <atomic>

#include "../define/IAudioSamples.h"
#include "../define/IVideoFrame.h"
#include "../utils/SyncNotifier.h"
#include "GLContext.h"

namespace av {

class AVSynchronizer {
public:
    explicit AVSynchronizer(std::shared_ptr<GLContext> glContext);
    ~AVSynchronizer();

    struct Listener {
        virtual ~Listener() = default;
        virtual void OnAVSynchronizerNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) = 0;
        virtual void OnAVSynchronizerNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) = 0;
    };

    void SetListener(AVSynchronizer::Listener* listener);

    void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples);
    void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame);

    void Reset(); // seek 触发
private:
    void Start();
    void Stop();
    void ThreadLoop();
    void Synchronize();
private:
    // 存储上一帧音视频数据的时间戳，用于同步，目前同步策略以音频的时间戳为基准，视频去同步音频。
    struct StreamInfo {
        double currentTimeStamp{0.0};
        void Reset() {
            currentTimeStamp = 0.0;
        }
    };

    std::mutex m_listenerMutex;
    AVSynchronizer::Listener* m_listener{nullptr};

    SyncNotifier m_notifier;

    // 接收 Player 传入的还没同步的音视频原始数据的队列
    std::mutex m_queueMutex;
    std::deque<std::shared_ptr<IAudioSamples>> m_audioQueue;
    std::deque<std::shared_ptr<IVideoFrame>> m_videoQueue;

    std::thread m_thread; // 音画同步线程
    std::atomic<bool> m_stoped{false};

    AVSynchronizer::StreamInfo m_audioStreamInfo;
    AVSynchronizer::StreamInfo m_videoStreamInfo;
    const double syncThreshold = 0.05; // 时间差在 50ms 内的数据正常播放

    std::shared_ptr<GLContext> m_glContext;

    std::atomic<bool> m_reset{false};
};

}