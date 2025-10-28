cd .\cmake-build-debug\
rmdir /s /q Debug
cmake .. -G "Visual Studio 17 2022" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_TOOLCHAIN_FILE=cmake-build-debug/build/generators/conan_toolchain.cmake
cmake --build . --config Debug
.\Debug\QtDemo.exe