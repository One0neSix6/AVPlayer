#pragma once

namespace av {

struct AudioStreamInfo {
    int sampleRate;
    int channels;
};

struct VideoStreamInfo {
    int width;
    int height;
    double fps;
};

struct FileParam {
    AudioStreamInfo audioInfo;
    VideoStreamInfo videoInfo;
};

}