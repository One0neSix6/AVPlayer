#include "VideoPipeline.h"

#include "../utils/log.h"

namespace av {

IVideoPipeline* IVideoPipeline::Create(std::shared_ptr<GLContext> glContext) {
    return new VideoPipeline(glContext);
}

VideoPipeline::VideoPipeline(std::shared_ptr<GLContext> glContext) : m_glContext(glContext) {
    m_thread = std::thread(&VideoPipeline::ThreadLoop, this);
    LogDebug("VideoPipeline thread create success, threadId = ", m_thread.get_id());
}

VideoPipeline::~VideoPipeline() {
    VideoPipeline::Stop();
}

void VideoPipeline::SetListener(IVideoPipeline::Listener* listener) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void VideoPipeline::NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    if (!videoFrame) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        m_queue.push_back(videoFrame);
    }
    m_notifier.Notify();
}

void VideoPipeline::Stop() {
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        m_stoped = true;
    }
    m_notifier.Notify();
    if (m_thread.joinable()) {
        LogDebug("[thread] VideoPipeline thread join begin");
        m_thread.join();
        LogDebug("[thread] VideoPipeline thread join end");
    }
    QOpenGLExtraFunctions* f = QOpenGLContext::currentContext()->extraFunctions();
    f->glDeleteTextures(2, m_textureIds);
}

void VideoPipeline::ThreadLoop() {
    m_glContext->Initialize(GLContextIndex::VIDEO);
    m_glContext->MakeCurrent(GLContextIndex::VIDEO);

    QOpenGLExtraFunctions* f = QOpenGLContext::currentContext()->extraFunctions();
    f->initializeOpenGLFunctions();

    // 预先创建双缓冲纹理
    f->glGenTextures(2, m_textureIds);
    for (int i = 0; i < 2; ++i) {
        f->glBindTexture(GL_TEXTURE_2D, m_textureIds[i]);
        f->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        f->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        f->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        f->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        f->glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // 避免行对齐踩坑
    }
    f->glBindTexture(GL_TEXTURE_2D, 0);

    while (true) {
        m_notifier.Wait();
        if (m_stoped) {
            break;
        }
        if (!m_queue.empty()) {
            std::shared_ptr<IVideoFrame> frame = m_queue.front();
            m_queue.pop_front();
            PrepareVideoFrame(frame);
            f->glFinish();
            std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
            if (m_listener) {
                m_listener->OnVideoPipelineNotifyVideoFrame(frame);
            }
        }
    }
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        m_queue.clear();
    }

    m_glContext->DoneCurrent(GLContextIndex::VIDEO);
}

void VideoPipeline::PrepareVideoFrame(std::shared_ptr<IVideoFrame> frame) {
    QOpenGLExtraFunctions* f = QOpenGLContext::currentContext()->extraFunctions();
    frame->textureId = m_textureFlag ? m_textureIds[0] : m_textureIds[1];
    m_textureFlag = !m_textureFlag;
    f->glBindTexture(GL_TEXTURE_2D, frame->textureId);
    f->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
        frame->width, frame->height, 0, GL_RGBA, GL_UNSIGNED_BYTE, frame->data.data());
}
}
