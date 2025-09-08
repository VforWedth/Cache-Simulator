@echo off
echo ========================================
echo Cache Simulator - System Verification
echo ========================================
echo.

echo Checking system requirements...
echo.

REM Check Windows version
echo 🖥️  Operating System:
ver
echo.

REM Check Visual Studio
echo 🔧 Visual Studio C++ Compiler:
where cl >nul 2>&1
if errorlevel 1 (
    echo ❌ MSVC compiler not found - Install Visual Studio 2022 with C++ workload
) else (
    echo ✅ Visual Studio C++ compiler found
    where cl
)
echo.

REM Check CMake
echo 🏗️  CMake Build System:
cmake --version >nul 2>&1
if errorlevel 1 (
    echo ❌ CMake not found - Download and install from cmake.org
) else (
    echo ✅ CMake found
    cmake --version | findstr "cmake version"
)
echo.

REM Check project structure
echo 📁 Project Structure:
if exist "GUI\CMakeLists.txt" (
    echo ✅ GUI CMakeLists.txt found
) else (
    echo ❌ GUI CMakeLists.txt missing
)

if exist "GUI\deps\glfw" (
    echo ✅ GLFW dependency found
) else (
    echo ❌ GLFW dependency missing
)

if exist "GUI\deps\imgui" (
    echo ✅ ImGui dependency found  
) else (
    echo ❌ ImGui dependency missing
)

if exist "GUI\deps\implot" (
    echo ✅ ImPlot dependency found
) else (
    echo ❌ ImPlot dependency missing
)

if exist "Source_files\*.cpp" (
    echo ✅ Source files found
) else (
    echo ❌ Source files missing
)
echo.

REM Check build output
echo 🎯 Build Output:
if exist "GUI\build\bin\Release\CacheSimulatorGUI.exe" (
    echo ✅ Executable built successfully
    dir "GUI\build\bin\Release\CacheSimulatorGUI.exe" | findstr "CacheSimulatorGUI.exe"
) else (
    echo ❌ Executable not found - Run setup.bat to build
)

if exist "GUI\build\bin\Release\glfw3.dll" (
    echo ✅ GLFW DLL present
) else (
    echo ❌ GLFW DLL missing
)
echo.

REM Check test files
echo 📝 Test Files:
set test_count=0
if exist "GUI\test1_first_cache.txt" (
    set /a test_count+=1
)
if exist "GUI\test2_cache_lines.txt" (
    set /a test_count+=1
)
if exist "GUI\test3a_writes.txt" (
    set /a test_count+=1
)
if exist "GUI\test4_conflicts.txt" (
    set /a test_count+=1
)
echo ✅ %test_count% test files available
echo.

REM Check documentation
echo 📚 Documentation:
if exist "GUI\comprehensive_test_cases.md" (
    echo ✅ Comprehensive test cases guide
) else (
    echo ❌ Test cases guide missing
)

if exist "REQUIREMENTS.md" (
    echo ✅ Requirements and setup guide
) else (
    echo ❌ Requirements guide missing
)
echo.

echo ========================================
echo 🏁 SYSTEM VERIFICATION COMPLETE
echo ========================================
echo.
echo Next steps:
echo 1. If any ❌ items above, address them first
echo 2. If all ✅, run: GUI\setup.bat to build
echo 3. Then launch: GUI\build\bin\Release\CacheSimulatorGUI.exe
echo.
echo For detailed setup instructions, see REQUIREMENTS.md
echo.
pause