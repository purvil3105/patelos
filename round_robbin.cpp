#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Process {
    int id, arrivalTime, burstTime, remainingTime, waitingTime, turnaroundTime, completionTime;
};

int main() {
    int n, quantum;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cin >> p[i].arrivalTime >> p[i].burstTime;
        p[i].remainingTime = p[i].burstTime;
    }
    cout << "Enter time quantum: ";
    cin >> quantum;

    queue<int> q;
    int currentTime = 0, completed = 0;
    vector<bool> inQueue(n, false);

    while (completed < n) {
        for (int i = 0; i < n; i++)
            if (!inQueue[i] && p[i].arrivalTime <= currentTime && p[i].remainingTime > 0) {
                q.push(i);
                inQueue[i] = true;
            }

        if (q.empty()) { currentTime++; continue; }

        int idx = q.front(); q.pop();
        int execTime = min(quantum, p[idx].remainingTime);
        p[idx].remainingTime -= execTime;
        currentTime += execTime;

        for (int i = 0; i < n; i++)
            if (!inQueue[i] && p[i].arrivalTime <= currentTime && p[i].remainingTime > 0) {
                q.push(i);
                inQueue[i] = true;
            }

        if (p[idx].remainingTime == 0) {
            completed++;
            p[idx].completionTime = currentTime;
            p[idx].turnaroundTime = currentTime - p[idx].arrivalTime;
            p[idx].waitingTime = p[idx].turnaroundTime - p[idx].burstTime;
        } else q.push(idx);
    }

    double totalWT = 0, totalTAT = 0;
    for (auto &x : p) {
        totalWT += x.waitingTime;
        totalTAT += x.turnaroundTime;
        cout << "P" << x.id << " CT:" << x.completionTime << " WT:" << x.waitingTime << " TAT:" << x.turnaroundTime << endl;
    }
    cout << "Avg WT:" << totalWT / n << " Avg TAT:" << totalTAT / n << endl;
}
