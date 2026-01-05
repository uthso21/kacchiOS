/* scheduler.c - Scheduler implementation */
#include "scheduler.h"
#include "process.h"

void init_scheduler() {
    init_processes();
}

void schedule() {
    // Keep scheduling processes until all are done
    int found_process = 1;
    while (found_process) {
        found_process = 0;
        
        // Find next ready process (round-robin)
        int start_idx = 0;
        if (current_pid != -1) {
            // Find current process index
            for (int i = 0; i < MAX_PROCESSES; i++) {
                if (processes[i].pid == current_pid) {
                    start_idx = (i + 1) % MAX_PROCESSES;
                    break;
                }
            }
        }
        
        // Search for next READY process
        for (int i = 0; i < MAX_PROCESSES; i++) {
            int idx = (start_idx + i) % MAX_PROCESSES;
            if (processes[idx].state == READY && !processes[idx].finished && processes[idx].pid != -1) {
                found_process = 1;
                switch_to_process(processes[idx].pid);
                break;
            }
        }
    }
    
    // No ready processes found - all done
    current_pid = -1;
}

void yield() {
    // For simple implementation, yield doesn't do anything
    // Processes run to completion
}