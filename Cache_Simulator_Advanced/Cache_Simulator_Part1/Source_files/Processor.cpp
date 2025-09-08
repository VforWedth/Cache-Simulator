#include "CacheSimulator.h"
#include <iostream>
#include <iomanip>
#include <string>

int main()
{
    // Create cache simulator with default configuration (4-way set-associative, 16KB)
    CacheSimulator simulator;
    
    std::cout << "=== CACHE SIMULATOR TEST ===\n";
    
    // Print main memory slice (first few bytes)
    std::cout << "Initial memory state (all zeros):\n";
    for (int i = 0; i < 24; i++) {
        if (i % 12 == 0) std::cout << "\n";
        std::cout << "0x00\t";
    }
    std::cout << "\n" << std::string(80, '-') << "\n";

    // Expected: read from main memory at address 0x20 (cache miss, value 0x00)
    uint32_t data1 = simulator.read(0x20);
    std::cout << "Value: 0x" << std::hex << data1 << std::endl;

    // Expected: write to both cache and main memory (write-through) the value 0x6139 at address 0x20
    simulator.write(0x20, 0x6139);

    // Expected: read from cache the value 0x6139 at address 0x20 (cache hit)
    uint32_t data2 = simulator.read(0x20);
    std::cout << "Value: 0x" << std::hex << data2 << std::endl;

    // Multiple writes to same address
    simulator.write(0x10, 0x52690723);
    simulator.write(0x10, 0x12345678);
    simulator.write(0x10, 0x77777777);
    simulator.write(0x10, 0x52690723);

    // Expected: read from cache at address 0x10 the value 0x52690723
    uint32_t data3 = simulator.read(0x10);
    std::cout << "Value: 0x" << std::hex << data3 << std::endl;

    // Cache thrashing test - accessing addresses that may conflict
    std::cout << "\nTesting cache behavior with multiple accesses...\n";
    simulator.read(0x1040);
    simulator.read(0x2040);
    simulator.read(0x3040);
    simulator.read(0x4040);   // May cause evictions depending on cache config

    for (uint8_t i = 0; i < 4; i++)
    {
        // These accesses will show cache hit/miss behavior
        simulator.read(0x0040);
        simulator.read(0x1040);
        simulator.read(0x2040);
        simulator.read(0x3040);
        simulator.read(0x4040);   // May cause evictions
    }

    // Print performance statistics
    std::cout << "\n=== PERFORMANCE RESULTS ===\n";
    simulator.printStatistics();

    std::cout << "\nPress any key to continue...\n";
    std::cin.get();
    
    return 0;
}