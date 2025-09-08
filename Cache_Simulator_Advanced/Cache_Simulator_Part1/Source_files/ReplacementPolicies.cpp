#include "ReplacementPolicies.h"
#include <algorithm>
#include <climits>
#include <cstdint>
#include <random>

// LRU Policy Implementation
void LRUPolicy::initialize(uint32_t ways) {
    numWays = ways;
    accessOrder.resize(ways, 0);
    timestamp = 0;
}

uint32_t LRUPolicy::getVictim() {
    auto minElement = std::min_element(accessOrder.begin(), accessOrder.end());
    return std::distance(accessOrder.begin(), minElement);
}

void LRUPolicy::updateAccess(uint32_t way) {
    if (way < numWays) {
        accessOrder[way] = ++timestamp;
    }
}

void LRUPolicy::reset() {
    std::fill(accessOrder.begin(), accessOrder.end(), 0);
    timestamp = 0;
}

// FIFO Policy Implementation
void FIFOPolicy::initialize(uint32_t ways) {
    numWays = ways;
    insertionOrder.resize(ways, 0);
    isValid.resize(ways, false);
    nextInsertionTime = 1;
}

uint32_t FIFOPolicy::getVictim() {
    if (numWays == 0) {
        throw std::runtime_error("Cannot get victim from empty cache set");
    }
    
    // Find the way with the earliest insertion time (lowest value)
    uint32_t victimWay = 0;
    uint32_t earliestTime = UINT32_MAX;
    
    for (uint32_t i = 0; i < numWays; i++) {
        if (isValid[i] && insertionOrder[i] < earliestTime) {
            earliestTime = insertionOrder[i];
            victimWay = i;
        }
    }
    
    return victimWay;
}

void FIFOPolicy::updateAccess(uint32_t way) {
    if (way < numWays) {
        // Only update insertion time for new entries (not on hits)
        if (!isValid[way]) {
            insertionOrder[way] = nextInsertionTime++;
            isValid[way] = true;
        }
        // Note: FIFO doesn't update on access - only on insertion
    }
}

void FIFOPolicy::reset() {
    std::fill(insertionOrder.begin(), insertionOrder.end(), 0);
    std::fill(isValid.begin(), isValid.end(), false);
    nextInsertionTime = 1;
}

// Random Policy Implementation
void RandomPolicy::initialize(uint32_t ways) {
    numWays = ways;
    std::random_device rd;
    rng.seed(rd());
    dist = std::uniform_int_distribution<uint32_t>(0, ways - 1);
}

uint32_t RandomPolicy::getVictim() {
    if (numWays == 0) {
        throw std::runtime_error("Cannot get victim from empty cache set");
    }
    return dist(rng);
}

void RandomPolicy::updateAccess(uint32_t /* way */) {
    // Random policy doesn't need to track accesses
}

void RandomPolicy::reset() {
    // Nothing to reset for random policy
}