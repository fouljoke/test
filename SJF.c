#include <stdio.h>

struct Process {
    int pid;        // Process ID
    int bt;         // Burst Time
    int art;        // Arrival Time
};

void printGanttChart(int gantt[], int total_time) {
    printf("\n--- Gantt Chart ---\n ");
    // Print the top bar
    for (int i = 0; i < total_time; i++) printf("--");
    printf("\n|");

    // Print process IDs
    for (int i = 0; i < total_time; i++) {
        if (gantt[i] == -1) printf("  "); // Idle time
        else printf("P%d", gantt[i]);
    }
    printf("|\n ");

    // Print the bottom bar
    for (int i = 0; i < total_time; i++) printf("--");
    printf("\n0");

    // Print time markers
    for (int i = 1; i <= total_time; i++) {
        printf("%2d", i);
    }
    printf("\n");
}

void findavgTime(struct Process proc[], int n) {
    int wt[n], tat[n], total_wt = 0, total_tat = 0;
    int rt[n];
    int gantt[1000]; // Array to store PID at each time unit
    
    for (int i = 0; i < n; i++) rt[i] = proc[i].bt;

    int complete = 0, t = 0, minm = 10000;
    int shortest = 0, check = 0;

    // First, print the input summary table
    printf("\n--- Input Summary Table ---\n");
    printf("P_ID\tArrival\tBurst\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\n", proc[i].pid, proc[i].art, proc[i].bt);
    }

    while (complete != n) {
        for (int j = 0; j < n; j++) {
            if ((proc[j].art <= t) && (rt[j] < minm) && rt[j] > 0) {
                minm = rt[j];
                shortest = j;
                check = 1;
            }
        }

        if (check == 0) {
            gantt[t] = -1; // -1 indicates CPU is idle
            t++;
            continue;
        }

        // Record current process in Gantt chart
        gantt[t] = proc[shortest].pid;
        rt[shortest]--;

        minm = rt[shortest];
        if (minm == 0) minm = 10000;

        if (rt[shortest] == 0) {
            complete++;
            check = 0;
            int finish_time = t + 1;
            wt[shortest] = finish_time - proc[shortest].bt - proc[shortest].art;
            if (wt[shortest] < 0) wt[shortest] = 0;
            tat[shortest] = proc[shortest].bt + wt[shortest];
        }
        t++;
    }

    printGanttChart(gantt, t);

    printf("\n--- Calculation Results ---\n");
    printf("P_ID\tArrival\tBurst\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        total_wt += wt[i];
        total_tat += tat[i];
        printf("%d\t%d\t%d\t%d\t%d\n", proc[i].pid, proc[i].art, proc[i].bt, wt[i], tat[i]);
    }

    printf("\nAverage waiting time = %.2f", (float)total_wt / (float)n);
    printf("\nAverage turn around time = %.2f\n", (float)total_tat / (float)n);
}

int main() {
    int n;
    printf("Enter number of processes: ");
    if(scanf("%d", &n) != 1) return 1;

    struct Process proc[n];
    for(int i=0; i<n; i++) {
        proc[i].pid = i + 1;
        printf("Enter Arrival Time and Burst Time for P%d: ", i+1);
        scanf("%d %d", &proc[i].art, &proc[i].bt);
    }

    findavgTime(proc, n);
    return 0;
}   
