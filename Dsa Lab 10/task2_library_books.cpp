#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Book {
public:
    int id;
    string f2;
    string f3;
    bool occupied;

    Book() {
        id = 0;
        f2 = "";
        f3 = "";
        occupied = false;
    }

    Book(int i, string a, string b) {
        id = i;
        f2 = a;
        f3 = b;
        occupied = true;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    Book table[SIZE];

    int hashFunction(int key) {
        return key % SIZE;
    }

public:
    void insert(int id, string a, string b) {
        int index = hashFunction(id);
        int start = index;

        while (table[index].occupied) {
            cout << "Collision: Book ID " << id << " hashed to index " << index << " (occupied)" << endl;
            index = (index + 1) % SIZE;
            if (index == start) {
                cout << "Hash table is full. Cannot insert Book ID " << id << endl;
                return;
            }
        }

        table[index] = Book(id, a, b);
        cout << "Inserted Book ID " << id << " at index " << index << endl;
    }

    void display() {
        cout << endl << "Final Hash Table" << endl;
        cout << left << setw(8) << "Index" << setw(16) << "Book ID" << setw(26) << "Book Title" << setw(26) << "Author Name" << endl;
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
    cout << "Library Book Management System" << endl << endl;
    HashTable ht;
    ht.insert(301, "Data Structures", "Mark Allen");
    ht.insert(311, "C++ Programming", "Bjarne");
    ht.insert(321, "Database Systems", "Elmasri");
    ht.insert(305, "Computer Networks", "Tanenbaum");
    ht.insert(315, "Operating Systems", "Galvin");
    ht.insert(308, "Artificial Intelligence", "Russell");
    ht.display();
    return 0;
}
