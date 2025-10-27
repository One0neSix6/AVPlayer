#include "VideoEncoder.h"

namespace av {

IVideoEncoder* IVideoEncoder::Create(std::shared_ptr<GLContext> glContext) {
    return new VideoEncoder(glContext);
}

VideoEncoder::VideoEncoder(std::shared_ptr<GLContext> glContext) : m_glContext(glContext) {

}

VideoEncoder::~VideoEncoder() {

}

bool VideoEncoder::Init(const RecordFileParam& param) {
    return true;
}

void VideoEncoder::SetListener(IVideoEncoder::Listener* listener) {

}

void VideoEncoder::NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {

}
}

