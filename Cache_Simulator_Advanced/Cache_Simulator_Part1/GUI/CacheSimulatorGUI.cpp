#include "CacheSimulatorGUI.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <sstream>

CacheSimulatorGUI::CacheSimulatorGUI() {
    mainMemory = std::make_unique<MainMemory>(); // 1MB main memory
    createNewSimulator();
    lastUpdateTime = std::chrono::steady_clock::now();
}

CacheSimulatorGUI::~CacheSimulatorGUI() = default;

void CacheSimulatorGUI::render() {
    renderMenuBar();
    
    if (state.showConfigWindow) {
        renderConfigurationWindow();
    }
    
    if (state.showCacheVisualization) {
        renderCacheVisualization();
    }
    
    if (state.showStatistics) {
        renderStatisticsWindow();
    }
    
    if (state.showPerformanceCharts) {
        renderPerformanceCharts();
    }
    
    if (state.showTraceWindow) {
        renderTraceWindow();
    }
    
    renderControlPanel();
    
    if (state.showAbout) {
        renderAboutWindow();
    }
    
    if (state.showDemo) {
        ImGui::ShowDemoWindow(&state.showDemo);
    }
}

void CacheSimulatorGUI::update() {
    auto currentTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastUpdateTime).count();
    
    if (state.isRunning && !state.isPaused && elapsed > (1000 / state.simulationSpeed)) {
        if (!state.stepMode) {
            stepSimulation();
        }
        lastUpdateTime = currentTime;
    }
    
    updatePerformanceData();
}

void CacheSimulatorGUI::renderMenuBar() {
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Load Trace...", "Ctrl+L")) {
                loadTraceFromFile();
            }
            if (ImGui::MenuItem("Generate Trace...", "Ctrl+G")) {
                generateTrace();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Export Results...", "Ctrl+E")) {
                // TODO: Implement export
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Alt+F4")) {
                // Handle exit
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Simulation")) {
            if (ImGui::MenuItem("Start", "F5", false, !state.isRunning)) {
                startSimulation();
            }
            if (ImGui::MenuItem("Pause", "F6", false, state.isRunning)) {
                pauseSimulation();
            }
            if (ImGui::MenuItem("Stop", "F7", false, state.isRunning)) {
                stopSimulation();
            }
            if (ImGui::MenuItem("Step", "F8")) {
                stepSimulation();
            }
            if (ImGui::MenuItem("Reset", "F9")) {
                resetSimulation();
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Configuration", nullptr, &state.showConfigWindow);
            ImGui::MenuItem("Cache Visualization", nullptr, &state.showCacheVisualization);
            ImGui::MenuItem("Statistics", nullptr, &state.showStatistics);
            ImGui::MenuItem("Performance Charts", nullptr, &state.showPerformanceCharts);
            ImGui::MenuItem("Trace Window", nullptr, &state.showTraceWindow);
            ImGui::Separator();
            ImGui::MenuItem("ImGui Demo", nullptr, &state.showDemo);
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About")) {
                state.showAbout = true;
            }
            ImGui::EndMenu();
        }
        
        ImGui::EndMenuBar();
    }
}

void CacheSimulatorGUI::renderConfigurationWindow() {
    if (ImGui::Begin("Cache Configuration", &state.showConfigWindow)) {
        ImGui::Text("Cache Parameters");
        ImGui::Separator();
        
        // Cache Size
        if (ImGui::SliderInt("Cache Size (bytes)", &state.cacheSize, 1024, 1048576, "%d", ImGuiSliderFlags_Logarithmic)) {
            // Round to nearest power of 2
            int logSize = (int)log2(state.cacheSize);
            state.cacheSize = 1 << logSize;
        }
        showHelpMarker("Total cache size in bytes (must be power of 2)");
        
        // Line Size
        if (ImGui::SliderInt("Line Size (bytes)", &state.lineSize, 16, 256, "%d", ImGuiSliderFlags_Logarithmic)) {
            int logSize = (int)log2(state.lineSize);
            state.lineSize = 1 << logSize;
        }
        showHelpMarker("Cache line size in bytes (must be power of 2)");
        
        // Mapping Type
        const char* mappingTypes[] = { "Direct Mapped", "Set Associative", "Fully Associative" };
        if (ImGui::Combo("Mapping Type", &state.mappingType, mappingTypes, 3)) {
            if (state.mappingType == 0) { // Direct mapped
                state.associativity = 1;
            } else if (state.mappingType == 2) { // Fully associative
                state.associativity = state.cacheSize / state.lineSize;
            }
        }
        showHelpMarker("Cache mapping technique");
        
        // Associativity (only for set-associative)
        if (state.mappingType == 1) {
            ImGui::SliderInt("Associativity", &state.associativity, 1, 64);
            showHelpMarker("Number of ways in set-associative cache");
        }
        
        // Replacement Policy
        const char* replacementPolicies[] = { "LRU", "FIFO", "Random" };
        ImGui::Combo("Replacement Policy", &state.replacementPolicy, replacementPolicies, 3);
        showHelpMarker("Block replacement algorithm");
        
        // Write Policy
        const char* writePolicies[] = { "Write Through", "Write Back" };
        ImGui::Combo("Write Policy", &state.writePolicy, writePolicies, 2);
        showHelpMarker("Write handling strategy");
        
        ImGui::Separator();
        ImGui::Text("Timing Parameters");
        
        ImGui::SliderInt("Hit Time (cycles)", &state.hitTime, 1, 10);
        ImGui::SliderInt("Memory Access Time (cycles)", &state.memoryTime, 50, 500);
        ImGui::SliderInt("Write Back Time (cycles)", &state.writeBackTime, 50, 500);
        
        ImGui::Separator();
        
        if (ImGui::Button("Apply Configuration")) {
            createNewSimulator();
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset to Defaults")) {
            state.cacheSize = 16384;
            state.lineSize = 64;
            state.associativity = 4;
            state.mappingType = 1;
            state.replacementPolicy = 0;
            state.writePolicy = 1;
            state.hitTime = 1;
            state.memoryTime = 100;
            state.writeBackTime = 100;
            createNewSimulator();
        }
        
        // Configuration summary
        if (ImGui::CollapsingHeader("Configuration Summary")) {
            const auto& config = simulator->getConfiguration();
            ImGui::Text("Cache Size: %u bytes", config.cacheSize);
            ImGui::Text("Line Size: %u bytes", config.lineSize);
            ImGui::Text("Number of Sets: %u", config.numSets);
            ImGui::Text("Associativity: %u-way", config.associativity);
            ImGui::Text("Total Lines: %u", config.numLines);
            ImGui::Text("Tag Bits: %u", config.tagBits);
            ImGui::Text("Set Index Bits: %u", config.setIndexBits);
            ImGui::Text("Byte Offset Bits: %u", config.byteOffsetBits);
        }
    }
    ImGui::End();
}

void CacheSimulatorGUI::createNewSimulator() {
    try {
        MappingType mapping = static_cast<MappingType>(state.mappingType);
        ReplacementPolicy replacement = static_cast<ReplacementPolicy>(state.replacementPolicy);
        WritePolicy write = static_cast<WritePolicy>(state.writePolicy);
        
        CacheConfiguration config(state.cacheSize, state.lineSize, state.associativity,
                                mapping, replacement, write);
        
        simulator = std::make_unique<CacheSimulator>();
        simulator->configureCache(config);
        simulator->configureTiming(state.hitTime, state.memoryTime, state.writeBackTime);
        
        // Reset performance tracking
        hitRateHistory.clear();
        amatHistory.clear();
        timeHistory.clear();
        
    } catch (const std::exception& e) {
        // Handle configuration errors
        std::cerr << "Configuration error: " << e.what() << std::endl;
    }
}

const char* CacheSimulatorGUI::getMappingTypeName(int type) {
    switch (type) {
        case 0: return "Direct Mapped";
        case 1: return "Set Associative";
        case 2: return "Fully Associative";
        default: return "Unknown";
    }
}

const char* CacheSimulatorGUI::getReplacementPolicyName(int policy) {
    switch (policy) {
        case 0: return "LRU";
        case 1: return "FIFO";
        case 2: return "Random";
        default: return "Unknown";
    }
}

const char* CacheSimulatorGUI::getWritePolicyName(int policy) {
    switch (policy) {
        case 0: return "Write Through";
        case 1: return "Write Back";
        default: return "Unknown";
    }
}

ImVec4 CacheSimulatorGUI::getHitMissColor(bool isHit) {
    return isHit ? ImVec4(0.0f, 0.8f, 0.0f, 1.0f) : ImVec4(0.8f, 0.0f, 0.0f, 1.0f);
}

void CacheSimulatorGUI::showHelpMarker(const char* desc) {
    ImGui::TextDisabled("(?)");
    if (ImGui::IsItemHovered()) {
        ImGui::BeginTooltip();
        ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
        ImGui::TextUnformatted(desc);
        ImGui::PopTextWrapPos();
        ImGui::EndTooltip();
    }
}

void CacheSimulatorGUI::renderCacheVisualization() {
    if (ImGui::Begin("Cache Visualization", &state.showCacheVisualization)) {
        if (!simulator) {
            ImGui::Text("No cache configured");
            ImGui::End();
            return;
        }
        
        const auto& config = simulator->getConfiguration();
        ImGui::Text("Cache: %u sets × %u ways × %u bytes", 
                   config.numSets, config.associativity, config.lineSize);
        
        // Legend
        ImGui::Separator();
        ImGui::Text("Legend:");
        ImGui::SameLine(); ImGui::TextColored(ImVec4(0.6f, 1.0f, 0.6f, 1.0f), "Clean"); 
        ImGui::SameLine(); ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.6f, 1.0f), "Dirty [D]");
        ImGui::SameLine(); ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "Empty");
        ImGui::Separator();
        
        // Cache state table
        if (ImGui::BeginTable("CacheState", config.associativity + 1, 
                             ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
            // Header row
            ImGui::TableSetupColumn("Set");
            for (uint32_t way = 0; way < config.associativity; way++) {
                ImGui::TableSetupColumn(("Way " + std::to_string(way)).c_str());
            }
            ImGui::TableHeadersRow();
            
            // Cache content (simplified visualization - would need access to internal cache state)
            for (uint32_t set = 0; set < std::min(config.numSets, 16u); set++) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::Text("%u", set);
                
                for (uint32_t way = 0; way < config.associativity; way++) {
                    ImGui::TableNextColumn();
                    
                    try {
                        if (simulator->getCache()->isValidCacheLine(set, way)) {
                            const auto& cacheLine = simulator->getCache()->getCacheLine(set, way);
                            
                            // Color coding for valid/dirty lines
                            if (cacheLine.dirty) {
                                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.6f, 0.6f, 1.0f)); // Red for dirty
                            } else {
                                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.6f, 1.0f, 0.6f, 1.0f)); // Green for clean
                            }
                            
                            ImGui::Text("Tag:0x%X%s", cacheLine.tag, cacheLine.dirty ? " [D]" : "");
                            ImGui::PopStyleColor();
                        } else {
                            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 0.5f, 0.5f, 1.0f)); // Gray for empty
                            ImGui::Text("Empty");
                            ImGui::PopStyleColor();
                        }
                    } catch (const std::exception& e) {
                        ImGui::Text("Error");
                    }
                }
            }
            
            if (config.numSets > 16) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::Text("... (%u more sets)", config.numSets - 16);
            }
            
            ImGui::EndTable();
        }
    }
    ImGui::End();
}

void CacheSimulatorGUI::renderStatisticsWindow() {
    if (ImGui::Begin("Statistics", &state.showStatistics)) {
        if (!simulator) {
            ImGui::Text("No simulation running");
            ImGui::End();
            return;
        }
        
        const auto& stats = simulator->getStatistics();
        
        ImGui::Text("Memory Access Statistics");
        ImGui::Separator();
        
        ImGui::Text("Total Accesses: %llu", stats.totalAccesses);
        ImGui::Text("Cache Hits: %llu", stats.hits);
        ImGui::Text("Cache Misses: %llu", stats.misses);
        
        if (stats.totalAccesses > 0) {
            float hitRate = stats.getHitRate();
            float missRate = stats.getMissRate();
            
            ImGui::Text("Hit Rate: %.2f%%", hitRate);
            ImGui::SameLine();
            ImGui::ProgressBar(hitRate / 100.0f, ImVec2(100, 0));
            
            ImGui::Text("Miss Rate: %.2f%%", missRate);
            ImGui::SameLine();
            ImGui::ProgressBar(missRate / 100.0f, ImVec2(100, 0));
        }
        
        ImGui::Separator();
        ImGui::Text("Read/Write Breakdown");
        
        ImGui::Text("Total Reads: %llu", stats.reads);
        ImGui::Text("Read Hits: %llu", stats.readHits);
        ImGui::Text("Read Misses: %llu", stats.readMisses);
        if (stats.reads > 0) {
            ImGui::Text("Read Hit Rate: %.2f%%", stats.getReadHitRate());
        }
        
        ImGui::Text("Total Writes: %llu", stats.writes);
        ImGui::Text("Write Hits: %llu", stats.writeHits);
        ImGui::Text("Write Misses: %llu", stats.writeMisses);
        if (stats.writes > 0) {
            ImGui::Text("Write Hit Rate: %.2f%%", stats.getWriteHitRate());
        }
        
        ImGui::Separator();
        ImGui::Text("Memory Traffic");
        
        ImGui::Text("Memory Accesses: %llu", stats.memoryAccesses);
        ImGui::Text("Write-backs: %llu", stats.writebacks);
        
        ImGui::Separator();
        ImGui::Text("Performance Metrics");
        
        ImGui::Text("Cache Hit Time: %u cycles", stats.cacheHitTime);
        ImGui::Text("Memory Access Time: %u cycles", stats.memoryAccessTime);
        ImGui::Text("AMAT: %.3f cycles", stats.getAMAT());
        
        // Progress for current trace
        if (!currentTrace.empty() && state.isRunning) {
            float progress = (float)currentTraceIndex / (float)currentTrace.size();
            ImGui::Separator();
            ImGui::Text("Trace Progress");
            ImGui::ProgressBar(progress, ImVec2(-1.0f, 0.0f), 
                             (std::to_string(currentTraceIndex) + "/" + std::to_string(currentTrace.size())).c_str());
        }
    }
    ImGui::End();
}

void CacheSimulatorGUI::renderPerformanceCharts() {
    if (ImGui::Begin("Performance Charts", &state.showPerformanceCharts)) {
        if (hitRateHistory.empty()) {
            ImGui::Text("No performance data available");
            ImGui::Text("Run a simulation to see performance charts");
            ImGui::End();
            return;
        }
        
        // Hit Rate Chart
        if (ImPlot::BeginPlot("Hit Rate Over Time")) {
            ImPlot::PlotLine("Hit Rate %", timeHistory.data(), hitRateHistory.data(), 
                           (int)hitRateHistory.size());
            ImPlot::EndPlot();
        }
        
        // AMAT Chart
        if (ImPlot::BeginPlot("Average Memory Access Time")) {
            ImPlot::PlotLine("AMAT (cycles)", timeHistory.data(), amatHistory.data(), 
                           (int)amatHistory.size());
            ImPlot::EndPlot();
        }
    }
    ImGui::End();
}

void CacheSimulatorGUI::renderTraceWindow() {
    if (ImGui::Begin("Trace Management", &state.showTraceWindow)) {
        ImGui::Text("Trace Configuration");
        ImGui::Separator();
        
        // File loading
        ImGui::InputText("Trace File", state.traceFilePath, sizeof(state.traceFilePath));
        ImGui::SameLine();
        if (ImGui::Button("Browse##trace")) {
            openFileDialog(state.traceFilePath, sizeof(state.traceFilePath), "Trace Files (*.txt)\0*.txt\0");
        }
        ImGui::SameLine();
        if (ImGui::Button("Load File")) {
            loadTraceFromFile();
        }
        
        ImGui::Separator();
        ImGui::Text("Generate Synthetic Trace");
        
        const char* traceTypes[] = { "Sequential", "Random", "Strided", "Locality" };
        ImGui::Combo("Trace Type", &state.traceType, traceTypes, 4);
        
        ImGui::SliderInt("Number of Accesses", &state.traceCount, 100, 10000);
        ImGui::InputInt("Start Address", &state.traceStartAddr, 0x100, 0x1000, ImGuiInputTextFlags_CharsHexadecimal);
        
        if (state.traceType == 1) { // Random
            ImGui::InputInt("Max Address", &state.traceMaxAddr, 0x1000, 0x10000, ImGuiInputTextFlags_CharsHexadecimal);
        } else if (state.traceType == 2) { // Strided
            ImGui::SliderInt("Stride", &state.traceStride, 4, 1024);
        } else if (state.traceType == 3) { // Locality
            ImGui::InputInt("Locality Window", &state.traceMaxAddr, 0x100, 0x1000, ImGuiInputTextFlags_CharsHexadecimal);
        }
        
        ImGui::SliderFloat("Write Ratio", &state.writeRatio, 0.0f, 1.0f);
        
        if (ImGui::Button("Generate Trace")) {
            generateTrace();
        }
        
        ImGui::Separator();
        ImGui::Text("Current Trace Info");
        
        if (!currentTrace.empty()) {
            ImGui::Text("Total Accesses: %zu", currentTrace.size());
            
            size_t reads = 0, writes = 0;
            for (const auto& access : currentTrace) {
                if (access.type == AccessType::READ) reads++;
                else writes++;
            }
            
            ImGui::Text("Reads: %zu (%.1f%%)", reads, (float)reads / currentTrace.size() * 100.0f);
            ImGui::Text("Writes: %zu (%.1f%%)", writes, (float)writes / currentTrace.size() * 100.0f);
            
            // Show first few trace entries
            if (ImGui::CollapsingHeader("Trace Preview")) {
                if (ImGui::BeginTable("TracePreview", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
                    ImGui::TableSetupColumn("Type");
                    ImGui::TableSetupColumn("Address");
                    ImGui::TableSetupColumn("Data");
                    ImGui::TableHeadersRow();
                    
                    for (size_t i = 0; i < std::min(currentTrace.size(), size_t(20)); i++) {
                        const auto& access = currentTrace[i];
                        ImGui::TableNextRow();
                        
                        ImGui::TableNextColumn();
                        ImGui::Text("%c", access.type == AccessType::READ ? 'R' : 'W');
                        
                        ImGui::TableNextColumn();
                        ImGui::Text("0x%08X", access.address);
                        
                        ImGui::TableNextColumn();
                        if (access.type == AccessType::WRITE) {
                            ImGui::Text("0x%08X", access.data);
                        } else {
                            ImGui::Text("-");
                        }
                    }
                    
                    if (currentTrace.size() > 20) {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::Text("...");
                        ImGui::TableNextColumn();
                        ImGui::Text("(%zu more)", currentTrace.size() - 20);
                    }
                    
                    ImGui::EndTable();
                }
            }
        } else {
            ImGui::Text("No trace loaded");
        }
    }
    ImGui::End();
}

void CacheSimulatorGUI::renderControlPanel() {
    ImGui::SetNextWindowPos(ImVec2(10, ImGui::GetIO().DisplaySize.y - 120), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(400, 100), ImGuiCond_Always);
    
    if (ImGui::Begin("Simulation Controls", nullptr, 
                    ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse)) {
        
        // Control buttons
        if (ImGui::Button(state.isRunning ? "Stop" : "Start", ImVec2(60, 30))) {
            if (state.isRunning) {
                stopSimulation();
            } else {
                startSimulation();
            }
        }
        
        ImGui::SameLine();
        if (ImGui::Button(state.isPaused ? "Resume" : "Pause", ImVec2(60, 30))) {
            pauseSimulation();
        }
        
        ImGui::SameLine();
        if (ImGui::Button("Step", ImVec2(60, 30))) {
            stepSimulation();
        }
        
        ImGui::SameLine();
        if (ImGui::Button("Reset", ImVec2(60, 30))) {
            resetSimulation();
        }
        
        // Simulation speed
        ImGui::Text("Speed:");
        ImGui::SameLine();
        ImGui::SliderFloat("##speed", &state.simulationSpeed, 0.1f, 10.0f, "%.1fx");
        
        // Status
        if (state.isRunning) {
            ImGui::Text("Status: Running");
        } else if (state.isPaused) {
            ImGui::Text("Status: Paused");
        } else {
            ImGui::Text("Status: Stopped");
        }
    }
    ImGui::End();
}

void CacheSimulatorGUI::renderAboutWindow() {
    if (ImGui::Begin("About Cache Simulator", &state.showAbout, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Advanced Cache Simulator with GUI");
        ImGui::Separator();
        ImGui::Text("Features:");
        ImGui::BulletText("Direct-mapped, Set-associative, Fully-associative caches");
        ImGui::BulletText("LRU, FIFO, Random replacement policies");
        ImGui::BulletText("Write-through and Write-back policies");
        ImGui::BulletText("Real-time visualization and statistics");
        ImGui::BulletText("Trace generation and loading");
        ImGui::BulletText("Performance analysis with AMAT calculation");
        
        ImGui::Separator();
        ImGui::Text("Built with Dear ImGui and ImPlot");
        ImGui::Text("C++ Cache Simulator Engine");
        
        if (ImGui::Button("Close")) {
            state.showAbout = false;
        }
    }
    ImGui::End();
}

// Simulation control methods
void CacheSimulatorGUI::startSimulation() {
    if (currentTrace.empty()) {
        // Generate a default trace if none exists
        generateTrace();
    }
    
    if (!currentTrace.empty()) {
        state.isRunning = true;
        state.isPaused = false;
        simulationStartTime = std::chrono::steady_clock::now();
        
        // Reset simulator if needed
        if (currentTraceIndex >= currentTrace.size()) {
            resetSimulation();
        }
    }
}

void CacheSimulatorGUI::stopSimulation() {
    state.isRunning = false;
    state.isPaused = false;
    resetSimulation();
}

void CacheSimulatorGUI::pauseSimulation() {
    if (state.isRunning) {
        state.isPaused = !state.isPaused;
    }
}

void CacheSimulatorGUI::stepSimulation() {
    if (currentTrace.empty() || !simulator) return;
    
    if (currentTraceIndex < currentTrace.size()) {
        const auto& access = currentTrace[currentTraceIndex];
        
        try {
            if (access.type == AccessType::READ) {
                simulator->read(access.address);
            } else {
                simulator->write(access.address, access.data);
            }
            
            currentTraceIndex++;
            updatePerformanceData();
            
        } catch (const std::exception& e) {
            std::cerr << "Simulation error: " << e.what() << std::endl;
            stopSimulation();
        }
        
        if (currentTraceIndex >= currentTrace.size()) {
            state.isRunning = false;
        }
    }
}

void CacheSimulatorGUI::resetSimulation() {
    currentTraceIndex = 0;
    if (simulator) {
        simulator->resetCache();
    }
    
    hitRateHistory.clear();
    amatHistory.clear();
    timeHistory.clear();
    
    state.isRunning = false;
    state.isPaused = false;
}

void CacheSimulatorGUI::loadTraceFromFile() {
    if (strlen(state.traceFilePath) == 0) return;
    
    currentTrace.clear();
    
    std::ifstream file(state.traceFilePath);
    if (!file.is_open()) {
        std::cerr << "Could not open trace file: " << state.traceFilePath << std::endl;
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        std::istringstream iss(line);
        char accessType;
        uint32_t address, data = 0;
        
        if (iss >> accessType >> std::hex >> address) {
            // Align address if needed
            if (address % sizeof(uint32_t) != 0) {
                address = address & ~(sizeof(uint32_t) - 1);
            }
            
            if (accessType == 'W' || accessType == 'w') {
                iss >> std::hex >> data;
                currentTrace.emplace_back(AccessType::WRITE, address, data);
            } else if (accessType == 'R' || accessType == 'r') {
                currentTrace.emplace_back(AccessType::READ, address);
            }
        }
    }
    
    file.close();
    currentTraceIndex = 0;
    
    std::cout << "Loaded " << currentTrace.size() << " trace entries from " << state.traceFilePath << std::endl;
}

void CacheSimulatorGUI::generateTrace() {
    currentTrace.clear();
    
    try {
        switch (state.traceType) {
            case 0: // Sequential
                for (int i = 0; i < state.traceCount; i++) {
                    uint32_t address = state.traceStartAddr + (i * 4);
                    bool isWrite = (float)rand() / RAND_MAX < state.writeRatio;
                    uint32_t data = isWrite ? rand() : 0;
                    
                    currentTrace.emplace_back(
                        isWrite ? AccessType::WRITE : AccessType::READ,
                        address, data
                    );
                }
                break;
                
            case 1: // Random
                for (int i = 0; i < state.traceCount; i++) {
                    uint32_t address = (rand() % (state.traceMaxAddr - state.traceStartAddr)) + state.traceStartAddr;
                    address &= 0xFFFFFFFC; // Align to 4-byte boundary
                    
                    bool isWrite = (float)rand() / RAND_MAX < state.writeRatio;
                    uint32_t data = isWrite ? rand() : 0;
                    
                    currentTrace.emplace_back(
                        isWrite ? AccessType::WRITE : AccessType::READ,
                        address, data
                    );
                }
                break;
                
            case 2: // Strided
                for (int i = 0; i < state.traceCount; i++) {
                    uint32_t address = state.traceStartAddr + (i * state.traceStride);
                    bool isWrite = (float)rand() / RAND_MAX < state.writeRatio;
                    uint32_t data = isWrite ? rand() : 0;
                    
                    currentTrace.emplace_back(
                        isWrite ? AccessType::WRITE : AccessType::READ,
                        address, data
                    );
                }
                break;
                
            case 3: // Locality
                for (int i = 0; i < state.traceCount; i++) {
                    uint32_t offset = rand() % state.traceMaxAddr;
                    offset &= 0xFFFFFFFC; // Align to 4-byte boundary
                    uint32_t address = state.traceStartAddr + offset;
                    
                    bool isWrite = (float)rand() / RAND_MAX < state.writeRatio;
                    uint32_t data = isWrite ? rand() : 0;
                    
                    currentTrace.emplace_back(
                        isWrite ? AccessType::WRITE : AccessType::READ,
                        address, data
                    );
                }
                break;
        }
        
        currentTraceIndex = 0;
        std::cout << "Generated " << currentTrace.size() << " trace entries" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error generating trace: " << e.what() << std::endl;
    }
}

void CacheSimulatorGUI::updatePerformanceData() {
    if (!simulator) return;
    
    const auto& stats = simulator->getStatistics();
    
    if (stats.totalAccesses > 0) {
        // Calculate time since simulation start
        auto currentTime = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            currentTime - simulationStartTime).count() / 1000.0f;
        
        timeHistory.push_back(elapsed);
        hitRateHistory.push_back(stats.getHitRate());
        amatHistory.push_back(stats.getAMAT());
        
        // Keep history size reasonable
        const size_t maxHistory = 1000;
        if (timeHistory.size() > maxHistory) {
            timeHistory.erase(timeHistory.begin());
            hitRateHistory.erase(hitRateHistory.begin());
            amatHistory.erase(amatHistory.begin());
        }
    }
}

// File dialog helpers (platform-specific implementation would go here)
bool CacheSimulatorGUI::openFileDialog(char* buffer, size_t bufferSize, const char* filter) {
    // This would need platform-specific implementation
    // For now, just return false to indicate no file selected
    return false;
}

bool CacheSimulatorGUI::saveFileDialog(char* buffer, size_t bufferSize, const char* filter) {
    // This would need platform-specific implementation
    // For now, just return false to indicate no file selected
    return false;
}