#include <queue>
#include <iostream>
using namespace std;

int main() {
    priority_queue<int> pq;

    pq.push(10);
    pq.push(30);
    pq.push(20);

    cout << "Top element (Max): " << pq.top() << endl;

    pq.pop();
    cout << "Top after pop: " << pq.top() << endl;

    return 0;
}
