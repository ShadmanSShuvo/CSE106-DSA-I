
#include <stdio.h>
#include <stdlib.h>

    struct Node {
  int data;
  struct Node *left;
  struct Node *right;
};

int countNodes(Node *node) {
  if (node == NULL)
    return 0;
  return 1 + countNodes(node->left) + countNodes(node->right);
}

void kthSmallestUtil(Node *node, int *k, int *result) {
  if (node == NULL || *result != -1)
    return;

  // Inorder traversal: left, root, right
  kthSmallestUtil(node->left, k, result);

  // Visit current node
  (*k)--;
  if (*k == 0) {
    *result = node->data;
    return;
  }

  kthSmallestUtil(node->right, k, result);
}

int kthSmallest(Node *node, int k) {
  if (node == NULL || k < 1 || k > countNodes(node))
    return -1;

  int result = -1;
  kthSmallestUtil(node, &k, &result);
  return result;
}
