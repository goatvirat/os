
#include <iostream>
using namespace std;

int main() {
    int n = 5, m = 3;

    int allocation[5][3] = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };

    int maxNeed[5][3] = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}
    };

    int available[3] = {3, 3, 2};
    int need[5][3];
    int finish[5] = {0};
    int safeSequence[5];

    // Calculate Need
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            need[i][j] = maxNeed[i][j] - allocation[i][j];
        }
    }

    int count = 0;

    // Check safe sequence
    while (count < n) {
        bool found = false;

        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                bool possible = true;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > available[j]) {
                        possible = false;
                        break;
                    }
                }

                if (possible) {
                    for (int j = 0; j < m; j++) {
                        available[j] += allocation[i][j];
                    }

                    safeSequence[count] = i;
                    count++;
                    finish[i] = 1;
                    found = true;
                }
            }
        }

        if (!found) {
            cout << "System is NOT in safe state";
            return 0;
        }
    }

    cout << "System is in SAFE state\n";
    cout << "Safe Sequence: ";

    for (int i = 0; i < n; i++) {
        cout << "P" << safeSequence[i];

        if (i != n - 1)
            cout << " -> ";
    }

    cout << endl;

    return 0;
}
