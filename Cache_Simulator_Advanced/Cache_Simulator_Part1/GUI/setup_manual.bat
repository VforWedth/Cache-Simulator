@echo off
echo Setting up Cache Simulator GUI with manual dependencies...
echo.

REM Check if deps directory exists
if not exist deps (
    echo Creating deps directory...
    mkdir deps
)

cd deps

echo Current directory structure should be:
echo GUI/deps/
echo   ├── glfw/     (from glfw-3.4.bin.WIN64.zip)
echo   ├── imgui/    (from Dear ImGui master.zip)
echo   └── implot/   (from ImPlot master.zip)
echo.

echo Checking dependencies...

if not exist glfw (
    echo ❌ GLFW not found at GUI/deps/glfw/
    echo    Please extract glfw-3.4.bin.WIN64.zip to GUI/deps/glfw/
    set MISSING=1
) else (
    echo ✅ GLFW found
)

if not exist imgui (
    echo ❌ Dear ImGui not found at GUI/deps/imgui/
    echo    Please download: https://github.com/ocornut/imgui/archive/refs/heads/master.zip
    echo    Extract to: GUI/deps/imgui/
    set MISSING=1
) else (
    echo ✅ Dear ImGui found
)

if not exist implot (
    echo ❌ ImPlot not found at GUI/deps/implot/
    echo    Please download: https://github.com/epezent/implot/archive/refs/heads/master.zip
    echo    Extract to: GUI/deps/implot/
    set MISSING=1
) else (
    echo ✅ ImPlot found
)

if defined MISSING (
    echo.
    echo ❌ Some dependencies are missing. Please download them first.
    echo.
    echo Download links:
    echo 1. Dear ImGui: https://github.com/ocornut/imgui/archive/refs/heads/master.zip
    echo 2. ImPlot: https://github.com/epezent/implot/archive/refs/heads/master.zip
    echo.
    echo After downloading, extract them to the appropriate directories and run this script again.
    pause
    exit /b 1
)

cd ..

echo.
echo ✅ All dependencies found! Ready to build.
echo.
echo Next steps:
echo 1. cd build
echo 2. cmake ..
echo 3. cmake --build . --config Release
echo.

pause