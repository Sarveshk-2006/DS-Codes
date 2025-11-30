#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

Node* head = NULL;

Node* createNode(int val) {
    Node* t = new Node;
    t->data = val;
    t->prev = NULL;
    t->next = NULL;
    return t;
}

void insertBeg(int val) {
    Node* t = createNode(val);
    if (!head) {
        head = t;
        return;
    }
    t->next = head;
    head->prev = t;
    head = t;
}

void insertEnd(int val) {
    Node* t = createNode(val);
    if (!head) {
        head = t;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = t;
    t->prev = temp;
}

void insertPos(int val, int pos) {
    if (pos == 1) {
        insertBeg(val);
        return;
    }
    Node* t = createNode(val);
    Node* temp = head;
    for (int i = 1; i < pos - 1 && temp; i++) temp = temp->next;
    if (!temp) {
        cout << "Invalid position\n";
        return;
    }
    t->next = temp->next;
    t->prev = temp;
    if (temp->next) temp->next->prev = t;
    temp->next = t;
}

void deleteBeg() {
    if (!head) {
        cout << "List empty\n";
        return;
    }
    Node* temp = head;
    head = head->next;
    if (head) head->prev = NULL;
    delete temp;
}

void deleteEnd() {
    if (!head) {
        cout << "List empty\n";
        return;
    }
    if (!head->next) {
        delete head;
        head = NULL;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->prev->next = NULL;
    delete temp;
}

void deletePos(int pos) {
    if (!head) {
        cout << "List empty\n";
        return;
    }
    if (pos == 1) {
        deleteBeg();
        return;
    }
    Node* temp = head;
    for (int i = 1; i < pos && temp; i++) temp = temp->next;
    if (!temp) {
        cout << "Invalid position\n";
        return;
    }
    if (temp->next) temp->next->prev = temp->prev;
    if (temp->prev) temp->prev->next = temp->next;
    delete temp;
}

void display() {
    if (!head) {
        cout << "List empty\n";
        return;
    }
    Node* temp = head;
    while (temp) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

int main() {
    int choice, val, pos;
    while (1) {
        cout << "\n--- Doubly Linked List Menu ---\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert at end\n";
        cout << "3. Insert at position\n";
        cout << "4. Delete from beginning\n";
        cout << "5. Delete from end\n";
        cout << "6. Delete from position\n";
        cout << "7. Display\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                insertBeg(val);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> val;
                insertEnd(val);
                break;
            case 3:
                cout << "Enter value and position: ";
                cin >> val >> pos;
                insertPos(val, pos);
                break;
            case 4:
                deleteBeg();
                break;
            case 5:
                deleteEnd();
                break;
            case 6:
                cout << "Enter position: ";
                cin >> pos;
                deletePos(pos);
                break;
            case 7:
                display();
                break;
            case 8:
                return 0;
            default:
                cout << "Invalid choice\n";
        }
    }
    return 0;
}
