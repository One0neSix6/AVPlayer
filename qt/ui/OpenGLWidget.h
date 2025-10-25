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
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
private:
    int m_glWidth{0};
    int m_glHeight{0};

    std::shared_ptr<av::IVideoDisplayView> m_videoDisplayView;
};
