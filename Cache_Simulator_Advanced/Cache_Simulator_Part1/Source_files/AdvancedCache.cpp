#include "AdvancedCache.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <stdexcept>
#include <cassert>

// AddressParts Implementation
AddressParts::AddressParts(uint32_t address, const CacheConfiguration& config) 
    : originalAddress(address) {
    byteOffset = address & ((1 << config.byteOffsetBits) - 1);
    setIndex = (address >> config.byteOffsetBits) & ((1 << config.setIndexBits) - 1);
    tag = address >> (config.byteOffsetBits + config.setIndexBits);
}

// CacheSet Implementation
CacheSet::CacheSet(uint32_t ways, uint32_t lineSize, ReplacementPolicy policy) 
    : ways(ways) {
    lines.reserve(ways);
    for (uint32_t i = 0; i < ways; i++) {
        lines.emplace_back(lineSize);
    }
    
    switch (policy) {
        case ReplacementPolicy::LRU:
            replacementPolicy = std::make_unique<LRUPolicy>();
            break;
        case ReplacementPolicy::FIFO:
            replacementPolicy = std::make_unique<FIFOPolicy>();
            break;
        case ReplacementPolicy::RANDOM:
            replacementPolicy = std::make_unique<RandomPolicy>();
            break;
    }
    
    replacementPolicy->initialize(ways);
}

CacheSet::CacheSet(CacheSet&& other) noexcept 
    : lines(std::move(other.lines)), 
      replacementPolicy(std::move(other.replacementPolicy)),
      ways(other.ways) {
}

CacheSet& CacheSet::operator=(CacheSet&& other) noexcept {
    if (this != &other) {
        lines = std::move(other.lines);
        replacementPolicy = std::move(other.replacementPolicy);
        ways = other.ways;
    }
    return *this;
}

int CacheSet::findLine(uint32_t tag) {
    for (uint32_t i = 0; i < lines.size(); i++) {
        if (lines[i].valid && lines[i].tag == tag) {
            return static_cast<int>(i);
        }
    }
    return -1; // Not found
}

int CacheSet::getVictimLine() {
    // First try to find an invalid line
    for (uint32_t i = 0; i < lines.size(); i++) {
        if (!lines[i].valid) {
            return static_cast<int>(i);
        }
    }
    
    // If all lines are valid, use replacement policy
    return static_cast<int>(replacementPolicy->getVictim());
}

void CacheSet::updateAccess(int wayIndex) {
    if (wayIndex >= 0 && wayIndex < static_cast<int>(lines.size())) {
        replacementPolicy->updateAccess(wayIndex);
    } else {
        throw std::out_of_range("Way index out of bounds in updateAccess");
    }
}

bool CacheSet::isFull() const {
    for (const auto& line : lines) {
        if (!line.valid) {
            return false;
        }
    }
    return true;
}

void CacheSet::reset() {
    for (auto& line : lines) {
        line.valid = false;
        line.dirty = false;
        line.tag = 0;
        std::fill(line.data.begin(), line.data.end(), 0);
    }
    replacementPolicy->reset();
}

// AdvancedCache Implementation
AdvancedCache::AdvancedCache(const CacheConfiguration& config, MainMemory* memory)
    : config(config), mainMemory(memory) {
    sets.reserve(config.numSets);
    for (uint32_t i = 0; i < config.numSets; i++) {
        sets.emplace_back(config.associativity, config.lineSize, config.replacementPolicy);
    }
}

AdvancedCache::AdvancedCache(AdvancedCache&& other) noexcept
    : config(other.config), sets(std::move(other.sets)), 
      mainMemory(other.mainMemory), stats(std::move(other.stats)) {
}

AdvancedCache& AdvancedCache::operator=(AdvancedCache&& other) noexcept {
    if (this != &other) {
        config = other.config;
        sets = std::move(other.sets);
        mainMemory = other.mainMemory;
        stats = std::move(other.stats);
    }
    return *this;
}

void AdvancedCache::loadLineFromMemory(AdvancedCacheLine& line, uint32_t address) {
    uint32_t lineStartAddress = address & ~(config.lineSize - 1);
    mainMemory->Read(lineStartAddress, config.lineSize, line.data.data());
    stats.recordMemoryAccess();
}

void AdvancedCache::writeLineToMemory(const AdvancedCacheLine& line, uint32_t address) {
    uint32_t lineStartAddress = address & ~(config.lineSize - 1);
    mainMemory->Write(lineStartAddress, config.lineSize, 
                      const_cast<uint8_t*>(line.data.data()));
    stats.recordMemoryAccess();
}

uint32_t AdvancedCache::reconstructAddress(uint32_t tag, uint32_t setIndex) const {
    // Validate inputs to prevent bit shift overflow
    if (setIndex >= config.numSets) {
        throw std::out_of_range("Set index exceeds number of sets");
    }
    if (config.byteOffsetBits + config.setIndexBits >= 32) {
        throw std::overflow_error("Address bit allocation exceeds 32 bits");
    }
    
    uint32_t address = (tag << (config.byteOffsetBits + config.setIndexBits)) |
                      (setIndex << config.byteOffsetBits);
    return address;
}

uint32_t AdvancedCache::read(uint32_t address) {
    AddressParts addrParts(address, config);
    
    // Boundary validation
    if (addrParts.setIndex >= config.numSets) {
        throw std::out_of_range("Set index exceeds cache bounds");
    }
    
    CacheSet& set = sets[addrParts.setIndex];
    
    int wayIndex = set.findLine(addrParts.tag);
    
    if (wayIndex != -1) {
        // Cache hit
        stats.recordHit(false);
        set.updateAccess(wayIndex);
        
        AdvancedCacheLine& line = set.getLine(wayIndex);
        
        // Bounds and alignment checking
        if (addrParts.byteOffset + sizeof(uint32_t) > config.lineSize) {
            throw std::out_of_range("Memory access exceeds cache line boundary");
        }
        if ((address % sizeof(uint32_t)) != 0) {
            throw std::invalid_argument("Unaligned memory access");
        }
        
        return *reinterpret_cast<uint32_t*>(&line.data[addrParts.byteOffset]);
    } else {
        // Cache miss
        stats.recordMiss(false);
        
        int victimWay = set.getVictimLine();
        AdvancedCacheLine& victimLine = set.getLine(victimWay);
        
        // Write back if dirty (write-back policy)
        if (config.writePolicy == WritePolicy::WRITE_BACK && 
            victimLine.valid && victimLine.dirty) {
            uint32_t victimAddress = reconstructAddress(victimLine.tag, addrParts.setIndex);
            writeLineToMemory(victimLine, victimAddress);
            stats.recordWriteback();
        }
        
        // Load new line from memory
        loadLineFromMemory(victimLine, address);
        victimLine.tag = addrParts.tag;
        victimLine.valid = true;
        victimLine.dirty = false;
        
        set.updateAccess(victimWay);
        
        // Bounds and alignment checking
        if (addrParts.byteOffset + sizeof(uint32_t) > config.lineSize) {
            throw std::out_of_range("Memory access exceeds cache line boundary");
        }
        if ((address % sizeof(uint32_t)) != 0) {
            throw std::invalid_argument("Unaligned memory access");
        }
        
        return *reinterpret_cast<uint32_t*>(&victimLine.data[addrParts.byteOffset]);
    }
}

void AdvancedCache::write(uint32_t address, uint32_t data) {
    AddressParts addrParts(address, config);
    
    // Boundary validation
    if (addrParts.setIndex >= config.numSets) {
        throw std::out_of_range("Set index exceeds cache bounds");
    }
    
    CacheSet& set = sets[addrParts.setIndex];
    
    int wayIndex = set.findLine(addrParts.tag);
    
    if (wayIndex != -1) {
        // Cache hit
        stats.recordHit(true);
        set.updateAccess(wayIndex);
        
        AdvancedCacheLine& line = set.getLine(wayIndex);
        
        // Bounds and alignment checking
        if (addrParts.byteOffset + sizeof(uint32_t) > config.lineSize) {
            throw std::out_of_range("Memory access exceeds cache line boundary");
        }
        if ((address % sizeof(uint32_t)) != 0) {
            throw std::invalid_argument("Unaligned memory access");
        }
        
        *reinterpret_cast<uint32_t*>(&line.data[addrParts.byteOffset]) = data;
        
        if (config.writePolicy == WritePolicy::WRITE_THROUGH) {
            // Write through to memory immediately
            mainMemory->Write(address, sizeof(uint32_t), 
                             reinterpret_cast<uint8_t*>(&data));
            stats.recordMemoryAccess();
        } else {
            // Write back policy - mark as dirty
            line.dirty = true;
        }
    } else {
        // Cache miss
        stats.recordMiss(true);
        
        if (config.writePolicy == WritePolicy::WRITE_THROUGH) {
            // Write allocate: bring line into cache then write
            int victimWay = set.getVictimLine();
            AdvancedCacheLine& victimLine = set.getLine(victimWay);
            
            // Write back if dirty
            if (victimLine.valid && victimLine.dirty) {
                uint32_t victimAddress = reconstructAddress(victimLine.tag, addrParts.setIndex);
                writeLineToMemory(victimLine, victimAddress);
                stats.recordWriteback();
            }
            
            // Load new line
            loadLineFromMemory(victimLine, address);
            victimLine.tag = addrParts.tag;
            victimLine.valid = true;
            victimLine.dirty = false;
            
            // Bounds and alignment checking
            if (addrParts.byteOffset + sizeof(uint32_t) > config.lineSize) {
                throw std::out_of_range("Memory access exceeds cache line boundary");
            }
            if ((address % sizeof(uint32_t)) != 0) {
                throw std::invalid_argument("Unaligned memory access");
            }
            
            // Write data to cache
            *reinterpret_cast<uint32_t*>(&victimLine.data[addrParts.byteOffset]) = data;
            
            // Write through to memory
            mainMemory->Write(address, sizeof(uint32_t), 
                             reinterpret_cast<uint8_t*>(&data));
            stats.recordMemoryAccess();
            
            set.updateAccess(victimWay);
        } else {
            // Write back policy with write allocate
            int victimWay = set.getVictimLine();
            AdvancedCacheLine& victimLine = set.getLine(victimWay);
            
            // Write back if dirty
            if (victimLine.valid && victimLine.dirty) {
                uint32_t victimAddress = reconstructAddress(victimLine.tag, addrParts.setIndex);
                writeLineToMemory(victimLine, victimAddress);
                stats.recordWriteback();
            }
            
            // Load new line
            loadLineFromMemory(victimLine, address);
            victimLine.tag = addrParts.tag;
            victimLine.valid = true;
            
            // Bounds and alignment checking
            if (addrParts.byteOffset + sizeof(uint32_t) > config.lineSize) {
                throw std::out_of_range("Memory access exceeds cache line boundary");
            }
            if ((address % sizeof(uint32_t)) != 0) {
                throw std::invalid_argument("Unaligned memory access");
            }
            
            // Write data to cache and mark dirty
            *reinterpret_cast<uint32_t*>(&victimLine.data[addrParts.byteOffset]) = data;
            victimLine.dirty = true;
            
            set.updateAccess(victimWay);
        }
    }
}

void AdvancedCache::flushCache() {
    for (uint32_t setIndex = 0; setIndex < config.numSets; setIndex++) {
        CacheSet& set = sets[setIndex];
        for (uint32_t way = 0; way < config.associativity; way++) {
            AdvancedCacheLine& line = set.getLine(way);
            if (line.valid && line.dirty) {
                uint32_t address = reconstructAddress(line.tag, setIndex);
                writeLineToMemory(line, address);
                stats.recordWriteback();
                line.dirty = false;
            }
        }
    }
}

void AdvancedCache::reset() {
    for (auto& set : sets) {
        set.reset();
    }
    stats.reset();
}

void AdvancedCache::printCacheState() const {
    std::cout << "\n=== CACHE STATE ===\n";
    std::cout << "Cache Configuration:\n";
    std::cout << "  Size: " << config.cacheSize << " bytes\n";
    std::cout << "  Line Size: " << config.lineSize << " bytes\n";
    std::cout << "  Associativity: " << config.associativity << "-way\n";
    std::cout << "  Sets: " << config.numSets << "\n";
    
    for (uint32_t setIndex = 0; setIndex < config.numSets; setIndex++) {
        bool hasValidLines = false;
        for (uint32_t way = 0; way < config.associativity; way++) {
            if (sets[setIndex].getLine(way).valid) {
                hasValidLines = true;
                break;
            }
        }
        
        if (hasValidLines) {
            std::cout << "Set " << setIndex << ": ";
            for (uint32_t way = 0; way < config.associativity; way++) {
                const auto& line = sets[setIndex].getLine(way);
                if (line.valid) {
                    std::cout << "[Tag:0x" << std::hex << line.tag;
                    if (line.dirty) std::cout << " D";
                    std::cout << "] ";
                } else {
                    std::cout << "[Empty] ";
                }
            }
            std::cout << std::dec << "\n";
        }
    }
    std::cout << "==================\n";
}

const CacheSet& AdvancedCache::getSet(uint32_t setIndex) const {
    if (setIndex >= config.numSets) {
        throw std::out_of_range("Set index out of range");
    }
    return sets[setIndex];
}

const AdvancedCacheLine& AdvancedCache::getCacheLine(uint32_t setIndex, uint32_t wayIndex) const {
    if (setIndex >= config.numSets) {
        throw std::out_of_range("Set index out of range");
    }
    if (wayIndex >= config.associativity) {
        throw std::out_of_range("Way index out of range");
    }
    return sets[setIndex].getLine(wayIndex);
}

bool AdvancedCache::isValidCacheLine(uint32_t setIndex, uint32_t wayIndex) const {
    if (setIndex >= config.numSets || wayIndex >= config.associativity) {
        return false;
    }
    return sets[setIndex].getLine(wayIndex).valid;
}