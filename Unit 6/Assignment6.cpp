#include <iostream>
using namespace std;

struct Faculty {
    int id;
    string name;
    string dept;
    Faculty* next;   // For chaining
};

class FacultyHash {
    static const int SIZE = 10;
    Faculty* table[SIZE];

public:
    FacultyHash() {
        for (int i = 0; i < SIZE; i++)
            table[i] = nullptr;
    }

    int hashFunction(int id) {
        return id % SIZE;  // Divide method
    }

    void insertRecord(int id, string name, string dept) {
        int index = hashFunction(id);
        Faculty* newNode = new Faculty{id, name, dept, nullptr};

        // If slot empty — directly insert
        if (table[index] == nullptr) {
            table[index] = newNode;
            cout << "Record inserted successfully!\n";
            return;
        }

        // Collision occurred — Linear Probing without Replacement
        int start = index;
        do {
            index = (index + 1) % SIZE;
            if (table[index] == nullptr) {
                table[index] = newNode;
                cout << "Collision handled using Linear Probing!\n";
                return;
            }
        } while (index != start);

        cout << "Hash Table is Full!\n";
    }

    void searchRecord(int id) {
        int index = hashFunction(id);
        int start = index;

        // Search through primary slot and probe if necessary
        do {
            Faculty* temp = table[index];
            while (temp != nullptr) {
                if (temp->id == id) {
                    cout << "\nFaculty Found:\n";
                    cout << "ID: " << temp->id << "\nName: " << temp->name
                         << "\nDepartment: " << temp->dept << endl;
                    return;
                }
                temp = temp->next;
            }
            index = (index + 1) % SIZE;
        } while (index != start);

        cout << "Faculty record not found!\n";
    }

    void displayRecords() {
        cout << "\nFaculty Records:\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "[" << i << "]: ";
            Faculty* temp = table[i];
            if (!temp)
                cout << "Empty\n";
            else {
                while (temp != nullptr) {
                    cout << "-> (ID: " << temp->id << ", Name: " << temp->name
                         << ", Dept: " << temp->dept << ") ";
                    temp = temp->next;
                }
                cout << endl;
            }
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
