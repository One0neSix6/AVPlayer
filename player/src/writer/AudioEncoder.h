#pragma once

#include <mutex>
#include <thread>
#include <deque>
#include <atomic>

#include "interface/IAudioEncoder.h"
#include "../utils/SyncNotifier.h"

extern "C" {
#include "libavcodec/avcodec.h"
#include "libswresample/swresample.h"
}

namespace av {

class AudioEncoder : public IAudioEncoder {
public:
    AudioEncoder();
    ~AudioEncoder() override;

    bool Init(const AudioStreamInfo& audioStreamInfo) override;
    void SetListener(IAudioEncoder::Listener* listener) override;
    void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
private:
    void ThreadLoop();
    void EncodeAudioSamples(std::shared_ptr<IAudioSamples> audioSamples);
    void EncodeFinish();
    void Destroy();
private:
    IAudioEncoder::Listener* m_listener{nullptr};
    std::mutex m_listenerMutex;

    AVCodecContext* m_codecContext{nullptr};
    AVPacket* m_avPacket{nullptr};
    AVFrame* m_avFrame{nullptr};
    SwrContext* m_swrContext{nullptr};

    std::thread m_thread;

    std::deque<std::shared_ptr<IAudioSamples>> m_audioQueue;
    std::mutex m_queueMutex;
    SyncNotifier m_notifier;
    std::atomic<bool> m_stoped{false}; // 停止采集标记
    int64_t m_pts{0};
};

}