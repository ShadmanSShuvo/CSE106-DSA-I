#include <iostream>
#include <algorithm>
using namespace std;

class CustomerScheduler {
private:
    // Structure to store the arrival and departure times of a customer
    struct Interval {
        int arrival;
        int departure;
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
    void readInterval(int a, int b) {
        intervals[current].arrival = a;
        intervals[current].departure = b;
        current++;
    }

    // Function to compare two intervals based on their departure times
    static bool compareInterval(Interval i1, Interval i2) {
        return (i1.departure < i2.departure);
    }

    // Function to serve the maximum number of customers possible
    void maximumCustomers() {
        // Sort the intervals based on their departure times
        sort(intervals, intervals + num_intervals, compareInterval);

        // Initialize variables to keep track of the number of customers served
        int count = 1;
        int curr_departure = intervals[0].departure;

        // Store the selected intervals
        Interval selected_intervals[num_intervals];
        selected_intervals[0] = intervals[0];
        int selected_count = 1;

        for (int i = 1; i < num_intervals; i++) {
            // If the arrival time of the next customer is after the departure
            // time of the current customer, increment the count and update
            // the current departure time
            if (intervals[i].arrival >= curr_departure) {
                count++;
                curr_departure = intervals[i].departure;
                selected_intervals[selected_count++] = intervals[i];
            }
        }

        // Print the maximum number of customers that can be served
        cout << "Maximum number of customers that can be served: " << count << endl;

        // Print the selected intervals
        cout << "Selected intervals: " << endl;
        for (int i = 0; i < selected_count; i++) {
            cout << selected_intervals[i].arrival << " " << selected_intervals[i].departure << endl;
        }
    }
};