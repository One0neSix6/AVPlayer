#pragma once

#include <iostream>

template<typename... Args>
void Debug(const Args&... args) {
#ifdef DEBUG
    std::cout << "[Debug] ";
    (std::cout << ... << args) << std::endl;
#endif
}