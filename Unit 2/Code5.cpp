#include <iostream>
using namespace std;

struct Node {
    int bit;
    Node* prev;
    Node* next;
};

Node* insertEnd(Node* head, int bit) {
    Node* temp = new Node;
    temp->bit = bit;
    temp->next = NULL;
    temp->prev = NULL;
    if (head == NULL) return temp;
    Node* t = head;
    while (t->next != NULL) t = t->next;
    t->next = temp;
    temp->prev = t;
    return head;
}

void display(Node* head) {
    while (head != NULL) {
        cout << head->bit;
        head = head->next;
    }
    cout << endl;
}

Node* onesComplement(Node* head) {
    Node* res = NULL;
    Node* t = head;
    while (t != NULL) {
        res = insertEnd(res, t->bit == 0 ? 1 : 0);
        t = t->next;
    }
    return res;
}

Node* twosComplement(Node* head) {
    Node* one = onesComplement(head);
    Node* t = one;
    while (t->next != NULL) t = t->next;
    int carry = 1;
    while (t != NULL && carry) {
        int sum = t->bit + carry;
        t->bit = sum % 2;
        carry = sum / 2;
        t = t->prev;
    }
    if (carry) {
        Node* newHead = new Node;
        newHead->bit = 1;
        newHead->prev = NULL;
        newHead->next = one;
        one->prev = newHead;
        one = newHead;
    }
    return one;
}

Node* addBinary(Node* a, Node* b) {
    Node* t1 = a, *t2 = b;
    while (t1->next != NULL) t1 = t1->next;
    while (t2->next != NULL) t2 = t2->next;
    Node* res = NULL;
    int carry = 0;
    while (t1 != NULL || t2 != NULL) {
        int x = (t1 ? t1->bit : 0);
        int y = (t2 ? t2->bit : 0);
        int sum = x + y + carry;
        res = insertEnd(res, sum % 2);
        carry = sum / 2;
        if (t1) t1 = t1->prev;
        if (t2) t2 = t2->prev;
    }
    if (carry) res = insertEnd(res, carry);
    Node* rev = NULL;
    Node* t = res;
    while (t != NULL) {
        Node* temp = new Node;
        temp->bit = t->bit;
        temp->next = rev;
        temp->prev = NULL;
        if (rev != NULL) rev->prev = temp;
        rev = temp;
        t = t->next;
    }
    return rev;
}

Node* inputBinary() {
    Node* head = NULL;
    string s;
    cout << "Enter binary number: ";
    cin >> s;
    for (char c : s) {
        head = insertEnd(head, c - '0');
    }
    return head;
}

int main() {
    Node* bin1 = NULL, *bin2 = NULL;
    while (true) {
        cout << "\n1. Enter Binary Number 1\n";
        cout << "2. Display 1's Complement of Binary 1\n";
        cout << "3. Display 2's Complement of Binary 1\n";
        cout << "4. Enter Binary Number 2\n";
        cout << "5. Add Binary 1 and Binary 2\n";
        cout << "6. Exit\n";
        int ch; cin >> ch;
        if (ch == 1) bin1 = inputBinary();
        else if (ch == 2 && bin1) {
            Node* ans = onesComplement(bin1);
            cout << "1's Complement: ";
            display(ans);
        }
        else if (ch == 3 && bin1) {
            Node* ans = twosComplement(bin1);
            cout << "2's Complement: ";
            display(ans);
        }
        else if (ch == 4) bin2 = inputBinary();
        else if (ch == 5 && bin1 && bin2) {
            Node* ans = addBinary(bin1, bin2);
            cout << "Sum: ";
            display(ans);
        }
        else if (ch == 6) break;
        else cout << "Invalid choice or missing input\n";
    }
    return 0;
}
