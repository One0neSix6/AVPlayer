#pragma once

#include "IVideoDisplayView.h"

namespace av {

class VideoDisplayView : public IVideoDisplayView {
public:
    VideoDisplayView();
    ~VideoDisplayView() override;

    void InitializeGL() override;
    void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;
    void Render(int width, int height, float red, float green, float blue) override;
};

}

