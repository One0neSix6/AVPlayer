#pragma once

namespace av {

struct RecordFileParam {
    int sampleRate{44100};
    int channels{2};

    int width{1280};
    int height{720};
    int fps{24};
};

}