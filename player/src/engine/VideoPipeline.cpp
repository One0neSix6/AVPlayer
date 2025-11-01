#include "VideoPipeline.h"

#include <utility>

#include "../utils/log.h"

namespace av {

IVideoPipeline* IVideoPipeline::Create(std::shared_ptr<GLContext> glContext) {
    return new VideoPipeline(std::move(glContext));
}

VideoPipeline::VideoPipeline(std::shared_ptr<GLContext> glContext) : m_glContext(std::move(glContext)) {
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
}

void VideoPipeline::ThreadLoop() {
    m_glContext->Initialize();
    m_glContext->MakeCurrent();

    QOpenGLExtraFunctions* f = QOpenGLContext::currentContext()->extraFunctions();
    f->initializeOpenGLFunctions();

    bool initTextureFlag = false;
    int index = 0;

    while (true) {
        m_notifier.Wait();
        if (m_stoped) {
            break;
        }
        std::lock_guard<std::mutex> lock(m_queueMutex);
        if (m_queue.empty()) {
            continue;
        }
        std::shared_ptr<IVideoFrame> frame = m_queue.front();
        m_queue.pop_front();
        if (!initTextureFlag) {
            f->glGenTextures(2, m_textureIds);
            f->glGenBuffers(2, m_pboIds);
            for (int i = 0; i < 2; i++) {
                f->glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_pboIds[i]);
                f->glBufferData(GL_PIXEL_UNPACK_BUFFER, frame->width * frame->height * 4, nullptr, GL_STREAM_DRAW);
                f->glBindTexture(GL_TEXTURE_2D, m_textureIds[i]);
                f->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                f->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                f->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                f->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

                f->glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // 避免行对齐踩坑
                f->glTexImage2D(GL_TEXTURE_2D, 0,
                    GL_RGBA, frame->width, frame->height,
                    0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
            }
            f->glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
            f->glBindTexture(GL_TEXTURE_2D, 0);
            initTextureFlag = true;
        }
        PrepareVideoFrame(frame, index);
        index = (index + 1) % 2;
        f->glFinish();
        std::lock_guard<std::recursive_mutex> listenerLock(m_listenerMutex);
        if (m_listener) {
            m_listener->OnVideoPipelineNotifyVideoFrame(frame);
        }
    }
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        m_queue.clear();
    }
    if (initTextureFlag) {
        f->glDeleteTextures(2, m_textureIds);
        f->glDeleteBuffers(2, m_pboIds);
    }
    m_glContext->DoneCurrent();
}

void VideoPipeline::PrepareVideoFrame(std::shared_ptr<IVideoFrame> frame, const int index) {
    QOpenGLExtraFunctions* f = QOpenGLContext::currentContext()->extraFunctions();
    frame->textureId = m_textureIds[index];
    int nextIndex = (index + 1) % 2;
    int dataSize = frame->width * frame->height * 4;

    // CPU 写当前 index 的数据
    f->glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_pboIds[index]);
    void* ptr = f->glMapBufferRange(
        GL_PIXEL_UNPACK_BUFFER,
        0,
        dataSize,
        GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_BUFFER_BIT
    );
    if (ptr) {
        memcpy(ptr, frame->data.data(), dataSize);
        f->glUnmapBuffer(GL_PIXEL_UNPACK_BUFFER);
    }
    // GPU 将下一个 index 作为纹理源
    f->glBindTexture(GL_TEXTURE_2D, frame->textureId);
    f->glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_pboIds[nextIndex]);
    f->glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0,
        frame->width, frame->height, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    f->glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
}
}
