
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, f;

    cout << "Enter number of pages: ";
    cin >> n;

    int pages[n];

    cout << "Enter reference string: ";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> f;

    if (n <= 0 || f <= 0) {
        cout << "Invalid input\n";
        return 0;
    }

    vector<int> frames;

    int faults = 0, hits = 0;

    for (int i = 0; i < n; i++) {
        int page = pages[i];

        if (find(frames.begin(), frames.end(), page)
            != frames.end()) {
            hits++;
            cout << page << " : HIT\t";
        }
        else {
            faults++;
            cout << page << " : FAULT\t";

            if (frames.size() < f) {
                frames.push_back(page);
            }
            else {
                int victim = -1;
                int farthest = -1;

                for (int j = 0; j < f; j++) {
                    int next = -1;

                    for (int k = i + 1; k < n; k++) {
                        if (pages[k] == frames[j]) {
                            next = k;
                            break;
                        }
                    }

                    if (next == -1) {
                        victim = j;
                        break;
                    }

                    if (next > farthest) {
                        farthest = next;
                        victim = j;
                    }
                }

                frames[victim] = page;
            }
        }

        cout << "[ ";
        for (int x : frames)
            cout << x << " ";
        cout << "]\n";
    }

    cout << "\nPage Hits = " << hits;
    cout << "\nPage Faults = " << faults;
    cout << "\nFault Rate = "
         << (double)faults / n * 100 << "%\n";

    return 0;
}
