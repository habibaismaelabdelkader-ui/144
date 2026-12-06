#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Service {
    int Id;
    string Name;
    double Price;
};
struct ServiceNode {
    Service data;
    ServiceNode* next;
};
struct Garment {
    string Type;
    int ServiceID;
    int Quantity;
};
struct GarmentNode {
    Garment data;
    GarmentNode* next;
};
struct Order {
    int id;
    string customerName;
    GarmentNode* items = nullptr;
    double total = 0;
    bool isUrgent, isDelivery;
    string status = "Waiting";
};
const double URGENT_FEE = 20, DELIVERY_FEE = 30;
