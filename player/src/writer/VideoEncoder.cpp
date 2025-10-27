#include "VideoEncoder.h"

namespace av {

IVideoEncoder* IVideoEncoder::Create(GLContext& glContext) {
    return new VideoEncoder(glContext);
}

VideoEncoder::VideoEncoder(GLContext& glContext) : m_glContext(glContext) {

}

VideoEncoder::~VideoEncoder() {

}

}

