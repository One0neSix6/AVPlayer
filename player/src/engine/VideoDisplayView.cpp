#include "VideoDisplayView.h"

namespace av {

IVideoDisplayView* IVideoDisplayView::Create() {
    return new VideoDisplayView();
}

VideoDisplayView::VideoDisplayView() {

}

VideoDisplayView::~VideoDisplayView() {
}

void VideoDisplayView::InitializeGL() {
}

void VideoDisplayView::NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {

}

void VideoDisplayView::Render(int width, int height, float red, float green, float blue) {

}

}
