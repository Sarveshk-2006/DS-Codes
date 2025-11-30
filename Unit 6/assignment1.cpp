#include <iostream>
using namespace std;

#define SIZE 10  // Size of hash table

class HashTable {
    int hashTable[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            hashTable[i] = -1;  // Initialize with -1 (empty)
    }

    // Hash function
    int hashFunction(int key) {
        return key % SIZE;
    }

    // Insert key using linear probing
    void insert(int key) {
        int index = hashFunction(key);
        int startIndex = index;

        while (hashTable[index] != -1) {
            cout << "Collision at index " << index << " for key " << key << endl;
            index = (index + 1) % SIZE;  // Linear probing
            if (index == startIndex) {
                cout << "Hash table is full, cannot insert " << key << endl;
                return;
            }
        }
        hashTable[index] = key;
        cout << "Inserted " << key << " at index " << index << endl;
    }

    // Search for a key
    void search(int key) {
        int index = hashFunction(key);
        int startIndex = index;

        while (hashTable[index] != -1) {
            if (hashTable[index] == key) {
                cout << "Key " << key << " found at index " << index << endl;
                return;
            }
            index = (index + 1) % SIZE;
            if (index == startIndex)
                break;
        }
        cout << "Key " << key << " not found in hash table." << endl;
    }

    // Display the hash table
    void display() {
        cout << "\nHash Table contents:\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << " --> ";
            if (hashTable[i] != -1)
                cout << hashTable[i];
            else
                cout << "empty";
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
