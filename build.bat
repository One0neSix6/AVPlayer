cd .\cmake-build-debug\
cmake .. -G "Visual Studio 17 2022" -DCMAKE_BUILD_TYPE=Debug
cmake --build . --config Debug
.\Debug\Player.exe