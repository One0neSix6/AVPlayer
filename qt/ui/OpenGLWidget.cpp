#include "OpenGLWidget.h"

OpenGLWidget::OpenGLWidget(QWidget *parent) : QOpenGLWidget(parent) {
    m_videoDisplayView = std::shared_ptr<av::IVideoDisplayView>(av::IVideoDisplayView::Create());
    // 禁止 Qt 默认的背景填充
    setAutoFillBackground(false);
    // 设置不透明绘制事件，避免背景颜色干扰
    setAttribute(Qt::WA_OpaquePaintEvent);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

std::shared_ptr<av::IVideoDisplayView> OpenGLWidget::GetVideoDisplayView() {
    return m_videoDisplayView;
}

void OpenGLWidget::initializeGL() {
    if (m_videoDisplayView) {
        m_videoDisplayView->InitializeGL();
    }

    // 首帧前计算一次（这时 m_videoW/H 可能还是 0，但不影响）
    const float dpr = devicePixelRatio();
    recalcViewport(static_cast<int>(width() * dpr), static_cast<int>(height() * dpr));
}

void OpenGLWidget::resizeGL(int w, int h) {
    const float dpr = devicePixelRatio();
    const int fbW = static_cast<int>(w * dpr);
    const int fbH = static_cast<int>(h * dpr);

    recalcViewport(fbW, fbH);
}

void OpenGLWidget::recalcViewport(int fbW, int fbH) {
    // 默认全窗口
    m_viewX = 0; m_viewY = 0; m_viewW = fbW; m_viewH = fbH;

    if (m_videoW > 0 && m_videoH > 0) {
        const double scale = std::min(static_cast<double>(fbW) / m_videoW,
                                      static_cast<double>(fbH) / m_videoH);
        m_viewW = static_cast<int>(std::round(m_videoW * scale));
        m_viewH = static_cast<int>(std::round(m_videoH * scale));
        m_viewX = (fbW - m_viewW) / 2;
        m_viewY = (fbH - m_viewH) / 2;
    }
}

void OpenGLWidget::paintGL() {
    if (m_videoDisplayView) {
        // 只在 m_viewW × m_viewH 这块区域绘制视频
        m_videoDisplayView->Render(m_viewX, m_viewY, m_viewW, m_viewH, 0.0f, 0.0f, 0.0f);
    }
    update();
}

void OpenGLWidget::SetVideoSourceSize(int w, int h) {
    m_videoW = w;
    m_videoH = h;
    const float dpr = devicePixelRatio();
    recalcViewport(static_cast<int>(width() * dpr), static_cast<int>(height() * dpr));
}