#include <iostream>
#include <algorithm>
using namespace std;

class CustomerScheduler {
private:
    // Structure to store the arrival and departure times of a customer
    struct Interval {
        int duration;
        int rank;
    };

    Interval* intervals;
    int num_intervals, current;

public:
    // Constructor to initialize the intervals and number of intervals
    CustomerScheduler(int n) {
        current = 0;
        num_intervals = n;
        intervals = new Interval[n];
    }

    // Destructor to deallocate the memory used by the intervals array
    ~CustomerScheduler() {
        delete[] intervals;
    }

    // Method to read the arrival and departure times of each customer
    void readInterval(int a) {
        intervals[current].duration = a;
        intervals[current].rank = ++current;
    }

    // Function to compare two intervals based on their departure times
    static bool compareInterval(Interval i1, Interval i2) {
        return (i1.duration < i2.duration);
    }

    // Function to serve the maximum number of customers possible
    void minimumTime() {
        // Sort the intervals based on their departure times
        sort(intervals, intervals + num_intervals, compareInterval);

        int sum = 0, time = 0;
        double avg;

        // Print order of the customers
        for (int i = 0; i < num_intervals; i++) {
            cout << intervals[i].rank << " ";
            if(i == num_intervals - 1) continue;
            sum += intervals[i].duration;
            time += sum;
        }

        avg = (double) time / num_intervals;

        cout << "\nMinimum average waiting time: " << avg << endl;        
    }       
};