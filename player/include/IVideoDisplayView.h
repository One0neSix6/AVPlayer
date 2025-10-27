#pragma once

#include "../src/define/IVideoFrame.h"
#include "IVideoFilter.h"

/*
 * 播放器界面和后台引擎库之间的桥梁，Player 类将视频数据交给 IVideoDisplayView ，PlayWidget 获取数据交给 OpenGL 渲染。
 */
namespace av {

struct IVideoDisplayView {
    static IVideoDisplayView* Create();

    virtual ~IVideoDisplayView() = default;

    virtual void InitializeGL() = 0;

    virtual void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) = 0;
    virtual void Render(int x, int y, int width, int height, float red, float green, float blue) = 0;

    virtual void AddVideoFilter(VideoFilterType type) = 0;
    virtual void RemoveVideoFilter(VideoFilterType type) = 0;
};

}