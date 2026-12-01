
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
    vector<int> lastUsed(f, -1);

    int faults = 0, hits = 0;

    for (int i = 0; i < n; i++) {
        int page = pages[i];

        auto it = find(frames.begin(), frames.end(), page);

        if (it != frames.end()) {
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
                int lru = 0;

                for (int j = 1; j < f; j++) {
                    if (lastUsed[j] < lastUsed[lru])
                        lru = j;
                }

                frames[lru] = page;
            }
        }

        int pos = find(frames.begin(), frames.end(), page)
                  - frames.begin();

        lastUsed[pos] = i;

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
