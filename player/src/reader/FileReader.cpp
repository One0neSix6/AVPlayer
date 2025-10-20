#include "FileReader.h"

#include "test/debug.h"

namespace av {

IFileReader* IFileReader::Create() {
    Debug("IFileReader::Create()");
    return new FileReader();
}

FileReader::FileReader() {
    Debug("FileReader::FileReader()");
    m_deMuxer = std::shared_ptr<IDeMuxer>(IDeMuxer::Create());
    m_audioDecoder = std::shared_ptr<IAudioDecoder>(IAudioDecoder::Create(2, 44100));

    m_deMuxer->SetListener(this);
    m_audioDecoder->SetListener(this);
}

FileReader::~FileReader() {
    Debug("FileReader::~FileReader()");
    m_deMuxer = nullptr;
}

void FileReader::SetListener(IFileReader::Listener* listener) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    m_listener = listener;
}

bool FileReader::Open(const std::string& url) {
    Debug("FileReader::Open()");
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

}

void FileReader::OnNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
    if (m_listener) {
        m_listener->OnFileReaderNotifyAudioSamples(audioSamples);
    }
}
}
