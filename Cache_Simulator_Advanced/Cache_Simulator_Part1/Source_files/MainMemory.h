#ifndef MAIN_MEMORY_H
#define MAIN_MEMORY_H

#include <cstdint>
#include <memory>
#include <array>

const uint32_t MAIN_MEMORY_SIZE = 1024 * 1024; // 1MB

class MainMemory
{
private:
    std::unique_ptr<std::array<uint8_t, MAIN_MEMORY_SIZE>> memory;

public:
    MainMemory();
    ~MainMemory();
    void Read(uint32_t startAddress, uint8_t size, uint8_t* destination);
    void Write(uint32_t startAddress, uint8_t size, uint8_t* source);
    void Print();
};

#endif