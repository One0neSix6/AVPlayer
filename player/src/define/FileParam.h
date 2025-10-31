#pragma once

extern "C" {
#include "libavutil/samplefmt.h"
}

namespace av {

struct AudioStreamInfo {
    int sampleRate;
    int channels;
    AVSampleFormat sampleFormat;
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