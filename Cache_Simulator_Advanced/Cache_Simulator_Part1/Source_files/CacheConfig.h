#ifndef CACHE_CONFIG_H
#define CACHE_CONFIG_H

#include <cstdint>

enum class MappingType {
    DIRECT_MAPPED,
    SET_ASSOCIATIVE,
    FULLY_ASSOCIATIVE
};

enum class ReplacementPolicy {
    LRU,    // Least Recently Used
    FIFO,   // First In First Out
    RANDOM  // Random
};

enum class WritePolicy {
    WRITE_THROUGH,  // Write to both cache and memory
    WRITE_BACK      // Write to cache only, memory updated on eviction
};

struct CacheConfiguration {
    uint32_t cacheSize;          // Total cache size in bytes
    uint32_t lineSize;           // Cache line size in bytes
    uint32_t associativity;      // Number of ways (1 for direct-mapped)
    MappingType mappingType;
    ReplacementPolicy replacementPolicy;
    WritePolicy writePolicy;
    
    // Calculated values
    uint32_t numSets;
    uint32_t numLines;
    uint8_t byteOffsetBits;
    uint8_t setIndexBits;
    uint8_t tagBits;
    
    CacheConfiguration(uint32_t size, uint32_t lineSize, uint32_t assoc, 
                      MappingType mapping, ReplacementPolicy replacement, WritePolicy write);
    void validateConfiguration();
    void calculateDerivedValues();
};

#endif