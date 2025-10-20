#pragma once

#include "interface/IVideoDecoder.h"

#include <mutex>
#include <list>

extern "C" {
#include "libavcodec/avcodec.h"
#include "libswscale/swscale.h"
#include "libavutil/rational.h"
}

namespace av {

class VideoDecoder final : public IVideoDecoder {
public:
    VideoDecoder();
    ~VideoDecoder() override;

    void SetListener(IVideoDecoder::Listener* listener) override;
    void SetStream(AVStream* stream) override;
    void Decode(std::shared_ptr<IAVPacket> packet) override;

    int GetVideoWidth() override;
    int GetVideoHeight() override;
private:
    void CleanUpContext();
private:
    // 数据回调
    std::recursive_mutex m_listenerMutex;
    IVideoDecoder::Listener* m_listener{nullptr};

    // 解码 & 格式转换
    std::mutex m_contextMutex;
    AVCodecContext* m_codecContext{nullptr}; // 解码器上下文
    SwsContext* m_swsContext{nullptr}; // 格式转换上下文
    AVRational m_timeBase{AVRational{1, 1}};

    // AVPacket 队列
    std::list<std::shared_ptr<IAVPacket>> m_packetQueue;
    std::mutex m_packetQueueMutex;
};

}