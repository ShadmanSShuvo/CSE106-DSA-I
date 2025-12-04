#include <stdio.h>
#include <stdlib.h>

struct Node {
  int data;
  struct Node *left;
  struct Node *right;
};

void findSecondLargest(Node *node, int *largest, int *secondLargest) {
  if (node == NULL)
    return;

  // Update largest and secondLargest
  if (node->data > *largest) {
    *secondLargest = *largest;
    *largest = node->data;
  } else if (node->data < *largest && node->data > *secondLargest) {
    *secondLargest = node->data;
  }

  // Recurse on both subtrees
  findSecondLargest(node->left, largest, secondLargest);
  findSecondLargest(node->right, largest, secondLargest);
}

int getSecondLargest(Node *node) {
  if (node == NULL)
    return -1; // Handle empty tree

  int largest = node->data;
  int secondLargest = -1;
  findSecondLargest(node, &largest, &secondLargest);
  return secondLargest;
}