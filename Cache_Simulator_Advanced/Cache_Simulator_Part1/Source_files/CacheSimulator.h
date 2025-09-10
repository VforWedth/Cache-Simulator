#ifndef CACHE_SIMULATOR_H
#define CACHE_SIMULATOR_H

#include <vector>
#include <memory>
#include <string>
#include "AdvancedCache.h"
#include "TraceProcessor.h"
#include "MainMemory.h"

class CacheSimulator {
private:
    std::unique_ptr<MainMemory> mainMemory;
    std::unique_ptr<AdvancedCache> cache;
    std::unique_ptr<TraceProcessor> traceProcessor;
    
public:
    CacheSimulator();
    ~CacheSimulator() = default;
    
    // Configuration methods
    void configureCache(const CacheConfiguration& config);
    void configureTiming(uint32_t hitTime, uint32_t memoryTime, uint32_t writeBackTime);
    
    // Simulation methods
    bool runSimulation(const std::string& traceFile, bool verbose = false);
    void runBenchmark(const std::vector<CacheConfiguration>& configs, const std::string& traceFile);
    void runSyntheticTests();
    
    // Cache operations
    uint32_t read(uint32_t address);
    void write(uint32_t address, uint32_t data);
    void flushCache();
    void resetCache();
    
    // Statistics and reporting
    void printStatistics() const;
    void printCacheState() const;
    void saveResults(const std::string& filename) const;
    
    // Trace generation
    void generateSequentialTrace(uint32_t startAddr, uint32_t count, const std::string& filename);
    void generateRandomTrace(uint32_t count, uint32_t maxAddr, float writeRatio, const std::string& filename);
    void generateStridedTrace(uint32_t startAddr, uint32_t stride, uint32_t count, const std::string& filename);
    void generateLocalityTrace(uint32_t baseAddr, uint32_t window, uint32_t count, float writeRatio, const std::string& filename);
    
    // Predefined configurations
    static CacheConfiguration getDirectMappedConfig(uint32_t size = 16384);
    static CacheConfiguration getSetAssociativeConfig(uint32_t size = 16384, uint32_t ways = 4);
    static CacheConfiguration getFullyAssociativeConfig(uint32_t size = 16384);
    
    // Getter methods
    const CacheStatistics& getStatistics() const;
    const CacheConfiguration& getConfiguration() const;
    AdvancedCache* getCache() const { return cache.get(); }
};

#endif