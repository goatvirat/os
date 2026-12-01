
#include <iostream>
#include <vector>
#include <queue>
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
    queue<int> q;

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
                q.push(page);
            }
            else {
                int old = q.front();
                q.pop();

                auto it = find(frames.begin(),
                               frames.end(), old);
                *it = page;

                q.push(page);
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
