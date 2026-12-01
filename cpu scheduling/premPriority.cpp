
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int at[20], bt[20], pr[20], rem[20];
    int ct[20], tat[20], wt[20], rt[20];
    string pid[20];
    bool started[20] = {false};

    for (int i = 0; i < n; i++) {
        cout << "Enter PID, AT, BT and Priority: ";
        cin >> pid[i] >> at[i] >> bt[i] >> pr[i];
        rem[i] = bt[i];
    }

    int time = 0, completed = 0;
    double avgWT = 0, avgTAT = 0;

    cout << "\nGantt Chart:\n";

    while (completed < n) {
        int best = -1;

        for (int i = 0; i < n; i++) {
            if (rem[i] > 0 && at[i] <= time) {
                if (best == -1 || pr[i] < pr[best])
                    best = i;
            }
        }

        if (best == -1) {
            cout << "| IDLE ";
            time++;
            continue;
        }

        if (!started[best]) {
            rt[best] = time - at[best];
            started[best] = true;
        }

        cout << "| " << pid[best] << " ";

        rem[best]--;
        time++;

        if (rem[best] == 0) {
            ct[best] = time;
            completed++;
        }
    }

    cout << "|\n";

    cout << "\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\tRT\n";

    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        avgWT += wt[i];
        avgTAT += tat[i];

        cout << pid[i] << "\t" << at[i] << "\t"
             << bt[i] << "\t" << pr[i] << "\t"
             << ct[i] << "\t" << tat[i] << "\t"
             << wt[i] << "\t" << rt[i] << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "Average WT = " << avgWT / n << "\n";
    cout << "Average TAT = " << avgTAT / n << "\n";

    return 0;
}
