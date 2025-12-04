#include <iostream>
#include <vector>

using namespace std;

bool isPossible(int n, int b, vector<int> &seats, int m) {
    int benchSize = n / b;
    int fakaSeat = 0;

    for (int i = 0; i < n; i += benchSize) {
        vector<bool> blocked(benchSize, false);
        for (int j = 0; j < benchSize; j++) {
            int idx = i + j;
            if (seats[idx] == 1 && (j + 1) < benchSize)
                blocked[j + 1] = true;

            if (seats[idx] == 2) {
                if (j > 0)
                    blocked[j - 1] = true;
                if (j + 1 < benchSize)
                    blocked[j + 1] = true;
            }
        }

        for (int j = 0; j < benchSize; j++) {
            int idx = i + j;
            if (seats[idx] == 0 && !blocked[j])
                fakaSeat++;
        }
    }

    return (fakaSeat >= m);
}

int main() {
    int n, b, m;
    cin >> n >> b;
    vector<int> seats(n);
    for (int i = 0; i < n; i++)
        cin >> seats[i];
    cin >> m;
    cout << (isPossible(n, b, seats, m) ? "true" : "false") << endl;
    return 0;
}