#ifndef CACHE_STATISTICS_H
#define CACHE_STATISTICS_H

#include <cstdint>
#include <string>

struct CacheStatistics {
    uint64_t totalAccesses;
    uint64_t hits;
    uint64_t misses;
    uint64_t reads;
    uint64_t writes;
    uint64_t readHits;
    uint64_t readMisses;
    uint64_t writeHits;
    uint64_t writeMisses;
    uint64_t writebacks;  // For write-back policy
    uint64_t memoryAccesses;  // Total memory accesses (reads + writebacks)
    
    // Timing parameters (in cycles)
    uint32_t cacheHitTime;
    uint32_t memoryAccessTime;
    uint32_t writeBackTime;
    
    CacheStatistics() : totalAccesses(0), hits(0), misses(0), reads(0), writes(0),
                       readHits(0), readMisses(0), writeHits(0), writeMisses(0),
                       writebacks(0), memoryAccesses(0), cacheHitTime(1),
                       memoryAccessTime(100), writeBackTime(100) {}
    
    void recordHit(bool isWrite);
    void recordMiss(bool isWrite);
    void recordWriteback();
    void recordMemoryAccess();
    
    double getHitRate() const;
    double getMissRate() const;
    double getReadHitRate() const;
    double getWriteHitRate() const;
    double getAMAT() const;  // Average Memory Access Time
    
    void reset();
    std::string generateReport() const;
};

#endif