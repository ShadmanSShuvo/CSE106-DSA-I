#include <bits/stdc++.h>
using namespace std;

struct Job {
    int id, deadline, profit;
};

bool comp(Job a, Job b) { return a.profit > b.profit; }

int jobScheduling(vector<Job> &jobs) {
    sort(jobs.begin(), jobs.end(), comp);
    int maxDeadline = 0;
    for (auto &job : jobs)
        maxDeadline = max(maxDeadline, job.deadline);
    vector<int> slots(maxDeadline + 1, -1);
    int totalProfit = 0;

    for (auto &job : jobs) {
        for (int i = job.deadline; i > 0; i--) {
            if (slots[i] == -1) {
                slots[i] = job.id;
                totalProfit += job.profit;
                break;
            }
        }
    }
    return totalProfit;
}

int main() {
    vector<Job> jobs = {
        {1, 2, 100}, {2, 1, 19}, {3, 2, 27}, {4, 1, 25}, {5, 3, 15}};
    cout << jobScheduling(jobs) << endl;
}
