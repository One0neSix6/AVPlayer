#include "VideoPipeline.h"

namespace av {

IVideoPipeline* IVideoPipeline::Create() {
    return new VideoPipeline();
}

VideoPipeline::VideoPipeline() {
}

VideoPipeline::~VideoPipeline() {

}

void VideoPipeline::SetListener(IVideoPipeline::Listener* listener) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    m_listener = listener;
}

void VideoPipeline::NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {

}

}
