// Lab 11 - Task 1: University Student Record Management System
// Hash Table (size 10) | Hash function: Student ID % 10 | Collision handling: Separate Chaining
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------- Node of a linked list (one student record) ----------
class StudentNode {
public:
    int id;
    string name;
    string department;
    double cgpa;
    StudentNode* next;

    StudentNode(int id, const string& name, const string& department, double cgpa)
        : id(id), name(name), department(department), cgpa(cgpa), next(nullptr) {}
};

// ---------- Hash Table using Separate Chaining ----------
class StudentHashTable {
private:
    static const int SIZE = 10;
    StudentNode* table[SIZE];

    int hashFunction(int id) const { return id % SIZE; }

public:
    StudentHashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = nullptr;
    }

    ~StudentHashTable() {
        for (int i = 0; i < SIZE; i++) {
            StudentNode* cur = table[i];
            while (cur != nullptr) {
                StudentNode* temp = cur;
                cur = cur->next;
                delete temp;
            }
            table[i] = nullptr;
        }
    }

    // Prevent shallow copies (class owns raw pointers)
    StudentHashTable(const StudentHashTable&) = delete;
    StudentHashTable& operator=(const StudentHashTable&) = delete;

    // Insertion: add at the end of the chain at index (ID % 10)
    bool insertStudent(int id, const string& name, const string& dept, double cgpa) {
        int index = hashFunction(id);
        StudentNode* cur = table[index];
        while (cur != nullptr) {
            if (cur->id == id) {
                cout << "  [!] Student ID " << id << " already exists. Insert rejected.\n";
                return false;
            }
            cur = cur->next;
        }
        StudentNode* node = new StudentNode(id, name, dept, cgpa);
        if (table[index] == nullptr) {
            table[index] = node;
        } else {
            StudentNode* tail = table[index];
            while (tail->next != nullptr) tail = tail->next;
            tail->next = node;
            cout << "  [Collision] ID " << id << " -> index " << index
                 << " (chained after existing record)\n";
        }
        return true;
    }

    // Searching
    StudentNode* searchStudent(int id) const {
        StudentNode* cur = table[hashFunction(id)];
        while (cur != nullptr) {
            if (cur->id == id) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    void searchAndShow(int id) const {
        StudentNode* s = searchStudent(id);
        if (s) {
            cout << "  Found at index " << hashFunction(id) << ": [" << s->id << " | "
                 << s->name << " | " << s->department << " | CGPA " << s->cgpa << "]\n";
        } else {
            cout << "  Student ID " << id << " not found.\n";
        }
    }

    // Deletion
    bool deleteStudent(int id) {
        int index = hashFunction(id);
        StudentNode* cur = table[index];
        StudentNode* prev = nullptr;
        while (cur != nullptr && cur->id != id) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) {
            cout << "  Student ID " << id << " not found. Nothing deleted.\n";
            return false;
        }
        if (prev == nullptr) table[index] = cur->next;   // deleting the head
        else prev->next = cur->next;
        delete cur;
        cout << "  Student ID " << id << " deleted from index " << index << ".\n";
        return true;
    }

    // Updating
    bool updateStudent(int id, const string& name, const string& dept, double cgpa) {
        StudentNode* s = searchStudent(id);
        if (s == nullptr) {
            cout << "  Student ID " << id << " not found. Nothing updated.\n";
            return false;
        }
        s->name = name;
        s->department = dept;
        s->cgpa = cgpa;
        cout << "  Student ID " << id << " updated successfully.\n";
        return true;
    }

    int countAtIndex(int index) const {
        int count = 0;
        for (StudentNode* cur = table[index]; cur != nullptr; cur = cur->next) count++;
        return count;
    }

    // Display all indexes with their linked lists
    void display() const {
        cout << "\n  ---------------- HASH TABLE (Separate Chaining) ----------------\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "  Index " << i << " : ";
            if (table[i] == nullptr) {
                cout << "NULL";
            } else {
                for (StudentNode* cur = table[i]; cur != nullptr; cur = cur->next)
                    cout << "[" << cur->id << " " << cur->name << "] -> ";
                cout << "NULL";
            }
            cout << "\n";
        }
        cout << "  ----------------------------------------------------------------\n";
    }

    // Count of students stored at each index
    void displayCounts() const {
        cout << "\n  Students stored at each index:\n";
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            int c = countAtIndex(i);
            total += c;
            cout << "  Index " << i << " -> " << c << " student(s)\n";
        }
        cout << "  Total students in table = " << total << "\n";
    }
};

int main() {
    StudentHashTable ht;

    cout << "=========== TASK 1: STUDENT RECORD MANAGEMENT SYSTEM ===========\n";

    cout << "\n>> Inserting initial student records...\n";
    ht.insertStudent(105, "Ali",    "BSDS", 3.45);
    ht.insertStudent(115, "Sara",   "BSAI", 3.80);
    ht.insertStudent(125, "Ahmed",  "BSDS", 3.10);
    ht.insertStudent(135, "Hina",   "BSCS", 3.62);
    ht.insertStudent(106, "Usman",  "BSAI", 2.95);
    ht.insertStudent(116, "Fatima", "BSDS", 3.90);
    ht.insertStudent(126, "Zain",   "BSCS", 3.25);
    ht.display();
    ht.displayCounts();

    cout << "\n>> Insertion of a new student (ID 107)...\n";
    ht.insertStudent(107, "Bilal", "BSDS", 3.55);
    ht.display();

    cout << "\n>> Duplicate insertion test (ID 105)...\n";
    ht.insertStudent(105, "Duplicate", "BSDS", 1.00);

    cout << "\n>> Searching...\n";
    ht.searchAndShow(125);
    ht.searchAndShow(999);

    cout << "\n>> Updating student ID 115...\n";
    ht.updateStudent(115, "Sara Khan", "BSDS", 3.95);
    ht.searchAndShow(115);
    ht.updateStudent(777, "Nobody", "NA", 0.0);

    cout << "\n>> Deleting student ID 125 (middle of chain)...\n";
    ht.deleteStudent(125);
    cout << ">> Deleting student ID 105 (head of chain)...\n";
    ht.deleteStudent(105);
    ht.deleteStudent(888);

    cout << "\n>> Final hash table:\n";
    ht.display();
    ht.displayCounts();
    return 0;
}
