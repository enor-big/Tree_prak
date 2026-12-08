#include <iostream>
#include <algorithm>




class AVL {

    friend struct Access;

public:

    AVL() : root(nullptr) {}
    ~AVL() {
        clear(root);
    }
    void insert(int value) {
        root = insert(root, value);
    }

    void remove(int value) {
        root = remove(root, value);
    }

    void preorder() {
        preorder(root);
    }

private:
    class Node {
    public:
        int value; 
        Node* left;     
        Node* right; 
        int height;    

        Node(int val) : value(val), left(nullptr), right(nullptr), height(0) {}
    };
    Node* root; 
    int height(Node* node) {
        if (node == nullptr) {
            return -1;
        } else {
            return node->height;
        }
    }

    int getBalance(Node* node) {
        if(node== nullptr) {
            return 0;
        } else{
            return height(node->left) - height(node->right);
        }
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = std::max(height(y->left), height(y->right)) + 1;
        x->height = std::max(height(x->left), height(x->right)) + 1;

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = std::max(height(x->left), height(x->right)) + 1;
        y->height = std::max(height(y->left), height(y->right)) + 1;

        return y;
    }

    Node* insert(Node* node, int value) {
        if (!node) {
            return new Node(value);
        }

        if (value < node->value) {
            node->left = insert(node->left, value);
        } else if (value > node->value) {
            node->right = insert(node->right, value);
        } else {
            return node;
        }

        node->height = 1 + std::max(height(node->left), height(node->right));

        int balance = getBalance(node);

        if (balance > 1 and value < node->left->value) {
            return rightRotate(node);
        }

        if (balance < -1 and value > node->right->value) {
            return leftRotate(node);
        }

        if (balance > 1 and value > node->left->value) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 and
             value < node->right->value) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    Node* minValueNode(Node* node) {
        Node* current = node;
        while (current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    Node* remove(Node* node, int value) {
        if (!node) return node;

        if (value < node->value) {
            node->left = remove(node->left, value);
        } else if (value > node->value) {
            node->right = remove(node->right, value);
        } else {
            if (!node->left or !node->right) {
                Node* temp = node->left ? node->left : node->right;

                if (!temp) { 
                    temp = node;
                    node = nullptr;
                } else { 
                    *node = *temp;
                }
                delete temp;
            } else {
                Node* temp = minValueNode(node->right);

                node->value = temp->value;

                node->right = remove(node->right, temp->value);
            }
        }

        if (!node) return node;

        node->height = 1 + std::max(height(node->left), height(node->right));

        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0) {
            return rightRotate(node);
        }

        if (balance > 1 and getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0) {
            return leftRotate(node);
        }

        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void preorder(Node* node) {
        if (node) {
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
