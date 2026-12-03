#pragma once
#include <algorithm>

namespace avl {
    struct Node {
        int key;
        int height = 0;
        Node* left = nullptr;
        Node* right = nullptr;
    };
    inline int getHeight(Node* node) {
        if (node == nullptr) {
            return -1;
        }
        else {
            return node->height;
        }
    }
    inline void updateHeight(Node* node) {
        if (node != nullptr) {
            node->height = 1 +
                std::max(getHeight(node->left),
                    getHeight(node->right));
        }
    }

    inline int getBalance(Node* node) {
        if (node == nullptr) {
            return 0;
        }
        int hleft = getHeight(node->left);
        int hright = getHeight(node->right);
        return hleft - hright;
    }
    inline Node* rotateLeft(Node* node) {
        Node* newRoot = node->right;
        node->right = newRoot->left;
        newRoot->left = node;
        updateHeight(node);
        updateHeight(newRoot);
        return newRoot;
    }
    inline Node* rotateRight(Node* node) {
        Node* newRoot = node->left;
        node->left = newRoot->right;
        newRoot->right = node;
        updateHeight(node);
        updateHeight(newRoot);
        return newRoot;
    }
    inline Node* rebalance(Node* node) {
        updateHeight(node);
        int bal = getBalance(node);
        if (bal > 1) {
            if (getBalance(node->left) < 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }
        else if (bal < -1) {
            if (getBalance(node->right) > 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }
        return node;
    }
    inline Node* insert(Node* node, int key) {
        if (node == nullptr) {
            return new Node{ key };
        }
        if (key < node->key) {
            node->left = insert(node->left, key);
        }
        else if (key > node->key) {
            node->right = insert(node->right, key);
        }
        else {
            return node;
        }
        updateHeight(node);
        int bal = getBalance(node);

        return rebalance(node);
    }
    inline bool contains(Node* node, int key) {
        while (node != nullptr) {
            if (node->key == key) {
                return true;
            }
            else if (key < node->key) {
                node = node->left;
            }
            else {
                node = node->right;
            }
        }
        return false;
    }
    inline Node* erase(Node* node, int key) {
        if (node == nullptr) {
            return nullptr;
        }
        if (key < node->key) {
            node->left = erase(node->left, key);
        }
        else if (key > node->key) {
            node->right = erase(node->right, key);
        }
        else {
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            }
            else if (node->left == nullptr) {
                Node* rightCh = node->right;
                delete node;
                return rightCh;
            }
            else if (node->right == nullptr) {
                Node* leftCh = node->left;
                delete node;
                return leftCh;
            }
            else {
                Node* successor = node->right;
                while (successor->left != nullptr) {
                    successor = successor->left;
                }
                node->key = successor->key;
                node->right = erase(node->right, successor->key);
            }
        }
        updateHeight(node);
        return rebalance(node);
    }
}