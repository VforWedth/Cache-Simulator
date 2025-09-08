#include "TraceProcessor.h"
#include <iostream>
#include <sstream>
#include <random>
#include <iomanip>

TraceProcessor::TraceProcessor(AdvancedCache* cachePtr) : cache(cachePtr) {}

bool TraceProcessor::loadTraceFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open trace file: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    trace.clear();
    
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;  // Skip empty lines and comments
        
        std::istringstream iss(line);
        char accessType;
        uint32_t address;
        uint32_t data = 0;
        
        if (iss >> accessType >> std::hex >> address) {
            if (accessType == 'W' || accessType == 'w') {
                iss >> std::hex >> data;  // Read data for write operations
                trace.emplace_back(AccessType::WRITE, address, data);
            } else if (accessType == 'R' || accessType == 'r') {
                trace.emplace_back(AccessType::READ, address);
            }
        }
    }
    
    file.close();
    return true;
}

void TraceProcessor::generateSequentialTrace(uint32_t startAddr, uint32_t count, AccessType type) {
    for (uint32_t i = 0; i < count; i++) {
        uint32_t address = startAddr + (i * 4);  // Assuming 4-byte accesses
        uint32_t data = (type == AccessType::WRITE) ? (0x12345678 + i) : 0;
        trace.emplace_back(type, address, data);
    }
}

void TraceProcessor::generateRandomTrace(uint32_t count, uint32_t maxAddr, float writeRatio) {
    if (maxAddr < 8) {
        throw std::invalid_argument("maxAddr must be at least 8 bytes");
    }
    if (writeRatio < 0.0f || writeRatio > 1.0f) {
        throw std::invalid_argument("writeRatio must be between 0.0 and 1.0");
    }
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint32_t> addrDist(0, maxAddr - 4);
    std::uniform_real_distribution<float> typeDist(0.0f, 1.0f);
    std::uniform_int_distribution<uint32_t> dataDist(0, 0xFFFFFFFF);
    
    for (uint32_t i = 0; i < count; i++) {
        uint32_t address = addrDist(gen) & 0xFFFFFFFC;  // Align to 4-byte boundary
        bool isWrite = typeDist(gen) < writeRatio;
        AccessType type = isWrite ? AccessType::WRITE : AccessType::READ;
        uint32_t data = isWrite ? dataDist(gen) : 0;
        
        trace.emplace_back(type, address, data);
    }
}

void TraceProcessor::generateStridedTrace(uint32_t startAddr, uint32_t stride, uint32_t count, AccessType type) {
    for (uint32_t i = 0; i < count; i++) {
        uint32_t address = startAddr + (i * stride);
        uint32_t data = (type == AccessType::WRITE) ? (0x11111111 * (i + 1)) : 0;
        trace.emplace_back(type, address, data);
    }
}

void TraceProcessor::generateLocalityTrace(uint32_t baseAddr, uint32_t localityWindow, uint32_t count, float writeRatio) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint32_t> offsetDist(0, localityWindow - 4);
    std::uniform_real_distribution<float> typeDist(0.0f, 1.0f);
    std::uniform_int_distribution<uint32_t> dataDist(0, 0xFFFFFFFF);
    
    for (uint32_t i = 0; i < count; i++) {
        uint32_t offset = offsetDist(gen) & 0xFFFFFFFC;  // Align to 4-byte boundary
        uint32_t address = baseAddr + offset;
        bool isWrite = typeDist(gen) < writeRatio;
        AccessType type = isWrite ? AccessType::WRITE : AccessType::READ;
        uint32_t data = isWrite ? dataDist(gen) : 0;
        
        trace.emplace_back(type, address, data);
    }
}

void TraceProcessor::executeTrace(bool verbose) {
    if (verbose) {
        std::cout << "Executing trace with " << trace.size() << " accesses...\n";
        std::cout << "Access# | Type | Address  | Data     | Result\n";
        std::cout << "--------|------|----------|----------|--------\n";
    }
    
    for (size_t i = 0; i < trace.size(); i++) {
        if (verbose) {
            std::cout << std::setw(7) << i << " | ";
        }
        executeSingleAccess(trace[i], verbose);
    }
    
    if (verbose) {
        std::cout << "\nTrace execution completed.\n";
    }
}

void TraceProcessor::executeSingleAccess(const MemoryAccess& access, bool verbose) {
    if (access.type == AccessType::READ) {
        uint32_t result = cache->read(access.address);
        if (verbose) {
            std::cout << " R   | " << std::hex << std::setw(8) << std::setfill('0') 
                     << access.address << " |    -     | " 
                     << std::setw(8) << result << std::dec << std::setfill(' ') << std::endl;
        }
    } else if (access.type == AccessType::WRITE) {
        try {
            cache->write(access.address, access.data);
            if (verbose) {
                std::cout << " W   | " << std::hex << std::setw(8) << std::setfill('0') 
                         << access.address << " | " << std::setw(8) << access.data 
                         << " |    -    " << std::dec << std::setfill(' ') << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error processing write at address 0x" << std::hex << access.address 
                     << ": " << e.what() << std::dec << std::endl;
            throw;
        }
    }
}

void TraceProcessor::clearTrace() {
    trace.clear();
}

void TraceProcessor::addAccess(AccessType type, uint32_t address, uint32_t data) {
    trace.emplace_back(type, address, data);
}

void TraceProcessor::printTraceInfo() const {
    uint32_t reads = 0, writes = 0;
    uint32_t minAddr = 0xFFFFFFFF, maxAddr = 0;
    
    for (const auto& access : trace) {
        if (access.type == AccessType::READ) reads++;
        else writes++;
        
        if (access.address < minAddr) minAddr = access.address;
        if (access.address > maxAddr) maxAddr = access.address;
    }
    
    std::cout << "\n=== TRACE INFORMATION ===\n";
    std::cout << "Total Accesses: " << trace.size() << "\n";
    std::cout << "Reads: " << reads << " (" << (reads * 100.0 / trace.size()) << "%)\n";
    std::cout << "Writes: " << writes << " (" << (writes * 100.0 / trace.size()) << "%)\n";
    std::cout << "Address Range: 0x" << std::hex << minAddr << " - 0x" << maxAddr << std::dec << "\n";
    std::cout << "Address Space: " << (maxAddr - minAddr + 4) << " bytes\n";
    std::cout << "========================\n";
}

void TraceProcessor::saveTraceToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot create trace file: " << filename << std::endl;
        return;
    }
    
    file << "# Memory Access Trace\n";
    file << "# Format: AccessType Address [Data]\n";
    file << "# AccessType: R (read) or W (write)\n";
    file << "# Address and Data in hexadecimal\n\n";
    
    for (const auto& access : trace) {
        file << (access.type == AccessType::READ ? 'R' : 'W') << " " 
             << std::hex << access.address;
        if (access.type == AccessType::WRITE) {
            file << " " << access.data;
        }
        file << "\n";
    }
    
    file.close();
    std::cout << "Trace saved to: " << filename << std::endl;
}