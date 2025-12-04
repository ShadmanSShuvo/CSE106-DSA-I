#include <bits/stdc++.h>
using namespace std;

struct Meeting {
    int start, end;
};

bool comp(Meeting a, Meeting b) { return a.end < b.end; }

int maxMeetings(vector<Meeting> &meetings) {
    sort(meetings.begin(), meetings.end(), comp);
    int count = 1, end = meetings[0].end;
    for (int i = 1; i < meetings.size(); i++) {
        if (meetings[i].start > end) {
            count++;
            end = meetings[i].end;
        }
    }
    return count;
}

int main() {
    vector<Meeting> meetings = {{1, 2}, {3, 4}, {0, 6}, {5, 7}, {8, 9}};
    cout << maxMeetings(meetings) << endl;
}
