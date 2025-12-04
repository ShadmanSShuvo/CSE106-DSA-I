#include <iostream>
#include <vector>
using namespace std;

class MaxSubArray{
    vector<int> array;     

    public:
    MaxSubArray(const vector<int> &array){
        this->array = array;
    }

    int divide(int i, int mid, int j){
        int sum = 0, leftSum = -INT_MAX, rightSum = -INT_MAX;

        for(int k = mid; k >= i; k--){
            sum += array[k];
            if(sum > leftSum)
                leftSum = sum;  // prefix sum          
        }

        sum = 0;

        for(int k = mid + 1; k <= j; k++){
            sum = sum + array[k];
            if(sum > rightSum)
                rightSum = sum;  // postfix sum
        }

        return leftSum + rightSum;  // total sum
    }


    int merge(int i, int j){
        if(i == j) return array[i];
        int mid = (i + j) / 2;
        return max(max(merge(i, mid), merge(mid + 1, j)), divide(i, mid, j));
    }
};

int main(){
    vector<int> array = {5, -4, 8, -8, 2, 7, -3};
    MaxSubArray obj(array);
    int minmax = obj.merge(0, array.size() - 1);
    cout << minmax;
    return 0;
}