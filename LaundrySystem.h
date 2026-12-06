#pragma once
#include "BST.h"
#include "Queue.h"
#include "Stack.h"
#include "Validation.h"

OrderBST orders;
QueueManager waiting;
OrderStack completed;
string lastAction = "NONE";
int lastId, deletedPosition;
Order backup{};

void saveAction(string action, int id) {
    freeItems(backup.items);
    backup.items = nullptr;
    lastAction = action;
    lastId = id;
}
void addService() {
    int id = readId("Service ID: ");
    string name = readName("Service name: ");
    double price = readDouble("Price: ");
    if (services.InsertService(id, name, price)) cout << "Service added.\n";
}
void deleteService() {
    int id = readId("Service ID: ");
    cout << (services.DeleteById(id) ? "Service deleted.\n" : "Service not found.\n");
}
void addItems(Order& o) {
    do {
        string type = readName("Garment: ");
        services.DisplayService();
        ServiceNode* s = services.SearchById(readId("Service ID: "));
        while (!s) {
            cout << "Service not found.\n";
            s = services.SearchById(readId("Service ID: "));
        }
        int qty = readId("Quantity: ");
        GarmentNode* n = new GarmentNode{{type, s->data.Id, qty}, nullptr};
        if (!o.items) o.items = n;
        else {
            GarmentNode* p = o.items;
            while (p->next) p = p->next;
            p->next = n;
        }
        o.total += s->data.Price * qty;
        cout << "Total so far: " << o.total << " EGP\n";
    } while (readYesNo("Add another item? (y/n): "));
}
void receiveOrder() {
    if (services.IsEmpty()) { cout << "Add a service first.\n"; return; }
    Order o{};
    o.id = readId("Order ID: ");
    if (orders.getOrder(o.id)) { cout << "Duplicate order ID.\n"; return; }
    o.customerName = readName("Customer name: ");
    addItems(o);
    o.isUrgent = readYesNo("Urgent? (+20 EGP) (y/n): ");
    o.isDelivery = readYesNo("Delivery? (+30 EGP) (y/n): ");
    cout << "Items: " << o.total << " EGP\n";
    if (o.isUrgent) { o.total += URGENT_FEE; cout << "Urgent fee: 20 EGP\n"; }
    if (o.isDelivery) { o.total += DELIVERY_FEE; cout << "Delivery fee: 30 EGP\n"; }
    cout << "Total: " << o.total << " EGP\n";
    orders.insertOrder(o);
    waiting.select(o.isUrgent).enqueue(o.id);
    saveAction("RECEIVE", o.id);
    cout << "Order is waiting.\n";
}
void processNextOrder() {
    Queue& q = waiting.nextQueue();
    if (q.isEmpty()) { cout << "No orders waiting.\n"; return; }
    int id = q.peek();
    q.dequeue();
    completed.push(id);
    orders.getOrder(id)->status = "Done";
    saveAction("PROCESS", id);
    cout << "Order " << id << " is done.\n";
}
void undoLastAction() {
    if (lastAction == "NONE") { cout << "Nothing to undo.\n"; return; }
    Order* o = orders.getOrder(lastId);
    if (lastAction == "RECEIVE") {
        waiting.select(o->isUrgent).removeOrder(lastId);
        orders.deleteOrder(lastId);
    } else if (lastAction == "PROCESS") {
        completed.pop();
        waiting.select(o->isUrgent).restoreOrder(lastId, 0);
        o->status = "Waiting";
    } else if (lastAction == "UPDATE") {
        freeItems(o->items);
        *o = backup;
        backup.items = nullptr;
    } else if (lastAction == "DELETE") {
        orders.insertOrder(backup);
        if (backup.status == "Waiting")
            waiting.select(backup.isUrgent).restoreOrder(lastId, deletedPosition);
        else completed.restoreOrder(lastId, deletedPosition);
        backup.items = nullptr;
    }
    lastAction = "NONE";
    cout << "Last action undone.\n";
}
void searchOrder() {
    Order* o = orders.getOrder(readId("Order ID: "));
    if (o) orders.printOrder(*o);
    else cout << "Order not found.\n";
}
void updateOrder() {
    Order* o = orders.getOrder(readId("Order ID: "));
    if (!o) { cout << "Order not found.\n"; return; }
    saveAction("UPDATE", o->id);
    backup = *o;
    backup.items = copyItems(o->items);
    o->customerName = readName("New customer name: ");
    if (o->status == "Waiting" && !services.IsEmpty() && readYesNo("Add more items? (y/n): "))
        addItems(*o);
    cout << "Order updated. Total: " << o->total << " EGP\n";
}
void deleteOrder() {
    Order* o = orders.getOrder(readId("Order ID: "));
    if (!o) { cout << "Order not found.\n"; return; }
    saveAction("DELETE", o->id);
    backup = *o;
    backup.items = copyItems(o->items);
    if (o->status == "Waiting") deletedPosition = waiting.select(o->isUrgent).removeOrder(o->id);
    else deletedPosition = completed.removeOrder(o->id);
    orders.deleteOrder(o->id);
    cout << "Order deleted.\n";
}
void showAllOrders() {
    cout << "--- Inorder ---\n";
    orders.displayInorder();
    cout << "--- Preorder ---\n";
    orders.displayPreorder();
}
void showCounts() {
    cout << "Waiting orders: " << waiting.totalSize() << '\n';
    if (waiting.totalSize()) cout << "Next order: " << waiting.nextQueue().peek() << '\n';
    cout << "Completed orders: " << completed.size() << '\n';
    if (!completed.isEmpty()) {
        cout << "Last completed: " << completed.peek() << '\n';
        completed.display();
    }
}
