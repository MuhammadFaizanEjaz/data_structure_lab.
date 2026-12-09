// Lab 11 - Task 3: Employee Record Management System
// Hash Table (size 10) | Hash function: Employee ID % 10 | Collision handling: Separate Chaining (linked lists)
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------- Node of a linked list (one employee record) ----------
class EmployeeNode {
public:
    int id;
    string name;
    double salary;
    EmployeeNode* next;

    EmployeeNode(int id, const string& name, double salary)
        : id(id), name(name), salary(salary), next(nullptr) {}
};

// ---------- Hash Table using Separate Chaining ----------
class EmployeeHashTable {
private:
    static const int SIZE = 10;
    EmployeeNode* table[SIZE];

    int hashFunction(int id) const { return id % SIZE; }

public:
    EmployeeHashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = nullptr;
    }

    ~EmployeeHashTable() {
        for (int i = 0; i < SIZE; i++) {
            EmployeeNode* cur = table[i];
            while (cur != nullptr) {
                EmployeeNode* temp = cur;
                cur = cur->next;
                delete temp;
            }
            table[i] = nullptr;
        }
    }

    // Prevent shallow copies (class owns raw pointers)
    EmployeeHashTable(const EmployeeHashTable&) = delete;
    EmployeeHashTable& operator=(const EmployeeHashTable&) = delete;

    // Insertion: add at the end of the chain at index (ID % 10)
    bool insertRecord(int id, const string& name, double salary) {
        int index = hashFunction(id);
        for (EmployeeNode* cur = table[index]; cur != nullptr; cur = cur->next) {
            if (cur->id == id) {
                cout << "  [!] Employee ID " << id << " already exists. Insert rejected.\n";
                return false;
            }
        }
        EmployeeNode* node = new EmployeeNode(id, name, salary);
        if (table[index] == nullptr) {
            table[index] = node;
        } else {
            EmployeeNode* tail = table[index];
            while (tail->next != nullptr) tail = tail->next;
            tail->next = node;
            cout << "  [Collision] ID " << id << " -> index " << index
                 << " (chained after existing record)\n";
        }
        return true;
    }

    // Searching
    EmployeeNode* searchRecord(int id) const {
        for (EmployeeNode* cur = table[hashFunction(id)]; cur != nullptr; cur = cur->next)
            if (cur->id == id) return cur;
        return nullptr;
    }

    void searchAndShow(int id) const {
        EmployeeNode* cur = searchRecord(id);
        if (cur)
            cout << "  Found at index " << hashFunction(id) << ": [" << cur->id << " | " << cur->name << " | " << cur->salary << "]\n";
        else
            cout << "  Employee ID " << id << " not found.\n";
    }

    // Deletion
    bool deleteRecord(int id) {
        int index = hashFunction(id);
        EmployeeNode* cur = table[index];
        EmployeeNode* prev = nullptr;
        while (cur != nullptr && cur->id != id) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) {
            cout << "  Employee ID " << id << " not found. Nothing deleted.\n";
            return false;
        }
        if (prev == nullptr) table[index] = cur->next;   // deleting the head
        else prev->next = cur->next;
        delete cur;
        cout << "  Employee ID " << id << " deleted from index " << index << ".\n";
        return true;
    }

    // Updating
    bool updateRecord(int id, const string& name, double salary) {
        EmployeeNode* node = searchRecord(id);
        if (node == nullptr) {
            cout << "  Employee ID " << id << " not found. Nothing updated.\n";
            return false;
        }
        node->name = name;
        node->salary = salary;
        cout << "  Employee ID " << id << " updated successfully.\n";
        return true;
    }

    // Display the hash table (indexes and their linked lists)
    void displayTable() const {
        cout << "\n  ---------------- HASH TABLE (Separate Chaining) ----------------\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "  Index " << i << " : ";
            for (EmployeeNode* cur = table[i]; cur != nullptr; cur = cur->next)
                cout << "[" << cur->id << "] -> ";
            cout << "NULL\n";
        }
        cout << "  ----------------------------------------------------------------\n";
    }

    // Display all employee records
    void displayAllRecords() const {
        cout << "\n  All employee records:\n";
        cout << "  Index : Employee ID | Name | Salary\n";
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            for (EmployeeNode* cur = table[i]; cur != nullptr; cur = cur->next) {
                cout << "  Index " << i << " : " << cur->id << " | " << cur->name << " | " << cur->salary << "\n";
                total++;
            }
        }
        cout << "  Total employees = " << total << "\n";
    }
};

int main() {
    EmployeeHashTable ht;

    cout << "=========== TASK 3: EMPLOYEE RECORD MANAGEMENT SYSTEM ===========\n";

    cout << "\n>> Inserting initial records...\n";
    ht.insertRecord(301, "Ahmed Raza", 85000.0);
    ht.insertRecord(311, "Sana Malik", 92000.0);
    ht.insertRecord(321, "Bilal Hussain", 78000.0);
    ht.insertRecord(302, "Ayesha Khan", 105000.0);
    ht.insertRecord(312, "Hamza Ali", 67000.0);
    ht.insertRecord(322, "Noor Fatima", 88000.0);
    ht.displayAllRecords();
    ht.displayTable();

    cout << "\n>> Insertion: adding a new employee (ID 303)...\n";
    ht.insertRecord(303, "Usman Tariq", 72000.0);
    ht.displayTable();

    cout << "\n>> Duplicate insertion test (ID 301)...\n";
    ht.insertRecord(301, "Duplicate Employee", 1.0);
    ht.displayTable();

    cout << "\n>> Searching for ID 312 (exists) and ID 999 (missing)...\n";
    ht.searchAndShow(312);
    ht.searchAndShow(999);
    ht.displayTable();

    cout << "\n>> Updating ID 321...\n";
    ht.updateRecord(321, "Bilal Hussain", 95000.0);
    ht.searchAndShow(321);
    ht.displayTable();

    cout << "\n>> Deleting ID 301 (head of a chain)...\n";
    ht.deleteRecord(301);
    ht.displayTable();

    cout << "\n>> Deleting ID 312 (middle of a chain)...\n";
    ht.deleteRecord(312);
    ht.displayTable();

    cout << "\n>> Deleting ID 555 (does not exist)...\n";
    ht.deleteRecord(555);
    ht.displayTable();

    cout << "\n>> Final records:\n";
    ht.displayAllRecords();
    return 0;
}
