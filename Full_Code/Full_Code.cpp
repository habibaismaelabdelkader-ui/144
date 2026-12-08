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

struct BSTNode {
    Order data;

    BSTNode* left;
    BSTNode* right;
};

class OrderBST {
private:
    BSTNode* root;

    BSTNode* insert(BSTNode* node, Order order) {
        if (node == nullptr) {
            BSTNode* newNode = new BSTNode;

            newNode->data = order;
            newNode->left = nullptr;
            newNode->right = nullptr;

            return newNode;
        }

        if (order.id < node->data.id) {
            node->left = insert(node->left, order);
        }
        else if (order.id > node->data.id) {
            node->right = insert(node->right, order);
        }

        return node;
    }

    BSTNode* search(BSTNode* node, int id) {
        if (node == nullptr || node->data.id == id) {
            return node;
        }

        if (id < node->data.id) {
            return search(node->left, id);
        }

        return search(node->right, id);
    }

    BSTNode* findMin(BSTNode* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    BSTNode* remove(BSTNode* node, int id) {
        if (node == nullptr) {
            return nullptr;
        }

        if (id < node->data.id) {
            node->left = remove(node->left, id);
        }
        else if (id > node->data.id) {
            node->right = remove(node->right, id);
        }
        else {
            if (node->left == nullptr) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* successor = findMin(node->right);
            node->data = successor->data;
            node->right = remove(node->right, successor->data.id);
        }

        return node;
    }

    void printOrder(Order o) {
        cout << "ID: " << o.id
            << " | Customer: " << o.customerName
            << " | " << (o.isUrgent ? "URGENT" : "Normal")
            << " | " << (o.isDelivery ? "Delivery" : "Pickup")
            << " | " << o.status
            << " | Total: " << o.total << " EGP" << endl;
        printItems(o.items);
    }

    void inorder(BSTNode* node) {
        if (node == nullptr) return;
        inorder(node->left);
        printOrder(node->data);
        inorder(node->right);
    }

    void preorder(BSTNode* node) {
        if (node == nullptr) return;
        printOrder(node->data);
        preorder(node->left);
        preorder(node->right);
    }

    void destroy(BSTNode* node) {
        if (node == nullptr) {
            return;
        }

        destroy(node->left);
        destroy(node->right);

        freeItems(node->data.items);
        delete node;
    }

public:
    OrderBST() {
        root = nullptr;
    }

    bool isEmpty() {
        return root == nullptr;
    }

    void setStatus(int id, string newStatus) {
        BSTNode* result = search(root, id);
        if (result != nullptr) {
            result->data.status = newStatus;
        }
    }

    bool isUrgent(int id) {
        BSTNode* result = search(root, id);
        return result != nullptr && result->data.isUrgent;
    }

    bool exists(int id) {
        return search(root, id) != nullptr;
    }

    bool insertOrder(Order order) {
        if (exists(order.id)) {
            cout << "Error: Order ID " << order.id << " already exists!\n";
            return false;
        }
        root = insert(root, order);
        cout << "Order added to BST successfully!\n";
        return true;
    }

    void searchOrder(int id) {
        BSTNode* result = search(root, id);

        if (result == nullptr) {
            cout << "Order not found!\n";
            return;
        }

        cout << "\n--- Order Found ---\n";

        cout << "Order ID: " << result->data.id << endl;
        cout << "Customer: " << result->data.customerName << endl;
        cout << "Items:" << endl;
        printItems(result->data.items);
        cout << "Total: " << result->data.total << " EGP" << endl;
        cout << "Priority: " << (result->data.isUrgent ? "URGENT (+" : "Normal");
        if (result->data.isUrgent) cout << URGENT_FEE << " EGP)";
        cout << endl;
        cout << "Delivery: " << (result->data.isDelivery ? "Yes (+" : "No, customer pickup");
        if (result->data.isDelivery) cout << DELIVERY_FEE << " EGP)";
        cout << endl;
        cout << "Status: " << result->data.status << endl;
    }

    Order* getOrder(int id) {
        BSTNode* result = search(root, id);
        if (result == nullptr) return nullptr;
        return &result->data;
    }

    bool updateOrder(int id, string newName) {
        BSTNode* result = search(root, id);

        if (result == nullptr) {
            cout << "Order not found!\n";
            return false;
        }

        result->data.customerName = newName;
        cout << "Order updated successfully!\n";
        return true;
    }

    bool deleteOrder(int id) {
        if (!exists(id)) {
            cout << "Order not found!\n";
            return false;
        }
        BSTNode* node = search(root, id);
        freeItems(node->data.items);
        root = remove(root, id);
        cout << "Order deleted successfully!\n";
        return true;
    }

    void displayInorder() {
        if (isEmpty()) {
            cout << "No orders.\n";
            return;
        }
        cout << "\n--- Orders (Inorder: sorted by ID) ---\n";
        inorder(root);
    }

    void displayPreorder() {
        if (isEmpty()) {
            cout << "No orders.\n";
            return;
        }
        cout << "\n--- Orders (Preorder) ---\n";
        preorder(root);
    }

    ~OrderBST() {
        destroy(root);
    }
};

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

int readInt(string msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x && cin.peek() == '\n') {
            cin.ignore(1000, '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cout << "Invalid input! Please enter a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

int readId(string msg) {
    int x = readInt(msg);
    while (x <= 0) {
        cout << "ID must be a positive number!\n";
        x = readInt(msg);
    }
    return x;
}

double readDouble(string msg) {
    double x;
    while (true) {
        cout << msg;
        if (cin >> x && cin.peek() == '\n') {
            cin.ignore(1000, '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cout << "Invalid input! Please enter a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string readText(string msg) {
    string s;
    while (true) {
        cout << msg;
        getline(cin, s);
        if (cin.eof()) exit(0);
        if (!s.empty()) return s;
        cout << "Input can't be empty!\n";
    }
}

string readName(string msg) {
    while (true) {
        string s = readText(msg);
        bool valid = false;
        for (char c : s) {
            if (isalpha((unsigned char)c)) {
                valid = true;
            }
            else if (c != ' ') {
                valid = false;
                break;
            }
        }
        if (valid) return s;
        cout << "Invalid name! Use letters only.\n";
    }
}

bool readYesNo(string msg) {
    while (true) {
        string s = readText(msg);
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
        cout << "Please enter y or n.\n";
    }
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

int main() {
    services.InsertService(1, "Wash", 15);
    services.InsertService(2, "Dry Clean", 40);
    services.InsertService(3, "Iron", 10);

    int choice;
    do {
        cout << "\n===== Laundry Service Order Manager =====\n";
        cout << " 1. Add Service\n";
        cout << " 2. Delete Service\n";
        cout << " 3. Show Services\n";
        cout << " 4. Receive New Order\n";
        cout << " 5. Process Next Order\n";
        cout << " 6. Undo Last Action\n";
        cout << " 7. Search Order by ID\n";
        cout << " 8. Update Order\n";
        cout << " 9. Delete Order\n";
        cout << "10. Show All Orders\n";
        cout << "11. Show Counts\n";
        cout << "12. Sort Services by Price\n";
        cout << " 0. Exit\n";
        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:  addService();          break;
        case 2:  deleteService();       break;
        case 3:  services.DisplayService(); break;
        case 4:  receiveOrder();        break;
        case 5:  processNextOrder();    break;
        case 6:  undoLastAction();      break;
        case 7:  searchOrder();         break;
        case 8:  updateOrder();         break;
        case 9:  deleteOrder();         break;
        case 10: showAllOrders();       break;
        case 11: showCounts();          break;
        case 12: services.SortByPrice(); services.DisplayService(); break;
        case 0:  cout << "Goodbye!\n";  break;
        default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    if (lastAction == "DELETE") {
        freeItems(deletedBackup.items);
    }

    return 0;
}
