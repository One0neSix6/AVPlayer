cmake_minimum_required(VERSION 3.31)
cmake_policy(SET CMP0091 NEW)
project(Player)

set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD 17)

# 启用 Qt 的自动化特性
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

if (CMAKE_BUILD_TYPE STREQUAL Debug)
    add_definitions(-DDEBUG)
endif ()

if (MSVC)
    add_compile_options(/utf-8)
    add_compile_options(/permissive-) # Qt 要求开启 严格标准兼容模式（/permissive-） 才能正确解析模板和 inline 函数。
    add_compile_options(/utf-8 /Zc:__cplusplus) # 确保 MSVC 识别出 __cplusplus 的正确值
endif()

# 让 CMake 能识别 Conan 生成的包
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_BINARY_DIR}/build/generators")

# Qt 安装路径
list(APPEND CMAKE_PREFIX_PATH "D:/QT/6.9.2/msvc2022_64/lib/cmake")

# 查找 Qt 模块
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGL OpenGLWidgets Multimedia Quick)

# 使用 CONFIG 模式查找 Conan 包
find_package(ffmpeg CONFIG REQUIRED)
find_package(OpenCV CONFIG REQUIRED)
find_package(stb CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
include_directories(
        ${ffmpeg_INCLUDE_DIRS}
        ${stb_INCLUDE_DIRS}
        ${CMAKE_CURRENT_SOURCE_DIR}/qt
        ${CMAKE_CURRENT_SOURCE_DIR}/qt/ui
        ${CMAKE_CURRENT_SOURCE_DIR}/player/include
        ${CMAKE_CURRENT_SOURCE_DIR}/player/qt
)

# 添加头文件路径
set(INCLUDE_DIRS
        ${CMAKE_CURRENT_SOURCE_DIR}/player/include
        ${CMAKE_CURRENT_SOURCE_DIR}/player/src
        ${Qt6_INCLUDES}
        ${Qt6OpenGL_INCLUDE_DIRS}
        ${Qt6OpenGLWidgets_INCLUDE_DIRS}
        ${Qt6Multimedia_INCLUDE_DIRS}
)

# 拷贝资源文件
file(COPY ${CMAKE_SOURCE_DIR}/resources DESTINATION ${CMAKE_BINARY_DIR})

# 静态库源文件
file(GLOB_RECURSE LIBRARY_SOURCE_FILES ${CMAKE_CURRENT_SOURCE_DIR}/player/*.cpp)
add_library(${PROJECT_NAME} STATIC ${LIBRARY_SOURCE_FILES})
# 为静态库设置包含目录
target_include_directories(${PROJECT_NAME} PUBLIC ${INCLUDE_DIRS})
# 为静态库添加链接库（统一命名空间，防止 Conan 版本差异）
target_link_libraries(${PROJECT_NAME} PRIVATE ffmpeg::ffmpeg opencv::opencv stb::stb glm::glm)

# QtDemo 可执行文件
file(GLOB_RECURSE DEMO_SOURCE_FILES ${CMAKE_CURRENT_SOURCE_DIR}/qt/*.cpp)
add_executable(QtDemo ${DEMO_SOURCE_FILES})
target_include_directories(QtDemo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/qt)

# 链接 Qt 和静态库
target_link_libraries(QtDemo
        Qt6::Core Qt6::Gui Qt6::Widgets
        Qt6::OpenGL Qt6::OpenGLWidgets Qt6::Multimedia Qt6::Quick
        ${PROJECT_NAME}
)
