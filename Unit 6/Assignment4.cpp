#include <iostream>
using namespace std;

struct Student {
    int rollNo;
    string name;
};

class StudentHash {
    static const int SIZE = 10;  // Size of hash table
    Student table[SIZE];

public:
    StudentHash() {
        for (int i = 0; i < SIZE; i++) {
            table[i].rollNo = -1; // -1 means empty
        }
    }

    int hashFunction(int rollNo) {
        return rollNo % SIZE;
    }

    void insertRecord(int rollNo, string name) {
        int index = hashFunction(rollNo);
        if (table[index].rollNo == -1) {
            table[index].rollNo = rollNo;
            table[index].name = name;
            cout << "Record inserted successfully!\n";
        } else {
            cout << "Collision occurred! Try another roll number.\n";
        }
    }

    void searchRecord(int rollNo) {
        int index = hashFunction(rollNo);
        if (table[index].rollNo == rollNo) {
            cout << "Record Found: " << table[index].name << " (Roll No: " << table[index].rollNo << ")\n";
        } else {
            cout << "Record not found!\n";
        }
    }

    void displayRecords() {
        cout << "\nStored Records:\n";
        for (int i = 0; i < SIZE; i++) {
            if (table[i].rollNo != -1)
                cout << "Index " << i << " -> Roll No: " << table[i].rollNo << ", Name: " << table[i].name << endl;
        }
    }
};

int main() {
    StudentHash s;
    int choice, rollNo;
    string name;

    while (true) {
        cout << "\n1. Insert Record\n2. Search Record\n3. Display Records\n4. Exit\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Roll Number: ";
                cin >> rollNo;
                cout << "Enter Name: ";
                cin >> name;
                s.insertRecord(rollNo, name);
                break;

            case 2:
                cout << "Enter Roll Number to Search: ";
                cin >> rollNo;
                s.searchRecord(rollNo);
                break;

            case 3:
                s.displayRecords();
                break;

            case 4:
                cout << "Exiting program.\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
