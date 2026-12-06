#pragma once
#include "Models.h"

class OrderStack {
    struct Node { int id; Node* next; };
    Node* top = nullptr;
public:
    bool isEmpty() { return top == nullptr; }
    int peek() { return top ? top->id : -1; }
    void push(int id) { top = new Node{id, top}; }
    void pop() {
        if (!top) return;
        Node* temp = top;
        top = top->next;
        delete temp;
    }
    int size() {
        int count = 0;
        for (Node* p = top; p; p = p->next) count++;
        return count;
    }
    void display() {
        for (Node* p = top; p; p = p->next) cout << p->id << ' ';
        cout << '\n';
    }
    int removeOrder(int id) {
        Node* p = top;
        Node* prev = nullptr;
        int pos = 0;
        while (p && p->id != id) {
            prev = p;
            p = p->next;
            pos++;
        }
        if (!p) return -1;
        if (prev) prev->next = p->next;
        else top = p->next;
        delete p;
        return pos;
    }
    void restoreOrder(int id, int pos) {
        if (pos <= 0 || !top) { push(id); return; }
        Node* p = top;
        for (int i = 1; i < pos && p->next; i++) p = p->next;
        p->next = new Node{id, p->next};
    }
    ~OrderStack() { while (!isEmpty()) pop(); }
};
