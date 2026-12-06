#include "process.h"

const char* get_state_name(State s)
{
    switch(s)
    {
        case NEW: return "NEW";
        case READY_ACTIVE: return "ACTIVE READY";
        case READY_SUSPENDED: return "SUSPENDED READY";
        case RUNNING: return "RUNNING";
        case BLOCKED_ACTIVE: return "ACTIVE BLOCKED";
        case BLOCKED_SUSPENDED: return "SUSPENDED BLOCKED";
        case TERMINATED: return "TERMINATED";
        default: return "UNKNOWN";
    }
}

int is_transition_legal(State from, State to)
{
    if(from == NEW && to == READY_ACTIVE) return 1;
    if(from == NEW && to == READY_SUSPENDED) return 1;

    if(from == READY_ACTIVE && to == RUNNING) return 1;
    if(from == RUNNING && to == BLOCKED_ACTIVE) return 1;
    if(from == BLOCKED_ACTIVE && to == READY_ACTIVE) return 1;

    if(from == READY_ACTIVE && to == READY_SUSPENDED) return 1;
    if(from == RUNNING && to == READY_SUSPENDED) return 1;
    if(from == BLOCKED_ACTIVE && to == BLOCKED_SUSPENDED) return 1;

    if(from == READY_SUSPENDED && to == READY_ACTIVE) return 1;
    if(from == BLOCKED_SUSPENDED && to == BLOCKED_ACTIVE) return 1;
    if(from == BLOCKED_SUSPENDED && to == READY_SUSPENDED) return 1;

    if(from == RUNNING && to == TERMINATED) return 1;

    return 0;
}

