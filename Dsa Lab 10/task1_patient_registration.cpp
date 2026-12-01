#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Patient {
public:
    int id;
    string f2;
    string f3;
    bool occupied;

    Patient() {
        id = 0;
        f2 = "";
        f3 = "";
        occupied = false;
    }

    Patient(int i, string a, string b) {
        id = i;
        f2 = a;
        f3 = b;
        occupied = true;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    Patient table[SIZE];

    int hashFunction(int key) {
        return key % SIZE;
    }

public:
    void insert(int id, string a, string b) {
        int index = hashFunction(id);
        int start = index;

        while (table[index].occupied) {
            cout << "Collision: Patient ID " << id << " hashed to index " << index << " (occupied)" << endl;
            index = (index + 1) % SIZE;
            if (index == start) {
                cout << "Hash table is full. Cannot insert Patient ID " << id << endl;
                return;
            }
        }

        table[index] = Patient(id, a, b);
        cout << "Inserted Patient ID " << id << " at index " << index << endl;
    }

    void display() {
        cout << endl << "Final Hash Table" << endl;
        cout << left << setw(8) << "Index" << setw(16) << "Patient ID" << setw(26) << "Patient Name" << setw(26) << "Disease" << endl;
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
    cout << "Hospital Patient Registration System" << endl << endl;
    HashTable ht;
    ht.insert(201, "Ahmed", "Fever");
    ht.insert(211, "Sara", "Flu");
    ht.insert(221, "Ali", "Diabetes");
    ht.insert(205, "Hassan", "Allergy");
    ht.insert(215, "Ayesha", "Asthma");
    ht.insert(208, "Bilal", "Fever");
    ht.display();
    return 0;
}
