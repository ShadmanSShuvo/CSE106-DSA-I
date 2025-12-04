#ifndef HEAP_H
#define HEAP_H
#include <iostream>
#include <vector>

class Heap {
private:
  int *heap;
  int capacity;
  int curSize;

  inline int parent(int index) { return (index - 1) / 2; }

  inline int leftChild(int index) { return 2 * index + 1; }

  inline int rightChild(int index) { return 2 * index + 2; }

  void heapifyUp(int index) {
    while (index > 0 && heap[parent(index)] < heap[index]) {
      std::swap(heap[index], heap[parent(index)]);
      index = parent(index);
    }
  }

  void heapifyDown(int index) {
    int maxIdx = index;
    int left = leftChild(index);
    int right = rightChild(index);

    if (left < curSize && heap[left] > heap[maxIdx]) {
      maxIdx = left;
    }
    if (right < curSize && heap[right] > heap[maxIdx]) {
      maxIdx = right;
    }
    if (index != maxIdx) {
      std::swap(heap[index], heap[maxIdx]);
      heapifyDown(maxIdx);
    }
  }

public:
  Heap(int size) : capacity(size), curSize(0) { heap = new int[capacity]; }

  Heap(int *numbers, int size) : capacity(size), curSize(0) {
    heap = new int[capacity];
    for (int i = 0; i < size; i++)
      insert(numbers[i]);
  }

  ~Heap() { delete[] heap; }

  void insert(int value) {
    if (curSize >= capacity) {
      return;
    }
    heap[curSize] = value;
    heapifyUp(curSize);
    curSize++;
  }

  int getMax() const {
    if (curSize == 0) {
      return 0;
    }
    return heap[0];
  }

  void deleteKey() {
    if (curSize == 0) {
      return;
    }
    heap[0] = heap[curSize - 1];
    curSize--;
    if (curSize > 0) {
      heapifyDown(0);
    }
  }

  inline int size() const { return curSize; }

  void printHeap() {
    for (int i = 0; i < size(); i++)
      std::cout << heap[i] << " ";

    std::cout << std::endl;
  }
};

void heapsort(std::vector<int> &v) {
  Heap h(v.size());

  for (int i = 0; i < v.size(); i++) {
    h.insert(v[i]);
  }

  for (int i = 0; i < v.size(); i++) {
    v[i] = h.getMax();
    h.deleteKey();
  }
}

#endif
