#include "GLContext.h"

namespace av {

GLContext::GLContext(QOpenGLContext* context) : m_sharedGLContext(context) {
}

GLContext::~GLContext() {
    DoneCurrent();
    Destroy();
}

void GLContext::Initialize() {
    if (!m_sharedGLContext) {
        return;
    }
    m_context = new QOpenGLContext();
    m_context->setShareContext(m_sharedGLContext);
    if (!m_context->create()) {
        return;
    }
    m_surface = new QOffscreenSurface();
    m_surface->create();
}

void GLContext::Destroy() {
    if (m_surface) {
        delete m_surface;
        m_surface = nullptr;
    }
    if (m_context) {
        delete m_context;
        m_context = nullptr;
    }
}

void GLContext::MakeCurrent() const {
    if (m_context && m_surface) {
        m_context->makeCurrent(m_surface);
    }
}

void GLContext::DoneCurrent() const {
    if (m_context) {
        m_context->doneCurrent();
    }
}

}
