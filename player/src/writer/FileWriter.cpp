#include "FileWriter.h"

namespace av {

IFileWriter* IFileWriter::Create(GLContext& glContext) {
    return new FileWriter(glContext);
}

FileWriter::FileWriter(GLContext& glContext) {

}

FileWriter::~FileWriter() {

}

bool FileWriter::Start(const std::string& filePath, const RecodeFileParam& param) {
    return true;
}

void FileWriter::Stop() {

}

}
