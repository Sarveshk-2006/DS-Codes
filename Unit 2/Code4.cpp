#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node* next;
};

void insert(Node* &head, string name) {
    Node* temp = new Node;
    temp->name = name;
    temp->next = NULL;
    if (head == NULL) {
        head = temp;
        return;
    }
    Node* t = head;
    while (t->next != NULL) t = t->next;
    t->next = temp;
}

bool search(Node* head, string name) {
    while (head != NULL) {
        if (head->name == name) return true;
        head = head->next;
    }
    return false;
}

void display(Node* head) {
    if (head == NULL) {
        cout << "Empty\n";
        return;
    }
    while (head != NULL) {
        cout << head->name << " ";
        head = head->next;
    }
    cout << endl;
}

Node* both(Node* A, Node* B) {
    Node* res = NULL;
    while (A != NULL) {
        if (search(B, A->name)) insert(res, A->name);
        A = A->next;
    }
    return res;
}

Node* eitherNotBoth(Node* A, Node* B) {
    Node* res = NULL;
    Node* t = A;
    while (t != NULL) {
        if (!search(B, t->name)) insert(res, t->name);
        t = t->next;
    }
    t = B;
    while (t != NULL) {
        if (!search(A, t->name)) insert(res, t->name);
        t = t->next;
    }
    return res;
}

int neither(Node* all, Node* A, Node* B) {
    int cnt = 0;
    while (all != NULL) {
        if (!search(A, all->name) && !search(B, all->name)) cnt++;
        all = all->next;
    }
    return cnt;
}

int main() {
    Node* cricket = NULL;
    Node* football = NULL;
    Node* all = NULL;
    int n;
    string name;
    cout << "Enter total students: ";
    cin >> n;
    cout << "Enter names of all students:\n";
    for (int i = 0; i < n; i++) {
        cin >> name;
        insert(all, name);
    }
    int c;
    cout << "Enter number of students who like Cricket: ";
    cin >> c;
    cout << "Enter their names:\n";
    for (int i = 0; i < c; i++) {
        cin >> name;
        insert(cricket, name);
    }
    int f;
    cout << "Enter number of students who like Football: ";
    cin >> f;
    cout << "Enter their names:\n";
    for (int i = 0; i < f; i++) {
        cin >> name;
        insert(football, name);
    }

    while (true) {
        cout << "\n1. Show both Cricket and Football\n";
        cout << "2. Show either Cricket or Football but not both\n";
        cout << "3. Show count of students liking neither\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        int ch;
        cin >> ch;
        if (ch == 1) {
            Node* ans = both(cricket, football);
            display(ans);
        } else if (ch == 2) {
            Node* ans = eitherNotBoth(cricket, football);
            display(ans);
        } else if (ch == 3) {
            cout << "Neither: " << neither(all, cricket, football) << endl;
        } else if (ch == 4) {
            break;
        } else {
            cout << "Invalid\n";
        }
    }
    return 0;
}
