#include <iostream>
using namespace std;

struct Seat {
    int seatNo;          // seat number in a row (1-8)
    bool booked;         // true if seat is booked
    Seat* next;
    Seat* prev;
};

Seat* createRow(int rowNo) {
    Seat* head = NULL;
    Seat* last = NULL;

    for (int i = 1; i <= 8; i++) {
        Seat* temp = new Seat;
        temp->seatNo = i;
        temp->booked = false;  // initially free
        temp->next = NULL;
        temp->prev = NULL;

        if (head == NULL) {
            head = temp;
            last = temp;
        } else {
            last->next = temp;
            temp->prev = last;
            last = temp;
        }
    }
    
    head->prev = last;
    last->next = head;
    return head;
}

void displayRow(Seat* head, int rowNo) {
    cout << "Row " << rowNo + 1 << ": ";
    Seat* temp = head;
    int count = 0;
    do {
        if (temp->booked)
            cout << "[X] ";  // booked
        else
            cout << "[" << temp->seatNo << "] ";
        temp = temp->next;
        count++;
    } while (temp != head && count < 8);
    cout << endl;
}

void displayHall(Seat* rows[]) {
    cout << "\n--- Current Seat Layout (X = booked) ---\n";
    for (int i = 0; i < 8; i++) {
        displayRow(rows[i], i);
    }
}

void bookSeat(Seat* rowHead, int seatNo) {
    Seat* temp = rowHead;
    int count = 1;
    while (count < seatNo) {
        temp = temp->next;
        count++;
    }
    if (temp->booked) {
        cout << "Seat already booked!\n";
    } else {
        temp->booked = true;
        cout << "Seat booked successfully.\n";
    }
}

void cancelSeat(Seat* rowHead, int seatNo) {
    Seat* temp = rowHead;
    int count = 1;
    while (count < seatNo) {
        temp = temp->next;
        count++;
    }
    if (!temp->booked) {
        cout << "Seat is already empty.\n";
    } else {
        temp->booked = false;
        cout << "Booking cancelled.\n";
    }
}

int main() {
    Seat* rows[8];
    // create all rows
    for (int i = 0; i < 8; i++) {
        rows[i] = createRow(i);
    }

    rows[0]->booked = true;              // row 1, seat 1
    rows[3]->next->next->booked = true;  // row 4, seat 3
    rows[5]->next->booked = true;        // row 6, seat 2

    int choice;
    while (true) {
        cout << "\n==== Galaxy Multiplex Menu ====\n";
        cout << "1. Display Seats\n";
        cout << "2. Book Seat\n";
        cout << "3. Cancel Booking\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            displayHall(rows);
        } else if (choice == 2) {
            int row, seat;
            cout << "Enter row (1-8): ";
            cin >> row;
            cout << "Enter seat (1-8): ";
            cin >> seat;
            if (row < 1 || row > 8 || seat < 1 || seat > 8) {
                cout << "Invalid input!\n";
            } else {
                bookSeat(rows[row - 1], seat);
            }
        } else if (choice == 3) {
            int row, seat;
            cout << "Enter row (1-8): ";
            cin >> row;
            cout << "Enter seat (1-8): ";
            cin >> seat;
            if (row < 1 || row > 8 || seat < 1 || seat > 8) {
                cout << "Invalid input!\n";
            } else {
                cancelSeat(rows[row - 1], seat);
            }
        } else if (choice == 4) {
            cout << "Thank you for using Galaxy Multiplex system!\n";
            break;
        } else {
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}
