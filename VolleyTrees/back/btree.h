#pragma once
#include <iostream>
#include <vector>
#include <stdexcept>

class BTree {
    friend struct Access;
private:
    class Node {
    public:
        std::vector<int> keys;
        std::vector<Node*> children;
    };

    Node* root;
    int t;

    int findIndex(Node* node, int value) {
        int i = 0;
        while (i < (int)node->keys.size() && node->keys[i] < value){
            i++;
        } 
        return i;
    }

    bool find(Node* node, int value) {
        if (!node){
             return false;
        }
        int i = findIndex(node, value);
        if (i < (int)node->keys.size() && node->keys[i] == value){
             return true;
        }
        if (node->children.empty()){
             return false;
        }
        return find(node->children[i], value);
    }

    void split(Node* parent, int i) {
        Node* left = parent->children[i];
        Node* right = new Node();
        int middle = left->keys[t - 1];
        for (int j = t; j < 2 * t - 1; j++){
             right->keys.push_back(left->keys[j]);
        }
        left->keys.resize(t - 1);
        if (!left->children.empty()) {
            for (int j = t; j < 2 * t; j++){
                 right->children.push_back(left->children[j]);
            }
            left->children.resize(t);
        }
        parent->keys.insert(parent->keys.begin() + i, middle);
        parent->children.insert(parent->children.begin() + i + 1, right);
    }

    void insert(Node* node, int value) {
        int i = findIndex(node, value);
        if (node->children.empty()) {
            node->keys.insert(node->keys.begin() + i, value);
            return;
        }
        if ((int)node->children[i]->keys.size() == 2 * t - 1) {
            split(node, i);
            if (value > node->keys[i]){
                 i++;
            }
        }
        insert(node->children[i], value);
    }

    void merge(Node* node, int i) {
        Node* left = node->children[i];
        Node* right = node->children[i + 1];
        left->keys.push_back(node->keys[i]);
        for (int value : right->keys){
             left->keys.push_back(value);
        }
        for (Node* child : right->children){
             left->children.push_back(child);
        }
        node->keys.erase(node->keys.begin() + i);
        node->children.erase(node->children.begin() + i + 1);
        delete right;
    }

    void borrowLeft(Node* node, int i) {
        Node* child = node->children[i];
        Node* brother = node->children[i - 1];
        child->keys.insert(child->keys.begin(), node->keys[i - 1]);
        node->keys[i - 1] = brother->keys.back();
        brother->keys.pop_back();
        if (!brother->children.empty()) {
            child->children.insert(child->children.begin(), brother->children.back());
            brother->children.pop_back();
        }
    }

    void borrowRight(Node* node, int i) {
        Node* child = node->children[i];
        Node* brother = node->children[i + 1];
        child->keys.push_back(node->keys[i]);
        node->keys[i] = brother->keys.front();
        brother->keys.erase(brother->keys.begin());
        if (!brother->children.empty()) {
            child->children.push_back(brother->children.front());
            brother->children.erase(brother->children.begin());
        }
    }

    void remove(Node* node, int value) {
        int i = findIndex(node, value);
        if (i < (int)node->keys.size() and node->keys[i] == value) {
            if (node->children.empty()) {
                node->keys.erase(node->keys.begin() + i);
            } else if ((int)node->children[i]->keys.size() >= t) {
                Node* temp = node->children[i];
                while (!temp->children.empty()){
                     temp = temp->children.back();
                }
                node->keys[i] = temp->keys.back();
                remove(node->children[i], node->keys[i]);
            } else if ((int)node->children[i + 1]->keys.size() >= t) {
                Node* temp = node->children[i + 1];
                while (!temp->children.empty()){
                     temp = temp->children.front();
                }
                node->keys[i] = temp->keys.front();
                remove(node->children[i + 1], node->keys[i]);
            } else {
                merge(node, i);
                remove(node->children[i], value);
            }
            return;
        }
        if (node->children.empty()) return;
        if ((int)node->children[i]->keys.size() == t - 1) {
            if (i > 0 && (int)node->children[i - 1]->keys.size() >= t) {
                borrowLeft(node, i);
            } else if (i + 1 < (int)node->children.size() and (int)node->children[i + 1]->keys.size() >= t) {
                borrowRight(node, i);
            } else if (i + 1 < (int)node->children.size()) {
                merge(node, i);
            } else {
                merge(node, i - 1);
                i--;
            }
        }
        remove(node->children[i], value);
    }

    void preorder(Node* node) {
        if (node) {
            std::cout << "[ ";
            for (int value : node->keys){
                std::cout << value << " ";
            } 
            std::cout << "] ";
            for (Node* child : node->children){
                 preorder(child);
            }
        }
    }

    void clear(Node* node) {
        if (node) {
            for (Node* child : node->children) clear(child);
            delete node;
        }
    }

public:
    BTree(int degree = 2) : root(nullptr), t(degree) {
        if (t < 2 || t > 5) throw std::invalid_argument("t must be 2..5");
    }
    ~BTree() { clear(root); }
    BTree(const BTree&) = delete;
    BTree& operator=(const BTree&) = delete;

    bool search(int value) { return find(root, value); }

    void insert(int value) {
        if (search(value)) return;
        if (!root) root = new Node();
        if ((int)root->keys.size() == 2 * t - 1) {
            Node* node = new Node();
            node->children.push_back(root);
            split(node, 0);
            root = node;
        }
        insert(root, value);
    }

    void remove(int value) {
        if (!search(value)) return;
        remove(root, value);
        if (root->keys.empty()) {
            Node* temp = root;
            if(root->children.empty()){
                 root=nullptr;
             } else{
                root=root->children[0];
             }
            delete temp;
        }
    }

    void preorder() {
        preorder(root);
        std::cout << std::endl;
    }
};
