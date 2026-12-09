// Lab 11 - Task 2: Library Book Management System
// Hash Table (size 10) | Hash function: Book ID % 10 | Collision handling: Separate Chaining (linked lists)
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------- Node of a linked list (one book record) ----------
class BookNode {
public:
    int id;
    string title;
    string author;
    BookNode* next;

    BookNode(int id, const string& title, const string& author)
        : id(id), title(title), author(author), next(nullptr) {}
};

// ---------- Hash Table using Separate Chaining ----------
class BookHashTable {
private:
    static const int SIZE = 10;
    BookNode* table[SIZE];

    int hashFunction(int id) const { return id % SIZE; }

public:
    BookHashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = nullptr;
    }

    ~BookHashTable() {
        for (int i = 0; i < SIZE; i++) {
            BookNode* cur = table[i];
            while (cur != nullptr) {
                BookNode* temp = cur;
                cur = cur->next;
                delete temp;
            }
            table[i] = nullptr;
        }
    }

    // Prevent shallow copies (class owns raw pointers)
    BookHashTable(const BookHashTable&) = delete;
    BookHashTable& operator=(const BookHashTable&) = delete;

    // Insertion: add at the end of the chain at index (ID % 10)
    bool insertRecord(int id, const string& title, const string& author) {
        int index = hashFunction(id);
        for (BookNode* cur = table[index]; cur != nullptr; cur = cur->next) {
            if (cur->id == id) {
                cout << "  [!] Book ID " << id << " already exists. Insert rejected.\n";
                return false;
            }
        }
        BookNode* node = new BookNode(id, title, author);
        if (table[index] == nullptr) {
            table[index] = node;
        } else {
            BookNode* tail = table[index];
            while (tail->next != nullptr) tail = tail->next;
            tail->next = node;
            cout << "  [Collision] ID " << id << " -> index " << index
                 << " (chained after existing record)\n";
        }
        return true;
    }

    // Searching
    BookNode* searchRecord(int id) const {
        for (BookNode* cur = table[hashFunction(id)]; cur != nullptr; cur = cur->next)
            if (cur->id == id) return cur;
        return nullptr;
    }

    void searchAndShow(int id) const {
        BookNode* cur = searchRecord(id);
        if (cur)
            cout << "  Found at index " << hashFunction(id) << ": [" << cur->id << " | " << cur->title << " | " << cur->author << "]\n";
        else
            cout << "  Book ID " << id << " not found.\n";
    }

    // Deletion
    bool deleteRecord(int id) {
        int index = hashFunction(id);
        BookNode* cur = table[index];
        BookNode* prev = nullptr;
        while (cur != nullptr && cur->id != id) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) {
            cout << "  Book ID " << id << " not found. Nothing deleted.\n";
            return false;
        }
        if (prev == nullptr) table[index] = cur->next;   // deleting the head
        else prev->next = cur->next;
        delete cur;
        cout << "  Book ID " << id << " deleted from index " << index << ".\n";
        return true;
    }

    // Updating
    bool updateRecord(int id, const string& title, const string& author) {
        BookNode* node = searchRecord(id);
        if (node == nullptr) {
            cout << "  Book ID " << id << " not found. Nothing updated.\n";
            return false;
        }
        node->title = title;
        node->author = author;
        cout << "  Book ID " << id << " updated successfully.\n";
        return true;
    }

    // Display the hash table (indexes and their linked lists)
    void displayTable() const {
        cout << "\n  ---------------- HASH TABLE (Separate Chaining) ----------------\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "  Index " << i << " : ";
            for (BookNode* cur = table[i]; cur != nullptr; cur = cur->next)
                cout << "[" << cur->id << "] -> ";
            cout << "NULL\n";
        }
        cout << "  ----------------------------------------------------------------\n";
    }

    // Display all Book IDs according to their hash indexes
    void displayAllRecords() const {
        cout << "\n  All books by hash index:\n";
        cout << "  Index : Book ID | Title | Author\n";
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            for (BookNode* cur = table[i]; cur != nullptr; cur = cur->next) {
                cout << "  Index " << i << " : " << cur->id << " | " << cur->title << " | " << cur->author << "\n";
                total++;
            }
        }
        cout << "  Total books = " << total << "\n";
    }
};

int main() {
    BookHashTable ht;

    cout << "=========== TASK 2: LIBRARY BOOK MANAGEMENT SYSTEM ===========\n";

    cout << "\n>> Inserting initial records...\n";
    ht.insertRecord(201, "Data Structures", "Weiss");
    ht.insertRecord(211, "Algorithms", "Cormen");
    ht.insertRecord(221, "C++ Primer", "Lippman");
    ht.insertRecord(202, "Database Systems", "Elmasri");
    ht.insertRecord(212, "Operating Systems", "Tanenbaum");
    ht.insertRecord(222, "Computer Networks", "Kurose");
    ht.insertRecord(203, "Artificial Intelligence", "Russell");
    ht.displayAllRecords();
    ht.displayTable();

    cout << "\n>> Insertion: adding a new book (ID 204)...\n";
    ht.insertRecord(204, "Machine Learning", "Mitchell");
    ht.displayTable();

    cout << "\n>> Duplicate insertion test (ID 201)...\n";
    ht.insertRecord(201, "Duplicate Book", "Nobody");
    ht.displayTable();

    cout << "\n>> Searching for ID 221 (exists) and ID 999 (missing)...\n";
    ht.searchAndShow(221);
    ht.searchAndShow(999);
    ht.displayTable();

    cout << "\n>> Updating ID 211...\n";
    ht.updateRecord(211, "Introduction to Algorithms", "Cormen and Leiserson");
    ht.searchAndShow(211);
    ht.displayTable();

    cout << "\n>> Deleting ID 201 (head of a chain)...\n";
    ht.deleteRecord(201);
    ht.displayTable();

    cout << "\n>> Deleting ID 212 (middle of a chain)...\n";
    ht.deleteRecord(212);
    ht.displayTable();

    cout << "\n>> Deleting ID 555 (does not exist)...\n";
    ht.deleteRecord(555);
    ht.displayTable();

    cout << "\n>> Final records:\n";
    ht.displayAllRecords();
    return 0;
}
