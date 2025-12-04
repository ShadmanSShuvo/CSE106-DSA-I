#include <iostream>
#include <vector>
using namespace std;

class Edit_Distance{
    vector<vector<int>> dp;
    string X, Y;

    public:
    Edit_Distance(string X, string Y){
        this-> X = X;
        this-> Y = Y;
        dp.resize(X.size() + 1, vector<int>(Y.size() + 1, 0));
    }

    int distance(){
        for(int i = 1; i <= X.length(); i++) dp[i][0] = i;
        for(int j = 1; j <= Y.length(); j++) dp[0][j] = j;

        for(int i = 1; i <= X.length(); i++){
            for(int j = 1; j <= Y.length(); j++){
                if(X[i - 1] == Y[j - 1]) dp[i][j] = min(min(dp[i - 1][j] + 1, dp[i][j - 1] + 1), dp[i - 1][j - 1]);
                else dp[i][j] = min(min(dp[i - 1][j], dp[i][j - 1]), dp[i - 1][j - 1]) + 1; 
            }
        }
        return dp[X.length()][Y.length()];
    }

};

int main(){
    string X = "SUNDAY", Y = "SATURDAY";
    Edit_Distance edit(X, Y);
    cout << edit.distance() << endl;
    return 0;
}