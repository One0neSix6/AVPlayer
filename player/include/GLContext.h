#pragma once

#include <vector>

#include <QOpenGLContext>
#include <QOffscreenSurface>
#include <QOpenGLExtraFunctions>

namespace av {

enum class GLContextIndex {
    GUI,
    SYNC,
    VIDEO,
    COUNT
};

class GLContext {
public:
    explicit GLContext(QOpenGLContext* context);
    virtual ~GLContext();

    void Initialize(GLContextIndex contextIndex);   // 初始化OpenGL上下文
    void MakeCurrent(GLContextIndex contextIndex) const;  // 设置当前OpenGL上下文
    void DoneCurrent(GLContextIndex contextIndex) const;  // 释放当前OpenGL上下文
private:
    void Destroy(GLContextIndex contextIndex);      // 销毁OpenGL上下文
private:
    QOpenGLContext* m_sharedGLContext{nullptr};
    std::vector<QOpenGLContext*> m_glContexts;
    std::vector<QOffscreenSurface*> m_surfaces;
};

}
