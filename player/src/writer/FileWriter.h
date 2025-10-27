#pragma once

#include <memory>

#include "../interface/IFileWriter.h"
#include "interface/IAudioEncoder.h"
#include "interface/IVideoEncoder.h"
#include "interface/IMuxer.h"

namespace av {

class FileWriter final : public IFileWriter,
                         public IAudioEncoder::Listener,
                         public IVideoEncoder::Listener {
public:
    explicit FileWriter(std::shared_ptr<GLContext> glContext);
    ~FileWriter() override;

    bool Start(const std::string &filePath, const RecordFileParam &param) override;
    void Stop() override;

    // IFileWriter
    void NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
    void NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;

    // IAudioEncoder::Listener
    void OnAudioEncoderNotifyPacket(std::shared_ptr<IAVPacket> packet) override;
    // IVideoEncoder::Listener
    void OnVideoEncoderNotifyPacket(std::shared_ptr<IAVPacket> packet) override;
private:
    std::shared_ptr<IAudioEncoder> m_audioEncoder;
    std::shared_ptr<IVideoEncoder> m_videoEncoder;
    std::shared_ptr<IMuxer> m_muxer;
};

}