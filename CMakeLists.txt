cmake_minimum_required(VERSION 3.16)
cmake_policy(SET CMP0091 NEW)
project(Player)

set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD 17)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

if (CMAKE_BUILD_TYPE STREQUAL Debug)
    add_definitions(-DDEBUG)
endif ()

if (MSVC)
    add_compile_options(/utf-8)
    add_compile_options(/utf-8 /Zc:__cplusplus) # 确保 MSVC 识别出 __cplusplus 的正确值
endif()

# 指向 Qt 安装路径
set(CMAKE_PREFIX_PATH "D:/QT/6.9.2/msvc2022_64/lib/cmake")

# 查找 Qt 模块
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGL OpenGLWidgets Multimedia Quick)

add_executable(Player main.cpp)

# 链接 Qt 库
target_link_libraries(Player
        Qt6::Core Qt6::Gui Qt6::Widgets
        Qt6::OpenGL Qt6::OpenGLWidgets Qt6::Multimedia Qt6::Quick
)
