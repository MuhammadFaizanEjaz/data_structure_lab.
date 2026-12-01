#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Order {
public:
    int id;
    string f2;
    string f3;
    bool occupied;

    Order() {
        id = 0;
        f2 = "";
        f3 = "";
        occupied = false;
    }

    Order(int i, string a, string b) {
        id = i;
        f2 = a;
        f3 = b;
        occupied = true;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    Order table[SIZE];

    int hashFunction(int key) {
        return key % SIZE;
    }

public:
    void insert(int id, string a, string b) {
        int index = hashFunction(id);
        int start = index;

        while (table[index].occupied) {
            cout << "Collision: Order ID " << id << " hashed to index " << index << " (occupied)" << endl;
            index = (index + 1) % SIZE;
            if (index == start) {
                cout << "Hash table is full. Cannot insert Order ID " << id << endl;
                return;
            }
        }

        table[index] = Order(id, a, b);
        cout << "Inserted Order ID " << id << " at index " << index << endl;
    }

    void display() {
        cout << endl << "Final Hash Table" << endl;
        cout << left << setw(8) << "Index" << setw(16) << "Order ID" << setw(26) << "Customer Name" << setw(26) << "Product Name" << endl;
        cout << string(70, '-') << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(16) << table[i].id << setw(26) << table[i].f2 << setw(26) << table[i].f3 << endl;
            } else {
                cout << setw(16) << "-" << setw(26) << "-" << setw(26) << "-" << endl;
            }
        }
    }
};

int main() {
    cout << "Online Shopping Order Management System" << endl << endl;
    HashTable ht;
    ht.insert(501, "Ali", "Laptop");
    ht.insert(511, "Ahmed", "Mobile");
    ht.insert(521, "Sara", "Headphones");
    ht.insert(506, "Bilal", "Keyboard");
    ht.insert(516, "Ayesha", "Mouse");
    ht.insert(526, "Hassan", "Monitor");
    ht.insert(508, "Fatima", "Printer");
    ht.insert(518, "Usman", "Tablet");
    ht.display();
    return 0;
}
