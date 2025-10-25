#include "OpenGLWidget.h"

OpenGLWidget::OpenGLWidget(QWidget *parent) : QOpenGLWidget(parent) {
    m_videoDisplayView = std::shared_ptr<av::IVideoDisplayView>(av::IVideoDisplayView::Create());
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

std::shared_ptr<av::IVideoDisplayView> OpenGLWidget::GetVideoDisplayView() {
    return m_videoDisplayView;
}

void OpenGLWidget::initializeGL() {
    if (m_videoDisplayView) {
        m_videoDisplayView->InitializeGL();
    }
}

void OpenGLWidget::resizeGL(int w, int h) {
    m_glWidth = w * devicePixelRatio();
    m_glHeight = h * devicePixelRatio();
}

void OpenGLWidget::paintGL() {
    if (m_videoDisplayView) {
        m_videoDisplayView->Render(m_glWidth, m_glHeight, 0.0f, 0.0f, 0.0f);
    }
    update();
}