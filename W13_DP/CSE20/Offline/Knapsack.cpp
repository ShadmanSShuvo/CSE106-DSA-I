#include <iostream>
#include <vector>
using namespace std;

class Knapsack{
    private:
        int n, W, count = 1;
        vector<int> weight, value;
        vector<int> taken;
        vector<vector<int>> dp;

    public:
        Knapsack(int n){
            this->n = n;
            weight.resize(n + 1, 0);
            value.resize(n + 1, 0);
            taken.resize(n + 1, 0);
        }

        void input(int w, int v){
            weight[count] = w;
            value[count] = v;
            count++;
        }

        void setCapacity(int W) { this->W = W; }

        void run(){
            dp.resize(n + 1, vector<int>(W + 1, 0));

            for (int i = 1; i <= n; i++){
                for (int j = 1; j <= W; j++){
                    if (j >= weight[i])
                        dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - weight[i]] + value[i]);
                    else
                        dp[i][j] = dp[i - 1][j];
                }
            }

            int w = W;
            for (int i = n; i >= 1; i--){
                if (dp[i][w] != dp[i - 1][w]){
                    taken[i] = 1;
                    w -= weight[i];
                }
            }
        }

        void print(){
            cout << dp[n][W] << endl;
            for (int i = 1; i <= n; i++)
                if (taken[i])
                    cout << weight[i] << " ";
            cout << endl;
        }
};