#pragma once
#include <iostream>
#include <string>
using namespace std;

class OrderStack {
private:
    struct Node {
        int data;
        Node* next;
    };
    Node* top;

public:
    OrderStack() {
        top = nullptr;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void push(int orderID) {
        Node* newNode = new Node;
        newNode->data = orderID;
        newNode->next = top;
        top = newNode;
    }

    void pop() {
        if (isEmpty()) {
            cout << "Stack underflow" << endl;
        }
        else {
            Node* temp = top;
            cout << "Popped element = " << top->data << endl;
            top = top->next;
            delete temp;
        }
    }

    int peek() {
        if (isEmpty()) {
            return -1;
        }
        else {
            return top->data;
        }
    }
    int size() {
        int count = 0;
        Node* ptr = top;

        while (ptr != nullptr) {
            count++;
            ptr = ptr->next;
        }

        return count;
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack empty" << endl;
        }
        else {
            Node* ptr = top;
            cout << "Stack elements: ";
            while (ptr != nullptr) {
                cout << ptr->data << " ";
                ptr = ptr->next;
            }
            cout << endl;
        }
    }

    void removeOrder(int targetID) {
        Node* temp_top = nullptr;
        bool found = false;

        while (!isEmpty()) {
            Node* originalNode = top;
            top = top->next;

            if (originalNode->data == targetID) {
                found = true;
                delete originalNode;
                break;
            }
            else {
                originalNode->next = temp_top;
                temp_top = originalNode;
            }
        }
        while (temp_top != nullptr) {
            Node* tempNode = temp_top;
            temp_top = temp_top->next;
            tempNode->next = top;
            top = tempNode;
        }
        if (found) {
            cout << "Order removed successfully" << endl;
        }
        else {
            cout << "Not found" << endl;
        }
    }
    ~OrderStack() {
        while (!isEmpty()) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }
};
