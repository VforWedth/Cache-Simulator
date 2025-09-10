#ifndef ADVANCED_CACHE_H
#define ADVANCED_CACHE_H

#include <vector>
#include <memory>
#include "CacheConfig.h"
#include "ReplacementPolicies.h"
#include "CacheStatistics.h"
#include "MainMemory.h"

struct AdvancedCacheLine {
    uint32_t tag;
    std::vector<uint8_t> data;
    bool valid;
    bool dirty;  // For write-back policy
    uint32_t lastAccessTime;  // For LRU tracking
    
    AdvancedCacheLine(uint32_t lineSize) : tag(0), data(lineSize), valid(false), 
                                          dirty(false), lastAccessTime(0) {}
};

struct AddressParts {
    uint32_t tag;
    uint32_t setIndex;
    uint32_t byteOffset;
    uint32_t originalAddress;
    
    AddressParts(uint32_t address, const CacheConfiguration& config);
};

class CacheSet {
private:
    std::vector<AdvancedCacheLine> lines;
    std::unique_ptr<ReplacementPolicyBase> replacementPolicy;
    uint32_t ways;
    
public:
    CacheSet(uint32_t ways, uint32_t lineSize, ReplacementPolicy policy);
    ~CacheSet() = default;
    
    // Move constructor and assignment
    CacheSet(CacheSet&& other) noexcept;
    CacheSet& operator=(CacheSet&& other) noexcept;
    
    // Delete copy constructor and assignment
    CacheSet(const CacheSet&) = delete;
    CacheSet& operator=(const CacheSet&) = delete;
    
    int findLine(uint32_t tag);
    int getVictimLine();
    void updateAccess(int wayIndex);
    AdvancedCacheLine& getLine(int wayIndex) { return lines[wayIndex]; }
    const AdvancedCacheLine& getLine(int wayIndex) const { return lines[wayIndex]; }
    bool isFull() const;
    void reset();
};

class AdvancedCache {
private:
    CacheConfiguration config;
    std::vector<CacheSet> sets;
    MainMemory* mainMemory;
    CacheStatistics stats;
    
    void loadLineFromMemory(AdvancedCacheLine& line, uint32_t address);
    void writeLineToMemory(const AdvancedCacheLine& line, uint32_t address);
    uint32_t reconstructAddress(uint32_t tag, uint32_t setIndex) const;
    
public:
    AdvancedCache(const CacheConfiguration& config, MainMemory* memory);
    ~AdvancedCache() = default;
    
    // Move constructor and assignment
    AdvancedCache(AdvancedCache&& other) noexcept;
    AdvancedCache& operator=(AdvancedCache&& other) noexcept;
    
    // Delete copy constructor and assignment
    AdvancedCache(const AdvancedCache&) = delete;
    AdvancedCache& operator=(const AdvancedCache&) = delete;
    
    uint32_t read(uint32_t address);
    void write(uint32_t address, uint32_t data);
    void flushCache();  // Write back all dirty lines
    
    const CacheStatistics& getStatistics() const { return stats; }
    CacheStatistics& getStatistics() { return stats; }
    const CacheConfiguration& getConfiguration() const { return config; }
    
    // Cache visualization access methods
    const CacheSet& getSet(uint32_t setIndex) const;
    const AdvancedCacheLine& getCacheLine(uint32_t setIndex, uint32_t wayIndex) const;
    bool isValidCacheLine(uint32_t setIndex, uint32_t wayIndex) const;
    
    void reset();
    void printCacheState() const;
};

#endif