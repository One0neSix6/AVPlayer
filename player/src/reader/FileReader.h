#pragma once

#include "interface/IFileReader.h"
#include "reader/interface/IDeMuxer.h"

#include <mutex>
#include <memory>

namespace av {

class FileReader final : public IFileReader {
public:
    FileReader();
    ~FileReader() override;

    void SetListener(IFileReader::Listener* listener) override;

    bool Open(const std::string& url) override;
private:
    // 数据回调
    IFileReader::Listener* m_listener{nullptr};
    std::recursive_mutex m_listenerMutex;

    // 解封装器
    std::shared_ptr<IDeMuxer> m_deMuxer;
};

}