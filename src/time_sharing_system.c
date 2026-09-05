#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/time.h>
#include <string.h>
#include <time.h>

#define MAX_PROCESSES 3
#define TIME_QUANTUM 2
#define MAX_BURST_TIME 10

typedef struct {
    int pid, burst_time, remaining_time, state, turnaround_time, waiting_time, start_time, completion_time;
    char name[10];
} Process;

Process processes[MAX_PROCESSES];
int current_process = 0, total_processes = MAX_PROCESSES, completed_processes = 0, current_time = 0;
struct itimerval timer;

void initialize_processes() {
    char *process_names[] = {"Process A", "Process B", "Process C"};
    
    for (int i = 0; i < total_processes; i++) {
        processes[i].pid = i + 1;
        strcpy(processes[i].name, process_names[i]);
        processes[i].burst_time = (rand() % MAX_BURST_TIME) + 2;
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].state = 0;
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
        processes[i].start_time = -1;
        processes[i].completion_time = 0;
    }
}

void schedule_next_process() {
    if (completed_processes >= total_processes) {
        return;
    }
    
    int start_index = current_process, found = 0;
    
    do {
        current_process = (current_process + 1) % total_processes;
        
        if (processes[current_process].state == 0) {
            processes[current_process].state = 1;
            
            if (processes[current_process].start_time == -1) {
                processes[current_process].start_time = current_time;
            }
            
            printf("\n[Time %d] Context Switch -> %s (PID: %d) is now RUNNING\n", current_time, processes[current_process].name, processes[current_process].pid);
            printf("Remaining Time: %d seconds\n", processes[current_process].remaining_time);
            found = 1;
            break;
        }
    } while (current_process != start_index);
    
    if (!found && (completed_processes < total_processes)) {
        schedule_next_process();
    }
}

void timer_handler(int signum) {
    if (completed_processes >= total_processes) {
        return;
    }
    
    if (processes[current_process].state == 1) {
        printf("\n[Time %d] %s (PID: %d) -> Time Quantum Expired\n", current_time, processes[current_process].name, processes[current_process].pid);
        
        if (processes[current_process].remaining_time > TIME_QUANTUM) {
            processes[current_process].remaining_time -= TIME_QUANTUM;
            current_time += TIME_QUANTUM;
            printf("Remaining Time: %d seconds\n", processes[current_process].remaining_time);
            processes[current_process].state = 0;
        } else {
            current_time += processes[current_process].remaining_time;
            processes[current_process].remaining_time = 0;
            processes[current_process].state = 2;
            processes[current_process].completion_time = current_time;
            processes[current_process].turnaround_time =  processes[current_process].completion_time - 0;
            processes[current_process].waiting_time =  processes[current_process].turnaround_time - processes[current_process].burst_time;
            
            completed_processes++;
            printf("Process COMPLETED! Total Time: %d seconds\n", processes[current_process].burst_time);
        }
    }
    
    schedule_next_process();
}

void setup_timer() {
    timer.it_value.tv_sec = TIME_QUANTUM;
    timer.it_value.tv_usec = 0;
    
    timer.it_interval.tv_sec = TIME_QUANTUM;
    timer.it_interval.tv_usec = 0;
    
    setitimer(ITIMER_REAL, &timer, NULL);
}

void print_statistics() {
    printf("Final Process Statistics:\n");
    printf("---------------------------------------------------------------------------------\n");
    printf(" %-3s | %-10s | %-10s | %-12s | %-15s | %-15s \n", "PID", "Name", "Burst Time", "Waiting Time", "Turnaround Time", "Completion Time");
    printf("---------------------------------------------------------------------------------\n");
    
    int total_waiting = 0;
    int total_turnaround = 0;
    
    for (int i = 0; i < total_processes; i++) {
        printf(" %-3d | %-10s | %-10d | %-12d | %-15d | %-15d \n",  processes[i].pid, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time, processes[i].completion_time);
        
        total_waiting += processes[i].waiting_time;
        total_turnaround += processes[i].turnaround_time;
    }
    
    printf("\nAverage Waiting Time: %.2f seconds\n", (((float)(total_waiting)) / total_processes));
    printf("Average Turnaround Time: %.2f seconds\n", (((float)(total_turnaround)) / total_processes));
    printf("Total Execution Time: %d seconds\n", current_time);
}

int main() {
    printf("=================================================================================\n");
    printf("              Time-Sharing System Simulation using Signals & Timers              \n");
    printf("=================================================================================\n\n");
    
    srand(time(NULL));
    
    initialize_processes();
    
    printf("Initial Process Queue:\n");
    printf("---------------------------------------------------------------------------------\n");
    printf(" %-3s | %-35s | %-10s | %-14s | %-5s \n", "PID", "Name", "Burst Time", "Remaining Time", "State");
    printf("---------------------------------------------------------------------------------\n");
    for (int i = 0; i < total_processes; i++) {
        printf(" %-3d | %-35s | %-10d | %-14d | %-5s \n", 
               processes[i].pid, processes[i].name, processes[i].burst_time, processes[i].remaining_time, (processes[i].state == 0) ? "Ready" : (processes[i].state == 1 ? "Running" : "Completed"));
    }
    printf("\n");
    
    signal(SIGALRM, timer_handler);
    
    setup_timer();
    
    printf("Starting Time-Sharing Simulation...\n");
    printf("Time Quantum: %d seconds\n", TIME_QUANTUM);
    
    while (completed_processes < total_processes) {
        pause();
    }
    
    timer.it_value.tv_sec = 0;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 0;
    setitimer(ITIMER_REAL, &timer, NULL);
    
    printf("\n=================================================================================\n");
    printf("                             All Processes Completed                             \n");
    printf("=================================================================================\n\n");
    
    print_statistics();
    
    return 0;
}
