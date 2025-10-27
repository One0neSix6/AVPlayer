#pragma once

#include "interface/IMuxer.h"

namespace av {

class Muxer : public IMuxer {
public:
    Muxer();
    ~Muxer() override;
};

}


