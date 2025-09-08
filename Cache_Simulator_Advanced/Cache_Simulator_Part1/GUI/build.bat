@echo off
echo Building Cache Simulator GUI...

REM Create build directory
if not exist build mkdir build
cd build

REM Run CMake to generate build files
echo Configuring with CMake...
cmake .. -G "Visual Studio 16 2019" -A x64

REM Build the project
echo Building project...
cmake --build . --config Release

echo Build complete!
echo Executable should be in: build\bin\Release\CacheSimulatorGUI.exe

pause