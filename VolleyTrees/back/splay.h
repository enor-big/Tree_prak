#pragma once
#include <iostream>

class Splay {
    friend struct Access;
private:
    class Node {
    public:
        int value;
        Node* left;
        Node* right;
        Node(int val) : value(val), left(nullptr), right(nullptr) {}
    };

    Node* root;

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        return y;
    }

    Node* splay(Node* node, int value) {
        if (!node || node->value == value) return node;
        if (value < node->value) {
            if (!node->left){
                return node;
            }
            if (value < node->left->value) {
                node->left->left = splay(node->left->left, value);
                node = rightRotate(node);
            } else if (value > node->left->value) {
                node->left->right = splay(node->left->right, value);
                if (node->left->right) {
                    node->left = leftRotate(node->left);
                }
            }
            if( node->left) {
                return rightRotate(node);
             } else{
                return node;
             } 
        }
        if (!node->right) return node;
        if (value > node->right->value) {
            node->right->right = splay(node->right->right, value);
            node = leftRotate(node);
        } else if (value < node->right->value) {
            node->right->left = splay(node->right->left, value);
            if (node->right->left) {
                node->right = rightRotate(node->right);
            }
        }
        if( node->right) {
             return leftRotate(node);
         }else{
                return node;
         } 
    }

    void preorder(Node* node) {
        if (node) {
            std::cout << node->value << " ";
            preorder(node->left);
            preorder(node->right);
        }
    }

    void clear(Node* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

public:
    Splay() : root(nullptr) {}
    ~Splay() { clear(root); }
    Splay(const Splay&) = delete;
    Splay& operator=(const Splay&) = delete;

    void insert(int value) {
        if (!root) {
            root = new Node(value);
            return;
        }
        root = splay(root, value);
        if (root->value == value) return;
        Node* node = new Node(value);
        if (value < root->value) {
            node->left = root->left;
            node->right = root;
            root->left = nullptr;
        } else {
            node->right = root->right;
            node->left = root;
            root->right = nullptr;
        }
        root = node;
    }

    bool search(int value) {
        root = splay(root, value);
        return root and root->value == value;
    }

    void remove(int value) {
        if (!search(value)) return;
        Node* temp = root;
        if (!root->left) {
            root = root->right;
        } else {
            root = splay(root->left, value);
            root->right = temp->right;
        }
        delete temp;
    }

    void preorder() {
        preorder(root);
        std::cout << std::endl;
    }
};
