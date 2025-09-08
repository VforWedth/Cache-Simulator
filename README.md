# Advanced Cache Simulator GUI

A comprehensive GUI application for cache simulation with real-time visualization, built using Dear ImGui and ImPlot.

## Features

### 🎯 Cache Configuration
- **Mapping Types**: Direct-mapped, Set-associative, Fully-associative
- **Replacement Policies**: LRU, FIFO, Random
- **Write Policies**: Write-through, Write-back
- **Configurable Parameters**: Cache size, line size, associativity, timing

### 📊 Real-time Visualization
- **Cache State Table**: Live view of cache contents with tags and dirty bits
- **Performance Charts**: Hit rate and AMAT trends over time
- **Statistics Dashboard**: Detailed metrics with progress bars

### 🔄 Trace Management
- **File Loading**: Import trace files in standard format
- **Trace Generation**: Create synthetic traces (sequential, random, strided, locality)
- **Live Preview**: View trace contents and statistics

### 🎮 Simulation Controls
- **Interactive Execution**: Start, stop, pause, step-through debugging
- **Variable Speed**: Adjustable simulation speed (0.1x to 10x)
- **Progress Tracking**: Visual progress with current trace position

## Requirements

### Dependencies
- **Dear ImGui**: Immediate-mode GUI framework
- **ImPlot**: Plotting extension for ImGui
- **GLFW**: Window and input handling
- **OpenGL**: Graphics rendering

### Build Tools
- **CMake** 3.16 or higher
- **Visual Studio 2019** or newer (Windows)
- **GCC/Clang** with C++17 support (Linux/macOS)

## Installation

### 1. Download Dependencies

#### Option A: Manual Setup
```bash
# Download Dear ImGui
git clone https://github.com/ocornut/imgui.git

# Download ImPlot
git clone https://github.com/epezent/implot.git

# Download GLFW (or install via package manager)
```

#### Option B: Package Managers
```bash
# Windows (vcpkg)
vcpkg install glfw3 opengl

# Linux (apt)
sudo apt install libglfw3-dev libgl1-mesa-dev

# macOS (homebrew)
brew install glfw
```

### 2. Project Setup
```bash
cd GUI
mkdir build
cd build
cmake ..
```

### 3. Build
```bash
# Windows
cmake --build . --config Release

# Linux/macOS
make -j4
```

### 4. Run
```bash
# Windows
bin/Release/CacheSimulatorGUI.exe

# Linux/macOS
./bin/CacheSimulatorGUI
```

## Usage Guide

### Getting Started
1. **Launch the application**
2. **Configure cache parameters** in the Configuration panel
3. **Generate or load a trace** in the Trace Management window
4. **Start simulation** using the control panel

### Window Layout
- **Configuration Panel**: Set cache parameters and timing
- **Cache Visualization**: View cache state in real-time
- **Statistics Window**: Monitor performance metrics
- **Performance Charts**: Track hit rate and AMAT trends
- **Trace Management**: Load files or generate synthetic traces
- **Control Panel**: Simulation controls (bottom of screen)

### Simulation Workflow
1. Configure cache (size, associativity, policies)
2. Load or generate memory trace
3. Start simulation and observe:
   - Cache state changes
   - Hit/miss patterns
   - Performance metrics
   - Real-time charts

### Advanced Features
- **Step-through Debugging**: Execute one access at a time
- **Multiple Trace Types**: Sequential, random, strided, locality patterns
- **Export Results**: Save statistics and performance data
- **Configuration Presets**: Quick setup for common cache types

## Trace File Format

Input trace files should use the following format:
```
# Comments start with #
R 00001000        # Read from address 0x1000
W 00001004 12345678  # Write 0x12345678 to address 0x1004
R 00001008        # Read from address 0x1008
```

## Screenshots

### Main Interface
![Main Interface](screenshots/main_interface.png)

### Cache Visualization
![Cache State](screenshots/cache_visualization.png)

### Performance Charts
![Performance Charts](screenshots/performance_charts.png)

## Troubleshooting

### Common Issues

#### Build Errors
- Ensure all dependencies are properly installed
- Check CMake configuration output for missing packages
- Verify C++17 compiler support

#### Runtime Issues
- **Black screen**: Check OpenGL driver installation
- **Missing fonts**: Verify ImGui font loading
- **Crash on startup**: Check console for error messages

#### Performance Issues
- Large caches (>1MB) may slow visualization
- Reduce simulation speed for better observation
- Consider smaller trace files for initial testing

## Architecture

### Core Components
- **CacheSimulatorGUI**: Main application class
- **CacheSimulator**: Core cache simulation engine
- **TraceProcessor**: Handles memory access traces
- **AdvancedCache**: Cache implementation with all policies

### GUI Framework
- **Dear ImGui**: Immediate-mode GUI with docking
- **ImPlot**: Real-time plotting and charts
- **GLFW + OpenGL**: Cross-platform window management

### File Structure
```
GUI/
├── main.cpp              # Application entry point
├── CacheSimulatorGUI.h   # Main GUI class header
├── CacheSimulatorGUI.cpp # GUI implementation
├── CMakeLists.txt        # Build configuration
├── build.bat             # Windows build script
└── README.md             # This file
```

## Contributing

### Adding Features
1. Fork the repository
2. Create feature branch
3. Implement changes with proper error handling
4. Add documentation and examples
5. Submit pull request

### Code Style
- Follow existing naming conventions
- Use RAII for resource management
- Add error handling for all user inputs
- Comment complex algorithms

## License

This project is part of the Advanced Cache Simulator educational tool.
See the main project README for license information.