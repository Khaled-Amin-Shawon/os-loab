#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    // tuple format: (id, arrival_time, burst_time,compilation_time, waiting_time, turnaround_time)
    vector<tuple<int, int, int, int, int, int>> processes;

    for (int i = 0; i < n; i++) {
        int at, bt;
        cout << "Enter Arrival Time and Burst Time for Process P" << i + 1 << ": ";
        cin >> at >> bt;
        processes.push_back(make_tuple(i + 1, at, bt,0, 0, 0));
    }

    // Sort by arrival time
    sort(processes.begin(), processes.end(), [](auto &a, auto &b) {
        return get<1>(a) < get<1>(b);
    });

    int currentTime = 0;
    float totalWT = 0, totalTAT = 0;

    cout << "\nFCFS Gantt Chart:\n";

    for (int i = 0; i < n; i++) {
        int id = get<0>(processes[i]);
        int at = get<1>(processes[i]);
        int bt = get<2>(processes[i]);
        if (currentTime < at)
            currentTime = at;
        int ct = currentTime + bt;

        int wt = currentTime - at;
        int tat = wt + bt;

        totalWT += wt;
        totalTAT += tat;
        currentTime += bt;

        processes[i] = make_tuple(id, at, bt, ct, wt, tat);

        cout << "[P" << id << " & t=" << currentTime << "] ";
    }

    // Output
    cout << "\n\nProcess\tAT\tBT\tCT\tWT\tTAT\n";
    for (auto &p : processes) {
        cout << "P" << get<0>(p) << "\t"
             << get<1>(p) << "\t"
             << get<2>(p) << "\t"
             << get<3>(p) << "\t"
             << get<4>(p) << "\t"
             << get<5>(p) << "\n";
    }

    cout << "\nAverage Waiting Time: " << totalWT / n;
    cout << "\nAverage Turnaround Time: " << totalTAT / n << "\n";

    return 0;
}
