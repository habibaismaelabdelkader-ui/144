#pragma once
#include "Models.h"

class LaundrySystem {
    ServiceNode* head = nullptr;
public:
    bool IsEmpty() { return head == nullptr; }
    ServiceNode* SearchById(int id) {
        for (ServiceNode* p = head; p; p = p->next)
            if (p->data.Id == id) return p;
        return nullptr;
    }
    bool InsertService(int id, string name, double price) {
        if (SearchById(id) || price < 0) {
            cout << "Invalid service ID or price.\n";
            return false;
        }
        ServiceNode* n = new ServiceNode{{id, name, price}, nullptr};
        if (!head) head = n;
        else {
            ServiceNode* p = head;
            while (p->next) p = p->next;
            p->next = n;
        }
        return true;
    }
    bool DeleteById(int id) {
        ServiceNode* p = head;
        ServiceNode* prev = nullptr;
        while (p && p->data.Id != id) {
            prev = p;
            p = p->next;
        }
        if (!p) return false;
        if (prev) prev->next = p->next;
        else head = p->next;
        delete p;
        return true;
    }
    void DisplayService() {
        if (!head) cout << "No services available.\n";
        for (ServiceNode* p = head; p; p = p->next)
            cout << "ID: " << p->data.Id << " | Name: " << p->data.Name
                 << " | Price: " << p->data.Price << " EGP\n";
    }
    void SortByPrice() {
        bool swapped;
        do {
            swapped = false;
            for (ServiceNode* p = head; p && p->next; p = p->next) {
                if (p->data.Price > p->next->data.Price) {
                    Service temp = p->data;
                    p->data = p->next->data;
                    p->next->data = temp;
                    swapped = true;
                }
            }
        } while (swapped);
    }
    ~LaundrySystem() {
        while (head) DeleteById(head->data.Id);
    }
};
LaundrySystem services;

void freeItems(GarmentNode* head) {
    while (head) {
        GarmentNode* temp = head;
        head = head->next;
        delete temp;
    }
}
GarmentNode* copyItems(GarmentNode* head) {
    GarmentNode* first = nullptr;
    GarmentNode* tail = nullptr;
    for (; head; head = head->next) {
        GarmentNode* n = new GarmentNode{head->data, nullptr};
        if (tail) tail->next = n;
        else first = n;
        tail = n;
    }
    return first;
}
void printItems(GarmentNode* head) {
    for (; head; head = head->next) {
        ServiceNode* s = services.SearchById(head->data.ServiceID);
        cout << "  " << head->data.Type << " x" << head->data.Quantity
             << " | " << (s ? s->data.Name : "Unknown service") << '\n';
    }
}
