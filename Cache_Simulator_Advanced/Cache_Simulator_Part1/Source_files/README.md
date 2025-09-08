# Advanced Cache Simulator

A comprehensive cache simulation system implementing various mapping techniques, replacement policies, and write strategies with detailed performance analysis.

## Features

### Cache Mapping Techniques
- **Direct-Mapped**: 1-way associative cache with fastest access but highest conflict rate
- **Set-Associative**: N-way associative cache (2, 4, 8-way) balancing performance and complexity
- **Fully-Associative**: All cache lines in single set, lowest miss rate but complex replacement

### Replacement Policies
- **LRU (Least Recently Used)**: Optimal for temporal locality, tracks access order
- **FIFO (First In First Out)**: Simple queue-based replacement
- **Random**: Random victim selection, simple hardware implementation

### Write Policies
- **Write-Through**: Immediate write to memory, ensures consistency
- **Write-Back**: Delayed write using dirty bit, reduces memory traffic

### Performance Metrics
- Hit/Miss rates with detailed breakdown
- Average Memory Access Time (AMAT) calculation
- Memory traffic analysis
- Separate read/write statistics

## File Structure

### Core Components
- `CacheConfig.h/cpp` - Configuration management and parameter calculation
- `AdvancedCache.h/cpp` - Main cache implementation with all mapping types
- `ReplacementPolicies.h/cpp` - LRU, FIFO, and Random replacement algorithms
- `CacheStatistics.h/cpp` - Performance tracking and AMAT calculation
- `TraceProcessor.h/cpp` - Memory trace generation and execution
- `CacheSimulator.h/cpp` - High-level simulator interface
- `MainMemory.h/cpp` - Simulated main memory system

### Applications
- `AdvancedProcessor.cpp` - Interactive menu-driven simulator
- `demo.cpp` - Comprehensive feature demonstration
- `test_simple.cpp` - Basic functionality testing

### Build System
- `Makefile` - Automated compilation with dependencies

## Compilation

```bash
# Compile the interactive simulator
g++ -std=c++14 -Wall -Wextra -O2 -g *.cpp -o AdvancedCacheSimulator

# Or use the Makefile
make

# Compile the demonstration
g++ -std=c++14 -Wall -Wextra -O2 -g CacheConfig.cpp ReplacementPolicies.cpp CacheStatistics.cpp AdvancedCache.cpp TraceProcessor.cpp CacheSimulator.cpp MainMemory.cpp demo.cpp -o demo
```

## Usage Examples

### 1. Basic Cache Test
```cpp
CacheSimulator simulator;
simulator.read(0x1000);  // Cache miss
simulator.read(0x1000);  // Cache hit
simulator.printStatistics();
```

### 2. Configure Direct-Mapped Cache
```cpp
CacheConfiguration config = CacheSimulator::getDirectMappedConfig(8192);
simulator.configureCache(config);
```

### 3. Configure Set-Associative Cache
```cpp
CacheConfiguration config = CacheSimulator::getSetAssociativeConfig(16384, 4);
simulator.configureCache(config);
```

### 4. Configure Fully-Associative Cache
```cpp
CacheConfiguration config = CacheSimulator::getFullyAssociativeConfig(4096);
simulator.configureCache(config);
```

### 5. Generate and Execute Traces
```cpp
// Generate synthetic traces
simulator.generateSequentialTrace(0x1000, 1000, "sequential.txt");
simulator.generateRandomTrace(500, 0x10000, 0.3f, "random.txt");

// Execute trace file
simulator.runSimulation("trace_file.txt", true);  // verbose=true
```

### 6. Performance Comparison
```cpp
std::vector<CacheConfiguration> configs = {
    CacheSimulator::getDirectMappedConfig(),
    CacheSimulator::getSetAssociativeConfig(16384, 4),
    CacheSimulator::getFullyAssociativeConfig()
};
simulator.runBenchmark(configs, "workload.txt");
```

## Trace File Format

Memory access traces use simple text format:
```
# Comment lines start with #
R 1000      # Read from address 0x1000
W 2000 ABCD # Write 0xABCD to address 0x2000
R 1000      # Read from address 0x1000
```

## Performance Analysis Results

The demonstration shows realistic cache behavior:

### Direct-Mapped vs Set-Associative
- Direct-mapped: 0% hit rate with conflicting addresses
- 4-way set-associative: 66.67% hit rate with same addresses
- Demonstrates how associativity reduces conflict misses

### Replacement Policy Comparison
- LRU: Best for locality patterns
- FIFO: Simpler but less effective
- Random: Variable performance, simple implementation

### Write Policy Impact
- Write-Through: Higher memory traffic but immediate consistency
- Write-Back: Lower memory traffic but requires writeback handling

### Cache Size Scaling
- 2KB: 92.2% hit rate, 8.8 cycles AMAT
- 4KB+: 94.8% hit rate, 6.2 cycles AMAT
- Shows diminishing returns beyond working set size

## Configuration Parameters

### Cache Size Calculation
- Total Size = Sets × Ways × Line Size
- Direct-Mapped: Sets = Total Lines, Ways = 1
- Set-Associative: Sets = Total Lines / Ways
- Fully-Associative: Sets = 1, Ways = Total Lines

### Address Breakdown
```
32-bit Address: [Tag Bits][Set Index Bits][Byte Offset Bits]
- Byte Offset: log2(Line Size)
- Set Index: log2(Number of Sets)
- Tag: Remaining bits
```

## Advanced Features

### Statistics Tracking
- Separate read/write statistics
- Memory access counting
- Writeback tracking for write-back policy
- AMAT calculation: Hit Time + Miss Rate × Miss Penalty

### Trace Generation
- Sequential: Consecutive addresses for spatial locality testing
- Random: Uniform distribution for capacity testing
- Strided: Fixed stride patterns for conflict analysis
- Locality: Windowed access for temporal locality simulation

### Interactive Testing
- Real-time cache operations
- State inspection
- Manual trace execution
- Performance monitoring

## Implementation Highlights

### Object-Oriented Design
- Polymorphic replacement policies
- Configurable cache architectures
- Modular component system

### Performance Optimizations
- Move semantics for large cache structures
- Efficient address parsing
- Minimal memory overhead

### Error Handling
- Parameter validation
- File I/O error checking
- Graceful degradation

This implementation provides a complete cache simulation environment suitable for education, research, and performance analysis of memory hierarchy designs.


  Available Applications:

  1. ./Processor ✅ - Your original test (already working)
  2. ./demo 🚀 - Full feature demonstration
  3. ./test_simple ⚡ - Quick 5-read test
  4. ./AdvancedCacheSimulator 🎛️ - Interactive menu system