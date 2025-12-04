#include <iostream>
#include <vector>
using namespace std;

class DPCoinChange{
    vector<int> coins;
    vector<long long> numbers;
    int money, n;

public:
    DPCoinChange(int money, const vector<int> &coins, int n){
        this->coins = coins;
        this->money = money;
        this->n = n;
    }

    int DPSolve(){
        numbers.resize(money + 1);
        numbers[0] = 0;
        for(int m = 1; m <= money; m++){
            numbers[m] = INT_MAX;
            for(int i = 0; i < n; i++){
                if(m >= coins[i]){
                    if(numbers[m - coins[i]] + 1 < numbers[m])
                        numbers[m] = numbers[m - coins[i]] + 1;
                }
            }
        }
        if (numbers[money] == INT_MAX) return 0;
        return numbers[money];
    }
};

int main(){
    freopen("CoinInput.txt", "r", stdin);
    freopen("CoinOutput.txt", "w", stdout);
    int M, n;
    cin >> n;
    vector<int> C(n);
    for(int i = 0; i < n; i++) cin >> C[i];
    cin >> M;
    DPCoinChange obj(M, C, n);
    cout << obj.DPSolve() << endl;
    return 0;
}