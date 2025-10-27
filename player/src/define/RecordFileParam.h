#pragma once

namespace av {

struct RecodeFileParam {
    int sampleRate{44100};
    int channels{2};

    int width{1920};
    int height{1080};
    int fps{30};
};

}