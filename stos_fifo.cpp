#include <iostream>
using namespace std;

class Element {
    int v;
    Element* next;

public:
    Element(int x, Element* next) : v(x), next(next) {}
    int getValue() {
        return v;
    }
    void setValue(int v) {
        this->v = v;
    }
    Element* getNext() {
        return next;
    }
    void setNext(Element* p) {
        next = p;
    }
};


class LinkedStack {
    Element* top;

public:
    LinkedStack() : top(nullptr) {}

    bool empty() {
        return top == NULL;
    }

    void push(int x) {
        Element* newElement = new Element(x, top);
        top = newElement;
    }

    int peek() {
        if (empty()) {
            cout << "Fatal Error, stack is empty ";
            return -1;
        }

        return top->getValue();
    }

    void pop() {
        if (top != nullptr) {
            Element* to_delete = top;
            top = to_delete->getNext();
            delete to_delete;
        }
    }
    void clear() {
        while (top != nullptr) {
            Element* temp = top->getNext();
            delete top;
            top = temp;
        }
    }
    friend std::ostream& operator<<(std::ostream& out, LinkedStack* s) {
        Element* to_print = s->top;
        while (to_print) {
            out << to_print->getValue() << " ";
            to_print = to_print->getNext();
        }
        return out;
    }
    ~LinkedStack() {
        clear();
    }
};

class ArrayStack {
    int* items;
    int capacity;
    int top;

public:
    explicit ArrayStack(int c) : items(new int[c]), capacity(c), top(-1) {}

    bool empty() {
        return top == -1;
    }

    bool full() {
        return top == capacity - 1;
    }

    void push(int x) {
        if (full()) {
            cout << "Fatal Error, stack is full ";
            return;
        }
        items[++top] = x;
    }

    int peek() {
        if (empty()) {
            cout << "Fatal Error, stack is empty ";
            return -1;
        }
        return items[top];
    }

    void pop() {
        if (!empty()) {
            --top;
        }
    }

    void clear() {
        top = -1;
    }
    friend std::ostream& operator<<(std::ostream& out, ArrayStack* s) {
        for (int i = s->top; i >= 0; i--) {
            out << s->items[i] << " ";
        }
        return out;
    }

    ~ArrayStack() {}
};

template <typename T>
void test_push(T* s, int x) {
    cout << "push("<<x<<"): ";
    s->push(x);
    cout << s << endl;
}

template <typename T>
void test_pop(T* s) {
    s->pop();
    cout << "pop(): " << s << endl;
}

template <typename T>
void test_clear(T* s) {
    s->clear();
    cout << "clear(): " << s << endl;
}

template <typename T>
void test_peek(T* s) {
    cout<<"peak(): " << s->peek() << endl;
}

int main() {
    //Zadanie 2 - przykładowy sposób testowania
    ArrayStack* s = new ArrayStack(8);
    cout<<endl << "empty(): 1 - " << s->empty() << endl;

    test_push(s, 4);
    test_push(s, 24);
    test_push(s, 44);
    test_push(s, 43);
    test_push(s, 46);
    test_push(s, 24);
    test_push(s, 44);
    test_push(s, 55);
    test_push(s, 66);
    test_push(s, 77);
    test_peek(s);
    test_pop(s);
    test_clear(s);

    test_push(s, 43);
    test_push(s, 46);
    test_push(s, 88);
    test_push(s, 24);
    test_push(s, 44);
    test_push(s, 43);
    test_push(s, 46);


    while (!s->empty()) {
        test_peek(s);
        test_pop(s);
        cout << endl;
    }
    test_pop(s);
}
