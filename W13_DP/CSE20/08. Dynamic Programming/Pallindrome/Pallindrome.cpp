#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Pallindrome{
    int n, count = 0;
    string s;
    vector<vector<bool>> dp;

    public:
    Pallindrome(string s){
        this->s = s;
        n = s.length();
        dp.resize(n, vector<bool>(n, false));
    }

    int countPallindromicStrings(){
        for(int i = 0; i < n; i++){
            dp[i][i] = true;
            count++;
        }

        for(int len = 2; len <= n; len++){
            for(int i = 0; i <= n - (len - 1); i++){
                int j = i + (len - 1);
                if(s[i] == s[j]) {
                    if(len == 2 || dp[i + 1][j - 1]){
                        dp[i][j] = true;
                        count++;
                    }                        
                }
            }
        }
        return count;
    }
};

int main() {
    string s = "ababa";
    Pallindrome pallindrome(s);
    cout << pallindrome.countPallindromicStrings() << endl;
    return 0; 
}