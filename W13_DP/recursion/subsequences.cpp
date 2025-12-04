#include <stdc++.h>

void printF(int index, vector<int> &ds, int arr[], int n)
{
    if (index == n)
    {
        for (auto it : ds)
            cout << it << " ";
        if (ds.empty())
            cout << "{}";
        cout << endl;
        return;
    }

    // Include the current element
    ds.push_back(arr[index]);
    printF(index + 1, ds, arr, n);

    // Exclude the current element
    ds.pop_back();
    printF(index + 1, ds, arr, n);
}

/*
? This code generates all subsequences of a given array using recursion.
! It uses a depth-first search approach to explore all combinations of including or excluding each element.
* The time complexity is O(n*2^n) since each element can either be included or excluded, leading to 2^n possible subsequences.
! The space complexity is O(n) for the recursion stack and O(n) for storing the current subsequence.
? The code prints each subsequence, including the empty subsequence represented by "{}".
! It is suitable for small arrays due to the exponential growth of subsequences with increasing array size.
* S.C O(n) for storing the subsequence and O(n) for recursion stack space.
*/

int main(int argc, char const *argv[])
{
    int arr[] = {3,1,2};
    int n = 3;
    vector<int> ds;
    printF(0, ds, arr, n);
    return 0;
}
