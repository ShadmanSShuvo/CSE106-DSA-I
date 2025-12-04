#include <algorithm> // For std::sort
#include <iostream>
#include <vector>
using namespace std;

// Function to count unique elements in a sorted array
int countUnique(vector<int> &arr, int low, int high) {
    // Base case: empty array or single element
    if (low > high)
        return 0;
    if (low == high)
        return 1;

    // Divide the array into two halves
    int mid = low + (high - low) / 2;

    // Recursively count unique elements in left and right halves
    int leftUnique = countUnique(arr, low, mid);
    int rightUnique = countUnique(arr, mid + 1, high);

    // Check if the element at mid is the same as the element at mid+1
    // Only add 1 if they are different, and ensure mid+1 is valid
    int boundaryAdjustment =
        (mid + 1 <= high && arr[mid] == arr[mid + 1]) ? -1 : 0;

    return leftUnique + rightUnique + boundaryAdjustment;
}

int main() {
    int n;
    cout << "Enter the size of the array: ";
    cin >> n;

    // Input validation
    if (n <= 0) {
        cout << "Invalid array size!" << endl;
        return 1;
    }

    // Use vector instead of VLA
    vector<int> arr(n);
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Sort the array to ensure the algorithm works correctly
    sort(arr.begin(), arr.end());

    // Call countUnique and print the result
    cout << "Number of unique elements: " << countUnique(arr, 0, n - 1) << endl;

    return 0;
}

/**
#include<iostream>
using namespace std;
int countUnique(int arr[], int low, int high)
{
    if(low>=high)
        return 1;
    int mid = (low+high)/2;
    return countUnique(arr,low,mid) + countUnique(arr,mid+1,high) + ((arr[mid]==arr[mid+1]) ? -1 : 0);
}
int main()
{
    int n;
    cin >> n;
    int arr[n];
    for(int i=0;i<n;i++)
    {
        cin >> arr[i];
    }
    cout << countUnique(arr,0,n-1) << endl;
}
*/