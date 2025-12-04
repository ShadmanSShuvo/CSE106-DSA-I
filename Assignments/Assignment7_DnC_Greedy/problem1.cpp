#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

bool canSplit(const vector<long long> &workL, int k, long long maxLoad) {
    int n = workL.size();
    int parts = 1;
    long long curLoad = 0;

    for (int load : workL) {
        if (load > maxLoad)
            return false;
        if ((curLoad + load) > maxLoad) {
            parts++;
            curLoad = load;
        } else
            curLoad = curLoad + load;
    }
    return (parts <= k);
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> workL(n);
    long long totalLoad = 0, maxLoad = 0;
    for (int i = 0; i < n; i++) {
        cin >> workL[i];
        totalLoad += workL[i];
        maxLoad = max(maxLoad, workL[i]);
    }

    if (k > n) {
        cout << -1 << endl;
        return 0;
    }

    if (k == n) {
        cout << maxLoad << endl;
        return 0;
    }

    long long left = maxLoad, right = totalLoad, result = totalLoad;

    while (left <= right) {
        long long mid = left + (right - left) / 2;
        if (canSplit(workL, k, mid)) {
            result = mid;
            right = mid - 1;
        } else
            left = mid + 1;
    }
    cout << result << endl;

    return 0;
}