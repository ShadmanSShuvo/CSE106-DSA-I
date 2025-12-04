#include <bits/stdc++.h>
using namespace std;

struct Node {
  int data;
  Node *left, *right;
  Node(int value) {
    data = value;
    left = right = nullptr;
  }
};

// Helper function to find ceil of a given key in BST
void secondLargest(Node *root, int &c) {
    if(root == nullptr || c>=2){
        return;
    }

    c++;
    if(c==2){
        cout << root->data;
    }
  
    secondLargest(root->right, c);
  
}

// Driver code
int main() {
  Node *root = new Node(8);
  root->left = new Node(4);
  root->right = new Node(12);
  root->left->left = new Node(2);
  root->left->right = new Node(6);
  root->right->left = new Node(10);
  root->right->right = new Node(14);
    int c=0;
  secondLargest(root, c);
  

  return 0;
}