#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* createNode(int val) {
    Node* t = new Node;
    t->data = val;
    t->next = NULL;
    return t;
}

void insertEnd(Node*& head, int val) {
    Node* t = createNode(val);
    if (!head) {
        head = t;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = t;
}

void display(Node* head) {
    while (head) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

void FrontBackSplit(Node* source, Node*& front, Node*& back) {
    if (!source || !source->next) {  // length < 2
        front = source;
        back = NULL;
        return;
    }
    Node* slow = source;
    Node* fast = source->next;

    // Move fast by 2 and slow by 1
    while (fast) {
        fast = fast->next;
        if (fast) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    front = source;
    back = slow->next;
    slow->next = NULL;
}

int main() {
    Node* head = NULL;
    int n, val;
    cout << "Enter number of elements: ";
    cin >> n;
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) {
        cin >> val;
        insertEnd(head, val);
    }

    cout << "Original List: ";
    display(head);

    Node* front = NULL;
    Node* back = NULL;
    FrontBackSplit(head, front, back);

    cout << "Front List: ";
    display(front);
    cout << "Back List: ";
    display(back);

    return 0;
}
