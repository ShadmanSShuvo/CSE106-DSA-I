#include <algorithm>
#include <iostream>
using namespace std;

pair<int, int> findMinMax(int arr[], int l, int r) {
    if (l == r)
        return {arr[l], arr[l]};
    if (r == l + 1)
        return {min(arr[l], arr[r]), max(arr[l], arr[r])};

    int mid = (l + r) / 2;
    auto left = findMinMax(arr, l, mid);
    auto right = findMinMax(arr, mid + 1, r);

    return {min(left.first, right.first), max(left.second, right.second)};
}


int main(int argc, char const *argv[])
{
    int arr[] = {1,4,1,2,3,6,7,2,3,8,6,10,5};
    cout << "min: " << findMinMax(arr, 0, 12).first << endl;
    cout << "max: " << findMinMax(arr, 0, 12).second<< endl;
    return 0;
}
