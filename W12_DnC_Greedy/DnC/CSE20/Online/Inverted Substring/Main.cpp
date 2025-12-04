#include <iostream>
#include <string>
#include "Divide_and_Conquer.cpp"
using namespace std;

int main(){
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    string s;
    cin >> s;

    InvertedSubString obj(s); //creating object with the string
    obj.print();

    return 0;
}
