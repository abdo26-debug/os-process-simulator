#include <stdio.h>
#include "process.h"

int cpu_busy = 0;

int main(void)
{
    int op, pid;
    while(1)
    {
        printf("\n==== Process State Simulator Menu ====\n");
        printf("1. Create process\n");
        printf("2. Admit process\n");
        printf("3. Dispatch process\n");
        printf("4. Request I/O\n");
        printf("5. Complete I/O event\n");
        printf("6. Suspend process\n");
        printf("7. Activate process\n");
        printf("8. Terminate process\n");
        printf("9. List processes\n");
        printf("0. Exit\n");
        printf("Enter your option: ");
        scanf("%d", &op);

        if(op == 0) break;

        switch(op)
        {
            case 1:
                printf("Input PID: ");
                scanf("%d", &pid);
                create_process(pid);
                break;
            case 2:
                printf("Input PID: ");
                scanf("%d", &pid);
                admit_process(pid,0);
                break;
            case 3:
                printf("Input PID: ");
                scanf("%d", &pid);
                dispatch_process(pid);
                break;
            case 4:
                printf("Input PID: ");
                scanf("%d", &pid);
                request_io(pid);
                break;
            case 5:
                printf("Input PID: ");
                scanf("%d", &pid);
                complete_io_event(pid);
                break;
            case 6:
                printf("Input PID: ");
                scanf("%d", &pid);
                suspend_process(pid);
                break;
            case 7:
                printf("Input PID: ");
                scanf("%d", &pid);
                activate_process(pid);
                break;
            case 8:
                printf("Input PID: ");
                scanf("%d", &pid);
                terminate_process(pid);
                break;
            case 9:
                list_all_processes();
                break;
            default:
                printf("Invalid menu choice!\n");
        }
    }
    printf("Program exit.\n");
    return 0;
}

