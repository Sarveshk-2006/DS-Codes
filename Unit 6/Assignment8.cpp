#include <iostream>
#include <cmath>
using namespace std;

struct Employee {
    int id;
    string name;
    string dept;
};

class EmployeeHash {
    static const int SIZE = 10;
    Employee table[SIZE];

public:
    EmployeeHash() {
        for (int i = 0; i < SIZE; i++)
            table[i].id = -1;  // -1 indicates empty slot
    }

    // --- Mid-Square Hash Function ---
    int hashFunction(int key) {
        long long square = (long long)key * key;
        string s = to_string(square);
        int len = s.length();

        // Take middle 2 digits (for example)
        int mid;
        if (len == 1)
            mid = square;
        else if (len % 2 == 0)
            mid = stoi(s.substr((len / 2) - 1, 2));
        else
            mid = stoi(s.substr(len / 2, 2));

        return mid % SIZE; // final index
    }

    void insertRecord(int id, string name, string dept) {
        int index = hashFunction(id);
        int start = index;

        // Linear probing if collision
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
        cout << "Record inserted successfully at index " << index << "!\n";
    }

    void searchRecord(int id) {
        int index = hashFunction(id);
        int start = index;

        while (table[index].id != -1) {
            if (table[index].id == id) {
                cout << "\nEmployee Found:\n";
                cout << "ID: " << table[index].id
                     << "\nName: " << table[index].name
                     << "\nDepartment: " << table[index].dept << endl;
                return;
            }
            index = (index + 1) % SIZE;
            if (index == start)
                break;
        }

        cout << "Employee record not found!\n";
    }

    void displayRecords() {
        cout << "\nEmployee Records in Hash Table:\n";
        for (int i = 0; i < SIZE; i++) {
            if (table[i].id != -1)
                cout << "[" << i << "] ID: " << table[i].id << ", Name: " << table[i].name
                     << ", Dept: " << table[i].dept << endl;
            else
                cout << "[" << i << "] Empty\n";
        }
    }
};

int main() {
    EmployeeHash h;
    int choice, id;
    string name, dept;

    while (true) {
        cout << "\n1. Insert Employee Record\n2. Search Employee\n3. Display All Records\n4. Exit\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Employee ID: ";
                cin >> id;
                cout << "Enter Employee Name: ";
                cin >> name;
                cout << "Enter Department: ";
                cin >> dept;
                h.insertRecord(id, name, dept);
                break;

            case 2:
                cout << "Enter Employee ID to Search: ";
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
