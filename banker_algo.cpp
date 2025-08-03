#include <iostream>
#include <vector>
using namespace std;

int main() {
    int P, R;

    cout << "Enter number of processes: ";
    cin >> P;
    cout << "Enter number of resource types: ";
    cin >> R;

    vector<int> available(R);
    cout << "Enter available resources for each type:\n";
    for (int i = 0; i < R; i++) {
        cout << "Resource " << i << ": ";
        cin >> available[i];
    }

    vector<vector<int>> max(P, vector<int>(R));
    cout << "Enter maximum demand matrix (Max[P][R]):\n";
    for (int i = 0; i < P; i++) {
        cout << "Process " << i << ":\n";
        for (int j = 0; j < R; j++) {
            cin >> max[i][j];
        }
    }

    vector<vector<int>> allocation(P, vector<int>(R));
    cout << "Enter allocation matrix (Allocation[P][R]):\n";
    for (int i = 0; i < P; i++) {
        cout << "Process " << i << ":\n";
        for (int j = 0; j < R; j++) {
            cin >> allocation[i][j];
        }
    }

    // Need matrix
    vector<vector<int>> need(P, vector<int>(R));
    for (int i = 0; i < P; i++) {
        for (int j = 0; j < R; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    vector<bool> finish(P, false);
    vector<int> safeSequence;
    vector<int> work = available;

    int count = 0;
    while (count < P) {
        bool found = false;
        for (int i = 0; i < P; i++) {
            if (!finish[i]) {
                bool canAllocate = true;
                for (int j = 0; j < R; j++) {
                    if (need[i][j] > work[j]) {
                        canAllocate = false;
                        break;
                    }
                }

                if (canAllocate) {
                    for (int j = 0; j < R; j++) {
                        work[j] += allocation[i][j];
                    }
                    safeSequence.push_back(i);
                    finish[i] = true;
                    found = true;
                    count++;
                }
            }
        }

        if (!found) {
            cout << "\nSystem is NOT in a safe state.\n";
            return 0;
        }
    }

    cout << "\nSystem is in a SAFE state.\nSafe Sequence: ";
    for (int i = 0; i < safeSequence.size(); i++) {
        cout << "P" << safeSequence[i];
        if (i != safeSequence.size() - 1) cout << " -> ";
    }
    cout << endl;

    return 0;
}
