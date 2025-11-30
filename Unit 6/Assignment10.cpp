#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    string dept;
    string company;
    double package;
    string status; // Placed / Unplaced
};

class PlacementPortal {
    vector<Student> table;
    vector<bool> occupied;
    int size;
    int count;

    int hash1(int key) { return key % size; }
    int hash2(int key) { return 7 - (key % 7); }

    double loadFactor() { return (double)count / size; }

    void rehash() {
        cout << "\n⚙️ Load factor exceeded. Rehashing...\n";
        int oldSize = size;
        size *= 2;
        vector<Student> oldTable = table;
        vector<bool> oldOccupied = occupied;

        table.assign(size, Student());
        occupied.assign(size, false);
        count = 0;

        for (int i = 0; i < oldSize; i++) {
            if (oldOccupied[i]) {
                insertRecord(oldTable[i].rollNo, oldTable[i].name, oldTable[i].dept,
                             oldTable[i].company, oldTable[i].package, oldTable[i].status);
            }
        }
    }

public:
    PlacementPortal(int s = 10) {
        size = s;
        table.resize(size);
        occupied.assign(size, false);
        count = 0;
    }

    void insertRecord(int rollNo, string name, string dept,
                      string company, double package, string status) {
        if (loadFactor() > 0.7)
            rehash();

        int index = hash1(rollNo);
        int step = hash2(rollNo);
        int start = index;

        while (occupied[index]) {
            index = (index + step) % size;
            if (index == start) {
                cout << "Hash table full! Cannot insert.\n";
                return;
            }
        }

        table[index] = {rollNo, name, dept, company, package, status};
        occupied[index] = true;
        count++;

        cout << "✅ Record inserted successfully!\n";
    }

    void searchRecord(int rollNo) {
        int index = hash1(rollNo);
        int step = hash2(rollNo);
        int start = index;

        while (occupied[index]) {
            if (table[index].rollNo == rollNo) {
                cout << "\n🎓 Student Found:\n";
                cout << "Roll No: " << table[index].rollNo << "\nName: " << table[index].name
                     << "\nDept: " << table[index].dept << "\nCompany: " << table[index].company
                     << "\nPackage: " << table[index].package << " LPA"
                     << "\nStatus: " << table[index].status << endl;
                return;
            }
            index = (index + step) % size;
            if (index == start)
                break;
        }
        cout << "❌ Student not found.\n";
    }

    void deleteRecord(int rollNo) {
        int index = hash1(rollNo);
        int step = hash2(rollNo);
        int start = index;

        while (occupied[index]) {
            if (table[index].rollNo == rollNo) {
                occupied[index] = false;
                cout << "🗑️ Record deleted successfully!\n";
                count--;
                return;
            }
            index = (index + step) % size;
            if (index == start)
                break;
        }

        cout << "❌ Record not found.\n";
    }

    void displayAll() {
        cout << "\n📋 Placement Records:\n";
        for (int i = 0; i < size; i++) {
            if (occupied[i]) {
                cout << "[" << i << "] "
                     << table[i].rollNo << " | " << table[i].name << " | "
                     << table[i].dept << " | " << table[i].company << " | "
                     << table[i].package << " LPA | " << table[i].status << endl;
            } else {
                cout << "[" << i << "] --- Empty ---\n";
            }
        }
    }
};

int main() {
    PlacementPortal portal;
    int choice, rollNo;
    string name, dept, company, status;
    double package;

    while (true) {
        cout << "\n==== Smart College Placement Portal ====\n";
        cout << "1. Insert Record\n2. Search Record\n3. Delete Record\n4. Display All\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Roll No: ";
                cin >> rollNo;
                cout << "Enter Name: ";
                cin >> name;
                cout << "Enter Department: ";
                cin >> dept;
                cout << "Enter Company: ";
                cin >> company;
                cout << "Enter Package (in LPA): ";
                cin >> package;
                cout << "Enter Status (Placed/Unplaced): ";
                cin >> status;
                portal.insertRecord(rollNo, name, dept, company, package, status);
                break;

            case 2:
                cout << "Enter Roll No to Search: ";
                cin >> rollNo;
                portal.searchRecord(rollNo);
                break;

            case 3:
                cout << "Enter Roll No to Delete: ";
                cin >> rollNo;
                portal.deleteRecord(rollNo);
                break;

            case 4:
                portal.displayAll();
                break;

            case 5:
                cout << "Exiting Portal... 👋\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
