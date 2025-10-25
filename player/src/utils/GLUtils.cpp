#include "GLUtils.h"

// 注意：这里需要定义STB_IMAGE_IMPLEMENTATION，否则编译器会报错
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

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

bool GLUtils::CheckGLError(const char* tag) {
    bool noErr = true;
    for (;;) {
        GLenum error = F()->glGetError();
        if (error == GL_NO_ERROR) {
            return noErr;
        }
        noErr = false;
        std::cerr << tag << " glGetError (0x" << std::hex << error << std::endl;
    }
}

GLuint GLUtils::GenerateTexture(int width, int height, GLenum internalFormat, GLenum format) {
    GLuint texture;
    F()->glGenTextures(1, &texture);
    F()->glBindTexture(GL_TEXTURE_2D, texture);
    F()->glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, NULL);
    F()->glBindTexture(GL_TEXTURE_2D, 0);
    return texture;
}

GLuint GLUtils::LoadImageFileToTexture(const std::string& imagePath, int& width, int& height) {
    GLuint texture = 0;
    int nrChannels;
    unsigned char* data = stbi_load(imagePath.c_str(), &width, &height, &nrChannels, STBI_rgb_alpha);
    if (data) {
        F()->glGenTextures(1, &texture);
        F()->glBindTexture(GL_TEXTURE_2D, texture);
        F()->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        F()->glGenerateMipmap(GL_TEXTURE_2D);
        F()->glBindTexture(GL_TEXTURE_2D, 0);
        stbi_image_free(data);
    } else {
        std::cerr << "Failed to load texture: " << imagePath << std::endl;
    }
    return texture;
}

}