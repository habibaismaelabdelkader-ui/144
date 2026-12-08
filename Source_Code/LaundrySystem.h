#pragma once
#include "BST.h"
#include "Queue.h"
#include "Stack.h"
#include "Validation.h"

OrderBST      orders;
QueueManager  waiting;
OrderStack    completed;

string lastAction = "NONE";
int    lastId = -1;
string oldName;
double oldTotal;
int    oldItemCount;
Order  deletedBackup;

GarmentNode* copyItems(GarmentNode* head) {
    GarmentNode* newHead = nullptr;
    GarmentNode* tail = nullptr;
    while (head != nullptr) {
        GarmentNode* n = new GarmentNode(head->data);
        if (newHead == nullptr) newHead = n;
        else tail->next = n;
        tail = n;
        head = head->next;
    }
    return newHead;
}

int countItems(GarmentNode* head) {
    int count = 0;
    while (head != nullptr) {
        count++;
        head = head->next;
    }
    return count;
}

void saveAction(string action, int id) {
    if (lastAction == "DELETE") {
        freeItems(deletedBackup.items);
    }
    lastAction = action;
    lastId = id;
}

void addService() {
    int id = readId("Service ID: ");
    string name = readName("Service name: ");
    double price = readDouble("Price: ");
    if (services.InsertService(id, name, price))
        cout << "Service added successfully!\n";
}

void deleteService() {
    int id = readInt("Service ID to delete: ");
    if (services.DeleteById(id))
        cout << "Service deleted successfully!\n";
    else
        cout << "Service not found!\n";
}

void addItems(Order* o) {
    do {
        string type = readName("Garment (e.g. Shirt): ");

        services.DisplayService();
        ServiceNode* s = services.SearchById(readInt("Choose service ID: "));
        while (s == nullptr) {
            cout << "Error: Service not found!\n";
            s = services.SearchById(readInt("Choose service ID: "));
        }

        int qty = readInt("Quantity: ");
        while (qty <= 0) {
            cout << "Quantity must be greater than zero!\n";
            qty = readInt("Quantity: ");
        }

        GarmentNode* newNode = new GarmentNode(Garment(type, s->data.Id, s->data.Name, qty));
        if (o->items == nullptr) {
            o->items = newNode;
        }
        else {
            GarmentNode* curr = o->items;
            while (curr->next != nullptr) {
                curr = curr->next;
            }
            curr->next = newNode;
        }

        double price = s->data.Price * qty;
        o->total += price;
        cout << type << " x" << qty << " = " << price
            << " EGP  (Total so far: " << o->total << " EGP)\n";
    } while (readYesNo("Add another item? (y/n): "));
}

void receiveOrder() {
    if (services.IsEmpty()) {
        cout << "No services available! Add a service first.\n";
        return;
    }
    Order o;
    o.id = readId("Order ID: ");
    if (orders.exists(o.id)) {
        cout << "Error: Order ID " << o.id << " already exists!\n";
        return;
    }
    o.customerName = readName("Customer name: ");
    o.items = nullptr;
    o.total = 0;

    addItems(&o);

    double itemsTotal = o.total;

    o.isUrgent = readYesNo("Urgent? (+" + to_string((int)URGENT_FEE) + " EGP) (y/n): ");
    if (o.isUrgent) {
        o.total += URGENT_FEE;
    }

    o.isDelivery = readYesNo("Delivery? (+" + to_string((int)DELIVERY_FEE) + " EGP) (y/n): ");
    if (o.isDelivery) {
        o.total += DELIVERY_FEE;
    }

    o.status = "Waiting";

    cout << "\n--- Bill ---\n";
    cout << "Items:        " << itemsTotal << " EGP\n";
    if (o.isUrgent)   cout << "Urgent fee:   " << URGENT_FEE << " EGP\n";
    if (o.isDelivery) cout << "Delivery fee: " << DELIVERY_FEE << " EGP\n";
    cout << "Total:        " << o.total << " EGP\n\n";

    orders.insertOrder(o);
    waiting.receiveOrder(o.id, o.isUrgent);
    saveAction("RECEIVE", o.id);
    cout << "Order " << o.id << " is now waiting. Total price: "
        << o.total << " EGP\n";
}

void processNextOrder() {
    int id = waiting.processNextOrder();
    if (id == -1) {
        cout << "No orders waiting.\n";
        return;
    }
    completed.push(id);
    orders.setStatus(id, "Done");
    saveAction("PROCESS", id);
    cout << "Order " << id << " is done.\n";
}

void undoLastAction() {
    if (lastAction == "NONE") {
        cout << "Nothing to undo.\n";
        return;
    }

    if (lastAction == "RECEIVE") {
        waiting.removeOrder(lastId);
        orders.deleteOrder(lastId);
        cout << "Undo: order " << lastId << " was not received.\n";
    }
    else if (lastAction == "PROCESS") {
        completed.pop();
        waiting.receiveOrder(lastId, orders.isUrgent(lastId));
        orders.setStatus(lastId, "Waiting");
        cout << "Undo: order " << lastId << " returned to the waiting queue.\n";
    }
    else if (lastAction == "UPDATE") {
        Order* o = orders.getOrder(lastId);
        o->customerName = oldName;
        o->total = oldTotal;
        GarmentNode* curr = o->items;
        for (int i = 1; i < oldItemCount; i++) {
            curr = curr->next;
        }
        freeItems(curr->next);
        curr->next = nullptr;
        cout << "Undo: order " << lastId << " restored to its old data.\n";
    }
    else if (lastAction == "DELETE") {
        orders.insertOrder(deletedBackup);
        if (deletedBackup.status == "Waiting") {
            waiting.receiveOrder(deletedBackup.id, deletedBackup.isUrgent);
        }
        else {
            completed.push(deletedBackup.id);
        }
        cout << "Undo: order " << lastId << " restored.\n";
    }

    lastAction = "NONE";
}

void searchOrder() {
    int id = readInt("Order ID: ");
    orders.searchOrder(id);
}

void updateOrder() {
    int id = readInt("Order ID to update: ");
    if (!orders.exists(id)) {
        cout << "Order not found!\n";
        return;
    }
    string name = readName("New customer name: ");
    Order* o = orders.getOrder(id);
    string nameBefore = o->customerName;
    double totalBefore = o->total;
    int countBefore = countItems(o->items);

    orders.updateOrder(id, name);
    if (!services.IsEmpty() && readYesNo("Add more items to this order? (y/n): ")) {
        addItems(o);
        cout << "New total: " << o->total << " EGP\n";
    }

    saveAction("UPDATE", id);
    oldName = nameBefore;
    oldTotal = totalBefore;
    oldItemCount = countBefore;
}

void deleteOrder() {
    int id = readInt("Order ID to delete: ");
    Order* o = orders.getOrder(id);
    if (o == nullptr) {
        cout << "Order not found!\n";
        return;
    }
    Order backup = *o;
    backup.items = copyItems(o->items);

    orders.deleteOrder(id);
    saveAction("DELETE", id);
    deletedBackup = backup;

    if (waiting.removeOrder(id)) {
        cout << "Order removed from waiting queue.\n";
    }
    else {
        completed.removeOrder(id);
    }
}

void showAllOrders() {
    orders.displayInorder();
    orders.displayPreorder();
}

void showCounts() {
    if (waiting.isEmpty()) {
        cout << "Waiting queue is empty.\n";
    }
    else {
        cout << "Orders in waiting queue: " << waiting.totalSize() << endl;
        cout << "Next order to process: " << waiting.nextOrder() << endl;
    }

    if (completed.isEmpty()) {
        cout << "Completed stack is empty.\n";
    }
    else {
        cout << "Completed orders (stack): " << completed.size() << endl;
        cout << "Last completed order: " << completed.peek() << endl;
        completed.display();
    }

    if (orders.isEmpty()) {
        cout << "No orders in the system.\n";
    }
}
