#include <iostream>
#include <vector>
using namespace std;

class LCS{
    vector<vector<int>> dp;
    string X, Y;

    public:
    LCS(string X, string Y){
        this-> X = X;
        this-> Y = Y;
        dp.resize(X.size() + 1, vector<int>(Y.size() + 1, 0));
    }

    int LCS_Length(){
        for(int i = 1; i <= X.length(); i++){
            for(int j = 1; j <= Y.length(); j++){
                if(X[i - 1] == Y[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
                else if(dp[i - 1][j] >= dp[i][j - 1]) dp[i][j] = dp[i - 1][j];
                else if(dp[i - 1][j] < dp[i][j - 1]) dp[i][j] = dp[i][j - 1];
            }
        }
        return dp[X.length()][Y.length()];
    }

    void print_LCS(int i, int j){
        if(i == 0 || j == 0) return;
        if(X[i - 1] == Y[j - 1]){            
            print_LCS(i - 1, j - 1);
            cout << X[i - 1];
        }
        else if(dp[i - 1][j] >= dp[i][j - 1]) print_LCS(i - 1, j);
        else if(dp[i - 1][j] < dp[i][j - 1]) print_LCS(i, j - 1);
    }
};

int main(){
    string X = "ABCBDAB", Y = "BDCABA";
    LCS lcs(X, Y);
    cout << lcs.LCS_Length() << endl;
    lcs.print_LCS(X.length(), Y.length());
    return 0;
}