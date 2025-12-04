#include <iostream>
#include <fstream>
#include "Divide_and_Conquer.cpp"
using namespace std;

int main(){
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n, a;
    cin >> n;

    InvertedPairs obj(n); //creating object with the size of vector

    for(int i=0; i<n; i++){
        cin >> a;
        obj.input(a); //using the input function to push elements into the vector
    }

    obj.print();

    return 0;
}