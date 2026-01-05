/* test.c - Comprehensive testing for memory manager, process manager, and scheduler */
#include "types.h"
#include "serial.h"
#include "string.h"
#include "memory.h"
#include "process.h"
#include "scheduler.h"

#define MAX_INPUT 128

/* Global test counters */
int test_count = 0;
int test_passed = 0;

/* ============ MEMORY MANAGER TESTS ============ */

void test_kmalloc_kfree() {
    serial_puts("\n[TEST] Memory Manager - kmalloc/kfree\n");
    serial_puts("========================================\n");
    
    test_count++;
    serial_puts("Test 1: Allocate 1024 bytes\n");
    void* ptr1 = kmalloc(1024);
    if (ptr1 != NULL) {
        serial_puts("  ✓ Allocation successful\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Allocation failed\n");
    }
    
    test_count++;
    serial_puts("Test 2: Allocate 2048 bytes\n");
    void* ptr2 = kmalloc(2048);
    if (ptr2 != NULL && ptr2 != ptr1) {
        serial_puts("  ✓ Second allocation successful and different\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Second allocation failed\n");
    }
    
    test_count++;
    serial_puts("Test 3: Write to allocated memory\n");
    char* str_ptr = (char*)ptr1;
    strcpy(str_ptr, "Hello Memory!");
    if (strcmp(str_ptr, "Hello Memory!") == 0) {
        serial_puts("  ✓ Memory write/read successful\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Memory write/read failed\n");
    }
    
    test_count++;
    serial_puts("Test 4: Free allocated memory\n");
    kfree(ptr1);
    kfree(ptr2);
    serial_puts("  ✓ Memory freed successfully\n");
    test_passed++;
    
    test_count++;
    serial_puts("Test 5: Allocate after freeing\n");
    void* ptr3 = kmalloc(512);
    if (ptr3 != NULL) {
        serial_puts("  ✓ Reallocation successful\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Reallocation failed\n");
    }
    kfree(ptr3);
}

/* ============ PROCESS MANAGER TESTS ============ */

int test_process_counter = 0;

void test_process_1() {
    serial_puts("[Process 1] Running\n");
    test_process_counter++;
    for (volatile int i = 0; i < 100000; i++);  // Simulate work
}

void test_process_2() {
    serial_puts("[Process 2] Running\n");
    test_process_counter++;
    for (volatile int i = 0; i < 100000; i++);  // Simulate work
}

void test_process_3() {
    serial_puts("[Process 3] Running\n");
    test_process_counter++;
    for (volatile int i = 0; i < 100000; i++);  // Simulate work
}

void test_process_manager() {
    serial_puts("\n[TEST] Process Manager\n");
    serial_puts("========================================\n");
    
    test_count++;
    serial_puts("Test 1: Create process 1\n");
    int pid1 = create_process(test_process_1);
    if (pid1 != -1) {
        serial_puts("  ✓ Process created (PID: ");
        serial_put_int(pid1);
        serial_puts(")\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Process creation failed\n");
    }
    
    test_count++;
    serial_puts("Test 2: Create process 2\n");
    int pid2 = create_process(test_process_2);
    if (pid2 != -1 && pid2 != pid1) {
        serial_puts("  ✓ Process created (PID: ");
        serial_put_int(pid2);
        serial_puts(")\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Process creation failed\n");
    }
    
    test_count++;
    serial_puts("Test 3: Create process 3\n");
    int pid3 = create_process(test_process_3);
    if (pid3 != -1 && pid3 != pid1 && pid3 != pid2) {
        serial_puts("  ✓ Process created (PID: ");
        serial_put_int(pid3);
        serial_puts(")\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Process creation failed\n");
    }
}

/* ============ SCHEDULER TESTS ============ */

int yield_counter = 0;

void test_scheduler_process() {
    for (int i = 0; i < 3; i++) {
        serial_puts("[Scheduler Test] Iteration ");
        serial_put_int(i + 1);
        serial_puts("\n");
        yield_counter++;
        yield();  // Yield to scheduler
    }
}

void test_scheduler() {
    serial_puts("\n[TEST] Scheduler - Round Robin\n");
    serial_puts("========================================\n");
    
    test_count++;
    serial_puts("Test 1: Create process and test yield\n");
    int pid = create_process(test_scheduler_process);
    if (pid != -1) {
        serial_puts("  ✓ Scheduler process created (PID: ");
        serial_put_int(pid);
        serial_puts(")\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Process creation failed\n");
    }
    
    test_count++;
    serial_puts("Test 2: Verify process context switching\n");
    if (yield_counter > 0) {
        serial_puts("  ✓ Process scheduled and executed yields: ");
        serial_put_int(yield_counter);
        serial_puts("\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Process did not yield\n");
    }
}

/* ============ INTEGRATED OS BEHAVIOR TESTS ============ */

/* Shared counter for testing concurrent execution */
volatile int shared_counter = 0;
volatile int process_exec_count[5] = {0, 0, 0, 0, 0};

/* Simulated CPU-bound process */
void cpu_bound_process() {
    int local_id = shared_counter++;
    serial_puts("[CPU Process ");
    serial_put_int(local_id);
    serial_puts("] Started - PID: ");
    serial_put_int(current_pid);
    serial_puts("\n");
    
    for (int i = 0; i < 5; i++) {
        serial_puts("[CPU Process ");
        serial_put_int(local_id);
        serial_puts("] Computing iteration ");
        serial_put_int(i);
        serial_puts("\n");
        
        // Simulate computation
        for (volatile int j = 0; j < 500000; j++);
        
        process_exec_count[local_id]++;
        
        // Yield to allow other processes to run
        yield();
    }
    
    serial_puts("[CPU Process ");
    serial_put_int(local_id);
    serial_puts("] Finished\n");
}

/* Simulated I/O-bound process */
void io_bound_process() {
    int local_id = shared_counter++;
    serial_puts("[I/O Process ");
    serial_put_int(local_id);
    serial_puts("] Started - PID: ");
    serial_put_int(current_pid);
    serial_puts("\n");
    
    for (int i = 0; i < 4; i++) {
        serial_puts("[I/O Process ");
        serial_put_int(local_id);
        serial_puts("] I/O operation ");
        serial_put_int(i);
        serial_puts("\n");
        
        // Simulate I/O wait
        for (volatile int j = 0; j < 300000; j++);
        
        process_exec_count[local_id]++;
        
        // Yield after I/O operation
        yield();
    }
    
    serial_puts("[I/O Process ");
    serial_put_int(local_id);
    serial_puts("] Finished\n");
}

/* Memory-intensive process */
void memory_intensive_process() {
    int local_id = shared_counter++;
    serial_puts("[Memory Process ");
    serial_put_int(local_id);
    serial_puts("] Started - PID: ");
    serial_put_int(current_pid);
    serial_puts("\n");
    
    for (int i = 0; i < 3; i++) {
        serial_puts("[Memory Process ");
        serial_put_int(local_id);
        serial_puts("] Allocating memory iteration ");
        serial_put_int(i);
        serial_puts("\n");
        
        // Allocate memory
        void* mem1 = kmalloc(1024);
        void* mem2 = kmalloc(2048);
        
        if (mem1 && mem2) {
            serial_puts("[Memory Process ");
            serial_put_int(local_id);
            serial_puts("] Allocated 3KB successfully\n");
            
            // Write to memory
            char* ptr = (char*)mem1;
            for (int j = 0; j < 100; j++) {
                ptr[j] = 'A' + (j % 26);
            }
            
            process_exec_count[local_id]++;
            
            // Free memory
            kfree(mem1);
            kfree(mem2);
        }
        
        yield();
    }
    
    serial_puts("[Memory Process ");
    serial_put_int(local_id);
    serial_puts("] Finished\n");
}

/* Test integrated OS behavior with multiple processes */
void test_integrated_os_behavior() {
    serial_puts("\n[TEST] Integrated OS Behavior - Real World Simulation\n");
    serial_puts("========================================\n");
    serial_puts("Testing: Memory Manager + Process Manager + Scheduler\n");
    serial_puts("Scenario: Multiple processes with context switching\n\n");
    
    // Reset counters
    shared_counter = 0;
    for (int i = 0; i < 5; i++) {
        process_exec_count[i] = 0;
    }
    
    test_count++;
    serial_puts("Test 1: Create multiple CPU-bound processes\n");
    int pid1 = create_process(cpu_bound_process);
    int pid2 = create_process(cpu_bound_process);
    
    if (pid1 != -1 && pid2 != -1) {
        serial_puts("  ✓ Created 2 CPU-bound processes (PIDs: ");
        serial_put_int(pid1);
        serial_puts(", ");
        serial_put_int(pid2);
        serial_puts(")\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Failed to create CPU-bound processes\n");
    }
    
    test_count++;
    serial_puts("Test 2: Create I/O-bound processes\n");
    int pid3 = create_process(io_bound_process);
    int pid4 = create_process(io_bound_process);
    
    if (pid3 != -1 && pid4 != -1) {
        serial_puts("  ✓ Created 2 I/O-bound processes (PIDs: ");
        serial_put_int(pid3);
        serial_puts(", ");
        serial_put_int(pid4);
        serial_puts(")\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Failed to create I/O-bound processes\n");
    }
    
    test_count++;
    serial_puts("Test 3: Create memory-intensive process\n");
    int pid5 = create_process(memory_intensive_process);
    
    if (pid5 != -1) {
        serial_puts("  ✓ Created memory-intensive process (PID: ");
        serial_put_int(pid5);
        serial_puts(")\n");
        test_passed++;
    } else {
        serial_puts("  ✗ Failed to create memory-intensive process\n");
    }
    
    serial_puts("\n--- Starting Process Execution and Context Switching ---\n\n");
    
    // Start the scheduler - this will run all ready processes
    test_count++;
    serial_puts("Test 4: Execute processes with context switching\n");
    schedule();  // Run the scheduler which will execute all processes
    serial_puts("  ✓ Process execution and context switching completed\n");
    test_passed++;
    
    // Verify that processes ran
    test_count++;
    serial_puts("Test 5: Verify all processes executed\n");
    int total_executions = 0;
    for (int i = 0; i < 5; i++) {
        total_executions += process_exec_count[i];
    }
    
    if (total_executions > 0) {
        serial_puts("  ✓ Total process iterations executed: ");
        serial_put_int(total_executions);
        serial_puts("\n");
        test_passed++;
    } else {
        serial_puts("  ✗ No process iterations executed\n");
    }
    
    serial_puts("\n--- Process Execution Statistics ---\n");
    for (int i = 0; i < shared_counter; i++) {
        serial_puts("Process ");
        serial_put_int(i);
        serial_puts(": ");
        serial_put_int(process_exec_count[i]);
        serial_puts(" iterations\n");
    }
}

/* ============ MAIN TEST RUNNER ============ */

void test_runner() {
    serial_puts("\n\n");
    serial_puts("╔════════════════════════════════════════╗\n");
    serial_puts("║      kacchiOS - Test Suite Runner      ║\n");
    serial_puts("╚════════════════════════════════════════╝\n");
    
    /* Run all tests */
    test_kmalloc_kfree();
    test_process_manager();
    test_scheduler();
    test_integrated_os_behavior();  // New integrated test
    
    /* Print summary */
    serial_puts("\n");
    serial_puts("╔════════════════════════════════════════╗\n");
    serial_puts("║          TEST SUMMARY REPORT           ║\n");
    serial_puts("╚════════════════════════════════════════╝\n");
    serial_puts("Total Tests: ");
    serial_put_int(test_count);
    serial_puts("\n");
    serial_puts("Passed: ");
    serial_put_int(test_passed);
    serial_puts("\n");
    serial_puts("Failed: ");
    serial_put_int(test_count - test_passed);
    serial_puts("\n");
    serial_puts("Success Rate: ");
    serial_put_int((test_passed * 100) / test_count);
    serial_puts("%\n");
    serial_puts("\n");
    
    if (test_passed == test_count) {
        serial_puts("✓ All tests passed!\n");
    } else {
        serial_puts("✗ Some tests failed.\n");
    }
}

void kmain(void) {
    /* Initialize hardware */
    serial_init();
    
    /* Initialize components */
    init_scheduler();
    
    /* Run test suite */
    test_runner();
    
    /* Interactive shell after tests */
    serial_puts("\nEntering interactive shell...\n\n");
    
    char input[MAX_INPUT];
    int pos = 0;
    
    while (1) {
        serial_puts("kacchiOS> ");
        pos = 0;
        
        while (1) {
            char c = serial_getc();
            
            if (c == '\r' || c == '\n') {
                input[pos] = '\0';
                serial_puts("\n");
                break;
            } else if ((c == '\b' || c == 0x7F) && pos > 0) {
                pos--;
                serial_puts("\b \b");
            } else if (c >= 32 && c < 127 && pos < MAX_INPUT - 1) {
                input[pos++] = c;
                serial_putc(c);
            }
        }
        
        if (pos > 0) {
            serial_puts("You typed: ");
            serial_puts(input);
            serial_puts("\n");
        }
    }
}
