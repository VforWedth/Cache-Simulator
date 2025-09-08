#include "CacheSimulator.h"
#include <iostream>
#include <fstream>
#include <iomanip>

CacheSimulator::CacheSimulator() {
    mainMemory = std::make_unique<MainMemory>();
    
    // Default configuration: 16KB, 64B lines, 4-way set-associative, LRU, write-through
    CacheConfiguration defaultConfig(16384, 64, 4, MappingType::SET_ASSOCIATIVE, 
                                   ReplacementPolicy::LRU, WritePolicy::WRITE_THROUGH);
    
    cache = std::make_unique<AdvancedCache>(defaultConfig, mainMemory.get());
    traceProcessor = std::make_unique<TraceProcessor>(cache.get());
}

void CacheSimulator::configureCache(const CacheConfiguration& config) {
    cache = std::make_unique<AdvancedCache>(config, mainMemory.get());
    traceProcessor = std::make_unique<TraceProcessor>(cache.get());
}

void CacheSimulator::configureTiming(uint32_t hitTime, uint32_t memoryTime, uint32_t writeBackTime) {
    auto& stats = cache->getStatistics();
    stats.cacheHitTime = hitTime;
    stats.memoryAccessTime = memoryTime;
    stats.writeBackTime = writeBackTime;
}

bool CacheSimulator::runSimulation(const std::string& traceFile, bool verbose) {
    if (!traceProcessor->loadTraceFromFile(traceFile)) {
        return false;
    }
    
    if (verbose) {
        traceProcessor->printTraceInfo();
    }
    
    cache->reset();
    traceProcessor->executeTrace(verbose);
    
    return true;
}

void CacheSimulator::runBenchmark(const std::vector<CacheConfiguration>& configs, const std::string& traceFile) {
    std::cout << "\n=== CACHE BENCHMARK RESULTS ===\n";
    std::cout << std::setw(20) << "Configuration" 
              << std::setw(12) << "Hit Rate" 
              << std::setw(12) << "Miss Rate" 
              << std::setw(12) << "AMAT" 
              << std::setw(15) << "Memory Traffic" << "\n";
    std::cout << std::string(71, '-') << "\n";
    
    for (const auto& config : configs) {
        configureCache(config);
        
        if (!traceProcessor->loadTraceFromFile(traceFile)) {
            std::cerr << "Failed to load trace file for benchmark\n";
            continue;
        }
        
        cache->reset();
        traceProcessor->executeTrace(false);
        
        const auto& stats = cache->getStatistics();
        
        std::string configName;
        switch (config.mappingType) {
            case MappingType::DIRECT_MAPPED: configName = "Direct-Mapped"; break;
            case MappingType::SET_ASSOCIATIVE: configName = std::to_string(config.associativity) + "-Way SA"; break;
            case MappingType::FULLY_ASSOCIATIVE: configName = "Fully-Assoc"; break;
        }
        
        std::cout << std::setw(20) << configName
                  << std::setw(11) << std::fixed << std::setprecision(2) << stats.getHitRate() << "%"
                  << std::setw(11) << stats.getMissRate() << "%"
                  << std::setw(11) << stats.getAMAT() << "c"
                  << std::setw(15) << stats.memoryAccesses << "\n";
    }
    std::cout << "===============================\n";
}

void CacheSimulator::runSyntheticTests() {
    std::cout << "\n=== RUNNING SYNTHETIC TESTS ===\n";
    
    std::vector<CacheConfiguration> testConfigs = {
        getDirectMappedConfig(),
        getSetAssociativeConfig(16384, 2),
        getSetAssociativeConfig(16384, 4),
        getFullyAssociativeConfig()
    };
    
    // Test 1: Sequential access pattern
    std::cout << "\n--- Test 1: Sequential Access Pattern ---\n";
    traceProcessor->clearTrace();
    traceProcessor->generateSequentialTrace(0x1000, 1000, AccessType::READ);
    
    for (const auto& config : testConfigs) {
        configureCache(config);
        cache->reset();
        traceProcessor->executeTrace(false);
        
        const auto& stats = cache->getStatistics();
        std::string configName = (config.mappingType == MappingType::DIRECT_MAPPED) ? "Direct" :
                               (config.mappingType == MappingType::FULLY_ASSOCIATIVE) ? "Fully-Assoc" :
                               std::to_string(config.associativity) + "-Way";
        
        std::cout << configName << ": Hit Rate = " << std::fixed << std::setprecision(2) 
                  << stats.getHitRate() << "%, AMAT = " << stats.getAMAT() << " cycles\n";
    }
    
    // Test 2: Random access pattern
    std::cout << "\n--- Test 2: Random Access Pattern ---\n";
    traceProcessor->clearTrace();
    traceProcessor->generateRandomTrace(1000, 0x10000, 0.3f);
    
    for (const auto& config : testConfigs) {
        configureCache(config);
        cache->reset();
        traceProcessor->executeTrace(false);
        
        const auto& stats = cache->getStatistics();
        std::string configName = (config.mappingType == MappingType::DIRECT_MAPPED) ? "Direct" :
                               (config.mappingType == MappingType::FULLY_ASSOCIATIVE) ? "Fully-Assoc" :
                               std::to_string(config.associativity) + "-Way";
        
        std::cout << configName << ": Hit Rate = " << std::fixed << std::setprecision(2) 
                  << stats.getHitRate() << "%, AMAT = " << stats.getAMAT() << " cycles\n";
    }
    
    // Test 3: Strided access pattern
    std::cout << "\n--- Test 3: Strided Access Pattern (stride=256) ---\n";
    traceProcessor->clearTrace();
    traceProcessor->generateStridedTrace(0x1000, 256, 500, AccessType::READ);
    
    for (const auto& config : testConfigs) {
        configureCache(config);
        cache->reset();
        traceProcessor->executeTrace(false);
        
        const auto& stats = cache->getStatistics();
        std::string configName = (config.mappingType == MappingType::DIRECT_MAPPED) ? "Direct" :
                               (config.mappingType == MappingType::FULLY_ASSOCIATIVE) ? "Fully-Assoc" :
                               std::to_string(config.associativity) + "-Way";
        
        std::cout << configName << ": Hit Rate = " << std::fixed << std::setprecision(2) 
                  << stats.getHitRate() << "%, AMAT = " << stats.getAMAT() << " cycles\n";
    }
    
    std::cout << "===============================\n";
}

uint32_t CacheSimulator::read(uint32_t address) {
    return cache->read(address);
}

void CacheSimulator::write(uint32_t address, uint32_t data) {
    cache->write(address, data);
}

void CacheSimulator::flushCache() {
    cache->flushCache();
}

void CacheSimulator::resetCache() {
    cache->reset();
}

void CacheSimulator::printStatistics() const {
    std::cout << cache->getStatistics().generateReport();
}

void CacheSimulator::printCacheState() const {
    cache->printCacheState();
}

void CacheSimulator::saveResults(const std::string& filename) const {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << cache->getStatistics().generateReport();
        file.close();
        std::cout << "Results saved to: " << filename << std::endl;
    } else {
        std::cerr << "Error: Cannot create results file: " << filename << std::endl;
    }
}

void CacheSimulator::generateSequentialTrace(uint32_t startAddr, uint32_t count, const std::string& filename) {
    traceProcessor->clearTrace();
    traceProcessor->generateSequentialTrace(startAddr, count, AccessType::READ);
    traceProcessor->saveTraceToFile(filename);
}

void CacheSimulator::generateRandomTrace(uint32_t count, uint32_t maxAddr, float writeRatio, const std::string& filename) {
    traceProcessor->clearTrace();
    traceProcessor->generateRandomTrace(count, maxAddr, writeRatio);
    traceProcessor->saveTraceToFile(filename);
}

void CacheSimulator::generateStridedTrace(uint32_t startAddr, uint32_t stride, uint32_t count, const std::string& filename) {
    traceProcessor->clearTrace();
    traceProcessor->generateStridedTrace(startAddr, stride, count, AccessType::READ);
    traceProcessor->saveTraceToFile(filename);
}

void CacheSimulator::generateLocalityTrace(uint32_t baseAddr, uint32_t window, uint32_t count, float writeRatio, const std::string& filename) {
    traceProcessor->clearTrace();
    traceProcessor->generateLocalityTrace(baseAddr, window, count, writeRatio);
    traceProcessor->saveTraceToFile(filename);
}

CacheConfiguration CacheSimulator::getDirectMappedConfig(uint32_t size) {
    return CacheConfiguration(size, 64, 1, MappingType::DIRECT_MAPPED, 
                             ReplacementPolicy::RANDOM, WritePolicy::WRITE_THROUGH);
}

CacheConfiguration CacheSimulator::getSetAssociativeConfig(uint32_t size, uint32_t ways) {
    return CacheConfiguration(size, 64, ways, MappingType::SET_ASSOCIATIVE, 
                             ReplacementPolicy::LRU, WritePolicy::WRITE_THROUGH);
}

CacheConfiguration CacheSimulator::getFullyAssociativeConfig(uint32_t size) {
    uint32_t numLines = size / 64;
    return CacheConfiguration(size, 64, numLines, MappingType::FULLY_ASSOCIATIVE, 
                             ReplacementPolicy::LRU, WritePolicy::WRITE_BACK);
}

const CacheStatistics& CacheSimulator::getStatistics() const {
    return cache->getStatistics();
}

const CacheConfiguration& CacheSimulator::getConfiguration() const {
    return cache->getConfiguration();
}