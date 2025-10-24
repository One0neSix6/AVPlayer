#pragma once

#include <mutex>

#include "../interface/IVideoPipeline.h"

namespace av {

class VideoPipeline : public IVideoPipeline {
public:
    VideoPipeline();
    ~VideoPipeline() override;

    void SetListener(IVideoPipeline::Listener* listener) override;
    void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;
private:
    std::recursive_mutex m_listenerMutex;
    IVideoPipeline::Listener* m_listener;
};

}