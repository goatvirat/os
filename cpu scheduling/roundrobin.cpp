
#include <iostream>
#include <queue>
#include <iomanip>
using namespace std;

int main() {
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;

    int at[20], bt[20], rem[20], ct[20], tat[20], wt[20], rt[20];
    string pid[20];
    bool started[20] = {false}, added[20] = {false};

    for (int i = 0; i < n; i++) {
        cout << "Enter PID, AT and BT: ";
        cin >> pid[i] >> at[i] >> bt[i];
        rem[i] = bt[i];
    }

    cout << "Enter Time Quantum: ";
    cin >> tq;

    if (tq <= 0) {
        cout << "Invalid time quantum\n";
        return 0;
    }

    queue<int> q;
    int time = 0, completed = 0;
    double avgWT = 0, avgTAT = 0;

    cout << "\nGantt Chart:\n";

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (!added[i] && at[i] <= time) {
                q.push(i);
                added[i] = true;
            }
        }

        if (q.empty()) {
            cout << "| IDLE ";
            time++;
            continue;
        }

        int i = q.front();
        q.pop();

        if (!started[i]) {
            rt[i] = time - at[i];
            started[i] = true;
        }

        int run = min(tq, rem[i]);

        cout << "| " << pid[i] << " ";

        for (int j = 0; j < run; j++) {
            time++;
            rem[i]--;

            // Add new arrivals to the ready queue
            for (int k = 0; k < n; k++) {
                if (!added[k] && at[k] <= time) {
                    q.push(k);
                    added[k] = true;
                }
            }
        }

        if (rem[i] == 0) {
            ct[i] = time;
            completed++;
        } else {
            q.push(i);
        }
    }

    cout << "|\n";

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\tRT\n";

    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        avgWT += wt[i];
        avgTAT += tat[i];

        cout << pid[i] << "\t" << at[i] << "\t"
             << bt[i] << "\t" << ct[i] << "\t"
             << tat[i] << "\t" << wt[i] << "\t"
             << rt[i] << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "Average WT = " << avgWT / n << "\n";
    cout << "Average TAT = " << avgTAT / n << "\n";

    return 0;
}
