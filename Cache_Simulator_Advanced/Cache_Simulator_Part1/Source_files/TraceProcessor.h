#ifndef TRACE_PROCESSOR_H
#define TRACE_PROCESSOR_H

#include <string>
#include <vector>
#include <fstream>
#include "AdvancedCache.h"

enum class AccessType {
    READ = 'R',
    WRITE = 'W'
};

struct MemoryAccess {
    AccessType type;
    uint32_t address;
    uint32_t data;  // Only used for writes
    
    MemoryAccess(AccessType t, uint32_t addr, uint32_t d = 0) 
        : type(t), address(addr), data(d) {}
};

class TraceProcessor {
private:
    std::vector<MemoryAccess> trace;
    AdvancedCache* cache;
    
public:
    TraceProcessor(AdvancedCache* cachePtr);
    
    // Load trace from file
    bool loadTraceFromFile(const std::string& filename);
    
    // Generate synthetic traces
    void generateSequentialTrace(uint32_t startAddr, uint32_t count, AccessType type = AccessType::READ);
    void generateRandomTrace(uint32_t count, uint32_t maxAddr, float writeRatio = 0.3f);
    void generateStridedTrace(uint32_t startAddr, uint32_t stride, uint32_t count, AccessType type = AccessType::READ);
    void generateLocalityTrace(uint32_t baseAddr, uint32_t localityWindow, uint32_t count, float writeRatio = 0.3f);
    
    // Execute trace
    void executeTrace(bool verbose = false);
    void executeSingleAccess(const MemoryAccess& access, bool verbose = false);
    
    // Trace management
    void clearTrace();
    void addAccess(AccessType type, uint32_t address, uint32_t data = 0);
    size_t getTraceSize() const { return trace.size(); }
    
    // Analysis
    void printTraceInfo() const;
    void saveTraceToFile(const std::string& filename) const;
    
    // Get trace data
    const std::vector<MemoryAccess>& getTrace() const { return trace; }
};

#endif