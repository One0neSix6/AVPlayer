#include "FileReader.h"

#include "../utils/log.h"

namespace av {

IFileReader* IFileReader::Create() {
    // LogDebug("IFileReader::Create()");
    return new FileReader();
}

FileReader::FileReader() {
    // LogDebug("FileReader::FileReader()");
    m_deMuxer = std::shared_ptr<IDeMuxer>(IDeMuxer::Create());

    m_audioDecoder = std::shared_ptr<IAudioDecoder>(IAudioDecoder::Create(2, 44100));
    m_videoDecoder = std::shared_ptr<IVideoDecoder>(IVideoDecoder::Create());

    m_deMuxer->SetListener(this);
    m_audioDecoder->SetListener(this);
    m_videoDecoder->SetListener(this);
}

FileReader::~FileReader() {
    // LogDebug("FileReader::~FileReader()");
    if (m_deMuxer) {
        m_deMuxer->Pause();
    }
    m_deMuxer = nullptr;
    m_audioDecoder = nullptr;
    m_videoDecoder = nullptr;
}

void FileReader::SetListener(IFileReader::Listener* listener) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    m_listener = listener;
}

bool FileReader::Open(const std::string& url) {
    // LogDebug("FileReader::Open()");
    if (!m_deMuxer) {
        return false;
    }
    bool res = m_deMuxer->Open(url);
    if (res) {
        std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
        if (m_listener) {
            m_listener->OnFileReaderNotifyOpenFileSuccess(m_fileParam);
        }
    }
    return res;
}

void FileReader::Start() {
    if (m_deMuxer) {
        m_deMuxer->Start();
    }
    if (m_audioDecoder) {
        m_audioDecoder->Start();
    }
    if (m_videoDecoder) {
        m_videoDecoder->Start();
    }
}

void FileReader::Pause() {
    if (m_deMuxer) {
        m_deMuxer->Pause();
    }
    if (m_audioDecoder) {
        m_audioDecoder->Pause();
    }
    if (m_videoDecoder) {
        m_videoDecoder->Pause();
    }
}

void FileReader::Stop() {
    if (m_deMuxer) {
        m_deMuxer->Stop();
    }
    if (m_audioDecoder) {
        m_audioDecoder->Stop();
    }
    if (m_videoDecoder) {
        m_videoDecoder->Stop();
    }
}

void FileReader::Seek(double progress, bool isPlay) {
    if (m_deMuxer) {
        m_deMuxer->Seek(progress, isPlay);
    }
}

double FileReader::GetDuration() {
    return m_deMuxer ? m_deMuxer->GetDuration() : 0;
}

void FileReader::OnNotifyAudioStream(AVStream* audioStream) {
    if (m_audioDecoder) {
        m_audioDecoder->SetStream(audioStream);
    }
}

void FileReader::OnNotifyVideoStream(AVStream* videoStream) {
    if (m_videoDecoder) {
        m_videoDecoder->SetStream(videoStream);
    }
}

void FileReader::OnNotifyAudioPacket(std::shared_ptr<IAVPacket> packet) {
    // LogDebug("OnNotifyAudioPacket", packet->avPacket->pts);
    if (m_audioDecoder) {
        m_audioDecoder->Decode(packet);
    }
}

void FileReader::OnNotifyVideoPacket(std::shared_ptr<IAVPacket> packet) {
    if (m_videoDecoder) {
        m_videoDecoder->Decode(packet);
    }
}

void FileReader::OnNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    // LogDebug("OnNotifyAudioSamples call");
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    if (m_listener) {
        m_listener->OnFileReaderNotifyAudioSamples(audioSamples);
    }
}

void FileReader::OnNotifySetAudioStreamSuccess(const AudioStreamInfo& info) {
    m_fileParam.audioInfo = info;
}

void FileReader::OnNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    // LogDebug("OnNotifyVideoFrame call");
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    if (m_listener) {
        m_listener->OnFileReaderNotifyVideoFrame(videoFrame);
    }
}

void FileReader::OnNotifySetVideoStreamSuccess(const VideoStreamInfo& info) {
    m_fileParam.videoInfo = info;
}

}
