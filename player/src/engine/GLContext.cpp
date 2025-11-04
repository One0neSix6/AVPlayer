#include "GLContext.h"

#include "../utils/log.h"

namespace av {

GLContext::GLContext(QOpenGLContext* context) : m_sharedGLContext(context), m_surface(new QOffscreenSurface()) {
    m_surface->create();
    LogDebug("GLContext Constructor, threadId = ", std::this_thread::get_id());
}

GLContext::~GLContext() {
    DoneCurrent();
    Destroy();
    LogDebug("GLContext DeConstructor, threadId = ", std::this_thread::get_id());
}

void GLContext::Initialize() {
    if (!m_sharedGLContext) {
        return;
    }
    m_glContext = new QOpenGLContext();
    m_glContext->setShareContext(m_sharedGLContext);
    m_glContext->create();
}

void GLContext::Destroy() {
    if (m_surface) {
        delete m_surface;
        m_surface = nullptr;
    }
    if (m_glContext) {
        delete m_glContext;
        m_glContext = nullptr;
    }
}

void GLContext::MakeCurrent() const {
    if (m_glContext && m_surface) {
        m_glContext->makeCurrent(m_surface);
    }
}

void GLContext::DoneCurrent() const {
    if (m_glContext) {
        m_glContext->doneCurrent();
    }
}

}
