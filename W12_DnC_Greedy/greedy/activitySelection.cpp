#include <bits/stdc++.h>
using namespace std;

bool comp(pair<int, int> a, pair<int, int> b) { return a.second < b.second; }

int maxActivities(vector<pair<int, int>> &activities) {
    sort(activities.begin(), activities.end(), comp);
    int count = 1, end = activities[0].second;
    for (int i = 1; i < activities.size(); i++) {
        if (activities[i].first >= end) {
            count++;
            end = activities[i].second;
        }
    }
    return count;
}

int main() {
    vector<pair<int, int>> activities = {
        {1, 2}, {3, 4}, {0, 6}, {5, 7}, {8, 9}};
    cout << maxActivities(activities) << endl;
}
