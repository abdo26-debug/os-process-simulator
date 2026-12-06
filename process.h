#ifndef PROCESS_H
#define PROCESS_H

typedef enum {
    NEW,
    READY_ACTIVE,
    READY_SUSPENDED,
    RUNNING,
    BLOCKED_ACTIVE,
    BLOCKED_SUSPENDED,
    TERMINATED
} State;

#define MAX_PROCESS 20

typedef struct {
    int pid;
    State state;
} Process;

extern int cpu_busy;

int is_transition_legal(State from, State to);
const char* get_state_name(State s);

int create_process(int pid);
int admit_process(int pid, int suspend_flag);
int find_by_pid(int pid);
void list_all_processes(void);

int dispatch_process(int pid);
int request_io(int pid);
int complete_io_event(int pid);
int terminate_process(int pid);

int suspend_process(int pid);
int activate_process(int pid);

#endif

