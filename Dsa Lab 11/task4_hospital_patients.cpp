// Lab 11 - Task 4: Hospital Patient Record Management System
// Hash Table (size 10) | Hash function: Patient ID % 10 | Collision handling: Separate Chaining (linked lists)
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------- Node of a linked list (one patient record) ----------
class PatientNode {
public:
    int id;
    string name;
    int age;
    string doctor;
    PatientNode* next;

    PatientNode(int id, const string& name, int age, const string& doctor)
        : id(id), name(name), age(age), doctor(doctor), next(nullptr) {}
};

// ---------- Hash Table using Separate Chaining ----------
class PatientHashTable {
private:
    static const int SIZE = 10;
    PatientNode* table[SIZE];

    int hashFunction(int id) const { return id % SIZE; }

public:
    PatientHashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = nullptr;
    }

    ~PatientHashTable() {
        for (int i = 0; i < SIZE; i++) {
            PatientNode* cur = table[i];
            while (cur != nullptr) {
                PatientNode* temp = cur;
                cur = cur->next;
                delete temp;
            }
            table[i] = nullptr;
        }
    }

    // Prevent shallow copies (class owns raw pointers)
    PatientHashTable(const PatientHashTable&) = delete;
    PatientHashTable& operator=(const PatientHashTable&) = delete;

    // Insertion: add at the end of the chain at index (ID % 10)
    bool insertRecord(int id, const string& name, int age, const string& doctor) {
        int index = hashFunction(id);
        for (PatientNode* cur = table[index]; cur != nullptr; cur = cur->next) {
            if (cur->id == id) {
                cout << "  [!] Patient ID " << id << " already exists. Insert rejected.\n";
                return false;
            }
        }
        PatientNode* node = new PatientNode(id, name, age, doctor);
        if (table[index] == nullptr) {
            table[index] = node;
        } else {
            PatientNode* tail = table[index];
            while (tail->next != nullptr) tail = tail->next;
            tail->next = node;
            cout << "  [Collision] ID " << id << " -> index " << index
                 << " (chained after existing record)\n";
        }
        return true;
    }

    // Searching
    PatientNode* searchRecord(int id) const {
        for (PatientNode* cur = table[hashFunction(id)]; cur != nullptr; cur = cur->next)
            if (cur->id == id) return cur;
        return nullptr;
    }

    void searchAndShow(int id) const {
        PatientNode* cur = searchRecord(id);
        if (cur)
            cout << "  Found at index " << hashFunction(id) << ": [" << cur->id << " | " << cur->name << " | " << cur->age << " | " << cur->doctor << "]\n";
        else
            cout << "  Patient ID " << id << " not found.\n";
    }

    // Deletion
    bool deleteRecord(int id) {
        int index = hashFunction(id);
        PatientNode* cur = table[index];
        PatientNode* prev = nullptr;
        while (cur != nullptr && cur->id != id) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) {
            cout << "  Patient ID " << id << " not found. Nothing deleted.\n";
            return false;
        }
        if (prev == nullptr) table[index] = cur->next;   // deleting the head
        else prev->next = cur->next;
        delete cur;
        cout << "  Patient ID " << id << " deleted from index " << index << ".\n";
        return true;
    }

    // Updating
    bool updateRecord(int id, const string& name, int age, const string& doctor) {
        PatientNode* node = searchRecord(id);
        if (node == nullptr) {
            cout << "  Patient ID " << id << " not found. Nothing updated.\n";
            return false;
        }
        node->name = name;
        node->age = age;
        node->doctor = doctor;
        cout << "  Patient ID " << id << " updated successfully.\n";
        return true;
    }

    // Display the hash table (indexes and their linked lists)
    void displayTable() const {
        cout << "\n  ---------------- HASH TABLE (Separate Chaining) ----------------\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "  Index " << i << " : ";
            for (PatientNode* cur = table[i]; cur != nullptr; cur = cur->next)
                cout << "[" << cur->id << "] -> ";
            cout << "NULL\n";
        }
        cout << "  ----------------------------------------------------------------\n";
    }

    // Display all patient records
    void displayAllRecords() const {
        cout << "\n  All patient records:\n";
        cout << "  Index : Patient ID | Name | Age | Doctor\n";
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            for (PatientNode* cur = table[i]; cur != nullptr; cur = cur->next) {
                cout << "  Index " << i << " : " << cur->id << " | " << cur->name << " | " << cur->age << " | " << cur->doctor << "\n";
                total++;
            }
        }
        cout << "  Total patients = " << total << "\n";
    }
};

int main() {
    PatientHashTable ht;

    cout << "=========== TASK 4: HOSPITAL PATIENT RECORD MANAGEMENT SYSTEM ===========\n";

    cout << "\n>> Inserting initial records...\n";
    ht.insertRecord(401, "Zara Ahmed", 34, "Dr. Khalid");
    ht.insertRecord(411, "Imran Shah", 52, "Dr. Saima");
    ht.insertRecord(421, "Mariam Noor", 27, "Dr. Khalid");
    ht.insertRecord(402, "Hassan Raza", 45, "Dr. Farooq");
    ht.insertRecord(412, "Laiba Tariq", 8, "Dr. Saima");
    ht.insertRecord(422, "Tariq Mehmood", 63, "Dr. Farooq");
    ht.insertRecord(403, "Amna Bibi", 39, "Dr. Khalid");
    ht.displayAllRecords();
    ht.displayTable();

    cout << "\n>> Insertion: adding a new patient (ID 404)...\n";
    ht.insertRecord(404, "Kamran Aziz", 41, "Dr. Saima");
    ht.displayTable();

    cout << "\n>> Duplicate insertion test (ID 401)...\n";
    ht.insertRecord(401, "Duplicate Patient", 1, "Nobody");
    ht.displayTable();

    cout << "\n>> Searching for ID 422 (exists) and ID 999 (missing)...\n";
    ht.searchAndShow(422);
    ht.searchAndShow(999);
    ht.displayTable();

    cout << "\n>> Updating ID 411...\n";
    ht.updateRecord(411, "Imran Shah", 53, "Dr. Farooq");
    ht.searchAndShow(411);
    ht.displayTable();

    cout << "\n>> Deleting ID 401 (head of a chain)...\n";
    ht.deleteRecord(401);
    ht.displayTable();

    cout << "\n>> Deleting ID 412 (middle of a chain)...\n";
    ht.deleteRecord(412);
    ht.displayTable();

    cout << "\n>> Deleting ID 555 (does not exist)...\n";
    ht.deleteRecord(555);
    ht.displayTable();

    cout << "\n>> Final records:\n";
    ht.displayAllRecords();
    return 0;
}
