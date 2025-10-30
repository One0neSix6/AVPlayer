#pragma once

#include <mutex>
#include <iostream>

static std::mutex g_logMutex;  // 所有线程共享的日志锁

template<typename... Args>
void LogDebug(const Args&... args) {
#ifdef DEBUG
    std::lock_guard<std::mutex> lock(g_logMutex);  // 保证完整输出不被打断
    std::cout << "[Debug] ";
    (std::cout << ... << args) << std::endl;
#endif
}

template<typename... Args>
void LogWarn(const Args&... args) {
#ifdef DEBUG
    std::lock_guard<std::mutex> lock(g_logMutex);
    std::cout << "[Warn] ";
    (std::cout << ... << args) << std::endl;
#endif
}