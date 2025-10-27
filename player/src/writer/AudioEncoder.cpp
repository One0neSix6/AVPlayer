#include "AudioEncoder.h"

namespace av {

IAudioEncoder* IAudioEncoder::Create() {
    return new AudioEncoder();
}

AudioEncoder::AudioEncoder() {

}

AudioEncoder::~AudioEncoder() {

}

bool AudioEncoder::Init(const RecordFileParam& param) {
    return true;
}

void AudioEncoder::SetListener(IAudioEncoder::Listener* listener) {

}

void AudioEncoder::NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {

}

}
