#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Registration {
public:
    int id;
    string f2;
    string f3;
    bool occupied;

    Registration() {
        id = 0;
        f2 = "";
        f3 = "";
        occupied = false;
    }

    Registration(int i, string a, string b) {
        id = i;
        f2 = a;
        f3 = b;
        occupied = true;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    Registration table[SIZE];

    int hashFunction(int key) {
        return key % SIZE;
    }

public:
    void insert(int id, string a, string b) {
        int index = hashFunction(id);
        int start = index;

        while (table[index].occupied) {
            cout << "Collision: Registration ID " << id << " hashed to index " << index << " (occupied)" << endl;
            index = (index + 1) % SIZE;
            if (index == start) {
                cout << "Hash table is full. Cannot insert Registration ID " << id << endl;
                return;
            }
        }

        table[index] = Registration(id, a, b);
        cout << "Inserted Registration ID " << id << " at index " << index << endl;
    }

    void display() {
        cout << endl << "Final Hash Table" << endl;
        cout << left << setw(8) << "Index" << setw(16) << "Registration ID" << setw(26) << "Student Name" << setw(26) << "Course Code" << endl;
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
    cout << "University Course Registration System" << endl << endl;
    HashTable ht;
    ht.insert(401, "Usman", "CS101");
    ht.insert(411, "Fatima", "AI201");
    ht.insert(421, "Hamza", "SE301");
    ht.insert(406, "Zain", "CS102");
    ht.insert(416, "Maryam", "AI202");
    ht.insert(426, "Hassan", "SE302");
    ht.insert(408, "Ayesha", "CS103");
    ht.display();
    return 0;
}
