#pragma once

#include <memory>

#include "../define/IVideoFrame.h"

namespace av {

struct IVideoPipeline {
    static IVideoPipeline* Create();
    virtual ~IVideoPipeline() = default;

    struct Listener {
        virtual ~Listener() = default;
        virtual void OnVideoPipelineNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) = 0;
    };
    virtual void SetListener(IVideoPipeline::Listener* listener) = 0;
    virtual void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) = 0;
};

}