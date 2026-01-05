/* process.c - Process management implementation with simple cooperative multitasking */
#include "process.h"
#include "memory.h"

process_t processes[MAX_PROCESSES];
int current_pid = -1;
static int next_pid = 0;
uint32_t scheduler_esp = 0;
uint32_t scheduler_ebp = 0;

void init_processes() {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = -1;
        processes[i].state = TERMINATED;
        processes[i].finished = 0;
    }
}

int create_process(void (*entry)()) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].state == TERMINATED) {
            processes[i].pid = next_pid++;
            processes[i].state = READY;
            processes[i].eip = (uint32_t)entry;
            processes[i].stack = alloc_stack();
            if (!processes[i].stack) return -1;
            processes[i].esp = (uint32_t)processes[i].stack + STACK_SIZE - 4;
            processes[i].ebp = processes[i].esp;
            processes[i].stack_top = processes[i].stack;
            processes[i].finished = 0;
            return processes[i].pid;
        }
    }
    return -1;
}

void terminate_process(int pid) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == pid) {
            processes[i].state = TERMINATED;
            processes[i].finished = 1;
            if (processes[i].stack) {
                free_stack(processes[i].stack);
                processes[i].stack = NULL;
            }
            if (current_pid == pid) {
                current_pid = -1;
            }
            return;
        }
    }
}

process_t* get_current_process() {
    if (current_pid == -1) return NULL;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == current_pid) {
            return &processes[i];
        }
    }
    return NULL;
}

void save_context() {
    // Not implemented for simple version
}

void restore_context(int pid) {
    // Not implemented for simple version
}

void switch_to_process(int pid) {
    process_t* proc = NULL;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == pid) {
            proc = &processes[i];
            break;
        }
    }
    
    if (!proc || proc->finished || proc->state == TERMINATED) return;
    
    current_pid = pid;
    proc->state = RUNNING;
    
    // Simply call the function - it will run to completion
    void (*entry)() = (void (*)())proc->eip;
    entry();
    
    // Mark as finished
    proc->finished = 1;
    proc->state = TERMINATED;
    current_pid = -1;
}
