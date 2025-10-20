#pragma once

namespace av {
    struct FileWriterParameters {
        // 音频相关参数
        int sampleRate{44100}; // 采样率
        int channels{2}; // 通道数
        // 视频相关参数
        int width{1280};
        int height{720};
        int fps{30}; // 帧率
    };
}