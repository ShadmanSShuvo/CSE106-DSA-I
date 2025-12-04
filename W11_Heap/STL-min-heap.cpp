#include <queue>
#include <iostream>
using namespace std;

int main() {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    minHeap.push(10);
    minHeap.push(30);
    minHeap.push(20);

    cout << "Top element (Min): " << minHeap.top() << endl;

    minHeap.pop();
    cout << "Top after pop: " << minHeap.top() << endl;

    return 0;
}
