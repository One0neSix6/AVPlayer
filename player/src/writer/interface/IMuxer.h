#pragma once

namespace av {

struct IMuxer {
    static IMuxer* Create();
    virtual ~IMuxer() = default;
};

}


