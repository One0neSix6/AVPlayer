#include "GLContext.h"

#include "../utils/log.h"

namespace av {

GLContext::GLContext(QOpenGLContext* context) : m_sharedGLContext(context) {
    constexpr int count = static_cast<int>(GLContextIndex::COUNT);
    for (int i = 0; i < count; i++) {
        m_surfaces.emplace_back(new QOffscreenSurface()); // QOffscreenSurface 在 GUI 线程预创建
        m_surfaces[i]->create();
    }
    m_glContexts.resize(count);
    LogDebug("GLContext Constructor, threadId = ", std::this_thread::get_id);
}

GLContext::~GLContext() {
    for (int i = 0; i < static_cast<int>(GLContextIndex::COUNT); i++) {
        DoneCurrent(static_cast<GLContextIndex>(i));
        Destroy(static_cast<GLContextIndex>(i));
    }
    LogDebug("GLContext DeConstructor, threadId = ", std::this_thread::get_id);
}

void GLContext::Initialize(GLContextIndex contextIndex) {
    if (!m_sharedGLContext) {
        return;
    }
    if (const int index = static_cast<int>(contextIndex); !m_glContexts[index]) {
        m_glContexts[index] = new QOpenGLContext();
        m_glContexts[index]->setShareContext(m_sharedGLContext);
        m_glContexts[index]->create();
    }
}

void GLContext::Destroy(GLContextIndex contextIndex) {
    const int index = static_cast<int>(contextIndex);
    if (m_surfaces[index]) {
        delete m_surfaces[index];
        m_surfaces[index] = nullptr;
    }
    if (m_glContexts[index]) {
        delete m_glContexts[index];
        m_glContexts[index] = nullptr;
    }
}

void GLContext::MakeCurrent(GLContextIndex contextIndex) const {
    const int index = static_cast<int>(contextIndex);
    if (m_glContexts[index] && m_surfaces[index]) {
        m_glContexts[index]->makeCurrent(m_surfaces[index]);
    }
}

void GLContext::DoneCurrent(GLContextIndex contextIndex) const {
    const int index = static_cast<int>(contextIndex);
    if (m_glContexts[index]) {
        m_glContexts[index]->doneCurrent();
    }
}

}
