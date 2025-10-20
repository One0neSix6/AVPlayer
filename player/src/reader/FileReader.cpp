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

}
