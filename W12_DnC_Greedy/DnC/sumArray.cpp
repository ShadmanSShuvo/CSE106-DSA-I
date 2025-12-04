#include <stdc++.h>

int sumArray(int arr[], int l, int r) {
    if (l > r)
        return 0;
    if (l == r)
        return arr[l];
    int mid = (l + r) / 2;
    return sumArray(arr, l, mid) + sumArray(arr, mid + 1, r);
}

int main(int argc, char const *argv[]) {
    int arr[] = {1, 4, 1, 2, 3, 6, 7, 2, 3, 8, 6, 10, 5};
    cout << sumArray(arr,0,12);
    return 0;
}