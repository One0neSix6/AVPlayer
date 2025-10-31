cd .\cmake-build-release\
rmdir /s /q Release
cmake .. -G "Visual Studio 17 2022" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=cmake-build-release/build/generators/conan_toolchain.cmake
cmake --build . --config Release
.\Release\QtDemo.exe