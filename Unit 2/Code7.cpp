#include <iostream>
using namespace std;

struct Node {
    int coeff, pow;
    Node* next;
};

Node* createNode(int c, int p) {
    Node* t = new Node;
    t->coeff = c;
    t->pow = p;
    t->next = NULL;
    return t;
}

void insert(Node*& head, int c, int p) {
    Node* t = createNode(c, p);
    if (!head)
        head = t;
    else {
        Node* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = t;
    }
}

Node* addPoly(Node* p1, Node* p2) {
    Node* res = NULL;
    while (p1 && p2) {
        if (p1->pow == p2->pow) {
            insert(res, p1->coeff + p2->coeff, p1->pow);
            p1 = p1->next;
            p2 = p2->next;
        } else if (p1->pow > p2->pow) {
            insert(res, p1->coeff, p1->pow);
            p1 = p1->next;
        } else {
            insert(res, p2->coeff, p2->pow);
            p2 = p2->next;
        }
    }
    while (p1) {
        insert(res, p1->coeff, p1->pow);
        p1 = p1->next;
    }
    while (p2) {
        insert(res, p2->coeff, p2->pow);
        p2 = p2->next;
    }
    return res;
}

void display(Node* head) {
    while (head) {
        cout << head->coeff << "x^" << head->pow;
        head = head->next;
        if (head) cout << " + ";
    }
    cout << endl;
}

int main() {
    Node* poly1 = NULL;
    Node* poly2 = NULL;

    insert(poly1, 3, 3);
    insert(poly1, 2, 2);
    insert(poly1, 5, 0);

    insert(poly2, 4, 3);
    insert(poly2, 1, 1);
    insert(poly2, 2, 0);

    cout << "Polynomial 1: ";
    display(poly1);

    cout << "Polynomial 2: ";
    display(poly2);

    Node* sum = addPoly(poly1, poly2);
    cout << "Sum: ";
    display(sum);
    return 0;
}
