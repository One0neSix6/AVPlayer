#pragma once

#include "interface/IVideoEncoder.h"

namespace av {

class VideoEncoder : public IVideoEncoder {
public:
    explicit VideoEncoder(std::shared_ptr<GLContext> glContext);
    ~VideoEncoder() override;

    bool Init(const RecordFileParam& param) override;
    void SetListener(IVideoEncoder::Listener* listener) override;
    void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;
private:
    std::shared_ptr<GLContext> m_glContext;
};

}