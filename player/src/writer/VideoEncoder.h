#pragma once

#include "interface/IVideoEncoder.h"

namespace av {

class VideoEncoder : public IVideoEncoder {
public:
    VideoEncoder(GLContext& glContext);
    ~VideoEncoder() override;
private:
    GLContext m_glContext;
};

}