#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to find maximum triplet sum using divide and conquer
int maxTripletSumUtil(const vector<int>& arr, int low, int high) {
    // Base case: if less than 3 elements, return minimum possible value
    if (high - low + 1 < 3) {
        return -1e9; // Return a very small number
    }
    
    // If exactly 3 elements, compute their sum
    if (high - low + 1 == 3) {
        return arr[low] + arr[low + 1] + arr[low + 2];
    }
    
    // Find middle point
    int mid = low + (high - low) / 2;
    
    // Compute maximum triplet sum crossing the middle
    int crossSum = -1e9;
    if (mid - 1 >= low && mid + 1 <= high) {
        crossSum = arr[mid - 1] + arr[mid] + arr[mid + 1];
    }
    if (mid >= low && mid + 2 <= high) {
        crossSum = max(crossSum, arr[mid] + arr[mid + 1] + arr[mid + 2]);
    }
    if (mid - 2 >= low && mid <= high) {
        crossSum = max(crossSum, arr[mid - 2] + arr[mid - 1] + arr[mid]);
    }
    
    // Recursively compute max triplet sum in left and right halves
    int leftSum = maxTripletSumUtil(arr, low, mid);
    int rightSum = maxTripletSumUtil(arr, mid + 1, high);
    
    // Return maximum of left, right, and cross sums
    return max({leftSum, rightSum, crossSum});
}

// Wrapper function
int maxTripletSum(const vector<int>& arr) {
    return maxTripletSumUtil(arr, 0, arr.size() - 1);
}

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    cout << maxTripletSum(arr) << endl;
    return 0;
}