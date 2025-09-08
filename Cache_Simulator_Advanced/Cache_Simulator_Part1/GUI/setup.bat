@echo off
echo ========================================
echo Cache Simulator - Automated Setup
echo ========================================
echo.

REM Check if we're in the correct directory
if not exist "CMakeLists.txt" (
    echo ERROR: Please run this script from the GUI directory
    echo Expected location: Cache_Simulator_Part1\GUI\
    pause
    exit /b 1
)

echo Step 1: Creating build directory...
if not exist "build" mkdir build
cd build

echo Step 2: Checking CMake availability...
cmake --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: CMake not found in PATH
    echo Please install CMake and add it to your system PATH
    pause
    exit /b 1
)

echo Step 3: Generating build files...
cmake ..
if errorlevel 1 (
    echo ERROR: CMake configuration failed
    echo Check that Visual Studio 2022 with C++ is installed
    pause
    exit /b 1
)

echo Step 4: Building project (Release mode)...
cmake --build . --config Release
if errorlevel 1 (
    echo ERROR: Build failed
    echo Check Visual Studio installation and dependencies
    pause
    exit /b 1
)

echo Step 5: Verifying build output...
cd bin\Release
if not exist "CacheSimulatorGUI.exe" (
    echo ERROR: Executable not found
    pause
    exit /b 1
)

if not exist "glfw3.dll" (
    echo ERROR: GLFW DLL not found
    pause
    exit /b 1
)

echo.
echo ========================================
echo ✅ BUILD SUCCESSFUL!
echo ========================================
echo.
echo Executable location: %CD%\CacheSimulatorGUI.exe
echo GLFW DLL: %CD%\glfw3.dll
echo.
echo Ready-to-use test files are available in the GUI directory:
echo - test1_first_cache.txt (Basic functionality)
echo - test2_cache_lines.txt (Cache line behavior)  
echo - test3a_writes.txt (Write policies)
echo - And many more...
echo.
echo To run the simulator:
echo   1. Open Command Prompt in this directory
echo   2. Run: CacheSimulatorGUI.exe
echo   3. Or double-click the executable in Explorer
echo.
echo For documentation, see:
echo - comprehensive_test_cases.md
echo - REQUIREMENTS.md  
echo - testing_guide.md
echo.
echo ========================================
echo Press any key to launch the simulator...
pause >nul

echo Launching Cache Simulator GUI...
start CacheSimulatorGUI.exe

echo Setup complete! Check the GUI window that should have opened.
pause