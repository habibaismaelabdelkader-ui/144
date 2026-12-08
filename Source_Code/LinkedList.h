#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Service {
    int Id;
    string Name;
    double Price;

    Service(int ServiceID = 0, string ServiceName = "", double ServicePrice = 0) {
        Id = ServiceID;
        Name = ServiceName;
        Price = ServicePrice;
    }
};
struct ServiceNode {
    Service data;
    ServiceNode* next;
    ServiceNode(const Service& S) {
        data = S;
        next = nullptr;
    }
};
struct Garment {
    string Type;
    int ServiceID;
    string ServiceName;
    int Quantity;

    Garment(string Gtype = "", int Id = 0, string SName = "", int Qty = 0) {
        Type = Gtype;
        ServiceID = Id;
        ServiceName = SName;
        Quantity = Qty;
    }
};
struct GarmentNode {
    Garment data;
    GarmentNode* next;
    GarmentNode(Garment g) {
        data = g;
        next = nullptr;
    }
};
class LaundrySystem {
private:
    ServiceNode* ServiceHead;
public:
    LaundrySystem() {
        ServiceHead = nullptr;
    }
    ~LaundrySystem() {
        while (ServiceHead != nullptr) {
            ServiceNode* temp = ServiceHead;
            ServiceHead = ServiceHead->next;
            delete temp;
        }
    }

    ServiceNode* SearchById(int Id) {
        ServiceNode* Curr = ServiceHead;
        while (Curr != nullptr) {
            if (Curr->data.Id == Id) {
                return Curr;
            }
            Curr = Curr->next;
        }
        return nullptr;
    }
    bool IsEmpty() {
        return ServiceHead == nullptr;
    }
    bool HasServiceId(int Id) {
        return SearchById(Id) != nullptr;
    }

    bool InsertService(int Id, string Name, double Price) {
        if (HasServiceId(Id)) {
            cout << "Error: service ID " << Id << " already exists\n";
            return false;
        }
        if (Price < 0) {
            cout << "Error: price can't be negative\n";
            return false;
        }
        ServiceNode* newNode = new ServiceNode(Service(Id, Name, Price));
        if (ServiceHead == nullptr) {
            ServiceHead = newNode;
            return true;
        }
        else {
            ServiceNode* Curr = ServiceHead;
            while (Curr->next != nullptr) {
                Curr = Curr->next;
            }
            Curr->next = newNode;
            return true;
        }
    }
    bool DeleteById(int TargetId) {
        if (ServiceHead == nullptr) {
            return false;
        }
        if (ServiceHead->data.Id == TargetId) {
            ServiceNode* Temp = ServiceHead;
            ServiceHead = ServiceHead->next;
            delete Temp;
            return true;
        }
        ServiceNode* Prev = ServiceHead;
        ServiceNode* Curr = ServiceHead->next;
        while (Curr != nullptr && Curr->data.Id != TargetId) {
            Prev = Curr;
            Curr = Curr->next;
        }
        if (Curr == nullptr) {
            return false;
        }
        Prev->next = Curr->next;
        delete Curr;
        return true;
    }

    void DisplayService() {
        if (ServiceHead == nullptr) {
            cout << "No services available\n";
            return;
        }
        ServiceNode* Curr = ServiceHead;
        cout << "--- Available Services ---\n";
        while (Curr != nullptr) {
            cout << "ID : " << Curr->data.Id
                << "  | Name : " << Curr->data.Name
                << "  | Price : " << Curr->data.Price << endl;
            Curr = Curr->next;
        }
    }

    void SortByPrice() {
        if (ServiceHead == nullptr) {
            cout << "No services available\n";
            return;
        }
        bool swapped;
        do {
            swapped = false;
            ServiceNode* Curr = ServiceHead;
            while (Curr->next != nullptr) {
                if (Curr->data.Price > Curr->next->data.Price) {
                    Service Temp = Curr->data;
                    Curr->data = Curr->next->data;
                    Curr->next->data = Temp;
                    swapped = true;
                }
                Curr = Curr->next;
            }
        } while (swapped);
        cout << "Services sorted by price.\n";
    }
};

LaundrySystem services;
