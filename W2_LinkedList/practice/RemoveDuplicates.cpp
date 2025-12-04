#include <iostream>
#include <unordered_set>
using namespace std;

struct Node {
    int data;
    Node *next;
    Node(int x) : data(x), next(NULL) {}
};

void removeDuplicateUnsorted(Node *head) {
    if (!head)
        return;

    unordered_set<int> seen;
    Node *current = head;
    Node *prev = NULL;

    while (current != NULL) {
        if (seen.find(current->data) != seen.end()) {
            prev->next = current->next;
            delete current;
        } else {
            seen.insert(current->data);
            prev = current;
        }
        current = prev->next;
    }
}

// Function to create a sample linked list and test the function
Node *createList(int arr[], int n) {
    if (n == 0)
        return NULL;
    Node *head = new Node(arr[0]);
    Node *current = head;
    for (int i = 1; i < n; i++) {
        current->next = new Node(arr[i]);
        current = current->next;
    }
    return head;
}

// Function to print the linked list
void printList(Node *head) {
    Node *temp = head;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

int main() {
    int arr[] = {4, 2, 4, 3, 2, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    Node *head = createList(arr, n);
    cout << "Original List: ";
    printList(head);
    removeDuplicateUnsorted(head);
    cout << "List after removing duplicates: ";
    printList(head);
    return 0;
}