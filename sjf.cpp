#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    // tuple: (id, arrival_time, burst_time, waiting_time, turnaround_time)
    vector<tuple<int, int, int, int, int>> processes;

    for (int i = 0; i < n; i++) {
        int at, bt;
        cout << "Enter Arrival Time and Burst Time for Process P" << i + 1 << ": ";
        cin >> at >> bt;
        processes.push_back(make_tuple(i + 1, at, bt, 0, 0)); // wt & tat initially 0
    }

    vector<bool> completed(n, false);
    int currentTime = 0;
    int completedCount = 0;
    float totalWT = 0, totalTAT = 0;

    cout << "\nGantt Chart:\n";

    while (completedCount < n) {
        int idx = -1;
        int minBT = INT_MAX;

        for (int i = 0; i < n; i++) {
            int at = get<1>(processes[i]);
            int bt = get<2>(processes[i]);

            if (!completed[i] && at <= currentTime && bt < minBT) {
                minBT = bt;
                idx = i;
            }
        }

        if (idx != -1) {
            int id = get<0>(processes[idx]);
            int at = get<1>(processes[idx]);
            int bt = get<2>(processes[idx]);

            int wt = currentTime - at;
            int tat = wt + bt;
            totalWT += wt;
            totalTAT += tat;

            currentTime += bt;
            completed[idx] = true;
            completedCount++;

            processes[idx] = make_tuple(id, at, bt, wt, tat);

            cout << "[P" << id << " @ t=" << currentTime << "] ";
        } else {
            currentTime++; // no process is ready yet
        }
    }

    // Output results
    cout << "\n\nProcess\tAT\tBT\tWT\tTAT\n";
    for (auto &p : processes) {
        cout << "P" << get<0>(p) << "\t"
             << get<1>(p) << "\t"
             << get<2>(p) << "\t"
             << get<3>(p) << "\t"
             << get<4>(p) << "\n";
    }

    cout << "\nAverage Waiting Time: " << totalWT / n;
    cout << "\nAverage Turnaround Time: " << totalTAT / n << "\n";

    return 0;
}
