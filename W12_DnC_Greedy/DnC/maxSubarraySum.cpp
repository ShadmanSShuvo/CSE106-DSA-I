#include <stdc++.h>

int maxCrossingSum(int arr[], int l, int m, int r) {
    int sum = 0, leftSum = INT_MIN, rightSum = INT_MIN;
    for (int i = m; i >= l; --i) {
        sum += arr[i];
        leftSum = max(leftSum, sum);
    }
    sum = 0;
    for (int i = m + 1; i <= r; ++i) {
        sum += arr[i];
        rightSum = max(rightSum, sum);
    }
    return leftSum + rightSum;
}

int maxSubArray(int arr[], int l, int r) {
    if (l == r)
        return arr[l];
    int m = (l + r) / 2;
    return max({maxSubArray(arr, l, m), maxSubArray(arr, m + 1, r),
                maxCrossingSum(arr, l, m, r)});
}
