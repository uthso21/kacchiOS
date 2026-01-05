/* process.h - Process management header */
#ifndef PROCESS_H
#define PROCESS_H

#include "types.h"

typedef enum { READY, RUNNING, TERMINATED } process_state_t;

typedef struct process {
    uint32_t pid;
    process_state_t state;
    uint32_t esp;
    uint32_t ebp;
    uint32_t eip;
    void* stack;
    void* stack_top;
    int finished;  // Track if process has finished execution
} process_t;

#define MAX_PROCESSES 10

extern process_t processes[MAX_PROCESSES];
extern int current_pid;
extern uint32_t scheduler_esp;
extern uint32_t scheduler_ebp;

int create_process(void (*entry)());
void terminate_process(int pid);
void switch_to_process(int pid);
void init_processes();
process_t* get_current_process();
void save_context();
void restore_context(int pid);

#endif