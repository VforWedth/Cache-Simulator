#include "CacheSimulator.h"
#include <iostream>
#include <vector>
#include <iomanip>

void demonstrateMappingTypes() {
    std::cout << "\n=== CACHE MAPPING TYPES DEMONSTRATION ===\n";
    
    std::vector<CacheConfiguration> configs = {
        CacheSimulator::getDirectMappedConfig(4096),
        CacheSimulator::getSetAssociativeConfig(4096, 2),
        CacheSimulator::getSetAssociativeConfig(4096, 4),
        CacheSimulator::getFullyAssociativeConfig(4096)
    };
    
    std::vector<std::string> names = {"Direct-Mapped", "2-Way Set-Assoc", "4-Way Set-Assoc", "Fully-Associative"};
    
    // Create conflicting addresses that map to the same set in direct-mapped
    std::vector<uint32_t> conflictingAddrs = {0x0000, 0x1000, 0x2000, 0x3000};
    
    for (size_t i = 0; i < configs.size(); i++) {
        CacheSimulator simulator;
        simulator.configureCache(configs[i]);
        
        std::cout << "\n--- " << names[i] << " ---\n";
        
        // Access conflicting addresses multiple times
        for (int round = 0; round < 3; round++) {
            for (uint32_t addr : conflictingAddrs) {
                simulator.read(addr);
            }
        }
        
        const auto& stats = simulator.getStatistics();
        std::cout << "Hit Rate: " << std::fixed << std::setprecision(2) 
                  << stats.getHitRate() << "%\n";
        std::cout << "Miss Rate: " << stats.getMissRate() << "%\n";
        std::cout << "Memory Accesses: " << stats.memoryAccesses << "\n";
    }
}

void demonstrateReplacementPolicies() {
    std::cout << "\n=== REPLACEMENT POLICIES DEMONSTRATION ===\n";
    
    std::vector<ReplacementPolicy> policies = {ReplacementPolicy::LRU, ReplacementPolicy::FIFO, ReplacementPolicy::RANDOM};
    std::vector<std::string> names = {"LRU", "FIFO", "Random"};
    
    for (size_t i = 0; i < policies.size(); i++) {
        CacheConfiguration config(2048, 64, 2, MappingType::SET_ASSOCIATIVE, policies[i], WritePolicy::WRITE_THROUGH);
        CacheSimulator simulator;
        simulator.configureCache(config);
        
        std::cout << "\n--- " << names[i] << " Policy ---\n";
        
        // Create access pattern that tests replacement policy
        std::vector<uint32_t> addresses = {0x0000, 0x0800, 0x1000}; // These should map to the same set
        
        // Access pattern: A, B, C, A, B, C, A...
        for (int round = 0; round < 10; round++) {
            for (uint32_t addr : addresses) {
                simulator.read(addr);
            }
        }
        
        const auto& stats = simulator.getStatistics();
        std::cout << "Hit Rate: " << std::fixed << std::setprecision(2) 
                  << stats.getHitRate() << "%\n";
        std::cout << "Total Accesses: " << stats.totalAccesses << "\n";
    }
}

void demonstrateWritePolicies() {
    std::cout << "\n=== WRITE POLICIES DEMONSTRATION ===\n";
    
    std::vector<WritePolicy> policies = {WritePolicy::WRITE_THROUGH, WritePolicy::WRITE_BACK};
    std::vector<std::string> names = {"Write-Through", "Write-Back"};
    
    for (size_t i = 0; i < policies.size(); i++) {
        CacheConfiguration config(4096, 64, 4, MappingType::SET_ASSOCIATIVE, ReplacementPolicy::LRU, policies[i]);
        CacheSimulator simulator;
        simulator.configureCache(config);
        
        std::cout << "\n--- " << names[i] << " ---\n";
        
        // Mixed read/write workload
        for (uint32_t addr = 0x1000; addr < 0x1100; addr += 4) {
            simulator.read(addr);   // Read to bring into cache
            simulator.write(addr, 0x12345678); // Write
        }
        
        const auto& stats = simulator.getStatistics();
        std::cout << "Write Hits: " << stats.writeHits << "\n";
        std::cout << "Write-backs: " << stats.writebacks << "\n";
        std::cout << "Total Memory Accesses: " << stats.memoryAccesses << "\n";
        std::cout << "AMAT: " << std::fixed << std::setprecision(2) << stats.getAMAT() << " cycles\n";
    }
}

void demonstrateTraceGeneration() {
    std::cout << "\n=== TRACE GENERATION DEMONSTRATION ===\n";
    
    CacheSimulator simulator;
    
    // Generate different types of traces
    std::cout << "Generating sequential trace...\n";
    simulator.generateSequentialTrace(0x1000, 100, "sequential_trace.txt");
    
    std::cout << "Generating random trace...\n";
    simulator.generateRandomTrace(100, 0x10000, 0.3f, "random_trace.txt");
    
    std::cout << "Generating strided trace...\n";
    simulator.generateStridedTrace(0x2000, 256, 50, "strided_trace.txt");
    
    std::cout << "Generating locality trace...\n";
    simulator.generateLocalityTrace(0x3000, 512, 100, 0.2f, "locality_trace.txt");
    
    std::cout << "Trace files generated successfully!\n";
}

void demonstratePerformanceAnalysis() {
    std::cout << "\n=== PERFORMANCE ANALYSIS ===\n";
    
    std::vector<std::pair<uint32_t, std::string>> cacheSizes = {
        {2048, "2KB"}, {4096, "4KB"}, {8192, "8KB"}, {16384, "16KB"}
    };
    
    std::cout << "Cache Size Performance Comparison (4-way set-associative):\n";
    std::cout << "Size\tHit Rate\tAMAT\tMemory Traffic\n";
    std::cout << "----\t--------\t----\t--------------\n";
    
    for (const auto& sizeInfo : cacheSizes) {
        CacheConfiguration config = CacheSimulator::getSetAssociativeConfig(sizeInfo.first, 4);
        CacheSimulator simulator;
        simulator.configureCache(config);
        
        // Generate workload - sequential then random accesses
        for (uint32_t addr = 0x1000; addr < 0x2000; addr += 4) {
            simulator.read(addr);
        }
        for (uint32_t i = 0; i < 200; i++) {
            uint32_t addr = 0x1000 + (i * 64) % 0x800; // Some locality
            simulator.read(addr);
        }
        
        const auto& stats = simulator.getStatistics();
        std::cout << sizeInfo.second << "\t" 
                  << std::fixed << std::setprecision(1) << stats.getHitRate() << "%\t\t"
                  << std::setprecision(1) << stats.getAMAT() << "c\t"
                  << stats.memoryAccesses << "\n";
    }
}

int main() {
    std::cout << "=== ADVANCED CACHE SIMULATOR DEMONSTRATION ===\n";
    std::cout << "This demonstration showcases all implemented features:\n";
    std::cout << "- Direct-mapped, Set-associative, Fully-associative mapping\n";
    std::cout << "- LRU, FIFO, Random replacement policies\n";
    std::cout << "- Write-through and Write-back policies\n";
    std::cout << "- Performance statistics and AMAT calculation\n";
    std::cout << "- Trace generation and processing\n";
    
    demonstrateMappingTypes();
    demonstrateReplacementPolicies();
    demonstrateWritePolicies();
    demonstratePerformanceAnalysis();
    demonstrateTraceGeneration();
    
    std::cout << "\n=== DEMONSTRATION COMPLETE ===\n";
    std::cout << "The cache simulator is fully functional with all requested features!\n";
    
    return 0;
}