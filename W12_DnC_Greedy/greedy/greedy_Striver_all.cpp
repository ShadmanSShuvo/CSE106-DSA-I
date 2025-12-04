// Greedy Algorithm Solutions in C++

#include <bits/stdc++.h>
using namespace std;

// 1. Assign Cookies
int findContentChildren(vector<int>& g, vector<int>& s) {
    sort(g.begin(), g.end());
    sort(s.begin(), s.end());
    int i = 0, j = 0;
    while (i < g.size() && j < s.size()) {
        if (s[j] >= g[i]) i++;
        j++;
    }
    return i;
}

// 2. Lemonade Change
bool lemonadeChange(vector<int>& bills) {
    int five = 0, ten = 0;
    for (int b : bills) {
        if (b == 5) five++;
        else if (b == 10) {
            if (five == 0) return false;
            five--; ten++;
        } else {
            if (ten > 0 && five > 0) { ten--; five--; }
            else if (five >= 3) five -= 3;
            else return false;
        }
    }
    return true;
}

// 3. Shortest Job First (Simplified version with arrival time = 0)
double SJF(vector<int>& jobs) {
    sort(jobs.begin(), jobs.end());
    int total = 0, wait = 0;
    for (int j : jobs) {
        wait += total;
        total += j;
    }
    return (double)wait / jobs.size();
}

// 4. Jump Game I
bool canJump(vector<int>& nums) {
    int reach = 0;
    for (int i = 0; i < nums.size(); ++i) {
        if (i > reach) return false;
        reach = max(reach, i + nums[i]);
    }
    return true;
}

// 5. Jump Game II
int jump(vector<int>& nums) {
    int jumps = 0, end = 0, far = 0;
    for (int i = 0; i < nums.size() - 1; ++i) {
        far = max(far, i + nums[i]);
        if (i == end) {
            jumps++;
            end = far;
        }
    }
    return jumps;
}

// 6. Job Sequencing
struct Job {
    int id, deadline, profit;
};
bool comp(Job a, Job b) { return a.profit > b.profit; }
int jobSequencing(Job arr[], int n) {
    sort(arr, arr + n, comp);
    int maxD = 0; for (int i = 0; i < n; ++i) maxD = max(maxD, arr[i].deadline);
    vector<int> slot(maxD + 1, -1);
    int count = 0, profit = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = arr[i].deadline; j > 0; --j) {
            if (slot[j] == -1) {
                slot[j] = i;
                count++; profit += arr[i].profit;
                break;
            }
        }
    }
    return profit;
}

// 7. N Meeting in One Room
struct Meeting {
    int start, end;
};
bool cmp(Meeting a, Meeting b) { return a.end < b.end; }
int maxMeetings(vector<Meeting>& meetings) {
    sort(meetings.begin(), meetings.end(), cmp);
    int count = 1, end = meetings[0].end;
    for (int i = 1; i < meetings.size(); ++i) {
        if (meetings[i].start > end) {
            count++;
            end = meetings[i].end;
        }
    }
    return count;
}

// 8. Non Overlapping Intervals
int eraseOverlapIntervals(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end(), [](auto &a, auto &b) { return a[1] < b[1]; });
    int count = 0, end = INT_MIN;
    for (auto &i : intervals) {
        if (i[0] < end) count++;
        else end = i[1];
    }
    return count;
}

// 9. Insert Interval
vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
    vector<vector<int>> res;
    int i = 0;
    while (i < intervals.size() && intervals[i][1] < newInterval[0])
        res.push_back(intervals[i++]);
    while (i < intervals.size() && intervals[i][0] <= newInterval[1]) {
        newInterval[0] = min(newInterval[0], intervals[i][0]);
        newInterval[1] = max(newInterval[1], intervals[i][1]);
        i++;
    }
    res.push_back(newInterval);
    while (i < intervals.size()) res.push_back(intervals[i++]);
    return res;
}

// 10. Minimum Number of Platforms
int findPlatform(int arr[], int dep[], int n) {
    sort(arr, arr + n);
    sort(dep, dep + n);
    int plat_needed = 1, result = 1;
    int i = 1, j = 0;
    while (i < n && j < n) {
        if (arr[i] <= dep[j]) {
            plat_needed++; i++;
        } else {
            plat_needed--; j++;
        }
        result = max(result, plat_needed);
    }
    return result;
}

// 11. Valid Parenthesis String
bool checkValidString(string s) {
    int low = 0, high = 0;
    for (char c : s) {
        if (c == '(') { low++; high++; }
        else if (c == ')') { low--; high--; }
        else { low--; high++; }
        if (high < 0) return false;
        if (low < 0) low = 0;
    }
    return low == 0;
}

// 12. Candy
int candy(vector<int>& ratings) {
    int n = ratings.size();
    vector<int> candies(n, 1);
    for (int i = 1; i < n; ++i)
        if (ratings[i] > ratings[i-1]) candies[i] = candies[i-1] + 1;
    for (int i = n - 2; i >= 0; --i)
        if (ratings[i] > ratings[i+1]) candies[i] = max(candies[i], candies[i+1] + 1);
    return accumulate(candies.begin(), candies.end(), 0);
}

// 13. Fractional Knapsack
struct Item {
    int value, weight;
};
bool cmp(Item a, Item b) {
    return (double)a.value / a.weight > (double)b.value / b.weight;
}
double fractionalKnapsack(int W, Item arr[], int n) {
    sort(arr, arr + n, cmp);
    double res = 0.0;
    for (int i = 0; i < n && W > 0; ++i) {
        if (arr[i].weight <= W) {
            W -= arr[i].weight;
            res += arr[i].value;
        } else {
            res += arr[i].value * ((double)W / arr[i].weight);
            break;
        }
    }
    return res;
}

// End of Greedy Algorithm Solutions
