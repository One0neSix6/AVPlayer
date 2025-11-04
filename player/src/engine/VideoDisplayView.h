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
    void Render(int x, int y, int width, int height) override;

    void AddVideoFilter(VideoFilterType type) override;
    void RemoveVideoFilter(VideoFilterType type) override;
private:

    std::shared_ptr<IVideoFrame> m_videoFrame;
    std::mutex m_frameMutex;

    unsigned int m_shaderProgram{0};
    unsigned int m_VAO{0};
    unsigned int m_VBO{0};
    unsigned int m_EBO{0};

    QOpenGLExtraFunctions* m_glFunc{nullptr};

    int m_videoFilter{0}; // 0: 无任何滤镜
    int m_videoFilterLocation{0}; // shader 中 uniform 的地址
    int m_textureLocation{0}; // shader 中 texture1 的地址
};

}

