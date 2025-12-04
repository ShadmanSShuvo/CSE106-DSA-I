#include <iostream>

using namespace std;

struct Node {
    int data;
    Node *next;
    Node(int x) : data(x), next(NULL) {}
};

void splitListIntoThree(Node *head, Node *&first, Node *&second, Node *&third) {
    if (head == nullptr) {
        first = second = third = nullptr;
        return;
    }
    if (head->next == nullptr) {
        first = head;
        second = third = nullptr;
        return;
    }
    if (head->next->next == nullptr) {
        first = head;
        second = head->next;
        third = nullptr;
        return;
    }

    Node *slow = head;
    Node *mid = head;
    Node *fast = head;

    // Move fast three steps, mid two steps, slow one step
    while (fast != nullptr && fast->next != nullptr &&
           fast->next->next != nullptr && fast->next->next->next != nullptr) {
        slow = slow->next;
        mid = mid->next->next;
        fast = fast->next->next->next;
    }


    first = head;
    second = slow->next;
    third = mid->next->next;
    mid->next->next = nullptr;
    slow->next = nullptr;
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
    int n = 24;
    int arr[n];
    for (int i = 0; i < n; i++)
        arr[i] = i + 1;

    
    Node *head = createList(arr, n);

    Node *firstPart = nullptr;
    Node *secondPart = nullptr;
    Node *thirdPart = nullptr;

    std::cout << "Original List: ";
    printList(head);

    splitListIntoThree(head, firstPart, secondPart, thirdPart);

    std::cout << "First Part: ";
    printList(firstPart);

    std::cout << "Second Part: ";
    printList(secondPart);

    std::cout << "Third Part: ";
    printList(thirdPart);
    return 0;
}