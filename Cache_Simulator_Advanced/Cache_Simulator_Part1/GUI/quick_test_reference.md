# Quick Test Reference Guide
## Essential Formulas and Expected Results

### Cache Address Mapping Formulas

#### Direct Mapped:
```
Line Number = (Address ÷ Line_Size) % Number_of_Lines
Tag = Address ÷ Line_Size
```

#### Set Associative:
```
Set Number = (Address ÷ Line_Size) % Number_of_Sets
Tag = Address ÷ (Line_Size × Number_of_Sets)
```

#### Fully Associative:
```
Set Number = 0 (only one set)
Tag = Address ÷ Line_Size
```

### Performance Calculation Formulas

#### Hit Rate:
```
Hit Rate (%) = (Cache_Hits ÷ Total_Accesses) × 100
Miss Rate (%) = (Cache_Misses ÷ Total_Accesses) × 100
Hit Rate + Miss Rate = 100%
```

#### AMAT (Average Memory Access Time):
```
Basic AMAT = (Hit_Rate × Hit_Time) + (Miss_Rate × Miss_Penalty)

With Write-Back:
AMAT = (Hit_Rate × Hit_Time) + (Miss_Rate × Miss_Penalty) + (Writeback_Rate × Writeback_Time)
```

### Quick Test Results Reference

| Test File | Configuration | Expected Hit Rate | Key Learning |
|-----------|---------------|-------------------|--------------|
| test1_first_cache.txt | 1KB, 64B lines, Direct | 33.33% | Basic hit/miss |
| test2_cache_lines.txt | 1KB, 64B lines, Direct | 66.67% | Cache line concept |
| test3a_writes.txt | 1KB, 64B lines, Write-Through | 66.67% | Write-through behavior |
| test4_conflicts.txt | 256B, 64B lines, Direct | 0.00% | Direct-mapped conflicts |
| test7_replacement.txt | 128B, 32B lines, 2-way | 16.67% | Replacement policies |
| test8_amat.txt | 1KB, 64B lines | 50.00% | AMAT calculation |
| test9_writebacks.txt | 128B, 32B lines, Write-Back | 25.00% | Writeback behavior |
| test11_pathological.txt | 1KB, 64B lines, Direct | 0.00% | Worst-case thrashing |
| test12_realistic.txt | 8KB, 64B lines, 2-way | 60-70% | Real workload simulation |

### Configuration Impact Guidelines

#### Cache Size Effect:
- **Tiny (128-256B)**: Low hit rates (20-40%)
- **Small (1-4KB)**: Medium hit rates (40-70%)  
- **Large (16KB+)**: High hit rates (80-95%)

#### Associativity Effect:
- **Direct Mapped**: Most conflicts, cheapest hardware
- **2-Way Set Associative**: Reduces conflicts significantly
- **4-Way Set Associative**: Diminishing returns start here
- **Fully Associative**: No mapping conflicts, most expensive

#### Line Size Effect:
- **Small Lines (16-32B)**: Less spatial locality benefit
- **Medium Lines (64B)**: Good balance for most workloads
- **Large Lines (128B+)**: Great for sequential, bad for random

### Write Policy Comparison

| Aspect | Write-Through | Write-Back |
|--------|---------------|------------|
| Memory Writes | Every write | Only on eviction |
| Cache Complexity | Simple | Complex (dirty bits) |
| Memory Traffic | Higher | Lower |
| Write Performance | Slower | Faster |
| Data Consistency | Always consistent | Temporarily inconsistent |

### Common Student Calculation Errors

1. **Wrong Line Size Division**: Remember addresses are in bytes!
2. **Forgetting Modulo Operation**: Must mod by number of lines/sets
3. **Mixing Hit Count vs Hit Rate**: Rate is percentage, count is absolute
4. **AMAT Unit Confusion**: Usually measured in cycles
5. **Write Policy Memory Access**: Don't forget write-through doubles write traffic

### Debugging Your Results

#### If Hit Rate Too Low:
- Check if addresses actually map to same cache lines
- Verify cache configuration matches test expectations
- Look for mapping conflicts in direct-mapped caches

#### If Hit Rate Too High:
- Ensure trace file loaded correctly
- Check for repeated addresses (temporal locality)
- Verify cache isn't oversized for the test

#### If AMAT Doesn't Match:
- Double-check hit/miss rates first
- Verify timing parameters (hit time, miss penalty)
- Account for write-back overhead if applicable

#### If Memory Accesses Wrong:
- Write-through: Misses + Writes
- Write-back: Misses + Writebacks
- Don't count hits as memory accesses

### Test Execution Checklist

- [ ] Configuration applied before loading trace
- [ ] Correct trace file selected and loaded
- [ ] Statistics window cleared/reset
- [ ] Step mode enabled if doing manual analysis
- [ ] Performance charts window open for trends
- [ ] Cache visualization window open for state inspection

### Expected Test Completion Time
- **Basic Tests (1-5)**: 15 minutes
- **Intermediate Tests (6-10)**: 30 minutes  
- **Advanced Tests (11-15)**: 45 minutes
- **Complete Suite (1-20)**: 90 minutes

This reference guide provides everything students need for quick verification and troubleshooting during cache simulator testing!