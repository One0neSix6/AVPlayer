#include "Muxer.h"

namespace av {

IMuxer* IMuxer::Create() {
    return new Muxer();
}

Muxer::Muxer() {

}

Muxer::~Muxer() {

}

}
