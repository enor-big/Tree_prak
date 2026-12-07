#pragma once

namespace rb {

    struct Node {
        int key;
        Node* left = nullptr;
        Node* right = nullptr;
        Node* parent = nullptr;
        bool red = true;
    };
    
    inline bool isRed(Node* node) {
        return node != nullptr and node->red;
    }
    inline void leftRotate(Node*& root, Node* node){
        Node* newRoot = node->right;
        node->right = newRoot->left;
        if (newRoot->left != nullptr) {
            newRoot->left->parent = node;
        }
        newRoot->parent = node->parent;
        if (node->parent == nullptr) {
            root = newRoot;
        } else if (node == node->parent->left) {
            node->parent->left = newRoot;
        } else {
            node->parent->right = newRoot;
        }
        newRoot->left = node;
        node->parent = newRoot;
    }
    inline void rightRotate(Node*& root, Node* node) {
        Node* newRoot = node->left;
        node->left = newRoot->right;
        if (newRoot->right != nullptr) {
            newRoot->right->parent = node;
        }
        newRoot->parent = node->parent;
        if (node->parent == nullptr) {
            root = newRoot;
        } else if (node == node->parent->right) {
            node->parent->right = newRoot;
        } else {
            node->parent->left = newRoot;
        }
        newRoot->right = node;
        node->parent = newRoot;
    }
   inline void insert(Node*& root, Node* node) {
    Node* parent = nullptr;
    Node* current = root;

    while (current != nullptr) {
        if (node->key == current->key) {
            return;
        }

        parent = current;
        if (node->key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    node->parent = parent;
    node->red = true;

    if (parent == nullptr) {
        root = node;
    } else if (node->key < parent->key) {
        parent->left = node;
    } else {
        parent->right = node;
    }

    while (isRed(node->parent)) {
        parent = node->parent;
        Node* grandparent = parent->parent;

        bool parentIsLeft = parent == grandparent->left;
        Node* uncle;
        if (parentIsLeft) {
            uncle = grandparent->right;
        } else{
            uncle = grandparent->left;
        }

        if (isRed(uncle)) {
            parent->red = false;
            uncle->red = false;
            grandparent->red = true;
            node = grandparent;
            continue;
        }

        //угол
        if (parentIsLeft and node == parent->right) {
            node = parent;
            leftRotate(root, node);
            parent = node->parent;
        } else if (!parentIsLeft and node == parent->left) {
            node = parent;
            rightRotate(root, node);
            parent = node->parent;
        }

        //линия
        parent->red = false;
        grandparent->red = true;

        if (parentIsLeft) {
            rightRotate(root, grandparent);
        } else {
            leftRotate(root, grandparent);
        }
    }

    root->red = false;
}
} 