#include <iostream>
#include <random>
#include <limits>

class Node {
    
public:
    int value, key, priority; 
    Node* left;     
    Node* right; 

    Node(int val) : value(val), key(val), priority(0), left(nullptr), right(nullptr) {}
};

class Treap {
    friend struct Access;
public:
    Treap() : root(nullptr), gen(std::random_device{}()) {}

    ~Treap() {
        clear(root);
    }

    Treap(const Treap&) = delete;
    Treap& operator=(const Treap&) = delete;

    void insert(int key) {
        if (find(root, key)) return;
        Node* newNode = new Node(key);
        newNode->priority = gen();
        Node *left, *right;
        split(root, key, left, right);
        root = merge(merge(left, newNode), right);
    }

    void remove(int key) {
        Node *left, *midRight, *target, *right;
        split(root, key, left, midRight);
        if (key == std::numeric_limits<int>::max()) {
            target = midRight;
            right = nullptr;
        } else {
            split(midRight, key + 1, target, right);
        }
        delete target;
        root = merge(left, right);
    }

    bool search(int key) {
        return find(root, key);
    }

    void preorder() {
        preorder(root);
        std::cout << std::endl;
    }

private:
    Node* root;
    std::mt19937 gen;

    void split(Node* node, int key, Node*& left, Node*& right) {
        if (!node) {
            left = nullptr;
            right = nullptr;
            return;
        }
        if (node->key < key) {
            split(node->right, key, node->right, right);
            left = node;
        } else {
            split(node->left, key, left, node->left);
            right = node;
        }
    }

    Node* merge(Node* left, Node* right) {
        if (!left) return right;
        if (!right) return left;

        if (left->priority > right->priority) {
            left->right = merge(left->right, right);
            return left;
        } else {
            right->left = merge(left, right->left);
            return right;
        }
    }

    bool find(Node* node, int key) {
        if (!node) return false;
        if (node->key == key) return true;
        if (key < node->key)  {
            return find(node->left, key);
         } else {
            return find(node->right, key);
         }
    }

    void preorder(Node* node) {
        if (node) {
            std::cout << node->key << " ";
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
};
