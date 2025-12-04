#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct item { 
    int weight, value;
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
                for (int k = 0; k * items[i-1].weight <= j; k++) {
                    dp[i][j] = max(dp[i][j], dp[i - 1][j - k * items[i-1].weight] + k * items[i-1].value);
                }
            }
        }
        return dp[items.size()][capacity];
    }
};

int main(){
    vector<item> items;
    items.push_back({4, 12, 3.0});
    items.push_back({2, 1, 0.5});
    items.push_back({1, 1, 1.0});
    items.push_back({10, 4, 0.4});
    items.push_back({2, 3, 1.5});
    Knapsack knapsack(items, 15);
    cout << knapsack.maxValue() << endl;
    return 0;
}