#pragma once

#include "../interface/IFileWriter.h"

namespace av {

class FileWriter final : public IFileWriter {
public:
    explicit FileWriter(GLContext& glContext);
    ~FileWriter() override;

    bool Start(const std::string &filePath, const RecodeFileParam &param) override;
    void Stop() override;
};

}