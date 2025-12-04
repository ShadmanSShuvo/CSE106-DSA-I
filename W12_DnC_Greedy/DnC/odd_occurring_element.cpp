#include <iostream>
#include <vector>

using namespace std;

// Function to find the odd occurring element using divide and conquer
int findOddOccurringUtil(const vector<int>& arr, int low, int high) {
    if (low == high) {
        return arr[low];
    }
    
    int mid = low + (high - low) / 2;
    
    // Ensure mid points to the second element of a pair
    if (mid % 2 == 1) {
        mid--;
    }
    
    // If elements at mid and mid+1 are paired, odd element is in right half
    if (mid + 1 <= high && arr[mid] == arr[mid + 1]) {
        return findOddOccurringUtil(arr, mid + 2, high);
    }
    
    // Otherwise, odd element is in left half or at mid
    return findOddOccurringUtil(arr, low, mid);
}

// Wrapper function
int findOddOccurring(const vector<int>& arr) {
    return findOddOccurringUtil(arr, 0, arr.size() - 1);
}

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    cout << findOddOccurring(arr) << endl;
    return 0;
}