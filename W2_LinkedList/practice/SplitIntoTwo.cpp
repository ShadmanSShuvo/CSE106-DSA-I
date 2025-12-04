#include <iostream>

class Node {
  public:
    int data;
    Node *next;
    Node(int value) : data(value), next(nullptr) {}
};

void splitList(Node *head, Node *&first, Node *&second) {
    if (head == nullptr || head->next == nullptr) {
        first = head;
        second = nullptr;
        return;
    }

    Node *slow = head;
    Node *fast = head->next;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }

    first = head;
    second = slow->next;
    slow->next = nullptr;
}

// Utility function to print the linked list
void printList(Node *head) {
    Node *temp = head;
    while (temp != nullptr) {
        std::cout << temp->data << " ";
        temp = temp->next;
    }
    std::cout << std::endl;
}

// Main function to test the split
int main() {
    // Creating a sample linked list: 1->2->3->4->5
    Node *head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);

    Node *firstHalf = nullptr;
    Node *secondHalf = nullptr;

    std::cout << "Original List: ";
    printList(head);

    splitList(head, firstHalf, secondHalf);

    std::cout << "First Half: ";
    printList(firstHalf);

    std::cout << "Second Half: ";
    printList(secondHalf);

    // Free memory (optional but good practice)
    while (firstHalf != nullptr) {
        Node *temp = firstHalf;
        firstHalf = firstHalf->next;
        delete temp;
    }
    while (secondHalf != nullptr) {
        Node *temp = secondHalf;
        secondHalf = secondHalf->next;
        delete temp;
    }

    return 0;
}