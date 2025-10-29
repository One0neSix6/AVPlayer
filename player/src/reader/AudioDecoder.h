#pragma once

#include <mutex>
#include <deque>
#include <functional>
#include <thread>
#include <atomic>

#include "interface/IAudioDecoder.h"
#include "../utils/SyncNotifier.h"

extern "C" {
#include "libavcodec/avcodec.h"
#include "libswresample/swresample.h"
#include "libavutil/rational.h"
}

namespace av {

class AudioDecoder final : public IAudioDecoder {
public:
    AudioDecoder(unsigned int targetChannels, unsigned int targetSampleRate);
    ~AudioDecoder() override;

    void SetListener(IAudioDecoder::Listener* listener) override;
    void SetStream(AVStream* stream) override;
    void Decode(std::shared_ptr<IAVPacket> packet) override;

    void Start() override;
    void Pause() override;
    void Stop() override;
private:
    void ThreadLoop();
    void CheckFlushPacket();
    void DecodeAVPacket();
    void ReleasePipelineAudioResource();
    void CleanUpContext();
private:
    unsigned int m_targetChannels;
    unsigned int m_targetSampleRate;
    // 数据回调
    IAudioDecoder::Listener* m_listener{nullptr};
    std::recursive_mutex m_listenerMutex;
    // 解码 & 重采样
    std::mutex m_contextMutex;
    AVCodecContext* m_codecContext{nullptr}; // 解码器上下文
    SwrContext* m_swrContext{nullptr}; // 重采样上下文
    AVRational m_timeBase{AVRational{1, 1}};
    // AVPacket 队列
    std::mutex m_packetQueueMutex;
    std::deque<std::shared_ptr<IAVPacket>> m_packetQueue;
    // 缓冲区相关
    std::atomic<int> m_pipelineResourceCount{3}; // 可用缓冲区大小
    std::shared_ptr<std::function<void()>> m_pipelineReleaseCallback;

    std::thread m_thread;
    SyncNotifier m_notifier;
    std::atomic<bool> m_pause{true};
    std::atomic<bool> m_stoped{false};

    AudioStreamInfo m_audioStreamInfo; // 音频流信息，回调给上层使用
};

}

