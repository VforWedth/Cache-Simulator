#include "CacheStatistics.h"
#include <sstream>
#include <iomanip>

void CacheStatistics::recordHit(bool isWrite) {
    totalAccesses++;
    hits++;
    if (isWrite) {
        writes++;
        writeHits++;
    } else {
        reads++;
        readHits++;
    }
}

void CacheStatistics::recordMiss(bool isWrite) {
    totalAccesses++;
    misses++;
    // Note: Memory access will be counted separately when actual memory operation occurs
    
    if (isWrite) {
        writes++;
        writeMisses++;
    } else {
        reads++;
        readMisses++;
    }
}

void CacheStatistics::recordWriteback() {
    writebacks++;
    memoryAccesses++;  // Writeback requires memory access
}

void CacheStatistics::recordMemoryAccess() {
    memoryAccesses++;
}

double CacheStatistics::getHitRate() const {
    if (totalAccesses == 0) return 0.0;
    return static_cast<double>(hits) / totalAccesses * 100.0;
}

double CacheStatistics::getMissRate() const {
    if (totalAccesses == 0) return 0.0;
    return static_cast<double>(misses) / totalAccesses * 100.0;
}

double CacheStatistics::getReadHitRate() const {
    if (reads == 0) return 0.0;
    return static_cast<double>(readHits) / reads * 100.0;
}

double CacheStatistics::getWriteHitRate() const {
    if (writes == 0) return 0.0;
    return static_cast<double>(writeHits) / writes * 100.0;
}

double CacheStatistics::getAMAT() const {
    if (totalAccesses == 0) return 0.0;
    
    double hitRate = static_cast<double>(hits) / totalAccesses;
    double missRate = static_cast<double>(misses) / totalAccesses;
    
    // More accurate AMAT calculation considering write-back overhead
    double missPenalty = memoryAccessTime;
    
    // Add write-back penalty for write-back caches
    if (writebacks > 0) {
        double writebackRatePerMiss = static_cast<double>(writebacks) / std::max(misses, 1ULL);
        missPenalty += (writebackRatePerMiss * writeBackTime);
    }
    
    // AMAT = Hit Time + Miss Rate × (Miss Penalty + Write-back Penalty)
    return (hitRate * cacheHitTime) + (missRate * missPenalty);
}

void CacheStatistics::reset() {
    totalAccesses = hits = misses = reads = writes = 0;
    readHits = readMisses = writeHits = writeMisses = 0;
    writebacks = memoryAccesses = 0;
}

std::string CacheStatistics::generateReport() const {
    std::stringstream ss;
    
    ss << "\n=== CACHE PERFORMANCE STATISTICS ===\n";
    ss << std::fixed << std::setprecision(2);
    
    ss << "Total Memory Accesses: " << totalAccesses << "\n";
    ss << "Cache Hits: " << hits << " (" << getHitRate() << "%)\n";
    ss << "Cache Misses: " << misses << " (" << getMissRate() << "%)\n";
    ss << "\nRead Statistics:\n";
    ss << "  Total Reads: " << reads << "\n";
    ss << "  Read Hits: " << readHits << " (" << getReadHitRate() << "%)\n";
    ss << "  Read Misses: " << readMisses << "\n";
    ss << "\nWrite Statistics:\n";
    ss << "  Total Writes: " << writes << "\n";
    ss << "  Write Hits: " << writeHits << " (" << getWriteHitRate() << "%)\n";
    ss << "  Write Misses: " << writeMisses << "\n";
    ss << "\nMemory Traffic:\n";
    ss << "  Total Memory Accesses: " << memoryAccesses << "\n";
    ss << "  Write-backs: " << writebacks << "\n";
    ss << "\nPerformance Metrics:\n";
    ss << "  Cache Hit Time: " << cacheHitTime << " cycles\n";
    ss << "  Memory Access Time: " << memoryAccessTime << " cycles\n";
    ss << "  Write-back Time: " << writeBackTime << " cycles\n";
    ss << "  Average Memory Access Time (AMAT): " << std::setprecision(3) << getAMAT() << " cycles\n";
    ss << "\nCache Efficiency:\n";
    ss << "  Memory Traffic Ratio: " << std::setprecision(2) << (static_cast<double>(memoryAccesses) / std::max(totalAccesses, 1ULL) * 100.0) << "%\n";
    if (writes > 0) {
        ss << "  Write-back Rate: " << std::setprecision(2) << (static_cast<double>(writebacks) / writes * 100.0) << "% of writes\n";
    }
    ss << "======================================\n";
    
    return ss.str();
}