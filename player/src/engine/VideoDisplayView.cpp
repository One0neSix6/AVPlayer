#include "VideoDisplayView.h"

#include <fstream>
#include <sstream>

#include "../utils/GLUtils.h"
#include "../test/debug.h"

namespace av {

//--------------------- 着色器 start
auto vertexPath = "shader/vertexShader.glsl";
auto fragmentPath = "shader/fragmentShader.glsl";
std::string vertexCode, fragmentCode;
std::ifstream vShaderFile, fShaderFile;
const char* vertexShaderSource;
const char* fragmentShaderSource;

int init = []() {
    vShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
    try {
        // 打开文件
        vShaderFile.open(vertexPath);
        fShaderFile.open(fragmentPath);
        std::stringstream vShaderStream, fShaderStream;
        // 读取文件的缓冲内容到数据流中
        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();
        // 关闭文件处理器
        vShaderFile.close();
        fShaderFile.close();
        // 转换数据流到string
        vertexCode   = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    } catch (std::ifstream::failure& e) {
        LogDebug("read file error, message: ", e.what());
    }
    vertexShaderSource = vertexCode.c_str();
    fragmentShaderSource = fragmentCode.c_str();

    return 0;
}();
//--------------------- 着色器 end

IVideoDisplayView* IVideoDisplayView::Create() {
    return new VideoDisplayView();
}

VideoDisplayView::VideoDisplayView() = default;

VideoDisplayView::~VideoDisplayView() {
    if (m_shaderProgram) {
        m_glFunc->glDeleteProgram(m_shaderProgram);
        m_videoFrame = nullptr;
    }
}

void VideoDisplayView::InitializeGL() {
    auto *ctx = QOpenGLContext::currentContext();
    Q_ASSERT(ctx);
    m_glFunc = ctx->extraFunctions();
    m_glFunc->initializeOpenGLFunctions();

    m_shaderProgram = GLUtils::CompileAndLinkProgram(vertexShaderSource, fragmentShaderSource);

    m_videoFilterLocation = m_glFunc->glGetUniformLocation(m_shaderProgram, "videoFilter");
    float vertices[] = {
         // positions         // texture coords
         1.0f,  1.0f, 0.0f,   1.0f, 1.0f,
         1.0f, -1.0f, 0.0f,   1.0f, 0.0f,
        -1.0f, -1.0f, 0.0f,   0.0f, 0.0f,
        -1.0f,  1.0f, 0.0f,   0.0f, 1.0f
    };

    unsigned int indices[] = {0, 1, 3, 1, 2, 3};

    m_glFunc->glGenVertexArrays(1, &m_VAO);
    m_glFunc->glGenBuffers(1, &m_VBO);
    m_glFunc->glGenBuffers(1, &m_EBO);

    m_glFunc->glBindVertexArray(m_VAO);

    m_glFunc->glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    m_glFunc->glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    m_glFunc->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    m_glFunc->glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    m_glFunc->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    m_glFunc->glEnableVertexAttribArray(0);

    m_glFunc->glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    m_glFunc->glEnableVertexAttribArray(1);

    m_glFunc->glBindVertexArray(0);
}

void VideoDisplayView::NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    if (!videoFrame) {
        return;
    }
    std::lock_guard<std::mutex> lock(m_frameMutex);
    m_videoFrame = videoFrame;
}

void VideoDisplayView::Render(int x, int y, int width, int height, float red, float green, float blue) {
    std::lock_guard<std::mutex> lock(m_frameMutex);

    m_glFunc->glClearColor(red, green, blue, 1.0f);
    m_glFunc->glClear(GL_COLOR_BUFFER_BIT);

    if (!m_videoFrame) {
        return;
    }

    if (!m_videoFrame->textureId) {
        m_glFunc->glGenTextures(1, &m_videoFrame->textureId);
        m_glFunc->glBindTexture(GL_TEXTURE_2D, m_videoFrame->textureId);
        m_glFunc->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_videoFrame->width, m_videoFrame->height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                     m_videoFrame->data.data());
        m_glFunc->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        m_glFunc->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }

    m_glFunc->glUseProgram(m_shaderProgram);
    GLint loc = m_glFunc->glGetUniformLocation(m_shaderProgram, "texture1");
    m_glFunc->glUniform1i(loc, 0);

    m_glFunc->glActiveTexture(GL_TEXTURE0);
    m_glFunc->glBindTexture(GL_TEXTURE_2D, m_videoFrame->textureId);

    m_glFunc->glBindVertexArray(m_VAO);

    m_glFunc->glViewport(x, y, width, height);

    // 处理滤镜
    m_glFunc->glUniform1i(m_videoFilterLocation, m_videoFilter);

    m_glFunc->glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    m_glFunc->glBindVertexArray(0);

    m_glFunc->glBindTexture(GL_TEXTURE_2D, 0);
}

void VideoDisplayView::AddVideoFilter(VideoFilterType type) {
    m_videoFilter |= 1 << static_cast<int>(type);
}

void VideoDisplayView::RemoveVideoFilter(VideoFilterType type) {
    m_videoFilter &= ~(1 << static_cast<int>(type));
}
}
