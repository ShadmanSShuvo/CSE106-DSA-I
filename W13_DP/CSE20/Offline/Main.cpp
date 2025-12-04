#include <iostream>
#include "Knapsack.cpp"
using namespace std;

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout); 
    int n, W, w, v;
    cin >> n;
    Knapsack knapsack(n);
    for (int i = 0; i < n; i++){
        cin >> w >> v;
        knapsack.input(w, v);
    }
    cin >> W;
    knapsack.setCapacity(W);
    knapsack.run();
    knapsack.print();
    return 0; 
}