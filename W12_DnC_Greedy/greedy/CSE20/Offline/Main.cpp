#include <iostream>
#include <fstream>
#include "Greedy.cpp"
using namespace std;

int main(){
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

    // Read the number of customers from the input file
    int n;
    cin >> n;

    // Create a CustomerScheduler object
    CustomerScheduler scheduler(n);

    // Read the arrival and departure times of each customer
    for (int i = 0; i < n; i++) {
        int a,b;
        cin >> a >> b;
        scheduler.readInterval(a,b);
    }

    scheduler.maximumCustomers();

    cin.rdbuf(stream_buffer_cin);
    cout.rdbuf(stream_buffer_cout);

    input_file.close();
    output_file.close();

    return 0;
}