#pragma once
#include <vector>

namespace btree {

    struct Node {
        std::vector<int> keys;
        std::vector<Node*> children {};
        int count =0;
        bool isLeaf = true;
    };
    inline bool contains( Node* node, int key) {
        if(node==nullptr) {
            return false;
        }
        int i =0;
        while (i<node->keys.size() and key>node->keys[i]) {
            i++;
        }
        if (i<node->keys.size() and key==node->keys[i]){
            return true;
        }
        if(node->isLeaf){
            return false;
        }
        return contains(node->children[i], key);
    }
    inline void splitChild(Node* parent, int i){
        Node* child = parent->children[i];
        int middle = child->keys[1];

        Node* right = new Node;
        right->isLeaf = child->isLeaf;

        right->keys.push_back(child->keys[2]);
        child->keys.resize(1);

        if (!child->isLeaf) {
            right->children.push_back(child->children[2]);
            right->children.push_back(child->children[3]);
            child->children.resize(2);
        }

        parent->keys.insert(parent->keys.begin() + i, middle);
        parent->children.insert(parent->children.begin() + i + 1, right);
    }
    inline void insertFull(Node* node, int key) {
        int i=0;
        while (i< node->keys.size() and node->keys[i] < key) {
            ++i;
        }
        node->keys.insert(node->keys.begin() +i ,key);
        if (node->children[i]->keys.size() == 3) {
            splitChild(node, i);

            if (key > node->keys[i]) {
                ++i;
            }
        }

        insertFull(node->children[i], key);
    }

    inline void insert(Node*& root, int key) {
        if (root == nullptr) {
            root = new Node;
            root->keys.push_back(key);
            return;
        }

        if (contains(root, key)) {
            return;
        }

        if (root->keys.size() == 3) {
            Node* newRoot = new Node;
            newRoot->isLeaf = false;
            newRoot->children.push_back(root);

            splitChild(newRoot, 0);
            root = newRoot;
        }

        insertFull(root, key);
    }
    inline void mergeChildren(Node* parent, int i) {
        Node* left = parent->children[i];
        Node* right = parent->children[i + 1];

        left->keys.push_back(parent->keys[i]);
        left->keys.insert(left->keys.end(),
                        right->keys.begin(), right->keys.end());

        if (!right->isLeaf) {
            left->children.insert(left->children.end(),
                                right->children.begin(), right->children.end());
        }

        parent->keys.erase(parent->keys.begin() + i);
        parent->children.erase(parent->children.begin() + i + 1);
        delete right;
    }
    
    inline void borrowFromLeft(Node* parent, int i) {
        Node* child = parent->children[i];
        Node* left = parent->children[i - 1];

        child->keys.insert(child->keys.begin(), parent->keys[i - 1]);

        parent->keys[i - 1] = left->keys.back();
        left->keys.pop_back();

        if (!child->isLeaf) {
            child->children.insert(child->children.begin(), left->children.back());
            left->children.pop_back();
        }
    }

    inline void borrowFromRight(Node* parent, int i) {
        Node* child = parent->children[i];
        Node* right = parent->children[i + 1];

        child->keys.push_back(parent->keys[i]);
        parent->keys[i] = right->keys.front();
        right->keys.erase(right->keys.begin());

        if (!child->isLeaf) {
            child->children.push_back(right->children.front());
            right->children.erase(right->children.begin());
        }
    }

    inline void eraseFromNode(Node* node, int key) {
        int i = 0;
        while (i < node->keys.size() and node->keys[i] < key) {
            ++i;
        }

        bool found = i < node->keys.size() and node->keys[i] == key;

        if (node->isLeaf) {
            if (found) {
                node->keys.erase(node->keys.begin() + i);
            }
            return;
        }

        if (found) {
            Node* left = node->children[i];
            Node* right = node->children[i + 1];

            if (left->keys.size() >= 2) {
                // наибольший в левом 
                Node* current = left;
                while (!current->isLeaf) {
                    current = current->children.back();
                }

                int predecessor = current->keys.back();
                node->keys[i] = predecessor;
                eraseFromNode(left, predecessor);
            } else if (right->keys.size() >= 2) {
                // наименьший в правом 
                Node* current = right;
                while (!current->isLeaf) {
                    current = current->children.front();
                }

                int successor = current->keys.front();
                node->keys[i] = successor;
                eraseFromNode(right, successor);
            } else {
                mergeChildren(node, i);
                eraseFromNode(node->children[i], key);
            }
            return;

        }

        if (node->children[i]->keys.size() == 1) {
            if (i > 0 and node->children[i - 1]->keys.size() >= 2) {
                borrowFromLeft(node, i);
            } else if (i + 1 < node->children.size() and
                    node->children[i + 1]->keys.size() >= 2) {
                borrowFromRight(node, i);
            } else if (i + 1 < node->children.size()) {
                mergeChildren(node, i);
            } else {
                --i;
                mergeChildren(node, i);
            }
        }
        eraseFromNode(node->children[i], key);
    }

    inline void erase(Node*& root, int key) {
        if (!contains(root, key)) {
            return;
        }

        eraseFromNode(root, key);

        if (root->keys.empty()) {
            Node* oldRoot = root;
            if(oldRoot->isLeaf) {
                root= nullptr;
            }
            else {
                root=oldRoot->children.front();
            }  
            delete oldRoot;
        }
    }

    inline void deleteTree(Node*& root) {
        if (root == nullptr) {
            return;
        }

        for (Node*& child : root->children) {
            deleteTree(child);
        }

        delete root;
        root = nullptr;
    }

}