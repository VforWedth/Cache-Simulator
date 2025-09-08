#ifndef CACHE_H
#define CACHE_H

#include <cstdint>
#include <array>
#include "MainMemory.h"
#include "ReplacementAlgorithms.h"

const uint8_t CACHE_WAYS = 4;
const uint8_t CACHE_SETS = 16;
const uint8_t CACHE_LINE_SIZE = 64;

struct CacheLine
{
    bool valid = false;
    uint32_t tag = 0;
    std::array<uint8_t, CACHE_LINE_SIZE> data;
};

struct AddressParts
{
    uint32_t byteOffset;
    uint32_t setIndex;
    uint32_t tag;
    
    AddressParts(uint32_t address)
    {
        byteOffset = address & (CACHE_LINE_SIZE - 1);
        setIndex = (address >> 6) & (CACHE_SETS - 1);
        tag = address >> 10;
    }
};

class CacheSet
{
private:
    CacheLine lines[CACHE_WAYS];
    RandomReplacement replacement;

public:
    CacheSet();
    ~CacheSet();
    CacheLine* Find(uint32_t tag);
    CacheLine* Replace(uint32_t tag, uint8_t* sourceData);
};

class Cache
{
private:
    CacheSet sets[CACHE_SETS];
    MainMemory* mainMemory;

public:
    void Initialize(MainMemory* memory);
    uint32_t Read(uint32_t address);
    void Write(uint32_t address, uint32_t data);
};

#endif