#include <iostream>
#include <string>
using namespace std;

struct Node {
    int prn;
    string name;
    Node* next;
};

Node* createMember(int prn, string name) {
    Node* temp = new Node;
    temp->prn = prn;
    temp->name = name;
    temp->next = NULL;
    return temp;
}
void addPresident(Node* &head, int prn, string name) {
    Node* temp = createMember(prn, name);
    temp->next = head;
    head = temp;
}

void addSecretary(Node* &head, int prn, string name) {
    Node* temp = createMember(prn, name);
    if (head == NULL) {
        head = temp;
    } else {
        Node* t = head;
        while (t->next != NULL) t = t->next;
        t->next = temp;
    }
}

void addMember(Node* &head, int prn, string name) {
    if (head == NULL) {
        cout << "List empty! First add President.\n";
        return;
    }
    Node* temp = createMember(prn, name);
    Node* t = head;
    while (t->next->next != NULL) { // before secretary
        t = t->next;
    }
    temp->next = t->next;
    t->next = temp;
}

void deleteMember(Node* &head, int prn) {
    if (head == NULL) {
        cout << "List empty!\n";
        return;
    }
    if (head->prn == prn) { // delete president
        Node* t = head;
        head = head->next;
        delete t;
        cout << "President deleted.\n";
        return;
    }
    Node* prev = NULL;
    Node* curr = head;
    while (curr != NULL && curr->prn != prn) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) {
        cout << "Member with PRN " << prn << " not found!\n";
        return;
    }
    prev->next = curr->next;
    delete curr;
    cout << "Member deleted.\n";
}

int countMembers(Node* head) {
    int cnt = 0;
    while (head != NULL) {
        cnt++;
        head = head->next;
    }
    return cnt;
}

void display(Node* head) {
    if (head == NULL) {
        cout << "No members!\n";
        return;
    }
    cout << "\nVertex Club Members:\n";
    while (head != NULL) {
        cout << head->prn << " - " << head->name << endl;
        head = head->next;
    }
}

Node* concat(Node* head1, Node* head2) {
    if (head1 == NULL) return head2;
    Node* t = head1;
    while (t->next != NULL) t = t->next;
    t->next = head2;
    return head1;
}

void reverse(Node* &head) {
    Node* prev = NULL, *curr = head, *next = NULL;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    head = prev;
}

void search(Node* head, int prn) {
    while (head != NULL) {
        if (head->prn == prn) {
            cout << "Found member: " << head->name << endl;
            return;
        }
        head = head->next;
    }
    cout << "Member with PRN " << prn << " not found!\n";
}

void sortList(Node* &head) {
    if (head == NULL) return;
    for (Node* i = head; i->next != NULL; i = i->next) {
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (i->prn > j->prn) {
                swap(i->prn, j->prn);
                swap(i->name, j->name);
            }
        }
    }
}

int main() {
    Node* divA = NULL;
    int choice, prn;
    string name;

    while (true) {
        cout << "\n==== Vertex Club Menu ====\n";
        cout << "1. Add President\n2. Add Secretary\n3. Add Member\n";
        cout << "4. Delete Member\n5. Display Members\n6. Count Members\n";
        cout << "7. Reverse List\n8. Search by PRN\n9. Sort by PRN\n";
        cout << "10. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter PRN and Name: ";
                cin >> prn >> name;
                addPresident(divA, prn, name);
                break;
            case 2:
                cout << "Enter PRN and Name: ";
                cin >> prn >> name;
                addSecretary(divA, prn, name);
                break;
            case 3:
                cout << "Enter PRN and Name: ";
                cin >> prn >> name;
                addMember(divA, prn, name);
                break;
            case 4:
                cout << "Enter PRN to delete: ";
                cin >> prn;
                deleteMember(divA, prn);
                break;
            case 5:
                display(divA);
                break;
            case 6:
                cout << "Total members: " << countMembers(divA) << endl;
                break;
            case 7:
                reverse(divA);
                cout << "List reversed.\n";
                break;
            case 8:
                cout << "Enter PRN to search: ";
                cin >> prn;
                search(divA, prn);
                break;
            case 9:
                sortList(divA);
                cout << "List sorted by PRN.\n";
                break;
            case 10:
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}


  