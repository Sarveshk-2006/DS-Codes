#include <iostream>
using namespace std;

struct Faculty {
    int id;
    string name;
    string dept;
};

class FacultyHash {
    static const int SIZE = 10;   // hash table size
    Faculty table[SIZE];

public:
    FacultyHash() {
        for (int i = 0; i < SIZE; i++) {
            table[i].id = -1;   // empty slot
        }
    }

    int hashFunction(int id) {
        return id % SIZE;       // MOD function
    }

    void insertRecord(int id, string name, string dept) {
        int index = hashFunction(id);
        int start = index;      // to detect full table

        while (table[index].id != -1) {
            index = (index + 1) % SIZE;
            if (index == start) {
                cout << "Hash Table is Full!\n";
                return;
            }
        }

        table[index].id = id;
        table[index].name = name;
        table[index].dept = dept;
        cout << "Record inserted successfully!\n";
    }

    void searchRecord(int id) {
        int index = hashFunction(id);
        int start = index;

        while (table[index].id != -1) {
            if (table[index].id == id) {
                cout << "\nFaculty Found:\n";
                cout << "ID: " << table[index].id << "\nName: " << table[index].name 
                     << "\nDepartment: " << table[index].dept << endl;
                return;
            }
            index = (index + 1) % SIZE;
            if (index == start) break;
        }

        cout << "Faculty record not found!\n";
    }

    void displayRecords() {
        cout << "\nFaculty Records:\n";
        for (int i = 0; i < SIZE; i++) {
            if (table[i].id != -1)
                cout << "[" << i << "] ID: " << table[i].id << ", Name: " 
                     << table[i].name << ", Dept: " << table[i].dept << endl;
        }
    }
};

int main() {
    FacultyHash h;
    int choice, id;
    string name, dept;

    while (true) {
        cout << "\n1. Insert Faculty Record\n2. Search Faculty\n3. Display All Records\n4. Exit\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Faculty ID: ";
                cin >> id;
                cout << "Enter Faculty Name: ";
                cin >> name;
                cout << "Enter Department: ";
                cin >> dept;
                h.insertRecord(id, name, dept);
                break;

            case 2:
                cout << "Enter Faculty ID to Search: ";
                cin >> id;
                h.searchRecord(id);
                break;

            case 3:
                h.displayRecords();
                break;

            case 4:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
