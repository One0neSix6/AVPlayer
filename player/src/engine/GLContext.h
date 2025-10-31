#pragma once

#include <QOpenGLContext>
#include <QOffscreenSurface>
#include <QOpenGLExtraFunctions>

namespace av {

class GLContext final {
public:
    explicit GLContext(QOpenGLContext* context);
    ~GLContext();

    void Initialize();   // 初始化OpenGL上下文
    void MakeCurrent() const;  // 设置当前OpenGL上下文
    void DoneCurrent() const;  // 释放当前OpenGL上下文
private:
    void Destroy();      // 销毁OpenGL上下文
private:
    QOpenGLContext* m_sharedGLContext{nullptr};
    QOpenGLContext* m_glContext{nullptr};
    QOffscreenSurface* m_surface{nullptr};
};

}
