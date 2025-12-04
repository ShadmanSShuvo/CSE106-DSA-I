#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct item { 
    int value, weight;
    float ratio; 
};

class Knapsack{
    vector<vector<int>> dp;
    vector<item> items;
    int capacity;

    public:
    Knapsack(const vector<item> &items, int capacity){
        this->items = items;
        this->capacity = capacity;
    }

    static bool compare(item i1, item i2){
        return i1.ratio > i2.ratio;
    }

    int maxValue(){
        dp.resize(items.size() + 1, vector<int>(capacity + 1, 0));
        sort(items.begin(), items.end(), compare);
        for(int i = 1; i <= items.size(); i++){
            for(int j = 1; j <= capacity; j++){
                if(items[i - 1].weight <= j) dp[i][j] = max(dp[i - 1][j - items[i - 1].weight] + items[i - 1].value, dp[i - 1][j]);
                else dp[i][j] = dp[i - 1][j];
            }
        }
        return dp[items.size()][capacity];
    }
};

int main(){
    vector<item> items;
    items.push_back({12, 2, 6.0});
    items.push_back({10, 1, 10.0});
    items.push_back({20, 3, (float)20/3});
    items.push_back({15, 2, 7.5});
    Knapsack knapsack(items, 5);
    cout << knapsack.maxValue() << endl;
    return 0;
}