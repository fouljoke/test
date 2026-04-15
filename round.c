#include <stdio.h>

#define MAX 10
#define MAX_GANTT 1000

int main() {
    int n, time_quantum;
    int arrival[MAX], burst[MAX], remaining_bt[MAX];
    int completion[MAX], waiting[MAX], turnaround[MAX];
    
    // Arrays to store Gantt Chart data
    int gantt_pids[MAX_GANTT];
    int gantt_times[MAX_GANTT];
    int gantt_index = 0;

    int current_time = 0, completed_count = 0, process_found;
    float total_waiting = 0, total_turnaround = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter arrival time and burst time of P%d: ", i + 1);
        scanf("%d %d", &arrival[i], &burst[i]);
        remaining_bt[i] = burst[i];
    }

    printf("Enter time quantum: ");
    scanf("%d", &time_quantum);

    // Initial time marker for Gantt Chart
    gantt_times[0] = 0;

    while (completed_count < n) {
        process_found = 0;
        
        for (int i = 0; i < n; i++) {
            // Check if process has arrived and still needs CPU time
            if (remaining_bt[i] > 0 && arrival[i] <= current_time) {
                process_found = 1;
                
                // Record for Gantt Chart
                gantt_pids[gantt_index] = i + 1;

                if (remaining_bt[i] <= time_quantum) {
                    current_time += remaining_bt[i];
                    remaining_bt[i] = 0;
                } else {
                    current_time += time_quantum;
                    remaining_bt[i] -= time_quantum;
                }

                // Store completion time marker
                gantt_index++;
                gantt_times[gantt_index] = current_time;

                if (remaining_bt[i] == 0) {
                    completion[i] = current_time;
                    turnaround[i] = completion[i] - arrival[i];
                    waiting[i] = turnaround[i] - burst[i];
                    completed_count++;
                }
            }
        }
        
        // If no process is ready at current time, increment time (CPU Idle)
        if (!process_found) {
            current_time++;
        }
    }

    // 1. Output Calculation Table
    printf("\n--- Scheduling Table ---\n");
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    printf("------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, arrival[i], burst[i], completion[i], turnaround[i], waiting[i]);
        total_waiting += waiting[i];
        total_turnaround += turnaround[i];
    }

    // 2. Gantt Chart Visualization
    printf("\n--- Gantt Chart ---\n ");
    
    // Top Border
    for (int i = 0; i < gantt_index; i++) printf("-----");
    printf("\n|");

    // Process IDs in slots
    for (int i = 0; i < gantt_index; i++) {
        printf(" P%d |", gantt_pids[i]);
    }
    
    printf("\n ");
    // Bottom Border
    for (int i = 0; i < gantt_index; i++) printf("-----");
    
    printf("\n");
    // Time markers
    for (int i = 0; i <= gantt_index; i++) {
        printf("%-5d", gantt_times[i]);
    }

    printf("\n\nAvg WT  = %.2f", total_waiting / n);
    printf("\nAvg TAT = %.2f\n", total_turnaround / n);

    return 0;
}
