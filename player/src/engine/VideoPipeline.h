#pragma once

#include <mutex>
#include <thread>
#include <deque>
#include <atomic>

#include "../interface/IVideoPipeline.h"
#include "../utils/SyncNotifier.h"
#include "GLContext.h"

namespace av {

class VideoPipeline : public IVideoPipeline {
public:
    VideoPipeline(std::shared_ptr<GLContext> glContext);
    ~VideoPipeline() override;

    void SetListener(IVideoPipeline::Listener* listener) override;
    void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;
    void Stop() override;
private:
    void ThreadLoop();
    void PrepareVideoFrame(std::shared_ptr<IVideoFrame> frame, int index);
private:
    std::recursive_mutex m_listenerMutex;
    IVideoPipeline::Listener* m_listener;

    SyncNotifier m_notifier;
    std::thread m_thread;

    std::deque<std::shared_ptr<IVideoFrame>> m_queue;
    std::mutex m_queueMutex;
    std::atomic<bool> m_stoped{false};

    std::shared_ptr<GLContext> m_glContext;

    // 使用两个纹理用于双缓冲
    unsigned int m_textureIds[2]{0, 0};
    unsigned int m_pboIds[2]{0, 0};
};

}