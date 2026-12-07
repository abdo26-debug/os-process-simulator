#include <stdio.h>
#include "process.h"

static Process proc_table[MAX_PROCESS];
static int proc_count = 0;

int find_by_pid(int pid) {
    for (int i = 0; i < proc_count; i++) {
        if (proc_table[i].pid == pid) return i;
    }
    return -1;
}

int create_process(int pid) {
    if (find_by_pid(pid) != -1) {
        printf("REJECTED: duplicate PID %%d\n", pid);
        return -1;
    }
    if (proc_count >= MAX_PROCESS) {
        printf("REJECTED: process table is full\n");
        return -1;
    }
    proc_table[proc_count].pid = pid;
    proc_table[proc_count].state = NEW;
    proc_count++;
    printf("Created process %%d in state %%s\n", pid, get_state_name(NEW));
    return 0;
}

int admit_process(int pid, int suspend_flag) {
    int idx = find_by_pid(pid);
    if (idx == -1) {
        printf("REJECTED: process %%d not found\n", pid);
        return -1;
    }
    State next = suspend_flag ? READY_SUSPENDED : READY_ACTIVE;
    if (!is_transition_legal(proc_table[idx].state, next)) {
        printf("REJECTED: process %%d is %%s, cannot admit to %%s\n", pid, get_state_name(proc_table[idx].state), get_state_name(next));
        return -1;
    }
    State old = proc_table[idx].state;
    proc_table[idx].state = next;
    printf("Process %%d: %%s -^> %%s\n", pid, get_state_name(old), get_state_name(next));
    return 0;
}

void list_all_processes(void) {
    if (proc_count == 0) {
        printf("No processes.\n");
        return;
    }
    for (int i = 0; i < proc_count; i++) {
        printf("PID %%d ^| State: %%s\n", proc_table[i].pid, get_state_name(proc_table[i].state));
    }
}
