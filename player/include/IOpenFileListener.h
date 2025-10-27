#pragma once

namespace av {

struct IOpenFileListener {
    virtual ~IOpenFileListener() = default;
    virtual void NotifyOpenFileSuccess(int width, int height) = 0; // 打开文件成功后的回调
};

}