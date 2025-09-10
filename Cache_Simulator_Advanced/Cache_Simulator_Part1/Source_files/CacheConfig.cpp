#include "CacheConfig.h"
#include <cmath>
#include <stdexcept>
#include <iostream>

CacheConfiguration::CacheConfiguration(uint32_t size, uint32_t lineSize, uint32_t assoc,
                                     MappingType mapping, ReplacementPolicy replacement, WritePolicy write)
    : cacheSize(size), lineSize(lineSize), associativity(assoc), mappingType(mapping),
      replacementPolicy(replacement), writePolicy(write) {
    validateConfiguration();
    calculateDerivedValues();
}

void CacheConfiguration::validateConfiguration() {
    // Basic range checks
    if (cacheSize == 0) {
        throw std::invalid_argument("Cache size cannot be zero");
    }
    if (lineSize == 0) {
        throw std::invalid_argument("Line size cannot be zero");
    }
    if (associativity == 0) {
        throw std::invalid_argument("Associativity cannot be zero");
    }
    
    // Power of 2 checks
    if ((cacheSize & (cacheSize - 1)) != 0) {
        throw std::invalid_argument("Cache size must be a power of 2");
    }
    if ((lineSize & (lineSize - 1)) != 0) {
        throw std::invalid_argument("Line size must be a power of 2");
    }
    
    // Reasonable size limits
    if (cacheSize > (1U << 30)) {  // 1GB limit
        throw std::invalid_argument("Cache size too large (max 1GB)");
    }
    if (lineSize < 4 || lineSize > 1024) {
        throw std::invalid_argument("Line size must be between 4 and 1024 bytes");
    }
    if (associativity > 512) {
        throw std::invalid_argument("Associativity too high (max 512-way)");
    }
    
    // Check if cache size is divisible by line size
    if (cacheSize % lineSize != 0) {
        throw std::invalid_argument("Cache size must be divisible by line size");
    }
    
    // For set-associative, check if associativity divides number of lines
    uint32_t totalLines = cacheSize / lineSize;
    if (mappingType == MappingType::SET_ASSOCIATIVE && totalLines % associativity != 0) {
        throw std::invalid_argument("Number of cache lines must be divisible by associativity");
    }
}

void CacheConfiguration::calculateDerivedValues() {
    numLines = cacheSize / lineSize;
    
    switch (mappingType) {
        case MappingType::DIRECT_MAPPED:
            numSets = numLines;
            associativity = 1;
            break;
        case MappingType::SET_ASSOCIATIVE:
            numSets = numLines / associativity;
            break;
        case MappingType::FULLY_ASSOCIATIVE:
            numSets = 1;
            associativity = numLines;
            break;
    }
    
    // Validate numSets is power of 2 (required for bit manipulation)
    if ((numSets & (numSets - 1)) != 0) {
        throw std::invalid_argument("Number of sets must be a power of 2");
    }
    
    byteOffsetBits = static_cast<uint8_t>(log2(lineSize));
    setIndexBits = static_cast<uint8_t>(log2(numSets));
    tagBits = 32 - byteOffsetBits - setIndexBits;
    
    // Validate bit allocation
    if (tagBits < 1) {
        throw std::invalid_argument("Cache configuration results in insufficient tag bits");
    }
}