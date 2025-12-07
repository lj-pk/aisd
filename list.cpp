#include <iostream>
using namespace std;

class Element {
    int v;
    Element* next;
    Element* prev;

public:
    Element(int x, Element* next, Element* prev) : v(x), next(next), prev(prev) {}
    int getValue() {
        return v;
    }
    void setValue(int v) {
        this->v = v;
    }
    Element* getNext() {
        return next;
    }
    Element* getPrev() {
        return prev;
    }
    void setNext(Element* p) {
        next = p;
    }
    void setPrev(Element* p) {
        prev = p;
    }
};

class LinkedList{
private:
    Element* head;                    //pozycja pierwszego elementu
    Element* tail;                    //pozycja ostatniego elementu
    int size;

public:
    LinkedList(): head(nullptr), tail(nullptr), size(0) {}
    bool empty() {
        return size == 0;
    }

    int getSize() {
        return size;
    }
    //  Element* getFirst();                         //zwraca pozycję (wskaźnik do) pierwszego elementu listy
    //  Element* getLast();                               //zwraca pozycję (wskaźnik do) ostatniego elementu listy
    //  Element* getNext(Element *p);               //zwraca pozycję (wskaźnik do) następnego elementu listy
    //  Element* getPrev(Element *p);              //zwraca pozycję (wskaźnik do) poprzedniego elementu listy
    //  int retrive(Element* p);                   //zwraca element (wartość) z pozycji (wskazywanej przez) p

    bool isValidElement(Element* p) {
        if (p) {
            Element* checked_emlement = head;
            while (checked_emlement) {
                if (checked_emlement == p) {
                    return true;
                }
                checked_emlement = checked_emlement->getNext();
            }
        }
        return false;
    }

    void insert(Element* p, int x) {
        if (!isValidElement(p)) {
            return;
        }

        Element* new_element = new Element(x, p, p->getPrev());
        if (p->getPrev()) {
            p->getPrev()->setNext(new_element);
        } else {
            head = new_element;
        }

        p->setPrev(new_element);
        size++;
    }

    void del(Element* p) {
        if (!isValidElement(p)) {
            return;
        }

        Element* to_remove = p;
        Element* prev = p->getPrev();
        Element* next = p->getNext();

        if (prev) {
            prev->setNext(to_remove->getNext());
        } else {
            head = next;
        }
        if (next) {
            next->setPrev(to_remove->getPrev());
        } else {
            tail = to_remove->getPrev();
        }
        delete to_remove;
        size--;
    }

    void deleteX(int x) {
        del(locate(x));
    }

    void append(int x) {
        if (empty()) {
            head = new Element(x, nullptr, nullptr);
            tail = head;
        } else {
            Element* newElement = new Element(x, nullptr, tail);
            tail->setNext(newElement);
            tail = newElement;
        }
        size++;
    }

    void preppend(int x) {
        if (empty()) {
            head = new Element(x, nullptr, nullptr);
            tail = head;
        } else {
            Element* newElement = new Element(x, head, nullptr);
            head->setPrev(newElement);
            head = newElement;
        }
        size++;
    }

    friend ostream& operator<<(ostream& out, LinkedList* l) {
        if (l->empty()) return out;

        Element* current = l->head;
        do {
            out << current->getValue() << " ";
        } while ( (current = current->getNext()) );
        out << endl;
        current = l->tail;
        do {
            out << current->getValue() << " ";
        } while ( (current = current->getPrev()) );

        return out;
    }

    Element* locate(int x) {
        Element* current = head;

        do {
            if (current->getValue() == x) return current;
        } while ( (current = current->getNext()) );

        return nullptr;
    }

    void clear() {
        Element* current = head;
        while (current) {
            Element* next = current->getNext();
            delete current;
            current = next;
        }
    }

    ~LinkedList() {
        clear();
    }
};


int main() {
    LinkedList* a = new LinkedList();
    cout << "empty(): 1 - " << a->empty() << endl;
    cout << "getSize():  0 - " << a->getSize() << endl;

    a->append(4);
    a->append(8);
    a->preppend(-6);
    a->append(9);
    a->preppend(55);
    a->preppend(-6);
    a->append(9);
    a->preppend(55);

    cout << endl << a << " size: " << a->getSize() << endl << endl;
    a->deleteX(55);
    a->deleteX(4);
    a->deleteX(9);
    a->deleteX(9);
    a->deleteX(-66);
    cout << endl << a << " size: " << a->getSize() << endl << endl;

    cout << "Insert 9 @ -6";
    a->insert(a->locate(-6), 9);
    cout << endl << a << " size: " << a->getSize() << endl << endl;

    cout << "Insert 88 @ 8";
    a->insert(a->locate(8), 88);
    cout << endl << a << " size: " << a->getSize() << endl << endl;

    cout << "Insert 44 @ 55";
    a->insert(a->locate(55), 44);
    cout << endl << a << " size: " << a->getSize() << endl << endl;

    for (int i = 0; i < 10; i++) {
        cout << i << ": " << a->locate(i) << " | ";
    }

    delete a;
}

