#include <iostream>
#include <algorithm>
using namespace std;

class Schedule{
    struct job{
        int start;
        int finish;
    };
    int count, size;
    job* jobs;
    int *resources;

    static bool compare(job job1, job job2){
        return job1.start < job2.start; 
    }

    public:
    Schedule(int n){
        count = 0;
        size = 1;
        jobs = new job[n];
        resources = new int[n];
    }

    ~Schedule(){
        delete[] jobs;
    }

    void insert(int start, int finish){
        jobs[count].start = start;
        jobs[count].finish = finish;
        count++;
    }

    int optimal(){
        sort(jobs, jobs + count, compare);
        resources[0] = jobs[0].finish;
        for(int i = 1; i < count; i++){
            int j = 0;
            while(j < size){
                if(jobs[i].start >= resources[j]){
                    resources[j] = jobs[i].finish;
                    break;
                }
                j++;
            }
            if(j == size){
                resources[size++] = jobs[i].finish;
            }
        }
        return size;
    }
};

int main(){
    Schedule schedule(5);
    schedule.insert(1, 4);
    schedule.insert(2, 5);
    schedule.insert(3, 6);
    schedule.insert(5, 7);
    schedule.insert(7, 8);
    cout << schedule.optimal() << endl;
    return 0;
}