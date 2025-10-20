#pragma once

#include <iostream>

template<typename... Args>
void LogDebug(const Args&... args) {
#ifdef DEBUG
    std::cout << "[Debug] ";
    (std::cout << ... << args) << std::endl;
#endif
}

template<typename... Args>
void LogWarn(const Args&... args) {
#ifdef DEBUG
    std::cout << "[Warn] ";
    (std::cout << ... << args) << std::endl;
#endif
}