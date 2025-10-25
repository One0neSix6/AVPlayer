#pragma once

#include <QOpenGLContext>
#include <QOffscreenSurface>
#include <QOpenGLExtraFunctions>

namespace av {

class GLContext {
public:
    explicit GLContext(QOpenGLContext* context);
    virtual ~GLContext();

    void Initialize();   // 初始化OpenGL上下文
    void Destroy();      // 销毁OpenGL上下文
    void MakeCurrent() const;  // 设置当前OpenGL上下文
    void DoneCurrent() const;  // 释放当前OpenGL上下文
private:
    QOpenGLContext* m_sharedGLContext{nullptr};
    QOpenGLContext* m_context{nullptr};
    QOffscreenSurface* m_surface{nullptr};
};

}
