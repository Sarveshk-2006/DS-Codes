#include <iostream>
using namespace std;

struct Student {
    int rollNo;
    string name;
    string dept;
};
class StudentHash {
    static const int SIZE = 10;
    Student table[SIZE];

public:
    StudentHash() {
        for (int i = 0; i < SIZE; i++)
            table[i].rollNo = -1; // -1 means empty slot
    }

    int hashFunction(int rollNo) {
        return rollNo % SIZE;
    }

    // Insert student record
    void insertRecord(int rollNo, string name, string dept) {
        int index = hashFunction(rollNo);
        int start = index;

        while (table[index].rollNo != -1 && table[index].rollNo != -2) {
            index = (index + 1) % SIZE; // Linear probing
            if (index == start) {
                cout << "Hash Table is Full!\n";
                return;
            }
        }

        table[index].rollNo = rollNo;
        table[index].name = name;
        table[index].dept = dept;
        cout << "Record inserted successfully!\n";
    }

    void searchRecord(int rollNo) {
        int index = hashFunction(rollNo);
        int start = index;

        while (table[index].rollNo != -1) {
            if (table[index].rollNo == rollNo) {
                cout << "\nStudent Found:\n";
                cout << "Roll No: " << table[index].rollNo
                     << "\nName: " << table[index].name
                     << "\nDepartment: " << table[index].dept << endl;
                return;
            }
            index = (index + 1) % SIZE;
            if (index == start)
                break;
        }

        cout << "Student record not found!\n";
    }

    void deleteRecord(int rollNo) {
        int index = hashFunction(rollNo);
        int start = index;

        while (table[index].rollNo != -1) {
            if (table[index].rollNo == rollNo) {
                table[index].rollNo = -2; // mark as deleted
                cout << "Record deleted successfully!\n";
                return;
            }
            index = (index + 1) % SIZE;
            if (index == start)
                break;
        }

        cout << "Record not found for deletion!\n";
    }

    // Display all records
    void displayRecords() {
        cout << "\nStudent Records:\n";
        for (int i = 0; i < SIZE; i++) {
            if (table[i].rollNo >= 0)
                cout << "[" << i << "] Roll No: " << table[i].rollNo
                     << ", Name: " << table[i].name
                     << ", Dept: " << table[i].dept << endl;
            else
                cout << "[" << i << "] Empty\n";
        }
    }
};

int main() {
    StudentHash h;
    int choice, rollNo;
    string name, dept;

    while (true) {
        cout << "\n1. Insert Student\n2. Search Student\n3. Delete Student\n4. Display All\n5. Exit\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Roll No: ";
                cin >> rollNo;
                cout << "Enter Name: ";
                cin >> name;
                cout << "Enter Department: ";
                cin >> dept;
                h.insertRecord(rollNo, name, dept);
                break;

            case 2:
                cout << "Enter Roll No to Search: ";
                cin >> rollNo;
                h.searchRecord(rollNo);
                break;

            case 3:
                cout << "Enter Roll No to Delete: ";
                cin >> rollNo;
                h.deleteRecord(rollNo);
                break;

            case 4:
                h.displayRecords();
                break;

            case 5:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
