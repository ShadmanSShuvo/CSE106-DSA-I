#include <stdc++.h>
int binarySearch(int arr[], int l, int r, int x) {
    if (l > r)
        return -1;
    int mid = (l + r) / 2;
    if (arr[mid] == x)
        return mid;
    if (x < arr[mid])
        return binarySearch(arr, l, mid - 1, x);
    return binarySearch(arr, mid + 1, r, x);
}

int main(int argc, char const *argv[])
{
    int arr[] = {1, 4, 1, 2, 3, 6, 7, 2, 3, 8, 6, 10, 5};
    cout << binarySearch(arr, 0,12,2);
    return 0;
}
