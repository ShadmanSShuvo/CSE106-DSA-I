#include <iostream>
#include <algorithm>
using namespace std;

class Schedule{
    struct job{
        int wait;
        int profit;
        int order;
    };
    int count, profit, size;
    job* jobs;
    int* customers;
    bool* time;

    static bool compare1(job job1, job job2){
        return job1.wait > job2.wait; 
    }

    static bool compare2(job job1, job job2){
        return job1.profit > job2.profit; 
    }

    public:
    Schedule(int n){
        count = 0;
        profit = 0;
        size = 0;
        jobs = new job[n];
        customers = new int[n];
    }

    ~Schedule(){
        delete[] jobs;
        delete[] customers;
    }

    void insert(int wait, int profit){
        jobs[count].wait = wait;
        jobs[count].profit = profit;
        jobs[count].order = count + 1;
        count++;
    }

    int optimal(){
        sort(jobs, jobs + count, compare1);
        time = new bool[jobs[0].wait];
        for(int i = 0; i < jobs[0].wait; i++) time[i] = false;
        sort(jobs, jobs + count, compare2);
        for(int i = 0; i < count; i++){
            for(int j = jobs[i].wait - 1; j >= 0; j--){
                if(!time[j]){
                    time[j] = true;
                    profit += jobs[i].profit;
                    customers[size] = jobs[i].order;
                    size++;
                    break;
                }
            }
        }
        return profit;
    }

    void print(){
        sort(customers, customers + size);
        for(int i = 0; i < size; i++){
            cout << customers[i] << " ";
        }
        cout << endl << profit << endl;
    }
};

int main(){
    Schedule schedule(10);
    schedule.insert(9, 15);
    schedule.insert(2, 2);
    schedule.insert(5, 18);
    schedule.insert(7, 1);
    schedule.insert(4, 25);
    schedule.insert(2, 20);
    schedule.insert(5, 8);
    schedule.insert(7, 10);
    schedule.insert(4, 12);
    schedule.insert(3, 5);    
    schedule.optimal();
    schedule.print();
    return 0;
}