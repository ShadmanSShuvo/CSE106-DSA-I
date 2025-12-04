#include <stdc++.h>
void printS(int index, vector<int> &ds, int sum, int target, int arr[], int n)
{
    if (index == n)
    {
        if (sum == target)
        {
            for (auto it : ds)
                cout << it << " ";
            cout << endl;
        }
        return;
    }

    // Include the current element
    ds.push_back(arr[index]);
    printS(index + 1, ds, sum + arr[index], target, arr, n);

    // Exclude the current element
    ds.pop_back();
    printS(index + 1, ds, sum, target, arr, n);
}
int main(int argc, char const *argv[])
{
    int arr [] = {31, 15, 20, 5, 30};
    int n = 5;
    int sum = 35;
    vector<int> ds;
    printS(0, ds, 0,  sum , arr, n);
    return 0;
}
