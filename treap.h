#pragma once

namespace treap {

    struct Node {
        int key;
        int priority;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    inline void split(Node* node, int key, Node*& less, Node*& greaterEqual) {
        if (node == nullptr) {
            less = nullptr;
            greaterEqual=nullptr;
        }
        else if (key <=node->key) {
            split(node->left, key, less, node->left);
            greaterEqual = node;
        } else{
            split(node->right, key, node->right, greaterEqual);
            less = node;

        }
    }
    inline Node* merge(Node* left, Node* right){
        if(left == nullptr) {
            return right;
        }
        if (right == nullptr) {
            return left;
        }
        if (left->priority >right->priority) {
            left ->right= merge(left->right, right);
            return left;
        } else {
            right ->left = merge(left, right->left);
            return right;
        }
    }
    inline bool contains(Node* node, int key) {
        while (node!=nullptr) {
            if(node->key == key) {
                return true;
            
            } else if(key<node->key) {
                node = node->left;

            } else {
                node= node->right;
            }
        }
        return false;
    }
    inline Node* insertNew(Node* node, int key, int priority) {
        if (node==nullptr) {
            return new Node{key, priority};
        }
        if (priority>node->priority) {
            Node* newNode = new Node{key, priority};
            split(node, key, newNode->left, newNode->right);
            return newNode;
        }
        if (key < node->key) {
            node->left = insertNew(node->left, key, priority);
        } else {
            node->right = insertNew(node->right, key, priority);
        }
        return node;
    }
    inline Node* insert(Node* node, int key, int priority) {
        if (contains(node, key)) {
            return node;
        }

        return insertNew(node, key, priority);
    }
    inline Node* erase(Node* node, int key) {
        if (node==nullptr) {
            return nullptr;
        }
        if (node->key == key) {
            Node* newNode = merge(node->left, node->right);
            delete node;
            return newNode;
        }
        if (key < node->key) {
            node->left = erase(node->left, key);
        } else {
            node->right = erase(node->right, key);
        }
        return node;
    }
    inline void deleteTree(Node*& node) {
        if (node == nullptr) {
            return;
        }
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
        node = nullptr;
    }

}