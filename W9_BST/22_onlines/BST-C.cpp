#include <stdio.h>
#include <stdlib.h>

struct Node {
  int data;
  struct Node *left;
  struct Node *right;
};

int countInRange(Node *node, int start, int end) {
  // Base case: empty node
  if (node == NULL)
    return 0;

  // If current node's value is less than start, skip left subtree
  if (node->data < start) {
    return countInRange(node->right, start, end);
  }
  // If current node's value is greater than end, skip right subtree
  else if (node->data > end) {
    return countInRange(node->left, start, end);
  }
  // If node->data is in [start, end], include it and recurse both subtrees
  else {
    return 1 + countInRange(node->left, start, end) +
           countInRange(node->right, start, end);
  }
}