
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int at[20], bt[20], pr[20], ct[20], tat[20], wt[20], rt[20];
    string pid[20];
    bool done[20] = {false};

    for (int i = 0; i < n; i++) {
        cout << "Enter PID, AT, BT and Priority: ";
        cin >> pid[i] >> at[i] >> bt[i] >> pr[i];
    }

    int time = 0;
    double avgWT = 0, avgTAT = 0;

    cout << "\nGantt Chart:\n";

    for (int count = 0; count < n; count++) {
        int best = -1;

        for (int i = 0; i < n; i++) {
            if (!done[i] && at[i] <= time) {
                if (best == -1 || pr[i] < pr[best])
                    best = i;
            }
        }

        if (best == -1) {
            time++;
            count--;
            continue;
        }

        rt[best] = time - at[best];

        cout << "| " << pid[best] << " ";

        time += bt[best];
        ct[best] = time;

        tat[best] = ct[best] - at[best];
        wt[best] = tat[best] - bt[best];

        avgWT += wt[best];
        avgTAT += tat[best];

        done[best] = true;
    }

    cout << "|\n";

    cout << "\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\tRT\n";

    for (int i = 0; i < n; i++) {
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
