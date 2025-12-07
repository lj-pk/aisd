#include <iostream>
using namespace std;

class Heap {
    int* kopiec;
    int capacity;
    int size;

public:
    Heap(int c) : capacity(c), size(0) {
        kopiec = new int[capacity];
    }

    bool empty() {
        return size == 0;
    }

    bool full() {
        return size == capacity;
    }

    void bottomUp(int i) {
        if (i == 0) return;

        for (int self = i, parent; self > 0; self = parent) {
            parent = (self-1)/2;
            if (kopiec[parent] < kopiec[self]) {
                swap(kopiec[parent], kopiec[self]);
            } else {
                break;
            }
        }
    }

    void topDown(int i) {
        int self = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        int bigger_child = left;
        if (kopiec[left] < kopiec[right]) {
            bigger_child = right;
        }

        if (kopiec[bigger_child] > kopiec[self]) {
            swap(kopiec())
        }

    }

    void insert(int x) {
        if (full()) return;
        kopiec[size++] = x;
        bottomUp(size-1);
    }

    void deleteP() {
    }

    void del(int i) {
        if (empty()) return;
        swap(kopiec[--size], kopiec[i]);
        topDown(0);
    }

    friend std::ostream& operator<<(std::ostream& out, Heap& h);
};

ostream& operator<<(ostream& out, Heap& h) {
    if (h.size == 0) {
        out << "(empty)";
        return out;
    }

    int count = 0, nextBreak = 1;
    for (int i = 0; i < h.size; i++)
    {
        out << h.kopiec[i] << " ";
        count++;
        if (count && !(count % 2)) out << "  ";
        if (count && !(count % 4)) out << "  ";

        if (count == nextBreak) {
            if (i >= h.size-1) break;
            out << "\n";
            nextBreak *= 2;
            count = 0;
        }
    }
    out << endl;

    return out;
}



int main() {

    cout << endl << "Zadanie 1 - test" << endl;
    Heap h(22);

    const int to_insert[] = {2, 3, 6, 7, 10, 11, 15, 1};
    for (int i : to_insert) {
        h.insert(i);
    }

    for (int i : {1,2,3,45,6,7,8,9,97,6}) {
        h.insert(i);
    }
    h.insert(91);
    cout << h << endl;

    h.del(0);
    cout << h;




    return 0;
}
