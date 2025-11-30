#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

Node* createNode(int val) {
    Node* t = new Node;
    t->data = val;
    t->prev = NULL;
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
    t->prev = temp;
}

void display(Node* head) {
    while (head) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

int length(Node* head) {
    int cnt = 0;
    while (head) {
        cnt++;
        head = head->next;
    }
    return cnt;
}

void bubbleSort(Node* head) {
    if (!head) return;
    int n = length(head);
    for (int i = 0; i < n - 1; i++) {
        Node* temp = head;
        for (int j = 0; j < n - i - 1; j++) {
            if (temp->data > temp->next->data) {
                int swap = temp->data;
                temp->data = temp->next->data;
                temp->next->data = swap;
            }
            temp = temp->next;
        }
    }
}

int main() {
    Node* head = NULL;
    int n, val;
    cout << "Enter number of elements: ";
    cin >> n;
    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        insertEnd(head, val);
    }
    cout << "Original List: ";
    display(head);
    bubbleSort(head);
    cout << "Sorted List: ";
    display(head);
    return 0;
}
