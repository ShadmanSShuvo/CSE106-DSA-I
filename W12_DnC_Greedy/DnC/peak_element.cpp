#include <iostream>
#include <vector>

using namespace std;

// Function to find a peak element using divide and conquer
int findPeakUtil(const vector<int>& arr, int low, int high, int n) {
    // Find the middle element
    int mid = low + (high - low) / 2;
    
    // Check if mid is a peak
    // For mid to be a peak, it should be greater than both neighbors
    // Handle edge cases for first and last elements
    bool isGreaterThanLeft = (mid == 0 || arr[mid] >= arr[mid - 1]);
    bool isGreaterThanRight = (mid == n - 1 || arr[mid] >= arr[mid + 1]);
    
    if (isGreaterThanLeft && isGreaterThanRight) {
        return arr[mid];
    }
    
    // If left neighbor is greater, search in left half
    if (mid > 0 && arr[mid - 1] > arr[mid]) {
        return findPeakUtil(arr, low, mid - 1, n);
    }
    
    // Otherwise, search in right half
    return findPeakUtil(arr, mid + 1, high, n);
}

// Wrapper function
int findPeak(const vector<int>& arr) {
    int n = arr.size();
    if (n == 0) return -1; // Handle empty array
    return findPeakUtil(arr, 0, n - 1, n);
}

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    cout << findPeak(arr) << endl;
    return 0;
}