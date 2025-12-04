#include <bits/stdc++.h>
using namespace std;

int findContentChildren(vector<int> &greed, vector<int> &cookies) {
    sort(greed.begin(), greed.end());
    sort(cookies.begin(), cookies.end());
    int i = 0, j = 0, count = 0;
    while (i < greed.size() && j < cookies.size()) {
        if (cookies[j] >= greed[i]) {
            count++;
            i++;
        }
        j++;
    }
    return count;
}

int main() {
    vector<int> greed = {1, 2, 3}, cookies = {1, 1};
    cout << findContentChildren(greed, cookies) << endl;
}
