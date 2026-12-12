#pragma once
#include <iostream>
#include <string>
using namespace std;

struct QueueNode {
    int orderID;
    QueueNode* next;
    QueueNode(int id) {
        orderID = id;
        next = nullptr;
    }
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;
public:
    Queue() {
        front = nullptr;
        rear = nullptr;
        count = 0;
    }
    bool isEmpty() {
        return count == 0;
    }
    void enqueue(int orderID) {
        if (isEmpty()) {
            front = new QueueNode(orderID);
            rear = front;
            count++;
        }
        else {
            QueueNode* newptr = new QueueNode(orderID);
            rear->next = newptr;
            rear = newptr;
            count++;
        }
    }
    void dequeue() {
        if (isEmpty()) {
            return;
        }
        else {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
            count--;
            if (front == nullptr)
                rear = nullptr;
        }
    }
    int peek() {
        if (isEmpty())
            return -1;
        return front->orderID;
    }

    int size() {
        return count;
    }
    bool removeOrder(int orderID) {
        bool found = false;
        int n = count;
        for (int i = 0; i < n; i++) {
            int id = peek();
            dequeue();
            if (id == orderID && !found) {
                found = true;
            }
            else {
                enqueue(id);
            }
        }
        return found;
    }
    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }
};
class QueueManager {
private:
    Queue urgentQueue;
    Queue normalQueue;
public:
    void receiveOrder(int orderID, bool isUrgent) {
        if (isUrgent) {
            urgentQueue.enqueue(orderID);
        }
        else {
            normalQueue.enqueue(orderID);
        }
    }
    int processNextOrder() {
        if (!urgentQueue.isEmpty()) {
            int orderID = urgentQueue.peek();
            urgentQueue.dequeue();
            return orderID;
        }
        else if (!normalQueue.isEmpty()) {
            int orderID = normalQueue.peek();
            normalQueue.dequeue();
            return orderID;
        }
        return -1;
    }
    bool isEmpty() {
        return urgentQueue.isEmpty() && normalQueue.isEmpty();
    }
    int totalSize() {
        return urgentQueue.size() + normalQueue.size();
    }
    int nextOrder() {
        if (!urgentQueue.isEmpty()) return urgentQueue.peek();
        if (!normalQueue.isEmpty()) return normalQueue.peek();
        return -1;
    }
    bool removeOrder(int orderID) {
        if (urgentQueue.removeOrder(orderID)) return true;
        return normalQueue.removeOrder(orderID);
    }
};
