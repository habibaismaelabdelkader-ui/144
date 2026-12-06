#pragma once
#include "LinkedList.h"

struct BSTNode {
    Order data;
    BSTNode *left, *right;
};
class OrderBST {
    BSTNode* root = nullptr;
    BSTNode* insert(BSTNode* p, const Order& o) {
        if (!p) return new BSTNode{o, nullptr, nullptr};
        if (o.id < p->data.id) p->left = insert(p->left, o);
        else p->right = insert(p->right, o);
        return p;
    }
    BSTNode* remove(BSTNode* p, int id) {
        if (!p) return nullptr;
        if (id < p->data.id) p->left = remove(p->left, id);
        else if (id > p->data.id) p->right = remove(p->right, id);
        else {
            if (!p->left || !p->right) {
                BSTNode* child = p->left ? p->left : p->right;
                delete p;
                return child;
            }
            BSTNode* next = p->right;
            while (next->left) next = next->left;
            p->data = next->data;
            p->right = remove(p->right, next->data.id);
        }
        return p;
    }
    void inorder(BSTNode* p) {
        if (!p) return;
        inorder(p->left);
        printOrder(p->data);
        inorder(p->right);
    }
    void preorder(BSTNode* p) {
        if (!p) return;
        printOrder(p->data);
        preorder(p->left);
        preorder(p->right);
    }
    void destroy(BSTNode* p) {
        if (!p) return;
        destroy(p->left);
        destroy(p->right);
        freeItems(p->data.items);
        delete p;
    }
public:
    bool isEmpty() { return root == nullptr; }
    Order* getOrder(int id) {
        BSTNode* p = root;
        while (p && p->data.id != id)
            p = id < p->data.id ? p->left : p->right;
        return p ? &p->data : nullptr;
    }
    bool insertOrder(const Order& o) {
        if (getOrder(o.id)) return false;
        root = insert(root, o);
        return true;
    }
    bool deleteOrder(int id) {
        Order* o = getOrder(id);
        if (!o) return false;
        freeItems(o->items);
        root = remove(root, id);
        return true;
    }
    void printOrder(const Order& o) {
        cout << "ID: " << o.id << " | Customer: " << o.customerName
             << " | " << (o.isUrgent ? "URGENT" : "Normal")
             << " | " << (o.isDelivery ? "Delivery" : "Pickup")
             << " | " << o.status << " | Total: " << o.total << " EGP\n";
        printItems(o.items);
    }
    void displayInorder() {
        if (isEmpty()) cout << "No orders.\n";
        else inorder(root);
    }
    void displayPreorder() {
        if (isEmpty()) cout << "No orders.\n";
        else preorder(root);
    }
    ~OrderBST() { destroy(root); }
};
