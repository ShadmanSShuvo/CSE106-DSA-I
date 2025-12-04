#include <stdc++.h>

int majority(vector<int> &nums, int l, int r) {
    if (l == r)
        return nums[l];
    int m = (l + r) / 2;
    int left = majority(nums, l, m);
    int right = majority(nums, m + 1, r);

    if (left == right)
        return left;
    int leftCount = count(nums.begin() + l, nums.begin() + r + 1, left);
    int rightCount = count(nums.begin() + l, nums.begin() + r + 1, right);
    return leftCount > rightCount ? left : right;
}
