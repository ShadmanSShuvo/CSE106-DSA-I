#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class WeightedInterval{
    vector<int> dp;
    struct job{ int start, finish, value; };
    vector<job> jobs;
    int count;

    public:
    WeightedInterval(int n){
        jobs.resize(n, {0, 0, 0});
        count = 0;
    }

    void insert(int start, int finish, int value){
        jobs[count].start = start;
        jobs[count].finish = finish;
        jobs[count].value = value;
        count++;
    }

    static bool compareInterval(job j1, job j2){
        return j1.finish < j2.finish;
    }

    int maxValue() {
        dp.resize(count + 1, 0);
        dp[1] = jobs[0].value;

        for (int i = 2; i <= count; i++) {
            int newValue = jobs[i - 1].value;
            int last = -1;
            for (int j = i - 2; j >= 0; j--)
                if (jobs[j].finish <= jobs[i - 1].start){ 
                    last = j;
                    break;
                }
            if (last != -1) {
                newValue += dp[last + 1];
            }
            dp[i] = max(newValue, dp[i - 1]);
        }

        return dp[count];
    }
};

int main(){
    freopen("IntervalInput.txt", "r", stdin);
    freopen("IntervalOutput.txt", "w", stdout);
    int start, finish, value;
    WeightedInterval weightedinterval(4);
    for(int i = 0; i < 4; i++){
        cin >> start >> finish >> value;
        weightedinterval.insert(start, finish, value);
    }
    cout << weightedinterval.maxValue() << endl;
    return 0;
}
