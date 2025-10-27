#include "AudioEncoder.h"

namespace av {

IAudioEncoder* IAudioEncoder::Create() {
    return new AudioEncoder();
}

AudioEncoder::AudioEncoder() {

}

AudioEncoder::~AudioEncoder() {

}

}
