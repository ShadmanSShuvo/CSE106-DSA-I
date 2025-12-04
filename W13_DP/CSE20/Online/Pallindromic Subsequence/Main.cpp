#include <iostream>
#include <string>
#include "Knapsack.cpp"
using namespace std;

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout); 
    string s;
    cin >> s;
    Pallindrome pallindrome(s);
    cout << pallindrome.countPallindromicStrings() << endl;
    return 0; 
}