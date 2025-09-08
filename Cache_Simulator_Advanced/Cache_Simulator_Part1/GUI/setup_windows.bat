@echo off
echo Setting up Cache Simulator GUI for Windows...

REM Create directories for dependencies
mkdir deps 2>nul
cd deps

echo Downloading Dear ImGui...
if not exist imgui (
    echo Please download Dear ImGui manually from: https://github.com/ocornut/imgui/archive/refs/heads/master.zip
    echo Extract to: GUI/deps/imgui/
    pause
)

echo Downloading ImPlot...
if not exist implot (
    echo Please download ImPlot manually from: https://github.com/epezent/implot/archive/refs/heads/master.zip
    echo Extract to: GUI/deps/implot/
    pause
)

echo Downloading GLFW...
if not exist glfw (
    echo Please download GLFW from: https://github.com/glfw/glfw/releases/latest
    echo Download: glfw-3.x.x.bin.WIN64.zip
    echo Extract to: GUI/deps/glfw/
    pause
)

echo Setup complete! 
echo Next steps:
echo 1. Download the dependencies mentioned above
echo 2. Run: cmake -DMANUAL_DEPS=ON ..
echo 3. Run: cmake --build . --config Release

cd ..
pause