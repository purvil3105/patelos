#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Process {
    int id;
    int arrival;
    int burst;
    int completion;
    int waiting;
    int turnaround;
    bool completed;
};

int main() {
    int n;
    
    cout << "Enter number of processes: ";
    cin >> n;
    
    vector<Process> processes(n);
    
    // Input process details
    for(int i = 0; i < n; i++) {
        processes[i].id = i + 1;
        cout << "Enter arrival time for process " << i + 1 << ": ";
        cin >> processes[i].arrival;
        cout << "Enter burst time for process " << i + 1 << ": ";
        cin >> processes[i].burst;
        processes[i].completed = false;
    }
    
    int currentTime = 0;
    int completed = 0;
    float totalWaiting = 0, totalTurnaround = 0;
    
    cout << "\nSJF Scheduling Results:\n";
    cout << "PID\tArrival\tBurst\tCompletion\tWaiting\tTurnaround\n";
    cout << "--------------------------------------------------------\n";
    
    while(completed < n) {
        int shortestIndex = -1;
        int shortestBurst = INT_MAX;
        
        // Find the process with shortest burst time that has arrived and not completed
        for(int i = 0; i < n; i++) {
            if(!processes[i].completed && 
               processes[i].arrival <= currentTime && 
               processes[i].burst < shortestBurst) {
                shortestBurst = processes[i].burst;
                shortestIndex = i;
            }
        }
        
        if(shortestIndex != -1) {
            Process &p = processes[shortestIndex];
            
            // Execute the process
            p.completion = currentTime + p.burst;
            p.turnaround = p.completion - p.arrival;
            p.waiting = p.turnaround - p.burst;
            
            // Update totals
            totalWaiting += p.waiting;
            totalTurnaround += p.turnaround;
            
            // Move current time to completion time
            currentTime = p.completion;
            
            // Mark as completed
            p.completed = true;
            completed++;
            
            // Display process results
            cout << "P" << p.id << "\t" << p.arrival << "\t" << p.burst << "\t"
                 << p.completion << "\t\t" << p.waiting << "\t" << p.turnaround << endl;
        } else {
            // If no process available, move time forward
            currentTime++;
        }
    }
    
    // Calculate and display averages
    cout << "\nAverage Waiting Time: " << totalWaiting / n << endl;
    cout << "Average Turnaround Time: " << totalTurnaround / n << endl;
    
    return 0;
}