#pragma once
#include <iostream>

class RB {
    friend struct Access;
private:
    class Node {
    public:
        int value;
        bool red;
        Node* left;
        Node* right;
        Node* parent;
        Node(int val) : value(val), red(true), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node* root;
    Node* nil;

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nil) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil){
             root = y;
        }
        else if (x == x->parent->left){
            x->parent->left = y;
        }
        else{
             x->parent->right = y;
        }
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != nil){
             x->right->parent = y;
        }
        x->parent = y->parent;
        if (y->parent == nil){
            root = x;
        }
        else if (y == y->parent->left){
             y->parent->left = x;
        }
        else{
             y->parent->right = x;
        }
        x->right = y;
        y->parent = x;
    }

    void fixInsert(Node* node) {
        while (node->parent->red) {
            Node* parent = node->parent;
            Node* grand = parent->parent;
            if (parent == grand->left) {
                Node* uncle = grand->right;
                if (uncle->red) {
                    parent->red = false;
                    uncle->red = false;
                    grand->red = true;
                    node = grand;
                } else {
                    if (node == parent->right) {
                        node = parent;
                        leftRotate(node);
                    }
                    node->parent->red = false;
                    node->parent->parent->red = true;
                    rightRotate(node->parent->parent);
                }
            } else {
                Node* uncle = grand->left;
                if (uncle->red) {
                    parent->red = false;
                    uncle->red = false;
                    grand->red = true;
                    node = grand;
                } else {
                    if (node == parent->left) {
                        node = parent;
                        rightRotate(node);
                    }
                    node->parent->red = false;
                    node->parent->parent->red = true;
                    leftRotate(node->parent->parent);
                }
            }
        }
        root->red = false;
    }

    void replace(Node* a, Node* b) {
        if (a->parent == nil){
             root = b;
        }
        else if (a == a->parent->left){
             a->parent->left = b;
        }
        else{
             a->parent->right = b;
        }
        b->parent = a->parent;
    }

    void fixRemove(Node* node) {
        while (node != root && !node->red) {
            if (node == node->parent->left) {
                Node* brother = node->parent->right;
                if (brother->red) {
                    brother->red = false;
                    node->parent->red = true;
                    leftRotate(node->parent);
                    brother = node->parent->right;
                }
                if (!brother->left->red and !brother->right->red) {
                    if (brother != nil) brother->red = true;
                    node = node->parent;
                } else {
                    if (!brother->right->red) {
                        brother->left->red = false;
                        brother->red = true;
                        rightRotate(brother);
                        brother = node->parent->right;
                    }
                    brother->red = node->parent->red;
                    node->parent->red = false;
                    brother->right->red = false;
                    leftRotate(node->parent);
                    node = root;
                }
            } else {
                Node* brother = node->parent->left;
                if (brother->red) {
                    brother->red = false;
                    node->parent->red = true;
                    rightRotate(node->parent);
                    brother = node->parent->left;
                }
                if (!brother->left->red && !brother->right->red) {
                    if (brother != nil)
                        brother->red = true;
                    node = node->parent;
                } else {
                    if (!brother->left->red) {
                        brother->right->red = false;
                        brother->red = true;
                        leftRotate(brother);
                        brother = node->parent->left;
                    }
                    brother->red = node->parent->red;
                    node->parent->red = false;
                    brother->left->red = false;
                    rightRotate(node->parent);
                    node = root;
                }
            }
        }
        node->red = false;
    }

    Node* find(Node* node, int value) {
        if (node == nil or node->value == value) return node;
        if( value < node->value){
            return find(node->left, value);
         } else {
            return find(node->right, value);
         }
    }

    void preorder(Node* node) {
        if (node != nil) {
            std::cout << node->value << " ";
            preorder(node->left);
            preorder(node->right);
        }
    }

    void clear(Node* node) {
        if (node != nil) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

public:
    RB() {
        nil = new Node(0);
        nil->red = false;
        nil->left = nil->right = nil->parent = nil;
        root = nil;
    }
    ~RB() { clear(root); delete nil; }
    RB(const RB&) = delete;
    RB& operator=(const RB&) = delete;

    bool search(int value) { return find(root, value) != nil; }

    void insert(int value) {
        Node* parent = nil;
        Node* current = root;
        while (current != nil) {
            parent = current;
            if (value == current->value) return;
            if( value < current->value){
                 current = current->left;
             } else{
                current =current->right;
             }
        }
        Node* node = new Node(value);
        node->left = node->right = nil;
        node->parent = parent;
        if (parent == nil) {
            root = node;
        }
        else if (value < parent->value){
             parent->left = node;
        }
        else{
             parent->right = node;
        }
        fixInsert(node);
    }

    void remove(int value) {
        Node* node = find(root, value);
        if (node == nil) return;
        Node* target = node;
        if (node->left != nil && node->right != nil) {
            target = node->right;
            while (target->left != nil)
                target = target->left;
            node->value = target->value;
        }
        bool wasRed = target->red;
        Node* child;
        if(target->left != nil) {
            Node* child =target->left;
        } else{
            Node* child =target->right;
        }
        replace(target, child);
        delete target;
        if (!wasRed) fixRemove(child);
        nil->parent = nil;
    }

    void preorder() {
        preorder(root);
        std::cout << std::endl;
    }
};
