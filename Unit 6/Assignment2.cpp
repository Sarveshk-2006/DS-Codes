#include <iostream>
using namespace std;

#define SIZE 10   // Hash table size

// Node structure for linked list
struct Node {
    int data;
    Node* next;
};

class HashTable {
    Node* table[SIZE];  // Array of pointers to linked lists

public:
    HashTable() {
        // Initialize all head pointers to NULL
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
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

        // If bucket is empty, insert directly
        if (table[index] == NULL) {
            table[index] = newNode;
        }
        else {
            // Collision → Insert at end of linked list
            Node* temp = table[index];
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newNode;
            cout << "Collision occurred at index " << index << ". Added key " << key << " using chaining.\n";
        }
    }

    void search(int key) {
        int index = hashFunction(key);
        Node* temp = table[index];
        int pos = 1;

        while (temp != NULL) {
            if (temp->data == key) {
                cout << "Key " << key << " found at index " << index << ", position " << pos << " in chain.\n";
                return;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Key " << key << " not found in hash table.\n";
    }

    // Display the hash table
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
