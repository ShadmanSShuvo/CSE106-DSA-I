#include <bits/stdc++.h>
using namespace std;

void findMinCoins(int amount, vector<int> &coins) {
    sort(coins.rbegin(), coins.rend());
    for (int coin : coins) {
        while (amount >= coin) {
            cout << coin << " ";
            amount -= coin;
        }
    }
}

int main() {
    int amount = 93;
    vector<int> coins = {1, 2, 5, 10, 20, 50, 100, 500};
    findMinCoins(amount, coins);
}
