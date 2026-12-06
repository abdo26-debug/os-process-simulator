#include <stdio.h>
#include "process.h" 

// We must assume the process table is a global array
extern Process process_table[MAX_PROCESS];
extern int cpu_busy;

int dispatch_process(int pid) {
    int idx = find_by_pid(pid);
    
    if (idx == -1) { 
        printf("REJECTED: Process %d not found.\n", pid);
        return 0;
    }
    
    if (process_table[idx].state != READY_ACTIVE) {
        printf("REJECTED: Process %d is not in READY_ACTIVE state.\n", pid);
        return 0;
    }
    
    if (cpu_busy == 1) {
        printf("REJECTED: CPU is busy. Process %d cannot be dispatched.\n", pid);
        return 0;
    }

    process_table[idx].state = RUNNING;
    cpu_busy = 1;
    printf("SUCCESS: Process %d dispatched. State: RUNNING. CPU is now BUSY.\n", pid);
    return 1;
}

int request_io(int pid) {
    int idx = find_by_pid(pid);
    
    if (idx == -1 || process_table[idx].state != RUNNING) {
        printf("REJECTED: Process %d is not RUNNING.\n", pid);
        return 0;
    }

    process_table[idx].state = BLOCKED_ACTIVE;
    cpu_busy = 0;
    printf("SUCCESS: Process %d requested I/O. State: BLOCKED_ACTIVE. CPU is now IDLE.\n", pid);
    return 1;
}

int complete_io_event(int pid) {
    int idx = find_by_pid(pid);
    
    if (idx == -1) {
        printf("REJECTED: Process %d not found.\n", pid);
        return 0;
    }

    if (process_table[idx].state == BLOCKED_ACTIVE) {
        process_table[idx].state = READY_ACTIVE;
        printf("SUCCESS: I/O completed. Process %d State: READY_ACTIVE.\n", pid);
        return 1;
    } else if (process_table[idx].state == BLOCKED_SUSPENDED) {
        process_table[idx].state = READY_SUSPENDED;
        printf("SUCCESS: I/O completed. Process %d State: READY_SUSPENDED.\n", pid);
        return 1;
    } else {
        printf("REJECTED: Process %d is not blocked waiting for I/O.\n", pid);
        return 0;
    }
}

int terminate_process(int pid) {
    int idx = find_by_pid(pid);
    
    if (idx == -1 || process_table[idx].state != RUNNING) {
        printf("REJECTED: Process %d is not RUNNING and cannot terminate.\n", pid);
        return 0;
    }

    process_table[idx].state = TERMINATED;
    cpu_busy = 0;
    printf("SUCCESS: Process %d terminated. State: TERMINATED. CPU is now IDLE.\n", pid);
    return 1;
}
