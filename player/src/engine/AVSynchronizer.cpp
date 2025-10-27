#include "AVSynchronizer.h"

#include "../test/debug.h"

namespace av {

AVSynchronizer::AVSynchronizer(std::shared_ptr<GLContext> glContext) : m_glContext(glContext) {
    Start();
}

AVSynchronizer::~AVSynchronizer() {
    Stop();
}

void AVSynchronizer::SetListener(AVSynchronizer::Listener* listener) {
    std::lock_guard<std::mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void AVSynchronizer::NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    if (!audioSamples) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        if (audioSamples->flags & AVFrameFlag::kFlush) {
            m_audioQueue.clear();
        }
        m_audioQueue.push_back(audioSamples);
    }
    m_notifier.Notify();
}

void AVSynchronizer::NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    if (!videoFrame) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        if (videoFrame->flags & AVFrameFlag::kFlush) {
            m_videoQueue.clear();
        }
        m_videoQueue.push_back(videoFrame);
    }
    m_notifier.Notify();
}

void AVSynchronizer::Reset() {
    m_reset = true;
    m_notifier.Notify();
}

void AVSynchronizer::Start() {
    m_stoped = false;
    m_audioStreamInfo.Reset();
    m_videoStreamInfo.Reset();
    m_thread = std::thread(&AVSynchronizer::ThreadLoop, this);
    LogDebug("AVSynchronizer thread create success, threadId = ", m_thread.get_id());
}

void AVSynchronizer::Stop() {
    m_stoped = true;
    m_notifier.Notify();
    if (m_thread.joinable()) {
        LogDebug("[thread] AVSynchronizer thread join begin");
        m_thread.join();
        LogDebug("[thread] AVSynchronizer thread join end");
    }
}

void AVSynchronizer::ThreadLoop() {
    m_glContext->Initialize(GLContextIndex::SYNC);
    m_glContext->MakeCurrent(GLContextIndex::SYNC);
    while (true) {
        m_notifier.Wait(100);
        if (m_stoped) {
            break;
        }
        if (m_reset) {
            m_audioQueue.clear();
            m_videoQueue.clear();
            m_reset = false;
        }
        Synchronize();
    }
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        m_videoQueue.clear(); // 只清空视频数据队列即可，在 Synchronize 方法中音频队列已经清空了
    }
    m_glContext->DoneCurrent(GLContextIndex::SYNC);
}

void AVSynchronizer::Synchronize() {
    std::lock_guard<std::mutex> lock(m_queueMutex);
    // 处理音频数据
    // 音频数据为基准数据，仅仅更新当前音频数据的时间戳，提供给视频做参考
    while (!m_audioQueue.empty()) {
        auto cur = m_audioQueue.front();
        if (cur->flags & AVFrameFlag::kFlush) {
            m_audioQueue.clear();
            m_videoQueue.clear();
            continue;
        }
        m_audioStreamInfo.currentTimeStamp = cur->getTimeStamp();
        m_audioQueue.pop_front();
        std::lock_guard<std::mutex> listenerLock(m_listenerMutex);
        if (m_listener) {
            m_listener->OnAVSynchronizerNotifyAudioSamples(cur);
        }
    }
    // 处理视频数据
    while (!m_videoQueue.empty()) {
        auto cur = m_videoQueue.front();

        if (cur->flags & AVFrameFlag::kFlush) {
            m_audioQueue.clear();
            m_videoQueue.clear();
            continue;
        }

        double diff = m_audioStreamInfo.currentTimeStamp - cur->getTimeStamp();

        if (diff > syncThreshold) {
            // 视频落后太多，不断处理视频数据，直到时间差在可控范围内
            m_videoQueue.pop_front();
            // m_videoStreamInfo.currentTimeStamp = cur->getTimeStamp(); // [可选] 暂时用不到视频时间戳，可以不更新
            std::lock_guard<std::mutex> listenerLock(m_listenerMutex);
            if (m_listener) {
                m_listener->OnAVSynchronizerNotifyVideoFrame(cur);
            }
            continue;
        }
        if (diff < -syncThreshold) {
            // 音频落后太多，暂时不处理视频帧
            break;
        }
        // 合理范围内，处理一帧数据即可
        m_videoQueue.pop_front();
        // m_videoStreamInfo.currentTimeStamp = cur->getTimeStamp(); // [可选] 暂时用不到视频时间戳，可以不更新
        std::lock_guard<std::mutex> listenerLock(m_listenerMutex);
        if (m_listener) {
            m_listener->OnAVSynchronizerNotifyVideoFrame(cur);
        }
        break;
    }
}
}
