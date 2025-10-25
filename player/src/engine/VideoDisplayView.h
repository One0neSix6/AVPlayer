#pragma once

#include <mutex>

#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>

#include "IVideoDisplayView.h"

namespace av {

class VideoDisplayView : public IVideoDisplayView {
public:
    VideoDisplayView();
    ~VideoDisplayView() override;

    void InitializeGL() override;
    void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;
    void Render(int width, int height, float red, float green, float blue) override;
private:

    std::shared_ptr<IVideoFrame> m_videoFrame;
    std::mutex m_frameMutex;

    unsigned int m_shaderProgram{0};
    unsigned int m_VAO{0};
    unsigned int m_VBO{0};
    unsigned int m_EBO{0};

    QOpenGLExtraFunctions* m_glFunc{nullptr};
};

}

