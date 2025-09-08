# Cache Simulator GUI Testing Framework

## Test Category 1: Configuration Window Validation

### Test 1.1: Power-of-2 Constraint Testing
**Objective:** Verify cache size and line size automatically round to power-of-2
**Steps:**
1. Open Configuration Window
2. Set Cache Size slider to 15000 (non-power-of-2)
3. **Expected:** Should auto-adjust to 16384 (2^14)
4. Set Line Size to 65
5. **Expected:** Should auto-adjust to 64 (2^6)

### Test 1.2: Mapping Type Logic Validation
**Objective:** Test associativity auto-adjustment based on mapping type
**Steps:**
1. Set Mapping Type to "Direct Mapped"
2. **Expected:** Associativity = 1 (grayed out)
3. Set Mapping Type to "Set Associative" 
4. **Expected:** Associativity slider becomes active (1-16 range)
5. Set Cache Size = 16384, Line Size = 64, then "Fully Associative"
6. **Expected:** Associativity = 256 (16384/64) (grayed out)

### Test 1.3: Configuration Application
**Steps:**
1. Set specific config: 8192 bytes, 32-byte lines, 4-way set-associative, LRU, Write-Back
2. Click "Apply Configuration"
3. **Expected:** Statistics window should reset to zeros
4. **Expected:** Performance charts should clear

## Test Category 2: Statistics Display Accuracy

### Test 2.1: Zero-Division Safety
**Objective:** Verify GUI handles empty statistics gracefully
**Setup:** Fresh configuration with no memory accesses
**Expected Results:**
- Total Accesses: 0
- Hit/Miss rates: Not displayed (prevented by totalAccesses > 0 check)
- AMAT: 0.000 cycles
- Read/Write sections: "0" values, no percentage calculations

### Test 2.2: Single Access Validation
**Objective:** Test statistics accuracy with minimal data
**Steps:**
1. Load simple trace: Single "R 0x1000" 
2. Run simulation
**Expected Results:**
- Total Accesses: 1
- Cache Hits: 0, Cache Misses: 1
- Hit Rate: 0.00%, Miss Rate: 100.00%
- Total Reads: 1, Read Hits: 0, Read Misses: 1
- Read Hit Rate: 0.00%
- Memory Accesses: 1 (for cache line load)

### Test 2.3: Mixed Read/Write Statistics
**Test Data:** Create trace with known pattern:
```
R 0x1000  # Miss
R 0x1000  # Hit (same line)
W 0x1004  # Hit (same line)
R 0x2000  # Miss (different line)
W 0x2004  # Hit (same line)
```
**Expected Results:**
- Total Accesses: 5
- Hits: 3, Misses: 2
- Hit Rate: 60.00%, Miss Rate: 40.00%
- Reads: 3 (2 hits, 1 miss), Read Hit Rate: 66.67%
- Writes: 2 (2 hits, 0 misses), Write Hit Rate: 100.00%

## Test Category 3: Write Policy Verification

### Test 3.1: Write-Through vs Write-Back Memory Traffic
**Setup:** Same trace with different write policies
**Trace:**
```
W 0x1000 0x12345678  # Miss + Write
W 0x1004 0xABCDEF00  # Hit + Write
R 0x2000             # Miss (causes eviction?)
```

**Write-Through Expected:**
- Memory Accesses: 3 (1 load + 2 immediate writes)
- Write-backs: 0

**Write-Back Expected:**
- Memory Accesses: 2 (1 load for 0x1000, 1 load for 0x2000)  
- Write-backs: 0 or 1 (depends on eviction)

### Test 3.2: AMAT Calculation Verification
**Test Direct-Mapped with Known Pattern:**
- Cache Size: 1024 bytes, Line Size: 64 bytes (16 lines)
- Hit Time: 1 cycle, Memory Time: 100 cycles
**Trace Pattern:** Access addresses 0x0000, 0x0400, 0x0800 repeatedly
- These map to same cache line → high miss rate
**Expected AMAT:** Close to 100 cycles (high miss penalty)

## Test Category 4: Real-time Performance Charts

### Test 4.1: Chart Data Accumulation
**Steps:**
1. Start simulation with continuous trace
2. Observe Performance Charts window
**Verification:**
- Hit Rate chart should show values 0-100%
- AMAT chart should show realistic timing values
- X-axis (time) should increment continuously
- Data points should accumulate (not reset)

### Test 4.2: Chart Responsiveness
**Steps:**
1. Run simulation with varying access patterns
2. Change simulation speed slider
**Expected:**
- Chart updates should follow simulation speed
- Sharp changes in access pattern should reflect in charts
- Charts should handle rapid data point accumulation

## Test Category 5: Trace Management

### Test 5.1: File Format Validation
**Test Files:**
```
# valid_trace.txt
R 0x1000
W 0x1004 0x12345678
R 0x2000

# invalid_trace.txt  
X 0x1000  # Invalid operation
R invalid_address
W 0x1000  # Missing data for write
```

**Expected Behavior:**
- Valid trace: Loads successfully, proper statistics
- Invalid trace: Graceful error handling, no crash

### Test 5.2: Synthetic Trace Generation
**Test Each Type:**
1. **Sequential:** Start=0x1000, Count=100
   - Expected: Addresses 0x1000, 0x1004, 0x1008...
2. **Random:** Count=100, MaxAddr=0x10000
   - Expected: Random addresses within range
3. **Strided:** Start=0x1000, Stride=256, Count=50
   - Expected: Addresses 0x1000, 0x1100, 0x1200...

## Test Category 6: Simulation Control Logic

### Test 6.1: Step Mode Verification
**Steps:**
1. Enable Step Mode
2. Click "Step" button repeatedly
**Expected:**
- Each click processes exactly one memory access
- Statistics increment by predictable amounts
- Trace window shows current access highlighted

### Test 6.2: Speed Control Testing  
**Steps:**
1. Set speed to maximum (10x)
2. Run simulation
3. Set speed to minimum (0.1x)
**Expected:**
- Visual update rate should change dramatically
- Statistics accumulation rate should change accordingly
- Charts should reflect different time scales

## Test Category 7: Cache Visualization

### Test 7.1: Cache State Display
**Setup:** Small cache for easy verification (256 bytes, 16-byte lines = 16 lines)
**Test Pattern:**
```
R 0x0000  # Load line 0
R 0x0010  # Load line 1  
R 0x0000  # Hit line 0
```
**Expected Cache State:**
- Line 0: Valid=true, Tag=0x000, recently accessed
- Line 1: Valid=true, Tag=0x001, less recently accessed
- Other lines: Valid=false

### Test 7.2: Dirty Bit Visualization (Write-Back Policy)
**Test:**
```
R 0x1000    # Load clean line
W 0x1000 0x12345678  # Mark dirty
```
**Expected:**
- Line should show Dirty=true visual indicator
- Different color/marking from clean lines

## Test Category 8: Edge Cases & Error Handling

### Test 8.1: Extreme Configurations
**Test Cases:**
1. Minimum config: 1024 bytes, 16-byte lines, direct-mapped
2. Large config: 1MB cache, 256-byte lines, 16-way set-associative

**Expected:**
- GUI should handle without crashes
- Statistics should remain accurate
- Performance should be reasonable

### Test 8.2: Memory Boundary Testing
**Test:** Access addresses near memory boundaries
- 0x00000000 (lowest)
- 0xFFFFFFF0 (near highest)

**Expected:**
- No crashes or overflow errors
- Proper address parsing and cache mapping

## Automated Testing Script Template

```cpp
// Basic validation framework
class GUITester {
    CacheSimulatorGUI* gui;
    
public:
    bool validateStatistics(uint64_t expectedHits, uint64_t expectedMisses) {
        auto stats = gui->getSimulator()->getStatistics();
        return (stats.hits == expectedHits && stats.misses == expectedMisses);
    }
    
    bool testConfiguration(int cacheSize, int lineSize, int assoc) {
        // Apply configuration and verify no exceptions
        try {
            gui->applyConfiguration(cacheSize, lineSize, assoc);
            return true;
        } catch (...) {
            return false;
        }
    }
};
```

## Success Criteria Summary

✅ **Configuration Window:** All constraints properly enforced
✅ **Statistics Display:** Mathematically accurate, real-time updates  
✅ **Write Policies:** Correct memory traffic patterns
✅ **Performance Charts:** Accurate data collection and display
✅ **Trace Management:** Robust file handling and generation
✅ **Simulation Control:** Responsive and accurate timing
✅ **Cache Visualization:** Accurate state representation
✅ **Error Handling:** Graceful failure modes, no crashes