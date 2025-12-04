#include<bits/stdc++.h>
using namespace std;

int Min(vector<int>&nums, int lo, int hi){
    int min = 10000;
    for(int i=lo; i<=hi; i++) if(nums[i]<min) min = nums[i];
    return min;
}
int Max(vector<int> &nums, int lo, int hi){
    int max = -10000;
    for(int i=lo; i<=hi; i++) if(nums[i]>max) max = nums[i];
    return max;
}
int maxDiff(vector<int> &nums, int lo, int hi){

    if(lo >= hi) return -1;
    int mid = (lo + hi)/2;
    int min = Min(nums, lo, mid);
    int max = Max(nums, mid+1, hi);
    int diff1 = maxDiff(nums, lo, mid);
    int diff2 = maxDiff(nums, mid+1, hi);
    int maxdiff = diff1>diff2 ? diff1 : diff2;
    if(max < min) return maxdiff;
    else{
        int diff = max - min;
        maxdiff = diff > maxdiff ? diff : maxdiff;
        //cout<<diff<<endl;
    }
    return maxdiff;

}
int main()
{
    vector<int> nums = {9, 8, 7, 14};
    cout<<maxDiff(nums, 0, nums.size()-1);
    return 0;
}
