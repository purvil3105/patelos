#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;
    int completion;
    int turnaround;
    int waiting;
    int remaining;
    bool completed;
};

void priorityScheduling(Process processes[], int n) {
    int currentTime = 0;
    int completed = 0;
    
    while (completed < n) {
        int highestPriority = INT_MIN;
        int selectedIdx = -1;
        
        // Find the highest priority process that has arrived and not completed
        for (int i = 0; i < n; i++) {
            if (!processes[i].completed && processes[i].arrival <= currentTime) {
                if (processes[i].priority > highestPriority) {
                    highestPriority = processes[i].priority;
                    selectedIdx = i;
                }
                // If same priority, choose the one that arrived first
                else if (processes[i].priority == highestPriority && selectedIdx != -1) {
                    if (processes[i].arrival < processes[selectedIdx].arrival) {
                        selectedIdx = i;
                    }
                }
            }
        }
        
        if (selectedIdx == -1) {
            currentTime++;
            continue;
        }
        
        // Execute the selected process for 1 time unit
        processes[selectedIdx].remaining--;
        currentTime++;
        
        // Check if process completed
        if (processes[selectedIdx].remaining == 0) {
            processes[selectedIdx].completed = true;
            processes[selectedIdx].completion = currentTime;
            processes[selectedIdx].turnaround = currentTime - processes[selectedIdx].arrival;
            processes[selectedIdx].waiting = processes[selectedIdx].turnaround - processes[selectedIdx].burst;
            completed++;
        }
    }
}

void printResults(Process processes[], int n) {
    double totalWaiting = 0, totalTurnaround = 0;
    
    cout << "\nPID\tArrival\tBurst\tPriority\tCompletion\tWaiting\tTurnaround\n";
    cout << "----------------------------------------------------------------\n";
    
    for (int i = 0; i < n; i++) {
        cout << processes[i].pid << "\t"
             << processes[i].arrival << "\t"
             << processes[i].burst << "\t"
             << processes[i].priority << "\t\t"
             << processes[i].completion << "\t\t"
             << processes[i].waiting << "\t"
             << processes[i].turnaround << endl;
        
        totalWaiting += processes[i].waiting;
        totalTurnaround += processes[i].turnaround;
    }
    
    cout << "----------------------------------------------------------------\n";
    cout << fixed << setprecision(2);
    cout << "Average Waiting Time: " << totalWaiting / n << endl;
    cout << "Average Turnaround Time: " << totalTurnaround / n << endl;
}

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    
    Process processes[n];
    
    for (int i = 0; i < n; i++) {
        cout << "Enter arrival, burst, priority for P" << i+1 << ": ";
        cin >> processes[i].arrival >> processes[i].burst >> processes[i].priority;
        processes[i].pid = i + 1;
        processes[i].remaining = processes[i].burst;
        processes[i].completed = false;
    }
    
    priorityScheduling(processes, n);
    printResults(processes, n);
    
    return 0;
}