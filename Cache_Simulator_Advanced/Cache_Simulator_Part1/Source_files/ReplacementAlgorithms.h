#ifndef REPLACEMENT_ALGORITHMS_H
#define REPLACEMENT_ALGORITHMS_H

#include <cstdint>

class RandomReplacement
{
private:
    uint8_t ways;

public:
    void SetWays(uint8_t numOfWays);
    uint8_t GetVictim() const;
};

#endif