#include "FileWriter.h"

#include "../test/debug.h"

namespace av {

IFileWriter* IFileWriter::Create() {
    return new FileWriter();
}

FileWriter::FileWriter() {
    m_audioEncoder = std::shared_ptr<IAudioEncoder>(IAudioEncoder::Create());
    m_videoEncoder = std::shared_ptr<IVideoEncoder>(IVideoEncoder::Create());
    m_muxer = std::shared_ptr<IMuxer>(IMuxer::Create());

    m_audioEncoder->SetListener(this);
    m_videoEncoder->SetListener(this);
}

FileWriter::~FileWriter() {
    m_audioEncoder = nullptr;
    m_videoEncoder = nullptr;
    m_muxer = nullptr;
}

bool FileWriter::Start(const std::string& filePath, const FileParam& param) {
    if (!m_audioEncoder->Init(param.audioInfo)) {
        LogDebug("init audio encoder fail");
        return false;
    }
    if (!m_videoEncoder->Init(param.videoInfo)) {
        LogDebug("init video encoder fail");
        return false;
    }
    if (!m_muxer->Init(filePath, param)) {
        LogDebug("init muxer fail");
        return false;
    }
    return true;
}

void FileWriter::Stop() {
    NotifyAudioFinish();
    NotifyVideoFinish();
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

void FileWriter::NotifyAudioFinish() {
    auto audioSamples = std::make_shared<IAudioSamples>();
    audioSamples->flags |= AVFrameFlag::kEos;
    NotifyAudioSamples(audioSamples);
}

void FileWriter::NotifyVideoFinish() {
    auto videoFrame = std::make_shared<IVideoFrame>();
    videoFrame->flags |= AVFrameFlag::kEos;
    NotifyVideoFrame(videoFrame);
}

void FileWriter::OnAudioEncoderNotifyPacket(std::shared_ptr<IAVPacket> packet) {
    // LogDebug("FileWriter::OnAudioEncoderNotifyPacket");
    if (m_muxer) {
        m_muxer->NotifyAudioPacket(packet);
    }
}

void FileWriter::OnAudioEncoderNotifyFinish() {
    if (m_muxer) {
        m_muxer->NotifyAudioFinish();
    }
}

void FileWriter::OnVideoEncoderNotifyPacket(std::shared_ptr<IAVPacket> packet) {
    // LogDebug("FileWriter::OnVideoEncoderNotifyPacket");
    if (m_muxer) {
        m_muxer->NotifyVideoPacket(packet);
    }
}

void FileWriter::OnVideoEncoderNotifyFinish() {
    if (m_muxer) {
        m_muxer->NotifyVideoFinish();
    }
}
}
