#include <stdc++.h>

long long mergeAndCount(vector<int> &arr, int l, int m, int r) {
    vector<int> left(arr.begin() + l, arr.begin() + m + 1);
    vector<int> right(arr.begin() + m + 1, arr.begin() + r + 1);

    int i = 0, j = 0, k = l;
    long long inv = 0;

    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j])
            arr[k++] = left[i++];
        else {
            arr[k++] = right[j++];
            inv += left.size() - i;
        }
    }

    while (i < left.size())
        arr[k++] = left[i++];
    while (j < right.size())
        arr[k++] = right[j++];
    return inv;
}

long long countInversions(vector<int> &arr, int l, int r) {
    if (l >= r)
        return 0;
    int m = (l + r) / 2;
    long long inv = countInversions(arr, l, m);
    inv += countInversions(arr, m + 1, r);
    inv += mergeAndCount(arr, l, m, r);
    return inv;
}
