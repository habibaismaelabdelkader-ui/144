#pragma once
#include "LinkedList.h"

const double URGENT_FEE = 20;
const double DELIVERY_FEE = 30;

struct Order {
    int id;
    string customerName;
    GarmentNode* items;
    double total;
    bool isUrgent;
    bool isDelivery;
    string status;
};

void freeItems(GarmentNode* head) {
    while (head != nullptr) {
        GarmentNode* temp = head;
        head = head->next;
        delete temp;
    }
}

void printItems(GarmentNode* head) {
    while (head != nullptr) {
        cout << "      - " << head->data.Type
            << " x" << head->data.Quantity
            << " | " << head->data.ServiceName << endl;
        head = head->next;
    }
}
