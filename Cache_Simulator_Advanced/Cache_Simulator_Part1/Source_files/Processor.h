#ifndef PROCESSOR_H
#define PROCESSOR_H

#include <cstdint>
#include "Cache.h"
#include "MainMemory.h"

class MemorySystem
{
private:
    Cache cache;
    MainMemory mainMemory;

public:
    MemorySystem();
    ~MemorySystem();
    uint32_t Read(uint32_t address);
    void Write(uint32_t address, uint32_t data);
    void PrintMainMemory();
};

#endif