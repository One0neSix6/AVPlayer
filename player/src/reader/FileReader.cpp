#include "FileReader.h"

#include "test/debug.h"

namespace av {

IFileReader* IFileReader::Create() {
    LogDebug("IFileReader::Create()");
    return new FileReader();
}

FileReader::FileReader() {
    LogDebug("FileReader::FileReader()");
    m_deMuxer = std::shared_ptr<IDeMuxer>(IDeMuxer::Create());

    m_audioDecoder = std::shared_ptr<IAudioDecoder>(IAudioDecoder::Create(2, 44100));
    m_videoDecoder = std::shared_ptr<IVideoDecoder>(IVideoDecoder::Create());

    m_deMuxer->SetListener(this);
    m_audioDecoder->SetListener(this);
    m_videoDecoder->SetListener(this);
}

FileReader::~FileReader() {
    LogDebug("FileReader::~FileReader()");
    m_deMuxer = nullptr;
    m_audioDecoder = nullptr;
    m_videoDecoder = nullptr;
}

void FileReader::SetListener(IFileReader::Listener* listener) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    m_listener = listener;
}

bool FileReader::Open(const std::string& url) {
    LogDebug("FileReader::Open()");
    if (!m_deMuxer) {
        return false;
    }
    return m_deMuxer->Open(url);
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

void FileReader::OnNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    if (m_listener) {
        m_listener->OnFileReaderNotifyAudioSamples(audioSamples);
    }
}

void FileReader::OnNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    if (m_listener) {
        m_listener->OnFileReaderNotifyVideoFrame(videoFrame);
    }
}
}
