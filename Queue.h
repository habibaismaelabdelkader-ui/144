#pragma once
#include "Models.h"

struct QueueNode {
    int id;
    QueueNode* next;
};
class Queue {
    QueueNode *front = nullptr, *rear = nullptr;
    int count = 0;
public:
    bool isEmpty() { return front == nullptr; }
    int size() { return count; }
    int peek() { return front ? front->id : -1; }
    void enqueue(int id) {
        QueueNode* n = new QueueNode{id, nullptr};
        if (rear) rear->next = n;
        else front = n;
        rear = n;
        count++;
    }
    void dequeue() {
        if (!front) return;
        QueueNode* temp = front;
        front = front->next;
        delete temp;
        if (!front) rear = nullptr;
        count--;
    }
    int removeOrder(int id) {
        QueueNode* p = front;
        QueueNode* prev = nullptr;
        int pos = 0;
        while (p && p->id != id) {
            prev = p;
            p = p->next;
            pos++;
        }
        if (!p) return -1;
        if (prev) prev->next = p->next;
        else front = p->next;
        if (p == rear) rear = prev;
        delete p;
        count--;
        return pos;
    }
    void restoreOrder(int id, int pos) {
        if (pos >= count) { enqueue(id); return; }
        QueueNode* n = new QueueNode{id, nullptr};
        if (pos <= 0) {
            n->next = front;
            front = n;
        } else {
            QueueNode* p = front;
            for (int i = 1; i < pos; i++) p = p->next;
            n->next = p->next;
            p->next = n;
        }
        count++;
    }
    ~Queue() { while (!isEmpty()) dequeue(); }
};
class QueueManager {
    Queue urgent, normal;
public:
    Queue& select(bool priority) { return priority ? urgent : normal; }
    Queue& nextQueue() { return urgent.isEmpty() ? normal : urgent; }
    int totalSize() { return urgent.size() + normal.size(); }
};
