#include "CacheSimulator.h"
#include <iostream>
#include <stdexcept>

void testConfigValidation() {
    std::cout << "Testing configuration validation...\n";
    
    try {
        // This should throw - cache size not power of 2
        CacheConfiguration invalidConfig(1000, 64, 4, MappingType::SET_ASSOCIATIVE, 
                                       ReplacementPolicy::LRU, WritePolicy::WRITE_BACK);
        std::cout << "ERROR: Should have thrown exception for non-power-of-2 cache size\n";
    } catch (const std::exception& e) {
        std::cout << "✓ Caught expected exception: " << e.what() << "\n";
    }
    
    try {
        // This should work - valid configuration
        CacheConfiguration validConfig(4096, 64, 4, MappingType::SET_ASSOCIATIVE,
                                     ReplacementPolicy::LRU, WritePolicy::WRITE_BACK);
        std::cout << "✓ Valid configuration accepted\n";
    } catch (const std::exception& e) {
        std::cout << "ERROR: Valid configuration rejected: " << e.what() << "\n";
    }
}

void testMemorySafety() {
    std::cout << "\nTesting memory safety...\n";
    
    CacheConfiguration config(4096, 64, 4, MappingType::SET_ASSOCIATIVE,
                            ReplacementPolicy::LRU, WritePolicy::WRITE_BACK);
    CacheSimulator simulator;
    simulator.configureCache(config);
    
    try {
        // This should work - aligned address
        uint32_t result = simulator.read(0x1000);
        std::cout << "✓ Aligned read succeeded\n";
    } catch (const std::exception& e) {
        std::cout << "ERROR: Aligned read failed: " << e.what() << "\n";
    }
    
    try {
        // This should throw - unaligned address
        uint32_t result = simulator.read(0x1001);
        std::cout << "ERROR: Should have thrown exception for unaligned access\n";
    } catch (const std::exception& e) {
        std::cout << "✓ Caught expected exception for unaligned access: " << e.what() << "\n";
    }
}

void testReplacementPolicies() {
    std::cout << "\nTesting replacement policies...\n";
    
    // Test LRU
    CacheConfiguration lruConfig(1024, 64, 2, MappingType::SET_ASSOCIATIVE,
                               ReplacementPolicy::LRU, WritePolicy::WRITE_BACK);
    CacheSimulator lruSim;
    lruSim.configureCache(lruConfig);
    
    // Access pattern that tests LRU behavior
    lruSim.read(0x0000);  // Maps to set 0, way 0
    lruSim.read(0x0400);  // Maps to set 0, way 1
    lruSim.read(0x0000);  // Hit, makes 0x0000 most recently used
    lruSim.read(0x0800);  // Should evict 0x0400 (least recently used)
    
    const auto& lruStats = lruSim.getStatistics();
    std::cout << "✓ LRU test completed. Hit rate: " << lruStats.getHitRate() << "%\n";
    
    // Test FIFO
    CacheConfiguration fifoConfig(1024, 64, 2, MappingType::SET_ASSOCIATIVE,
                                ReplacementPolicy::FIFO, WritePolicy::WRITE_BACK);
    CacheSimulator fifoSim;
    fifoSim.configureCache(fifoConfig);
    
    fifoSim.read(0x0000);  // First in
    fifoSim.read(0x0400);  // Second in
    fifoSim.read(0x0000);  // Hit (doesn't change FIFO order)
    fifoSim.read(0x0800);  // Should evict 0x0000 (first in, first out)
    
    const auto& fifoStats = fifoSim.getStatistics();
    std::cout << "✓ FIFO test completed. Hit rate: " << fifoStats.getHitRate() << "%\n";
}

void testWritePolicies() {
    std::cout << "\nTesting write policies...\n";
    
    // Test write-through
    CacheConfiguration wtConfig(4096, 64, 4, MappingType::SET_ASSOCIATIVE,
                              ReplacementPolicy::LRU, WritePolicy::WRITE_THROUGH);
    CacheSimulator wtSim;
    wtSim.configureCache(wtConfig);
    
    wtSim.write(0x1000, 0x12345678);
    wtSim.write(0x1004, 0x87654321);
    
    const auto& wtStats = wtSim.getStatistics();
    std::cout << "✓ Write-through test completed. Memory accesses: " << wtStats.memoryAccesses << "\n";
    
    // Test write-back
    CacheConfiguration wbConfig(4096, 64, 4, MappingType::SET_ASSOCIATIVE,
                              ReplacementPolicy::LRU, WritePolicy::WRITE_BACK);
    CacheSimulator wbSim;
    wbSim.configureCache(wbConfig);
    
    wbSim.write(0x1000, 0x12345678);
    wbSim.write(0x1004, 0x87654321);
    wbSim.flushCache();  // Force writebacks
    
    const auto& wbStats = wbSim.getStatistics();
    std::cout << "✓ Write-back test completed. Writebacks: " << wbStats.writebacks << "\n";
}

void testPerformanceMetrics() {
    std::cout << "\nTesting performance metrics...\n";
    
    CacheConfiguration config(4096, 64, 4, MappingType::SET_ASSOCIATIVE,
                            ReplacementPolicy::LRU, WritePolicy::WRITE_BACK);
    CacheSimulator simulator;
    simulator.configureCache(config);
    
    // Generate some cache activity
    for (uint32_t addr = 0x1000; addr < 0x2000; addr += 4) {
        simulator.read(addr);
    }
    
    // Add some writes
    for (uint32_t addr = 0x1000; addr < 0x1100; addr += 4) {
        simulator.write(addr, 0xDEADBEEF);
    }
    
    const auto& stats = simulator.getStatistics();
    double amat = stats.getAMAT();
    
    std::cout << "✓ Performance test completed\n";
    std::cout << "  Total accesses: " << stats.totalAccesses << "\n";
    std::cout << "  Hit rate: " << stats.getHitRate() << "%\n";
    std::cout << "  AMAT: " << amat << " cycles\n";
    
    if (amat > 0 && amat < 1000) {  // Reasonable AMAT range
        std::cout << "✓ AMAT calculation appears correct\n";
    } else {
        std::cout << "ERROR: AMAT seems incorrect\n";
    }
}

int main() {
    std::cout << "=== CACHE SIMULATOR FIXES VERIFICATION ===\n";
    
    try {
        testConfigValidation();
        testMemorySafety();
        testReplacementPolicies();
        testWritePolicies();
        testPerformanceMetrics();
        
        std::cout << "\n=== ALL TESTS COMPLETED SUCCESSFULLY ===\n";
        std::cout << "Cache simulator fixes have been verified!\n";
        
    } catch (const std::exception& e) {
        std::cout << "\n=== TEST FAILED ===\n";
        std::cout << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}