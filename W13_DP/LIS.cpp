// recursive brute force
// O(2^n)

int LISRec(vector<int> &arr, int prev, int curr) {
    if (curr == arr.size())
        return 0;

    int taken = 0;
    if (arr[curr] > prev)
        taken = 1 + LISRec(arr, arr[curr], curr + 1);

    int notTaken = LISRec(arr, prev, curr + 1);

    return max(taken, notTaken);
}

// Wrapper
int lengthOfLIS(vector<int> &nums) { return LISRec(nums, INT_MIN, 0); }

// memoization top down
/*
⏱️ Time Complexity: O(n²)
📦 Space: O(n²) (or O(n) with index-based optimization)


*/

int dp[2501];

int LISMemo(vector<int> &nums, int prev_index, int curr_index) {
    if (curr_index == nums.size())
        return 0;

    int &res = dp[curr_index];
    if (res != -1)
        return res;

    int taken = 0;
    if (prev_index == -1 || nums[curr_index] > nums[prev_index])
        taken = 1 + LISMemo(nums, curr_index, curr_index + 1);

    int notTaken = LISMemo(nums, prev_index, curr_index + 1);

    return res = max(taken, notTaken);
}

// Wrapper
int lengthOfLIS(vector<int> &nums) {
    memset(dp, -1, sizeof(dp));
    return LISMemo(nums, -1, 0);
}

/*
Bottom-Up Dynamic Programming (Tabulation)
🔸 Idea:
dp[i] stores the length of LIS ending at index i.

For each i, loop through all j < i, and if nums[i] > nums[j], update dp[i].

⏱️ Time Complexity: O(n²)
📦 Space: O(n)



*/

int lengthOfLIS(vector<int> &nums) {
    int n = nums.size();
    vector<int> dp(n, 1);

    for (int i = 1; i < n; i++)
        for (int j = 0; j < i; j++)
            if (nums[i] > nums[j])
                dp[i] = max(dp[i], dp[j] + 1);

    return *max_element(dp.begin(), dp.end());
}

/*
Optimized DP with Binary Search (Patience Sorting Approach)
🔸 Idea:
Maintain a list sub where sub[i] is the smallest possible tail of an increasing
subsequence of length i+1. Use binary search to find the correct position to
insert/replace.

⏱️ Time Complexity: O(n log n)
📦 Space: O(n)
✅ Best for large inputs

*/
int lengthOfLIS(vector<int> &nums) {
    vector<int> sub;
    for (int x : nums) {
        auto it = lower_bound(sub.begin(), sub.end(), x);
        if (it == sub.end())
            sub.push_back(x);
        else
            *it = x;
    }
    return sub.size();
}

/*
Method	                        Time 	    Space	Suitable for
Recursive (Brute Force)	        O(2ⁿ)	    O(n)	Very small n
DP Memoization (Top-down)	    O(n²)	    O(n²)	Small/medium
DP Tabulation (Bottom-up)	    O(n²)	    O(n)	Medium
Binary Search (Patience sort)	O(nlogn)	O(n)	Large inputs

*/

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

vector<int> findLIS(vector<int> &nums) {
    int n = nums.size();
    if (n == 0)
        return {};

    vector<int> dp(n, 1);      // dp[i] = length of LIS ending at i
    vector<int> parent(n, -1); // parent[i] = previous index in LIS

    int max_len = 1;
    int max_index = 0;

    // Build dp and parent tables
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[i] > nums[j] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
                parent[i] = j;
            }
        }
        if (dp[i] > max_len) {
            max_len = dp[i];
            max_index = i;
        }
    }

    // Reconstruct LIS sequence
    vector<int> lis;
    for (int i = max_index; i != -1; i = parent[i]) {
        lis.push_back(nums[i]);
    }
    reverse(lis.begin(), lis.end());

    return lis;
}

// Example usage
int main() {
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    vector<int> lis = findLIS(nums);

    cout << "LIS Length: " << lis.size() << endl;
    cout << "LIS Sequence: ";
    for (int num : lis)
        cout << num << " ";
    cout << endl;

    return 0;
}
