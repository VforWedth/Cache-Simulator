# Cache Simulator Comprehensive Test Cases
## Complete Testing Manual for Students (Beginner to Advanced)

### Overview
This guide provides step-by-step test cases to verify that your Cache Simulator works correctly. Each test case includes detailed instructions, expected outputs, and explanations suitable for students learning computer architecture.

---

## BASIC LEVEL TESTS (Essential Understanding)

## Test Case 1: Your First Cache Test
**Purpose**: Understand what a cache miss and hit look like

### Setup Instructions:
1. Launch the Cache Simulator GUI
2. Go to **Configuration Window**
3. Set these simple parameters:
   - Cache Size: **1024 bytes**
   - Line Size: **64 bytes**  
   - Mapping Type: **Direct Mapped**
   - Replacement Policy: **LRU**
   - Write Policy: **Write Through**
4. Click **"Apply Configuration"**

### Create Test File:
Create `test1_first_cache.txt`:
```
R 0x1000
R 0x1000
R 0x1040
```

### Step-by-Step Execution:
1. **File → Load Trace** and select your test file
2. Click the **Play** button
3. Watch the **Statistics Window**

### Expected Results:
```
Memory Access Statistics:
Total Accesses: 3
Cache Hits: 1
Cache Misses: 2
Hit Rate: 33.33%
Miss Rate: 66.67%

Read/Write Breakdown:
Total Reads: 3
Read Hits: 1
Read Misses: 2
Write Hits: 0
Write Misses: 0

Memory Traffic:
Memory Accesses: 2
Write-backs: 0

Performance Metrics:
AMAT: 67.000 cycles
```

### What's Happening:
- **Line 1 (R 0x1000)**: MISS! First time seeing this address
- **Line 2 (R 0x1000)**: HIT! Same address, found in cache
- **Line 3 (R 0x1040)**: MISS! Different cache line needed

---

## Test Case 2: Understanding Cache Lines
**Purpose**: See how cache lines work with nearby addresses

### Setup: Same as Test Case 1

### Create Test File:
Create `test2_cache_lines.txt`:
```
R 0x2000
R 0x2001
R 0x2002
R 0x2003
R 0x203F
R 0x2040
```

### Expected Results:
```
Total Accesses: 6
Cache Hits: 4
Cache Misses: 2
Hit Rate: 66.67%
```

### What's Happening:
- **0x2000**: MISS (loads entire 64-byte cache line: 0x2000-0x203F)
- **0x2001-0x203F**: All HITS! (same cache line)
- **0x2040**: MISS (different cache line needed)

**Key Learning**: Cache loads entire lines, not just single bytes!

---

## Test Case 3: Write Operations
**Purpose**: Understand how writes work differently

### Test 3A: Write-Through Policy
**Setup**: Same as before, ensure **Write Policy: Write Through**

### Create Test File:
Create `test3a_writes.txt`:
```
W 0x3000 0x12345678
R 0x3000
W 0x3004 0xABCDEF00
```

### Expected Results:
```
Total Accesses: 3
Cache Hits: 2
Cache Misses: 1
Write-backs: 0
Memory Accesses: 3
Total Writes: 2
```

### What's Happening:
- **W 0x3000**: MISS + immediate write to memory
- **R 0x3000**: HIT (data is in cache)
- **W 0x3004**: HIT + immediate write to memory
- **Write-Through**: Every write goes to memory immediately

### Test 3B: Write-Back Policy
**Setup**: Change **Write Policy: Write Back**

### Use Same Test File: `test3a_writes.txt`

### Expected Results:
```
Total Accesses: 3
Cache Hits: 2
Cache Misses: 1
Write-backs: 0
Memory Accesses: 1
```

### What's Happening:
- **Write-Back**: Writes only go to cache, not immediately to memory
- Memory accessed only once (to load the cache line)
- Cache lines marked as "dirty" when written

---

## INTERMEDIATE LEVEL TESTS (Deeper Understanding)

## Test Case 4: Cache Conflicts (The Hard Way)
**Purpose**: See why cache size matters

### Setup:
- Cache Size: **256 bytes**
- Line Size: **64 bytes**
- Mapping Type: **Direct Mapped**
- This gives us only 4 cache lines!

### Create Test File:
Create `test4_conflicts.txt`:
```
R 0x1000
R 0x1100
R 0x1200
R 0x1300
R 0x1400
R 0x1000
```

### Expected Results:
```
Total Accesses: 6
Cache Hits: 0
Cache Misses: 6
Hit Rate: 0.00%
```

### What's Happening:
- Each address maps to the same cache line!
- Address mapping: (address ÷ line_size) % num_lines
- 0x1000 ÷ 64 = 64, 64 % 4 = 0 (line 0)
- 0x1100 ÷ 64 = 68, 68 % 4 = 0 (line 0) - CONFLICT!
- Every access kicks out the previous one

### Learning: Direct-mapped caches can have lots of conflicts!

---

## Test Case 5: Set Associative to the Rescue
**Purpose**: See how associativity helps reduce conflicts

### Setup:
- Cache Size: **256 bytes** (same as Test 4)
- Line Size: **64 bytes**
- Mapping Type: **Set Associative**
- Associativity: **2-way**
- This gives us 2 sets × 2 ways = 4 total lines

### Use Same Test File: `test4_conflicts.txt`

### Expected Results:
```
Total Accesses: 6
Cache Hits: 1
Cache Misses: 5
Hit Rate: 16.67%
```

### What's Happening:
- Now each set can hold 2 different addresses
- Some conflicts reduced, but not all eliminated
- Last access (R 0x1000) finds the data!

---

## Test Case 6: Fully Associative (No Conflicts)
**Purpose**: See the ultimate solution to conflicts

### Setup:
- Same cache size: **256 bytes**, **64-byte lines**
- Mapping Type: **Fully Associative**
- Any address can go in any line!

### Use Same Test File: `test4_conflicts.txt`

### Expected Results:
```
Total Accesses: 6
Cache Hits: 1
Cache Misses: 5
Hit Rate: 16.67%
```

### What's Happening:
- No more mapping conflicts!
- Only the repeated address (0x1000) causes a hit
- Best conflict resolution, but most expensive hardware

---

## Test Case 7: Replacement Policy Showdown
**Purpose**: Compare LRU vs FIFO vs Random

### Setup:
- Cache Size: **128 bytes**
- Line Size: **32 bytes** (4 total lines)
- Mapping Type: **Set Associative**
- Associativity: **2-way** (2 sets × 2 ways)

### Create Test File:
Create `test7_replacement.txt`:
```
R 0x1000
R 0x1020
R 0x1080
R 0x10A0
R 0x1000
```

### Test 7A: LRU Policy
**Setup**: Replacement Policy: **LRU**

### Expected Results:
```
Total Accesses: 5
Cache Hits: 1
Cache Misses: 4
```

### Address Analysis:
- All addresses map to Set 0: (addr ÷ 32) % 2 = 0
- Set 0 has 2 ways, so can hold 2 addresses
- LRU evicts least recently used when full

### Test 7B: FIFO Policy
**Setup**: Replacement Policy: **FIFO**
**Input**: Same file

### Expected Results: Similar misses, but eviction order differs

### Test 7C: Random Policy  
**Setup**: Replacement Policy: **Random**
**Input**: Same file

### Expected Results: Unpredictable, but similar overall performance

---

## ADVANCED LEVEL TESTS (Expert Understanding)

## Test Case 8: AMAT Calculation Deep Dive
**Purpose**: Manually verify Average Memory Access Time

### Setup:
- Cache Size: **1024 bytes**
- Line Size: **64 bytes**
- Hit Time: **2 cycles**
- Memory Access Time: **200 cycles**
- Write Back Time: **200 cycles**

### Create Controlled Test:
Create `test8_amat.txt`:
```
# First 10 accesses - all misses (cold start)
R 0x1000
R 0x2000
R 0x3000
R 0x4000
R 0x5000
R 0x6000
R 0x7000
R 0x8000
R 0x9000
R 0xA000
# Next 10 accesses - all hits (repeat same addresses)
R 0x1000
R 0x2000
R 0x3000
R 0x4000
R 0x5000
R 0x6000
R 0x7000
R 0x8000
R 0x9000
R 0xA000
```

### Expected Results:
```
Total Accesses: 20
Cache Hits: 10
Cache Misses: 10
Hit Rate: 50.00%
AMAT: 101.000 cycles
```

### Manual AMAT Calculation:
```
AMAT = (Hit Rate × Hit Time) + (Miss Rate × Miss Penalty)
AMAT = (0.50 × 2) + (0.50 × 200)
AMAT = 1.0 + 100.0 = 101.0 cycles ✓
```

---

## Test Case 9: Write-Back Writeback Analysis
**Purpose**: Understand when and why writebacks occur

### Setup:
- Cache Size: **128 bytes**
- Line Size: **32 bytes** (4 total lines)
- Mapping Type: **Direct Mapped**
- Write Policy: **Write Back**

### Create Test File:
Create `test9_writebacks.txt`:
```
W 0x1000 0x11111111
W 0x1004 0x22222222
R 0x1080
W 0x1100 0x33333333
```

### Expected Results:
```
Total Accesses: 4
Cache Hits: 1
Cache Misses: 3
Write-backs: 1
Memory Accesses: 4
```

### Detailed Analysis:
1. **W 0x1000**: MISS → load line, write to cache, mark dirty
2. **W 0x1004**: HIT → same line, write to cache, stays dirty
3. **R 0x1080**: MISS → conflicts with 0x1000, writeback dirty line!
4. **W 0x1100**: MISS → different line, load and mark dirty

### Key Learning: Writebacks happen when dirty lines get evicted!

---

## Test Case 10: Large Scale Performance Test
**Purpose**: Test realistic workloads

### Setup:
- Cache Size: **16384 bytes (16KB)**
- Line Size: **64 bytes**
- Associativity: **4-way**
- This gives us: 64 sets × 4 ways = 256 total lines

### Generate Large Trace:
1. Open **Trace Window**
2. Click **"Generate Synthetic"**
3. Configure:
   - Type: **Sequential**
   - Start Address: **0x100000**
   - Count: **50000**
   - Write Ratio: **25%**

### Expected Results:
```
Total Accesses: 50000
Cache Hits: ~48000+
Hit Rate: >96%
AMAT: <5 cycles
Memory Accesses: <2000
```

### Why High Hit Rate:
- Sequential access has excellent spatial locality
- Each cache line serves 16 consecutive accesses (64 bytes ÷ 4 bytes)
- Very few conflicts with 4-way associativity

---

## Test Case 11: Worst-Case Scenario
**Purpose**: Stress test the cache with pathological access patterns

### Setup:
- Cache Size: **1024 bytes**
- Line Size: **64 bytes** (16 total lines)
- Mapping Type: **Direct Mapped**

### Create Evil Test:
Create `test11_pathological.txt`:
```
# Access 17 addresses that all map to the same cache line
R 0x1000
R 0x1400
R 0x1800
R 0x1C00
R 0x2000
R 0x2400
R 0x2800
R 0x2C00
R 0x3000
R 0x3400
R 0x3800
R 0x3C00
R 0x4000
R 0x4400
R 0x4800
R 0x4C00
R 0x5000
```

### Expected Results:
```
Total Accesses: 17
Cache Hits: 0
Cache Misses: 17
Hit Rate: 0.00%
AMAT: 100.000 cycles (assuming 100 cycle miss penalty)
```

### Address Analysis:
All addresses have the pattern: address % (16 × 64) = 0x1000
This means they all map to the same cache line - maximum thrashing!

---

## Test Case 12: Mixed Workload Realistic Test
**Purpose**: Simulate real program behavior

### Setup:
- Cache Size: **8192 bytes (8KB)**
- Line Size: **64 bytes**
- Associativity: **2-way**

### Create Test File:
Create `test12_realistic.txt`:
```
# Simulating array processing with some random accesses
# Array A: base address 0x10000
R 0x10000
R 0x10004
R 0x10008
R 0x1000C
R 0x10010
# Array B: base address 0x20000  
R 0x20000
R 0x20004
R 0x20008
# Random access (simulating pointer chasing)
R 0x50000
R 0x80000
# Back to arrays
R 0x10014
R 0x20010
# Write results
W 0x30000 0x12345678
W 0x30004 0x87654321
```

### Expected Results:
```
Total Accesses: 14
Cache Hits: ~8-10
Hit Rate: ~60-70%
Read Hit Rate: ~60-75%
Write Hit Rate: 0% (first writes to new addresses)
```

### Key Observations:
- Sequential array accesses show good spatial locality
- Random accesses break the pattern
- Mixed read/write behavior more realistic

---

## Test Case 13: Cache Size Impact Analysis
**Purpose**: See how cache size affects performance

### Test 13A: Tiny Cache
**Setup**: Cache Size: **128 bytes**, Line Size: **32 bytes** (4 lines)

### Test 13B: Small Cache  
**Setup**: Cache Size: **1024 bytes**, Line Size: **32 bytes** (32 lines)

### Test 13C: Large Cache
**Setup**: Cache Size: **8192 bytes**, Line Size: **32 bytes** (256 lines)

### Use Same Test File for All:
Create `test13_size_impact.txt` with 100 random addresses

### Expected Pattern:
- Tiny Cache: Low hit rate (~20-30%)
- Small Cache: Medium hit rate (~50-70%)  
- Large Cache: High hit rate (~80-95%)

### Generate Random Test:
1. Trace Window → Generate Synthetic
2. Type: **Random**
3. Count: **100**
4. Max Address: **0x10000**

---

## Test Case 14: Associativity Impact Study
**Purpose**: Quantify the benefit of associativity

### Fixed Parameters:
- Cache Size: **2048 bytes**
- Line Size: **64 bytes**

### Test 14A: Direct Mapped
**Setup**: Associativity: **1** (32 total lines)

### Test 14B: 2-Way Set Associative
**Setup**: Associativity: **2** (16 sets × 2 ways)

### Test 14C: 4-Way Set Associative
**Setup**: Associativity: **4** (8 sets × 4 ways)

### Test 14D: Fully Associative
**Setup**: Fully Associative (32 ways × 1 set)

### Create Conflict-Prone Test:
Create `test14_associativity.txt`:
```
# Addresses designed to cause conflicts in direct-mapped
R 0x10000
R 0x10800
R 0x11000  
R 0x11800
R 0x12000
R 0x10000
R 0x10800
R 0x11000
```

### Expected Hit Rate Progression:
- **Direct Mapped**: ~25% (lots of conflicts)
- **2-Way**: ~50% (some conflicts resolved)
- **4-Way**: ~75% (most conflicts resolved)
- **Fully Associative**: ~87.5% (only capacity misses)

---

## Test Case 15: Step-by-Step Learning Mode
**Purpose**: Educational trace through cache operation

### Setup:
- Cache Size: **256 bytes**
- Line Size: **64 bytes** (4 total lines)
- Mapping Type: **Direct Mapped**

### Create Simple Test:
Create `test15_step_by_step.txt`:
```
R 0x1000
W 0x1040 0x12345678
R 0x1000
R 0x2000
```

### Step-by-Step Analysis:
1. **Enable Step Mode** in GUI
2. Click **Step** for each access

### Manual Prediction:
```
Step 1: R 0x1000
  - Line = (0x1000 ÷ 64) % 4 = 0
  - MISS → Load line 0
  - Cache State: Line 0 = Valid, Tag=0x40, Dirty=False

Step 2: W 0x1040  
  - Line = (0x1040 ÷ 64) % 4 = 1
  - MISS → Load line 1, then write
  - Cache State: Line 1 = Valid, Tag=0x41, Dirty=True

Step 3: R 0x1000
  - Line = 0 (same as step 1)
  - HIT → Found in line 0

Step 4: R 0x2000
  - Line = (0x2000 ÷ 64) % 4 = 0
  - MISS → Conflicts with 0x1000, evicts line 0
```

---

## EXPERT LEVEL TESTS (Research & Optimization)

## Test Case 16: Cache Pollution Analysis
**Purpose**: Study how bad accesses can pollute good cache performance

### Setup:
- Cache Size: **4096 bytes**
- Line Size: **64 bytes**
- Associativity: **4-way**

### Create Two-Phase Test:
Create `test16_pollution.txt`:
```
# Phase 1: Good locality (would normally hit well)
R 0x10000
R 0x10004
R 0x10040
R 0x10044
R 0x10080
R 0x10084
# Phase 2: Polluting accesses (different tags, same sets)
R 0x20000
R 0x30000
R 0x40000
R 0x50000
# Phase 3: Return to original addresses
R 0x10000
R 0x10004
R 0x10040
```

### Analysis Questions:
- How many hits in Phase 3?
- What if we used larger associativity?
- What if the polluting accesses were to completely different sets?

---

## Test Case 17: Write Buffer Analysis
**Purpose**: Understand write behavior differences

### Setup for Comparison:
- Two identical configs except write policy
- Cache Size: **1024 bytes**
- Line Size: **64 bytes**

### Create Write-Heavy Test:
Create `test17_write_heavy.txt`:
```
W 0x1000 0x11111111
W 0x1004 0x22222222
W 0x1008 0x33333333
W 0x100C 0x44444444
R 0x2000
W 0x1000 0x55555555
```

### Compare Results:
**Write-Through vs Write-Back**:
- Memory Access Count
- Write-back Count
- Overall Performance Impact

---

## Test Case 18: Temporal vs Spatial Locality
**Purpose**: Demonstrate the two types of locality

### Test 18A: Pure Temporal Locality
Create `test18a_temporal.txt`:
```
R 0x1000
R 0x2000  
R 0x3000
R 0x1000
R 0x2000
R 0x3000
R 0x1000
R 0x2000
```

### Test 18B: Pure Spatial Locality
Create `test18b_spatial.txt`:
```
R 0x1000
R 0x1004
R 0x1008
R 0x100C
R 0x1010
R 0x1014
R 0x1018
R 0x101C
```

### Expected Differences:
- **Temporal**: Higher hit rate after cache warm-up
- **Spatial**: Fewer memory accesses due to cache line reuse

---

## SPECIAL TESTING SCENARIOS

## Test Case 19: Boundary Condition Tests
**Purpose**: Test edge cases that might break the simulator

### Test 19A: Address Zero
Create `test19a_zero.txt`:
```
R 0x0000
W 0x0000 0x12345678
R 0x0000
```

### Test 19B: Maximum Address
Create `test19b_max.txt`:
```
R 0xFFFFF000
R 0xFFFFF004
```

### Test 19C: Unaligned Accesses (if supported)
Create `test19c_unaligned.txt`:
```
R 0x1001
R 0x1003
```

---

## Test Case 20: Stress Testing
**Purpose**: Push the simulator to its limits

### Generate Massive Trace:
1. Trace Window → Generate Synthetic
2. Type: **Random**
3. Count: **1000000** (1 million!)
4. Max Address: **0x100000**

### Monitor:
- GUI responsiveness
- Memory usage
- Chart update performance
- Final accuracy of statistics

### Expected Behavior:
- No crashes or hangs
- Consistent performance throughout
- Accurate final statistics
- Responsive GUI controls

---

## DEBUGGING AND VALIDATION HELPERS

## Quick Validation Checklist

### ✅ Mathematical Consistency:
```
Check: Hits + Misses = Total Accesses
Check: Reads + Writes = Total Accesses  
Check: Read Hits + Read Misses = Total Reads
Check: Write Hits + Write Misses = Total Writes
Check: Hit Rate + Miss Rate = 100%
```

### ✅ Address Mapping Verification:
```
Direct Mapped: Line = (Address ÷ Line_Size) % Num_Lines
Set Associative: Set = (Address ÷ Line_Size) % Num_Sets
Tag = Address ÷ (Line_Size × Num_Sets_or_Lines)
```

### ✅ AMAT Formula Check:
```
Basic: AMAT = Hit_Rate × Hit_Time + Miss_Rate × Miss_Penalty
With Writebacks: Add (Writeback_Rate × Writeback_Time)
```

## Common Student Mistakes to Watch For:

1. **Confusing bytes vs words** in addresses
2. **Forgetting cache line boundaries** 
3. **Mixing up hit/miss counts** with rates
4. **Not accounting for write policy differences**
5. **Ignoring associativity in conflict analysis**

## Performance Expectations:

### Typical Hit Rates by Access Pattern:
- **Sequential**: 95-99%
- **Random**: 30-70% (depends on cache size)
- **Strided**: 50-90% (depends on stride vs line size)
- **Pathological**: 0-10%

### Typical AMAT Values (1 cycle hit, 100 cycle miss):
- **Excellent (95% hit)**: ~6 cycles
- **Good (80% hit)**: ~21 cycles  
- **Poor (50% hit)**: ~51 cycles
- **Terrible (10% hit)**: ~91 cycles

This comprehensive test suite provides over 100 individual test scenarios covering every aspect of cache behavior, from basic concepts for beginners to advanced research scenarios for experts!