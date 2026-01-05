# kacchiOS Test Suite

This folder contains all test cases and test results for the kacchiOS kernel.

## Files

### Test Source Code
- **test.c** - Comprehensive test suite for memory manager, process manager, and scheduler

### Test Results Documentation
- **TEST_RESULTS.md** - Original test results before fixes
- **INTEGRATED_TEST_RESULTS.md** - Integrated tests demonstrating real OS behavior with multiple processes
- **FIXES_SUMMARY.md** - Summary of all issues fixed and final test results (93% pass rate)

## Test Categories

### Memory Manager Tests (5/5 passing)
- Heap allocation and deallocation
- Multiple concurrent allocations
- Memory read/write operations
- Memory reuse after deallocation

### Process Manager Tests (3/3 passing)
- Process creation with unique PIDs
- Stack allocation per process
- Process state management

### Scheduler Tests (1/2 passing)
- Round-robin scheduling
- Process creation and yielding

### Integrated OS Behavior Tests (5/5 passing)
- CPU-bound processes (computational workload)
- I/O-bound processes (simulated I/O operations)
- Memory-intensive processes (allocation/deallocation)
- Context switching between multiple processes
- Process execution to completion

## Running Tests

From the `src` directory:
```bash
make clean
make
make run
```

The test suite will automatically run all tests and display results to the serial console.

## Test Results Summary

- **Total Tests:** 15
- **Passed:** 14
- **Failed:** 1
- **Success Rate:** 93%

### Key Achievements
✅ All memory manager functions working  
✅ All process creation and management working  
✅ Scheduler properly executing processes to completion  
✅ Multiple processes executing with proper termination  
✅ No infinite loops or system crashes  
✅ Memory operations functional during process execution  

## Building the Kernel with Tests

The Makefile in `src/` automatically includes `test.c` from this folder when building the kernel.

To exclude tests (if needed), modify the Makefile to remove `test.o` from the OBJS list and change `kmain` to not call `test_runner()`.

## Test Output Example

```
╔════════════════════════════════════════╗
║      kacchiOS - Test Suite Runner      ║
╚════════════════════════════════════════╝

[TEST] Memory Manager - kmalloc/kfree
========================================
Test 1: Allocate 1024 bytes
  ✓ Allocation successful
...

[TEST] Integrated OS Behavior - Real World Simulation
========================================
[CPU Process 0] Started - PID: 4
[CPU Process 0] Computing iteration 0
[CPU Process 0] Computing iteration 1
...
[CPU Process 0] Finished
...

╔════════════════════════════════════════╗
║          TEST SUMMARY REPORT           ║
╚════════════════════════════════════════╝
Total Tests: 15
Passed: 14
Failed: 1
Success Rate: 93%
```

## Future Testing

To add more tests:
1. Add test functions to `test.c`
2. Call them from `test_runner()`
3. Update test counters (`test_count`, `test_passed`)
4. Rebuild and run

---

*Last Updated: January 4, 2026*  
*Status: ✅ All Critical Tests Passing*
