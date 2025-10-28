#include "FileWriter.h"

#include "../test/debug.h"

namespace av {

IFileWriter* IFileWriter::Create(std::shared_ptr<GLContext> glContext) {
    return new FileWriter(glContext);
}

FileWriter::FileWriter(std::shared_ptr<GLContext> glContext) {
    m_audioEncoder = std::shared_ptr<IAudioEncoder>(IAudioEncoder::Create());
    m_videoEncoder = std::shared_ptr<IVideoEncoder>(IVideoEncoder::Create(glContext));
    m_muxer = std::shared_ptr<IMuxer>(IMuxer::Create());

    m_audioEncoder->SetListener(this);
    m_videoEncoder->SetListener(this);
}

FileWriter::~FileWriter() {
    m_audioEncoder = nullptr;
    m_videoEncoder = nullptr;
    m_muxer = nullptr;
}

bool FileWriter::Start(const std::string& filePath, const RecordFileParam& param) {
    auto res1 = m_audioEncoder->Init(param);
    auto res2 = m_videoEncoder->Init(param);
    auto res3 = m_muxer->Init(filePath, param);
    LogDebug("FileWriter Start, AudioEncoder init: ", res1, ", VideoEncoder init: ", res2, ", Muxer init: ", res3);
    return res1 && res2 && res3;
}

void FileWriter::Stop() {

}

void FileWriter::NotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    if (m_audioEncoder) {
        m_audioEncoder->NotifyAudioSamples(audioSamples);
    }
}

void FileWriter::NotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    if (m_videoEncoder) {
        m_videoEncoder->NotifyVideoFrame(videoFrame);
    }
}

void FileWriter::OnAudioEncoderNotifyPacket(std::shared_ptr<IAVPacket> packet) {
    // LogDebug("FileWriter::OnAudioEncoderNotifyPacket");
    if (m_muxer) {
        m_muxer->NotifyAudioPacket(packet);
    }
}

void FileWriter::OnVideoEncoderNotifyPacket(std::shared_ptr<IAVPacket> packet) {
    // LogDebug("FileWriter::OnVideoEncoderNotifyPacket");
    if (m_muxer) {
        m_muxer->NotifyVideoPacket(packet);
    }
}

}
