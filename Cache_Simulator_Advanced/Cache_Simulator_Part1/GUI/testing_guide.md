# Cache Simulator GUI Testing Guide
## Step-by-Step Validation Procedures

### Quick Start Testing Protocol

#### Phase 1: Basic GUI Functionality (5 minutes)
1. **Launch Application**
   ```bash
   cd "GUI/build/bin/Release"
   ./CacheSimulatorGUI.exe
   ```
   **✅ Success:** Window opens with menu bar and default windows

2. **Window Management Test**
   - Click View menu → toggle each window on/off
   **✅ Success:** All windows (Configuration, Statistics, Performance Charts, etc.) show/hide properly

#### Phase 2: Configuration Logic Verification (10 minutes)

3. **Power-of-2 Constraint Test**
   - Configuration Window → Cache Size slider to ~15000
   **✅ Expected:** Auto-snaps to 16384
   - Line Size slider to ~65  
   **✅ Expected:** Auto-snaps to 64

4. **Mapping Type Logic Test**
   - Set "Direct Mapped" → **✅ Expected:** Associativity = 1 (grayed out)
   - Set "Set Associative" → **✅ Expected:** Associativity slider active (1-16)
   - Cache Size=8192, Line Size=32, set "Fully Associative"
   **✅ Expected:** Associativity = 256 (8192/32, grayed out)

5. **Configuration Application**
   - Set specific config: 4096 bytes, 32 bytes, 2-way, LRU, Write-Back
   - Click "Apply Configuration"
   **✅ Expected:** Statistics window shows all zeros, charts clear

#### Phase 3: Statistics Accuracy Testing (15 minutes)

6. **Zero State Validation**  
   - Fresh config, no simulation
   **✅ Expected Results:**
   ```
   Total Accesses: 0
   Cache Hits: 0, Cache Misses: 0
   (No hit rate percentages shown)
   AMAT: 0.000 cycles
   ```

7. **Single Access Test**
   - File → Load Trace → `test_trace_simple.txt`
   - Run simulation (Play button)
   **✅ Expected Results:**
   ```
   Total Accesses: 1
   Cache Hits: 0, Cache Misses: 1
   Hit Rate: 0.00%, Miss Rate: 100.00%
   Total Reads: 1, Read Hits: 0, Read Misses: 1
   Memory Accesses: 1
   AMAT: ~100.000 cycles (depends on timing config)
   ```

8. **Mixed Pattern Test**
   - Load `test_trace_mixed.txt`
   - Reset simulation, then run
   **✅ Expected Results:**
   ```
   Total Accesses: 5  
   Cache Hits: 3, Cache Misses: 2
   Hit Rate: 60.00%, Miss Rate: 40.00%
   Total Reads: 3 (Hits: 2, Misses: 1)
   Total Writes: 2 (Hits: 2, Misses: 0)  
   Read Hit Rate: 66.67%
   Write Hit Rate: 100.00%
   ```

#### Phase 4: Write Policy Verification (10 minutes)

9. **Write-Back Policy Test**
   - Configuration: 1024 bytes, 64 bytes, Direct Mapped, Write-Back
   - Apply configuration
   - Load `test_trace_writebacks.txt`
   - Run simulation
   **✅ Expected:** Write-backs > 0 (should show 1 writeback)

10. **Write-Through Comparison**
    - Same config but Write-Through policy
    - Apply, load same trace, run
    **✅ Expected:** Write-backs = 0, Memory Accesses higher

#### Phase 5: Real-time Charts Testing (10 minutes)

11. **Chart Data Accumulation**
    - Load longer trace or generate synthetic (Sequential, 1000 accesses)
    - Open Performance Charts window
    - Run simulation at normal speed
    **✅ Expected:**
    - Hit Rate chart shows trend line (0-100% range)
    - AMAT chart shows timing values
    - X-axis increments with time
    - Data points accumulate continuously

12. **Speed Control Test**
    - Set simulation speed to 0.1x (slowest)
    - Observe chart update rate
    - Set speed to 10x (fastest)
    **✅ Expected:** Visible difference in update rates

#### Phase 6: Advanced Feature Testing (15 minutes)

13. **Synthetic Trace Generation**
    - Trace Window → Generate Synthetic
    - Type: Sequential, Start: 0x1000, Count: 100
    - Generate → Run simulation
    **✅ Expected:** 100 accesses, predictable pattern

14. **Step Mode Verification**
    - Enable Step Mode
    - Click Step button 5 times
    **✅ Expected:** 
    - Statistics increment by exact amounts each step
    - Current access highlighted in trace window

15. **Cache Visualization Test**
    - Small cache config: 256 bytes, 16-byte lines
    - Load simple trace with known addresses
    - Open Cache Visualization window
    **✅ Expected:** 
    - Valid/Invalid lines correctly shown
    - Tag values match expected calculations
    - Dirty bits reflect write operations

### Mathematical Verification Formulas

#### Hit Rate Calculation
```
Hit Rate = (Cache Hits / Total Accesses) × 100%
Miss Rate = (Cache Misses / Total Accesses) × 100%
Hit Rate + Miss Rate = 100%
```

#### AMAT Verification
```
Basic AMAT = Hit Rate × Hit Time + Miss Rate × Miss Penalty
With Writebacks = Hit Rate × Hit Time + Miss Rate × (Miss Penalty + Writeback Rate × Writeback Time)
```

#### Cache Mapping Verification
```
Direct Mapped: Line Index = (Address / Line Size) % Number of Lines
Set Associative: Set Index = (Address / Line Size) % Number of Sets
Tag = Address / (Line Size × Number of Sets)
```

### Troubleshooting Common Issues

#### Issue 1: Statistics Don't Update
- **Check:** Is simulation running? (Play button pressed)  
- **Check:** Is trace loaded properly?
- **Fix:** Reset simulation, reload trace

#### Issue 2: Incorrect Hit Rate
- **Verify:** Trace file format (R/W addresses correct)
- **Check:** Cache configuration matches expectations
- **Debug:** Use step mode to verify each access

#### Issue 3: Charts Not Displaying
- **Check:** Performance Charts window is open
- **Verify:** Simulation has run long enough to generate data
- **Fix:** Reset and run longer trace

#### Issue 4: Configuration Errors
- **Symptom:** "Apply Configuration" fails
- **Check:** Cache size ≥ Line size × Associativity
- **Check:** All values are positive powers of 2

### Performance Benchmarks

#### Typical AMAT Values (1 cycle hit, 100 cycle miss):
- **High Hit Rate (90%):** AMAT ≈ 10.9 cycles
- **Medium Hit Rate (70%):** AMAT ≈ 30.7 cycles  
- **Low Hit Rate (30%):** AMAT ≈ 70.3 cycles

#### Expected Memory Traffic:
- **Write-Through:** Memory Accesses = Misses + Writes
- **Write-Back:** Memory Accesses = Misses + Writebacks

### Automated Testing Checklist

```
□ GUI launches without errors
□ All windows open/close properly  
□ Configuration constraints enforced
□ Statistics mathematically correct
□ Charts display real-time data
□ Trace loading works for all formats
□ Step mode functions accurately
□ Write policies behave differently  
□ Cache visualization shows correct state
□ Performance scales appropriately
□ Error handling prevents crashes
□ Memory usage remains reasonable
```

### Expected Test Duration
- **Quick Validation:** 15-20 minutes
- **Comprehensive Testing:** 45-60 minutes  
- **Performance/Stress Testing:** 30+ minutes

### Success Criteria
✅ **All basic functionality works without crashes**
✅ **Statistics match manual calculations**
✅ **Real-time updates are smooth and accurate**
✅ **Configuration changes properly affect behavior**
✅ **Charts provide meaningful performance insight**