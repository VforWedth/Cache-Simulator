#ifndef REPLACEMENT_POLICIES_H
#define REPLACEMENT_POLICIES_H

#include <cstdint>
#include <vector>
#include <queue>
#include <random>

class ReplacementPolicyBase {
public:
    virtual ~ReplacementPolicyBase() = default;
    virtual void initialize(uint32_t ways) = 0;
    virtual uint32_t getVictim() = 0;
    virtual void updateAccess(uint32_t way) = 0;
    virtual void reset() = 0;
};

class LRUPolicy : public ReplacementPolicyBase {
private:
    std::vector<uint32_t> accessOrder;
    uint32_t timestamp;
    uint32_t numWays;

public:
    LRUPolicy() : timestamp(0) {}
    void initialize(uint32_t ways) override;
    uint32_t getVictim() override;
    void updateAccess(uint32_t way) override;
    void reset() override;
};

class FIFOPolicy : public ReplacementPolicyBase {
private:
    std::vector<uint32_t> insertionOrder;  // Track insertion order
    std::vector<bool> isValid;             // Track which ways are valid
    uint32_t nextInsertionTime;
    uint32_t numWays;

public:
    void initialize(uint32_t ways) override;
    uint32_t getVictim() override;
    void updateAccess(uint32_t way) override;
    void reset() override;
};

class RandomPolicy : public ReplacementPolicyBase {
private:
    uint32_t numWays;
    mutable std::mt19937 rng;  // Thread-safe random number generator
    mutable std::uniform_int_distribution<uint32_t> dist;

public:
    void initialize(uint32_t ways) override;
    uint32_t getVictim() override;
    void updateAccess(uint32_t way) override;
    void reset() override;
};

#endif