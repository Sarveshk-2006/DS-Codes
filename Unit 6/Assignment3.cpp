#include <iostream>
using namespace std;

#define SIZE 10   // Hash table size

struct Node {
    int data;
    Node* next;
};

class HashTable {
    Node* table[SIZE];   // Array of linked lists (chains)

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;   // Initialize all heads to NULL
    }

    // Hash function
    int hashFunction(int key) {
        return key % SIZE;
    }

    void insert(int key) {
        int index = hashFunction(key);

        Node* newNode = new Node();
        newNode->data = key;
        newNode->next = NULL;

        if (table[index] == NULL) {
            table[index] = newNode;
            cout << "Inserted " << key << " at index " << index << endl;
        } else {
            cout << "Collision occurred at index " << index << ". Adding " << key << " to linked list.\n";
            Node* temp = table[index];
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newNode;
        }
    }

    // Search key in hash table
    void search(int key) {
        int index = hashFunction(key);
        Node* temp = table[index];
        int pos = 1;

        while (temp != NULL) {
            if (temp->data == key) {
                cout << "Key " << key << " found at index " << index << " (position " << pos << " in chain).\n";
                return;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Key " << key << " not found.\n";
    }

    // Display hash table
    void display() {
        cout << "\nHash Table contents:\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " --> ";
            Node* temp = table[i];
            if (temp == NULL)
                cout << "empty";
            else {
                while (temp != NULL) {
                    cout << temp->data;
                    if (temp->next != NULL)
                        cout << " -> ";
                    temp = temp->next;
                }
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, key;

    do {
        cout << "\nMenu:\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Display\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter key to insert: ";
                cin >> key;
                ht.insert(key);
                break;
            case 2:
                cout << "Enter key to search: ";
                cin >> key;
                ht.search(key);
                break;
            case 3:
                ht.display();
                break;
            case 4:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
