#include <iostream>

class Node {
  public:
    int data;
    Node *next;
    Node(int value) : data(value), next(nullptr) {}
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

    // Calculate length to determine split points
    int length = 0;
    Node *temp = head;
    while (temp != nullptr) {
        length++;
        temp = temp->next;
    }

    Node *slow = head;
    Node *mid = head;

    // Move slow to the 3rd node (for first part end)
    for (int i = 0; i < 2 && slow != nullptr; i++) {
        slow = slow->next;
    }
    // Move mid to the 5th node (for second part end)
    for (int i = 0; i < 4 && mid != nullptr; i++) {
        mid = mid->next;
    }

    // Split the list
    first = head;
    if (slow != nullptr) {
        second = slow->next;
        slow->next = nullptr;
    } else {
        second = nullptr;
    }
    if (mid != nullptr) {
        third = mid->next;
        mid->next = nullptr;
    } else {
        third = nullptr;
    }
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
    // Creating a sample linked list: 1->2->3->4->5->6
    Node *head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);
    head->next->next->next->next->next = new Node(6);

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

    // Free memory
    while (firstPart != nullptr) {
        Node *temp = firstPart;
        firstPart = firstPart->next;
        delete temp;
    }
    while (secondPart != nullptr) {
        Node *temp = secondPart;
        secondPart = secondPart->next;
        delete temp;
    }
    while (thirdPart != nullptr) {
        Node *temp = thirdPart;
        thirdPart = thirdPart->next;
        delete temp;
    }

    return 0;
}