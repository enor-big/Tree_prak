#pragma once
#include <algorithm>

namespace splay {
    struct Node {
        int key;
        Node* left = nullptr;
        Node* right = nullptr;
    };
    inline Node* rotateLeft(Node* node) {
        Node* newRoot = node->right;
        node->right = newRoot->left;
        newRoot->left = node;
        return newRoot;
    }
    inline Node* rotateRight(Node* node) {
        Node* newRoot= node->left;
        node->left = newRoot->right;
        newRoot->right = node;
        return newRoot;
    }
    inline Node* splay(Node* node, int key) {
        if (node == nullptr || node->key == key) {
            return node;
        }

        if (key < node->key) {
            if (node->left == nullptr) {
                return node;
            }

            if (key < node->left->key) {
                // RR
                node->left->left = splay(node->left->left, key);
                node = rotateRight(node);
            } else if (key > node->left->key) {
                // LR
                node->left->right = splay(node->left->right, key);
                if (node->left->right != nullptr) {
                    node->left = rotateLeft(node->left);
                }
            }

            if (node->left != nullptr) {
                return rotateRight(node);
            }
            return node;
        }

        if (node->right == nullptr) {
            return node;
        }

        if (key > node->right->key) {
            // LL
            node->right->right = splay(node->right->right, key);
            node = rotateLeft(node);
        } else if (key < node->right->key) {
            // RL
            node->right->left = splay(node->right->left, key);
            if (node->right->left != nullptr) {
                node->right = rotateRight(node->right);
            }
        }

        if (node->right != nullptr) {
            return rotateLeft(node);
        }
        return node;
    }
    inline Node* insert(Node* node, int key){
        if (node== nullptr) {
            return new Node{key};
        }
        node = splay(node, key);
        if (node->key == key){
            return node;
        }
        Node* newRoot = new Node{key};
        if (key<node->key){
            newRoot->left = node->left;
            newRoot->right = node;
            node->left = nullptr;
        } else{
            newRoot->right = node->right;
            newRoot->left = node;
            node->right = nullptr;
        }
        return newRoot;
    }
    inline Node* erase(Node* node, int key){
        node=splay(node, key);
        if (node== nullptr || node->key != key){
            return node;
        }
         Node* left = node->left;
        Node* right = node->right;
        delete node;

        if (left == nullptr) {
            return right;
        }

        Node* maxNode = left;
        while (maxNode->right != nullptr) {
            maxNode = maxNode->right;
        }

        Node* newRoot = splay(left, maxNode->key);
        newRoot->right = right;
        return newRoot;

    }
    inline bool contains(Node*& root, int key) {
        root = splay(root, key);
        return root != nullptr && root->key == key;
    }
}