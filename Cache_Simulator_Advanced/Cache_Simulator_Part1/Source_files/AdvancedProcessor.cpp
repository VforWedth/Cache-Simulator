#include "CacheSimulator.h"
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

void printMenu() {
    std::cout << "\n=== ADVANCED CACHE SIMULATOR ===\n";
    std::cout << "1. Run Synthetic Tests\n";
    std::cout << "2. Configure and Test Cache\n";
    std::cout << "3. Load and Execute Trace File\n";
    std::cout << "4. Generate Trace Files\n";
    std::cout << "5. Benchmark Different Configurations\n";
    std::cout << "6. Interactive Cache Testing\n";
    std::cout << "7. Compare Write Policies\n";
    std::cout << "8. Compare Replacement Policies\n";
    std::cout << "0. Exit\n";
    std::cout << "================================\n";
    std::cout << "Enter your choice: ";
}

void configureAndTestCache(CacheSimulator& simulator) {
    std::cout << "\n--- Cache Configuration ---\n";
    std::cout << "Select mapping type:\n";
    std::cout << "1. Direct-Mapped\n";
    std::cout << "2. Set-Associative\n";
    std::cout << "3. Fully-Associative\n";
    std::cout << "Choice: ";
    
    int mappingChoice;
    std::cin >> mappingChoice;
    
    uint32_t size, lineSize, associativity = 1;
    std::cout << "Cache size (bytes): ";
    std::cin >> size;
    std::cout << "Line size (bytes): ";
    std::cin >> lineSize;
    
    MappingType mapping;
    switch (mappingChoice) {
        case 1:
            mapping = MappingType::DIRECT_MAPPED;
            associativity = 1;
            break;
        case 2:
            mapping = MappingType::SET_ASSOCIATIVE;
            std::cout << "Associativity (ways): ";
            std::cin >> associativity;
            break;
        case 3:
            mapping = MappingType::FULLY_ASSOCIATIVE;
            associativity = size / lineSize;
            break;
        default:
            mapping = MappingType::SET_ASSOCIATIVE;
            associativity = 4;
    }
    
    std::cout << "Select replacement policy:\n";
    std::cout << "1. LRU\n2. FIFO\n3. Random\nChoice: ";
    int replChoice;
    std::cin >> replChoice;
    
    ReplacementPolicy replacement;
    switch (replChoice) {
        case 1: replacement = ReplacementPolicy::LRU; break;
        case 2: replacement = ReplacementPolicy::FIFO; break;
        case 3: replacement = ReplacementPolicy::RANDOM; break;
        default: replacement = ReplacementPolicy::LRU;
    }
    
    std::cout << "Select write policy:\n";
    std::cout << "1. Write-Through\n2. Write-Back\nChoice: ";
    int writeChoice;
    std::cin >> writeChoice;
    
    WritePolicy writePolicy = (writeChoice == 2) ? WritePolicy::WRITE_BACK : WritePolicy::WRITE_THROUGH;
    
    CacheConfiguration config(size, lineSize, associativity, mapping, replacement, writePolicy);
    simulator.configureCache(config);
    
    std::cout << "\nCache configured successfully!\n";
    std::cout << "Size: " << size << " bytes\n";
    std::cout << "Line Size: " << lineSize << " bytes\n";
    std::cout << "Sets: " << config.numSets << "\n";
    std::cout << "Associativity: " << config.associativity << "-way\n";
    std::cout << "Tag bits: " << static_cast<int>(config.tagBits) << "\n";
    std::cout << "Set index bits: " << static_cast<int>(config.setIndexBits) << "\n";
    std::cout << "Byte offset bits: " << static_cast<int>(config.byteOffsetBits) << "\n";
}

void generateTraceFiles(CacheSimulator& simulator) {
    std::cout << "\n--- Trace Generation ---\n";
    std::cout << "1. Sequential Trace\n";
    std::cout << "2. Random Trace\n";
    std::cout << "3. Strided Trace\n";
    std::cout << "4. Locality Trace\n";
    std::cout << "Choice: ";
    
    int choice;
    std::cin >> choice;
    
    std::string filename;
    std::cout << "Output filename: ";
    std::cin >> filename;
    
    switch (choice) {
        case 1: {
            uint32_t startAddr, count;
            std::cout << "Start address (hex): 0x";
            std::cin >> std::hex >> startAddr;
            std::cout << "Number of accesses: ";
            std::cin >> std::dec >> count;
            simulator.generateSequentialTrace(startAddr, count, filename);
            break;
        }
        case 2: {
            uint32_t count, maxAddr;
            float writeRatio;
            std::cout << "Number of accesses: ";
            std::cin >> count;
            std::cout << "Max address (hex): 0x";
            std::cin >> std::hex >> maxAddr;
            std::cout << "Write ratio (0.0-1.0): ";
            std::cin >> std::dec >> writeRatio;
            simulator.generateRandomTrace(count, maxAddr, writeRatio, filename);
            break;
        }
        case 3: {
            uint32_t startAddr, stride, count;
            std::cout << "Start address (hex): 0x";
            std::cin >> std::hex >> startAddr;
            std::cout << "Stride: ";
            std::cin >> std::dec >> stride;
            std::cout << "Number of accesses: ";
            std::cin >> count;
            simulator.generateStridedTrace(startAddr, stride, count, filename);
            break;
        }
        case 4: {
            uint32_t baseAddr, window, count;
            float writeRatio;
            std::cout << "Base address (hex): 0x";
            std::cin >> std::hex >> baseAddr;
            std::cout << "Locality window: ";
            std::cin >> std::dec >> window;
            std::cout << "Number of accesses: ";
            std::cin >> count;
            std::cout << "Write ratio (0.0-1.0): ";
            std::cin >> writeRatio;
            simulator.generateLocalityTrace(baseAddr, window, count, writeRatio, filename);
            break;
        }
    }
}

void interactiveTest(CacheSimulator& simulator) {
    std::cout << "\n--- Interactive Cache Testing ---\n";
    std::cout << "Commands: r <addr> (read), w <addr> <data> (write), s (statistics), c (cache state), q (quit)\n";
    
    std::string command;
    while (true) {
        std::cout << "cache> ";
        std::cin >> command;
        
        if (command == "q") break;
        else if (command == "r") {
            uint32_t addr;
            std::cin >> std::hex >> addr;
            uint32_t data = simulator.read(addr);
            std::cout << "Read 0x" << std::hex << addr << " -> 0x" << data << std::dec << std::endl;
        }
        else if (command == "w") {
            uint32_t addr, data;
            std::cin >> std::hex >> addr >> data;
            simulator.write(addr, data);
            std::cout << "Write 0x" << std::hex << addr << " <- 0x" << data << std::dec << std::endl;
        }
        else if (command == "s") {
            simulator.printStatistics();
        }
        else if (command == "c") {
            simulator.printCacheState();
        }
        else {
            std::cout << "Unknown command. Use: r <addr>, w <addr> <data>, s, c, q\n";
        }
    }
}

void compareWritePolicies(CacheSimulator& simulator) {
    std::cout << "\n--- Write Policy Comparison ---\n";
    
    std::vector<CacheConfiguration> configs = {
        CacheConfiguration(16384, 64, 4, MappingType::SET_ASSOCIATIVE, ReplacementPolicy::LRU, WritePolicy::WRITE_THROUGH),
        CacheConfiguration(16384, 64, 4, MappingType::SET_ASSOCIATIVE, ReplacementPolicy::LRU, WritePolicy::WRITE_BACK)
    };
    
    std::vector<std::string> policyNames = {"Write-Through", "Write-Back"};
    
    // Generate a mixed read/write trace
    simulator.configureCache(configs[0]);
    simulator.resetCache();
    
    std::cout << "Running mixed read/write workload...\n";
    std::cout << std::setw(15) << "Policy" << std::setw(12) << "Hit Rate" 
              << std::setw(15) << "Memory Traffic" << std::setw(12) << "AMAT" << "\n";
    std::cout << std::string(54, '-') << "\n";
    
    for (size_t i = 0; i < configs.size(); i++) {
        simulator.configureCache(configs[i]);
        simulator.resetCache();
        
        // Generate mixed workload
        for (uint32_t addr = 0x1000; addr < 0x2000; addr += 4) {
            simulator.read(addr);
            if (addr % 16 == 0) {
                simulator.write(addr, 0x12345678);
            }
        }
        
        const auto& stats = simulator.getStatistics();
        std::cout << std::setw(15) << policyNames[i]
                  << std::setw(11) << std::fixed << std::setprecision(2) << stats.getHitRate() << "%"
                  << std::setw(15) << stats.memoryAccesses
                  << std::setw(11) << stats.getAMAT() << "c\n";
    }
}

void compareReplacementPolicies(CacheSimulator& simulator) {
    std::cout << "\n--- Replacement Policy Comparison ---\n";
    
    std::vector<ReplacementPolicy> policies = {ReplacementPolicy::LRU, ReplacementPolicy::FIFO, ReplacementPolicy::RANDOM};
    std::vector<std::string> policyNames = {"LRU", "FIFO", "Random"};
    
    std::cout << "Testing with conflicting access pattern...\n";
    std::cout << std::setw(10) << "Policy" << std::setw(12) << "Hit Rate" 
              << std::setw(12) << "Miss Rate" << std::setw(12) << "AMAT" << "\n";
    std::cout << std::string(46, '-') << "\n";
    
    for (size_t i = 0; i < policies.size(); i++) {
        CacheConfiguration config(4096, 64, 2, MappingType::SET_ASSOCIATIVE, policies[i], WritePolicy::WRITE_THROUGH);
        simulator.configureCache(config);
        simulator.resetCache();
        
        // Create conflicting access pattern
        uint32_t addresses[] = {0x0000, 0x1000, 0x2000, 0x3000};
        for (int round = 0; round < 100; round++) {
            for (uint32_t addr : addresses) {
                simulator.read(addr);
            }
        }
        
        const auto& stats = simulator.getStatistics();
        std::cout << std::setw(10) << policyNames[i]
                  << std::setw(11) << std::fixed << std::setprecision(2) << stats.getHitRate() << "%"
                  << std::setw(11) << stats.getMissRate() << "%"
                  << std::setw(11) << stats.getAMAT() << "c\n";
    }
}

int main() {
    CacheSimulator simulator;
    
    std::cout << "Advanced Cache Simulator - Comprehensive Testing Suite\n";
    std::cout << "Supports: Direct-Mapped, Set-Associative, Fully-Associative\n";
    std::cout << "Replacement: LRU, FIFO, Random | Write: Through, Back\n";
    
    int choice;
    do {
        printMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                simulator.runSyntheticTests();
                break;
                
            case 2:
                configureAndTestCache(simulator);
                break;
                
            case 3: {
                std::string filename;
                std::cout << "Enter trace filename: ";
                std::cin >> filename;
                std::cout << "Verbose output? (y/n): ";
                char verbose;
                std::cin >> verbose;
                
                if (simulator.runSimulation(filename, verbose == 'y')) {
                    simulator.printStatistics();
                } else {
                    std::cout << "Failed to load trace file.\n";
                }
                break;
            }
            
            case 4:
                generateTraceFiles(simulator);
                break;
                
            case 5: {
                std::string filename;
                std::cout << "Enter trace filename for benchmark: ";
                std::cin >> filename;
                
                std::vector<CacheConfiguration> configs = {
                    CacheSimulator::getDirectMappedConfig(),
                    CacheSimulator::getSetAssociativeConfig(16384, 2),
                    CacheSimulator::getSetAssociativeConfig(16384, 4),
                    CacheSimulator::getSetAssociativeConfig(16384, 8),
                    CacheSimulator::getFullyAssociativeConfig()
                };
                
                simulator.runBenchmark(configs, filename);
                break;
            }
            
            case 6:
                interactiveTest(simulator);
                break;
                
            case 7:
                compareWritePolicies(simulator);
                break;
                
            case 8:
                compareReplacementPolicies(simulator);
                break;
                
            case 0:
                std::cout << "Exiting simulator...\n";
                break;
                
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
        
    } while (choice != 0);
    
    return 0;
}