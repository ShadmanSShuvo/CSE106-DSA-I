#include <iostream>
#include <queue>
using namespace std;

// Node structure for BST
struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Function to perform level order traversal
void levelOrderTraversal(Node* root) {
    if (root == nullptr) return;

    // Create a queue to hold nodes
    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();
        
        // Print current node's data
        cout << current->data << " ";

        // Push left child to queue
        if (current->left != nullptr)
            q.push(current->left);
            
        // Push right child to queue
        if (current->right != nullptr)
            q.push(current->right);
    }
}

// Function to insert a node in BST (for testing)
Node* insert(Node* root, int data) {
    if (root == nullptr) {
        return new Node(data);
    }
    if (data < root->data) {
        root->left = insert(root->left, data);
    } else if (data > root->data) {
        root->right = insert(root->right, data);
    }
    return root;
}

// Main function to test the code
int main() {
    Node* root = nullptr;
    
    // Create a sample BST
    //       50
    //      /  \
    //     30   70
    //    / \   / \
    //   20 40 60 80
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 70);
    root = insert(root, 60);
    root = insert(root, 80);

    cout << "Level Order Traversal of BST: ";
    levelOrderTraversal(root);
    cout << endl;

    return 0;
}