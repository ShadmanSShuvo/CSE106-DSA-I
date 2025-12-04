//#pragma once
#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <iostream>

struct Node
{
    int element;
    Node *next;
    Node *prev;
};

class LinkedList
{
  private:
  public:
    Node *head;
    Node *tail;
    Node *cur;
    int size;
    LinkedList() { init(this); }

    ~LinkedList() { free_list(this); }
    class Iterator
    {
      private:
        Node *node;

      public:
        Iterator(Node *n) : node(n) {}
        int &operator*() { return node->element; }
        Iterator &operator++()
        {
            node = node->next;
            return *this;
        }
        bool operator!=(const Iterator &other) const
        {
            return node != other.node;
        }
    };

    Iterator begin() const { return Iterator(head); }
    Iterator end() const { return Iterator(nullptr); }

    void init(LinkedList *list)
    {
        list->head = nullptr;
        list->cur = nullptr;
        list->tail = nullptr;
        list->size = 0;
    }
    // Copy Constructor
    LinkedList(const LinkedList &other)
    {
        init(this); // Initialize head, tail, cur, size to 0/nullptr
        if(other.head)
        {
            head = new Node(*other.head); // Copy first node
            head->prev = nullptr;         // Ensure prev is set correctly
            Node *current_this = head;
            Node *current_other = other.head->next;
            while(current_other)
            {
                current_this->next = new Node(*current_other);
                current_this->next->prev = current_this; // Set prev pointer
                current_this = current_this->next;
                current_other = current_other->next;
            }
            tail = current_this; // Set tail to the last node
            cur = tail;          // Set cur to tail (consistent with append)
            size = other.size;   // Copy size
        }
    }

    // Copy Assignment Operator
    LinkedList &operator=(const LinkedList &other)
    {
        if(this != &other)
        { // Handle self-assignment
            // 1. Deallocate current resources
            clear(); // Assuming a clear() method exists to deallocate all nodes

            // 2. Deep copy logic (similar to copy constructor)
            if(other.head)
            {
                head = new Node(*other.head);
                Node *current_this = head;
                Node *current_other = other.head->next;
                while(current_other)
                {
                    current_this->next = new Node(*current_other);
                    current_this = current_this->next;
                    current_other = current_other->next;
                }
            }
            else
            {
                head = nullptr;
            }
        }
        return *this;
    }

    // Move Constructor (Rule of Five)
    LinkedList(LinkedList &&other) noexcept : head(other.head)
    {
        other.head = nullptr; // Steal the resource and nullify the source
    }

    // Move Assignment Operator (Rule of Five)
    LinkedList &operator=(LinkedList &&other) noexcept
    {
        if(this == &other)
        {
            return *this;
        }
        // Clear existing resources
        Node *current = head;
        while(current != nullptr)
        {
            Node *nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = other.head;    // Steal the resource
        other.head = nullptr; // Nullify the source
        return *this;
    }

    void free_list(LinkedList *list)
    {
        Node *current = list->head;
        while(current != nullptr)
        {
            Node *temp = current->next;
            delete current;
            current = temp;
        }
        list->head = nullptr;
        list->tail = nullptr;
        list->cur = nullptr;
        list->size = 0;
    }

    

    int delete_cur()
    {
        if(cur == nullptr)
            return -1;

        Node *temp = cur;
        int deleted = temp->element;

        if(head == tail)
        { // single element
            head = tail = cur = nullptr;
        }
        else if(cur == head)
        { // delete head
            head = cur->next;
            head->prev = nullptr;
            cur = head;
        }
        else if(cur == tail)
        { // delete tail
            tail = cur->prev;
            tail->next = nullptr;
            cur = tail;
        }
        else
        { // delete middle
            cur->prev->next = cur->next;
            cur->next->prev = cur->prev;
            cur = cur->next;
        }
        delete temp;
        size--;

        return deleted;
    }

    void append(int item)
    {
        Node *newNode = new Node{item, nullptr, tail};
        if(tail != nullptr)
            tail->next = newNode;
        else
            head = newNode;

        tail = newNode;
        cur = newNode;
        size++;

    }

    int get_size() const { return size; }



    bool is_present(int n) const
    {
        Node *temp = head;
        while(temp != nullptr)
        {
            if(temp->element == n)
                return true;
            temp = temp->next;
        }
        return false;
    }

    void clear()
    {
        free_list(this);
        init(this);
    }

    void delete_item(int item)
    {
        Node *temp = head;
        while(temp != nullptr)
        {
            if(temp->element == item)
            {
                cur = temp;
                delete_cur();
                return;
            }
            temp = temp->next;
        }
        std::cout << item << " not found" << std::endl;
    }

    
};

#endif // LINKED_LIST_H