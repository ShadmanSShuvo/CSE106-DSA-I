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

// Function to print the queue contents
void printQueue(queue<Node*> q) {
    cout << "[ ";
    while (!q.empty()) {
        cout << q.front()->data << " ";
        q.pop();
    }
    cout << "]";
}

// Function to perform level order traversal with queue visualization
void levelOrderTraversal(Node* root) {
    if (root == nullptr) {
        cout << "Tree is empty" << endl;
        return;
    }

    // Create a queue to hold nodes
    queue<Node*> q;
    q.push(root);
    int iteration = 1;

    cout << "Level Order Traversal with Queue Visualization:\n";
    while (!q.empty()) {
        cout << "Iteration " << iteration << ":\n";
        cout << "  Current Queue: ";
        printQueue(q);
        cout << endl;

        Node* current = q.front();
        q.pop();
        
        // Print current node's data
        cout << "  Processing Node: " << current->data << endl;

        // Push left child to queue
        if (current->left != nullptr)
            q.push(current->left);
            
        // Push right child to queue
        if (current->right != nullptr)
            q.push(current->right);

        cout << "  Updated Queue: ";
        printQueue(q);
        cout << "\n" << endl;
        iteration++;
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

    levelOrderTraversal(root);

    return 0;
}