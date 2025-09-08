#include "CacheSimulator.h"
#include <iostream>

int main() {
    CacheSimulator simulator;
    
    // Simple test - read a few addresses
    std::cout << "Testing simple cache operations...\n";
    
    // Read the same address multiple times (should hit after first miss)
    uint32_t addr = 0x1000;
    for (int i = 0; i < 5; i++) {
        uint32_t data = simulator.read(addr);
        std::cout << "Read " << i << ": address 0x" << std::hex << addr 
                  << " -> data 0x" << data << std::dec << std::endl;
    }
    
    // Print statistics
    simulator.printStatistics();
    
    return 0;
}