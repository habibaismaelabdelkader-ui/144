#pragma once
#include "Order.h"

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
