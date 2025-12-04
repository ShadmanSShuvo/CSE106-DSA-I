#include <iostream>
#include <fstream>
#include "Knapsack.cpp"
using namespace std;


int main() {
    ifstream input_file;
    ofstream output_file;

    input_file.open("input.txt", ios::in);
    output_file.open("output.txt", ios::out);

    streambuf* stream_buffer_cout = cout.rdbuf();
    streambuf* stream_buffer_cin = cin.rdbuf();

    streambuf* stream_buffer_fin = input_file.rdbuf();
    streambuf* stream_buffer_fout = output_file.rdbuf();

    cin.rdbuf(stream_buffer_fin);
    cout.rdbuf(stream_buffer_fout);

    int n, M;
    cin >> n >> M;

    Knapsack k(n, M);

    for (int i = 0; i < n; i++) {
        int value, weight;
        cin >> value >> weight;
        k.add(value, weight);
    }

    k.knapsack();

    cin.rdbuf(stream_buffer_cin);
    cout.rdbuf(stream_buffer_cout);

    input_file.close();
    output_file.close();

    return 0;
}