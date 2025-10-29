#pragma once

#include "../interface/IFileReader.h"
#include "../reader/interface/IDeMuxer.h"
#include "interface/IAudioDecoder.h"
#include "interface/IVideoDecoder.h"

#include <mutex>
#include <memory>

namespace av {

class FileReader final : public IFileReader,
                         public IDeMuxer::Listener,
                         public IAudioDecoder::Listener,
                         public IVideoDecoder::Listener {
public:
    FileReader();
    ~FileReader() override;

    void SetListener(IFileReader::Listener* listener) override;

    bool Open(const std::string& url) override;
    void Start() override;
    void Pause() override;
    void Stop() override;
    void Seek(double progress, bool isPlay) override;

    double GetDuration() override;
private:
    // IDeMuxer::Listener
    void OnNotifyAudioStream(AVStream* audioStream) override;
    void OnNotifyVideoStream(AVStream* videoStream) override;
    void OnNotifyAudioPacket(std::shared_ptr<IAVPacket> packet) override;
    void OnNotifyVideoPacket(std::shared_ptr<IAVPacket> packet) override;
    // IAudioDecoder::Listener
    void OnNotifyAudioSamples(std::shared_ptr<IAudioSamples>) override;
    void OnNotifySetAudioStreamSuccess(const AudioStreamInfo& info) override;
    // IVideoDecoder::Listener
    void OnNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;
    void OnNotifySetVideoStreamSuccess(const VideoStreamInfo& info) override;
private:
    // 数据回调
    IFileReader::Listener* m_listener{nullptr};
    std::recursive_mutex m_listenerMutex;

    // 解封装器
    std::shared_ptr<IDeMuxer> m_deMuxer;

    // 解码器
    std::shared_ptr<IAudioDecoder> m_audioDecoder;
    std::shared_ptr<IVideoDecoder> m_videoDecoder;

    FileParam m_fileParam;
};

}