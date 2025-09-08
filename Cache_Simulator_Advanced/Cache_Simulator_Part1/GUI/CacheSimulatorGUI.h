#ifndef CACHE_SIMULATOR_GUI_H
#define CACHE_SIMULATOR_GUI_H

#include <memory>
#include <vector>
#include <string>
#include <chrono>
#include "imgui.h"
#include "implot.h"
#include "CacheSimulator.h"
#include "TraceProcessor.h"
#include "MainMemory.h"

class CacheSimulatorGUI {
public:
    CacheSimulatorGUI();
    ~CacheSimulatorGUI();
    
    void render();
    void update();
    
private:
    // GUI State
    struct GUIState {
        bool showConfigWindow = true;
        bool showCacheVisualization = true;
        bool showStatistics = true;
        bool showPerformanceCharts = true;
        bool showTraceWindow = true;
        bool showAbout = false;
        bool showDemo = false;
        
        // Simulation state
        bool isRunning = false;
        bool isPaused = false;
        bool stepMode = false;
        float simulationSpeed = 1.0f;
        
        // Configuration
        int cacheSize = 16384;
        int lineSize = 64;
        int associativity = 4;
        int mappingType = 1; // 0=Direct, 1=Set-Assoc, 2=Fully-Assoc
        int replacementPolicy = 0; // 0=LRU, 1=FIFO, 2=Random
        int writePolicy = 1; // 0=Write-Through, 1=Write-Back
        
        // Timing parameters
        int hitTime = 1;
        int memoryTime = 100;
        int writeBackTime = 100;
        
        // Trace settings
        char traceFilePath[512] = "";
        int traceType = 0; // 0=Sequential, 1=Random, 2=Strided, 3=Locality
        int traceCount = 1000;
        int traceStartAddr = 0x1000;
        int traceMaxAddr = 0x10000;
        int traceStride = 64;
        float writeRatio = 0.3f;
    } state;
    
    // Core components
    std::unique_ptr<CacheSimulator> simulator;
    std::unique_ptr<MainMemory> mainMemory;
    std::vector<MemoryAccess> currentTrace;
    size_t currentTraceIndex = 0;
    
    // Performance tracking
    std::vector<float> hitRateHistory;
    std::vector<float> amatHistory;
    std::vector<float> timeHistory;
    
    // Timing
    std::chrono::steady_clock::time_point lastUpdateTime;
    std::chrono::steady_clock::time_point simulationStartTime;
    
    // GUI Methods
    void renderMenuBar();
    void renderConfigurationWindow();
    void renderCacheVisualization();
    void renderStatisticsWindow();
    void renderPerformanceCharts();
    void renderTraceWindow();
    void renderControlPanel();
    void renderAboutWindow();
    
    // Simulation methods
    void createNewSimulator();
    void startSimulation();
    void stopSimulation();
    void pauseSimulation();
    void stepSimulation();
    void resetSimulation();
    void loadTraceFromFile();
    void generateTrace();
    void updatePerformanceData();
    
    // Utility methods
    const char* getMappingTypeName(int type);
    const char* getReplacementPolicyName(int policy);
    const char* getWritePolicyName(int policy);
    ImVec4 getHitMissColor(bool isHit);
    void showHelpMarker(const char* desc);
    
    // File dialog helpers
    bool openFileDialog(char* buffer, size_t bufferSize, const char* filter);
    bool saveFileDialog(char* buffer, size_t bufferSize, const char* filter);
};

#endif // CACHE_SIMULATOR_GUI_H