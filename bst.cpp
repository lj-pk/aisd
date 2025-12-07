//
// Created by ljelen on 22.11.2025.
//
#include <iostream>
using namespace std;

// ======================
//      Node
// ======================

class Node {
    int value;
    Node* left;
    Node* right;
    Node* parent;

public:
    Node(int v, Node* l = nullptr, Node* r = nullptr, Node* p = nullptr)
        : value(v), left(l), right(r), parent(p) {}

    int getValue() { return value; }
    Node* getLeft() { return left; }
    Node* getRight() { return right; }
    Node* getParent() { return parent; }

    void setValue(int v) { value = v; }
    void setLeft(Node* l) { left = l; }
    void setRight(Node* r) { right = r; }
    void setParent(Node* p) { parent = p; }
};

// ======================
//      BSTree
// ======================
class BSTree {
    Node* root;

public:
    BSTree() : root(nullptr) {}
    ~BSTree() {
        remove(root);
    }

    Node* getRoot() { return root; }

    bool empty(Node* p) {
        return p == nullptr;
    }

    void inorder(Node* p) {
        if (!p) return;

        inorder(p->getLeft());
        cout << p->getValue() << " ";
        inorder(p->getRight());
    }

    // ====== MOCK BST OPERATIONS ======

    void insert(int x) {
        Node* current = root;
        Node* parent = nullptr;

        while (current) {
            parent = current;
            if (x <= current->getValue()) {
                current = current->getLeft();
            } else {
                current = current->getRight();
            }
        }

        Node* node = new Node(x, nullptr, nullptr, parent);
        if (parent) {
            if (x <= parent->getValue()) {
                parent->setLeft(node);
            } else {
                parent->setRight(node);
            }
        } else {
            root = node;
        }
    }

    Node* search(int x) {
        Node* current = root;
        while (current) {
            if (x == current->getValue()) {
                return current;
            } else if (x <= current->getValue()) {
                current = current->getLeft();
            } else {
                current = current->getRight();
            }
        }
        return nullptr;
    }

    Node* minimum(Node* p) {
        if (!p) return nullptr;

        while (p->getLeft()) {
            p = p->getLeft();
        }

        return p;
    }

    Node* maximum(Node* p) {
        if (!p) return nullptr;

        while (p->getRight()) {
            p = p->getRight();
        }
        return p;
    }

    Node* successor(Node* p) {
        if (!p) return nullptr;
        if (p->getRight())
            return minimum(p->getRight());

        Node* parent = p->getParent();
        while (parent && p == parent->getRight()) {
            p = parent;
            parent = parent->getParent();
        }

        return parent;
    }

    Node* predecessor(Node* p) {
        if (!p) return nullptr;
        if (p->getLeft())
            return maximum(p->getLeft());

        Node* parent = p->getParent();
        while (parent && p == parent->getLeft()) {
            p = parent;
            parent = parent->getParent();
        }

        return parent;
    }

    void deleteSubtree(Node *p) {
        if (!p) return;
        deleteSubtree(p->getLeft());
        deleteSubtree(p->getRight());
        delete p;
    }

    void remove(Node* p) {
        Node* parent = p->getParent();
        if (parent) {
            if (parent->getLeft() == p) {
                parent->setLeft(nullptr);
            } else {
                parent->setRight(nullptr);
            }
        }
        deleteSubtree(p);
    }

    void del(Node* p) {
        if (!p) return;
        if (p->getLeft() && p->getRight()) {

        }
    }

    int height(Node* p) {
        if (!p) return -1;
        if (p->getLeft() || p->getRight())
            return 1 + std::max(height(p->getLeft()), height(p->getRight()));
        return 0;
    }

};


// ======================
//         MAIN
// ======================

int main() {
    cout << endl << "Zadanie 1 - test" << endl;

    BSTree* t = new BSTree();

    // Przykładowe wywołania, tylko żeby pokazać że się kompiluje
    cout << "Height: " << t->height(t->getRoot()) << endl;
    t->insert(2);
    cout << "Height: " << t->height(t->getRoot()) << endl;
    t->insert(5);
    cout << "Height: " << t->height(t->getRoot()) << endl;
    t->insert(9);
    cout << "Height: " << t->height(t->getRoot()) << endl;
    t->insert(13);
    t->insert(1);
    t->insert(4);
    t->insert(6);
    t->insert(11);
    t->insert(12);

    t->inorder(t->getRoot());

    cout << endl;
    for (int i = 0; i < 20; ++i)
        cout << "i: " << i << ": " << t->search(i) << endl;

    Node* minimum = t->minimum(t->getRoot());
    if (minimum)
        cout << "Minimum: " << minimum->getValue() << endl;

    Node* maximum = t->maximum(t->getRoot());
    if (maximum)
        cout << "Maximum: " << maximum->getValue() << endl;

    cout << endl;
    for (int i = 0; i < 20; ++i) {
        Node* predecessor = t->predecessor(t->search(i));
        if (predecessor)
            cout << "Predecessor of: " << i << " is " << predecessor->getValue() << endl;
    }

    cout << endl;
    for (int i = 0; i < 20; ++i) {
        Node* succesor = t->successor(t->search(i));
        if (succesor)
            cout << "successor of: " << i << " is " << succesor->getValue() << endl;
    }

    cout << t->height(t->getRoot()) << endl;

    t->remove(t->search(9));
    cout << t->height(t->getRoot()) << endl;
    t->inorder(t->getRoot());

    delete t;
    return 0;
}
