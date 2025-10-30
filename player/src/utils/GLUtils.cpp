#include "GLUtils.h"

#include <iostream>

namespace av {

static QOpenGLExtraFunctions* F() {
    auto *ctx = QOpenGLContext::currentContext();
    Q_ASSERT(ctx);
    auto *fx = ctx->extraFunctions();
    fx->initializeOpenGLFunctions(); // 只要第一次调用时初始化即可（无害）
    return fx;
}

static unsigned int CompileShader(unsigned int type, const char* source) {

    unsigned int shader = F()->glCreateShader(type);
    F()->glShaderSource(shader, 1, &source, nullptr);
    F()->glCompileShader(shader);

    int success;
    char infoLog[512];
    F()->glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        F()->glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    return shader;
}

unsigned int GLUtils::CompileAndLinkProgram(const char* vertexShaderSource, const char* fragmentShaderSource) {
    auto vertexShader = CompileShader(GL_VERTEX_SHADER, vertexShaderSource);
    auto fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    auto shaderProgram = F()->glCreateProgram();
    F()->glAttachShader(shaderProgram, vertexShader);
    F()->glAttachShader(shaderProgram, fragmentShader);
    F()->glLinkProgram(shaderProgram);
    F()->glDeleteShader(vertexShader);
    F()->glDeleteShader(fragmentShader);

    return shaderProgram;
}

}