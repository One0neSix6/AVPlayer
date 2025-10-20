#pragma once

#include <string>

namespace av {
    struct IDeMuxer {
        static IDeMuxer* Create();

        virtual ~IDeMuxer() = default;

        virtual bool Open(const std::string& url) = 0;
    };
}