# Time-Sharing-System-Simulation

A C program developed as a project for the COMP6697001 – Introduction to Operating Systems that simulates a time-sharing operating system using Round Robin scheduling, implemented with POSIX signals and interval timers to model preemptive context switching between processes.

## Table of Contents

- [Overview](#overview)
- [Group Members](#group-members)
- [Project Structure](#project-structure)
- [Getting Started](#getting-started)
- [How It Works](#how-it-works)
- [Process Data Structure](#process-data-structure)
- [Sample Output](#sample-output)
- [Notes](#notes)

## Overview

This project simulates how a time-sharing operating system schedules multiple processes using the **Round Robin scheduling algorithm**. Rather than manually looping through time steps, it uses real POSIX interval timers (`setitimer`) and signal handling (`SIGALRM`) to simulate the periodic timer interrupts that a real OS kernel relies on to preempt running processes and trigger context switches.

Three processes (`Process A`, `Process B`, `Process C`) are scheduled cyclically, each running for a fixed **time quantum of 2 seconds** at a time, until all processes complete. Each process is assigned a random burst time between 2 and 11 seconds.

## Group Members

| Name | Student ID |
|---|---|
| Jonathan Alvindo Fernandi | 2602089143 |
| Kenneth Wilson Wijaya | 2702218613 |
| Christopher Muljono | 2702219603 |
| Cleavon Hezekia Natanael | 2702222730 |

**Course**: COMP6697001 – Introduction to Operating Systems  
**Class:** LA07

## Project Structure

```
Time-Sharing-System-Simulation/
├── src/
│   └── time_sharing_system.c
├── Makefile
├── .gitignore
└── README.md
```

## Getting Started

### Prerequisites

- A POSIX-compliant environment (Linux, macOS, or WSL on Windows) with `gcc` installed

### Build and Run

Using `make`:

```bash
make
./time_sharing_system
```

Or compile directly:

```bash
gcc -Wall -Wextra -std=c99 -o time_sharing_system src/time_sharing_system.c
./time_sharing_system
```

## How It Works

1. **Initialization**: Three processes are created with randomized burst times and initialized to the `Ready` state.
2. **Timer setup**: A repeating interval timer is configured to fire every `TIME_QUANTUM` (2) seconds via `setitimer(ITIMER_REAL, ...)`.
3. **Signal handling**: When the timer expires, the OS delivers a `SIGALRM` signal, invoking `timer_handler()`.
4. **Preemption logic**: Inside the handler, the currently running process's remaining time is decremented by one time quantum:
   - If time remains, the process returns to the `Ready` state for its next turn.
   - If the process has no remaining time, it transitions to `Completed`, and its turnaround time and waiting time are calculated.
5. **Scheduling**: `schedule_next_process()` cycles through the process list to find the next `Ready` process and marks it `Running`, printing a context switch log.
6. **Termination**: The main loop waits (`pause()`) until all processes are marked `Completed`, then disables the timer and prints final statistics.

## Process Data Structure

Each process is represented by the following fields:

| Field | Description |
|---|---|
| `pid` | Process ID |
| `name` | Process name (e.g., "Process A") |
| `burst_time` | Total CPU time required, randomly assigned (2-11 seconds) |
| `remaining_time` | CPU time still needed before completion |
| `state` | `0` = Ready, `1` = Running, `2` = Completed |
| `start_time` | Time at which the process first began running |
| `completion_time` | Time at which the process finished |
| `turnaround_time` | `completion_time - arrival_time` (arrival assumed at time 0) |
| `waiting_time` | `turnaround_time - burst_time` |

## Sample Output

The simulation prints a live log of context switches and quantum expirations, for example:

```
[Time 0] Context Switch -> Process A (PID: 1) is now RUNNING
Remaining Time: 7 seconds

[Time 2] Process A (PID: 1) -> Time Quantum Expired
Remaining Time: 5 seconds

[Time 2] Context Switch -> Process B (PID: 2) is now RUNNING
Remaining Time: 4 seconds
```

At the end of the simulation, a summary table reports burst time, waiting time, turnaround time, and completion time per process, along with average waiting time, average turnaround time, and total execution time.

## Notes

- Burst times are randomized using `rand()` seeded with the current time (`srand(time(NULL))`), so results will vary between runs. For reproducible testing, consider adding a fixed-seed mode.
- The simulation assumes all processes arrive at time 0. It does not model staggered process arrivals.
- Because the program relies on POSIX signals and real-time interval timers, it will not compile or run natively on Windows without a POSIX-compatible layer such as WSL or Cygwin.
