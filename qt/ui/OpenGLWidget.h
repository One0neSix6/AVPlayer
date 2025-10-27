#pragma once

#include <memory>

#include <QOpenGLWidget>

#include "IVideoDisplayView.h"

class OpenGLWidget final : public QOpenGLWidget {
    Q_OBJECT
public:
    explicit OpenGLWidget(QWidget* parent = nullptr);
    ~OpenGLWidget() override = default;

    std::shared_ptr<av::IVideoDisplayView> GetVideoDisplayView();

    void SetVideoSourceSize(int w, int h);
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;

    void recalcViewport(int fbW, int fbH);

    void paintGL() override;
private:
    std::shared_ptr<av::IVideoDisplayView> m_videoDisplayView;

    int m_videoW{0}, m_videoH{0};
    int m_viewX{0}, m_viewY{0}, m_viewW{0}, m_viewH{0};
};
