
#include "MainMemory.h"
#include <array>
#include <iostream>
#include <sstream>
#include <cstring>
#include <string>

MainMemory::MainMemory()
{
    // Allocate memory region
    memory = std::make_unique<std::array<uint8_t, MAIN_MEMORY_SIZE>>();
    // Fill main memory with zeros
    memory.get()->fill(0x00);
}

MainMemory::~MainMemory()
{
    }

void MainMemory::Read(uint32_t startAddress, uint8_t size, uint8_t* destination)
{
    std::stringstream ss;
    ss << "Reading from main memory (address: 0x" << std::hex << startAddress << ")";
    std::cout << ss.str() << std::endl;

// Read the requested amount of memory and copy to destination
memcpy(destination, &memory.get()->at(startAddress), size);
    }

void MainMemory::Write(uint32_t startAddress, uint8_t size, uint8_t* source)
{
    std::stringstream ss;
    ss << "Writing to main memory (address: 0x" << std::hex << startAddress << ")";
    std::cout << ss.str() << std::endl;

    // Copy the requested amount of memory from the source to main memory
    memcpy(&memory.get()->at(startAddress), source, size);
}

void MainMemory::Print()
{
    // Print a slice of the memory region (for debug)
    const uint32_t ROMS = 24;
    const uint8_t COLUMNS = 12;

    for (uint32_t row = 0; row < ROMS; row++)
    {
    for (uint32_t column = 0; column < COLUMNS; column++)
    {
            std::stringstream ss;
            ss << "0x" << std::hex << (int)memory.get()->at(row * COLUMNS + column) << "\t";
            std::cout << ss.str();
    }
    std::cout << std::endl;
    }
    std::cout << std::endl;
for (uint32_t dash = 0; dash < 80; dash++)
{
    std::cout << "-";
}
std::cout << std::endl;
}