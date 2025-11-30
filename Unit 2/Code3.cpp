#include <iostream>
using namespace std;

struct Appointment {
    int start;  // start time in minutes (from 9:00)
    int end;    // end time in minutes
    Appointment* next;
};

Appointment* head = NULL;

void printTime(int minutes) {
    int hr = 9 + minutes / 60;
    int min = minutes % 60;
    if (hr < 10) cout << "0";
    cout << hr << ":";
    if (min < 10) cout << "0";
    cout << min;
}
void displayAppointments() {
    if (head == NULL) {
        cout << "No appointments booked yet.\n";
        return;
    }
    Appointment* temp = head;
    cout << "\nBooked Appointments:\n";
    while (temp != NULL) {
        printTime(temp->start);
        cout << " - ";
        printTime(temp->end);
        cout << endl;
        temp = temp->next;
    }
}
void displayAvailable() {
    cout << "\nAvailable Slots:\n";
    int dayStart = 0;    // 9:00
    int dayEnd = 480;    // till 17:00

    Appointment* temp = head;
    while (temp != NULL) {
        if (dayStart < temp->start) {
            printTime(dayStart);
            cout << " - ";
            printTime(temp->start);
            cout << endl;
        }
        dayStart = temp->end;
        temp = temp->next;
    }
    if (dayStart < dayEnd) {
        printTime(dayStart);
        cout << " - ";
        printTime(dayEnd);
        cout << endl;
    }
}

bool isAvailable(int s, int e) {
    Appointment* temp = head;
    while (temp != NULL) {
        if (!(e <= temp->start || s >= temp->end)) {
            return false; // overlap
        }
        temp = temp->next;
    }
    return true;
}

// book appointment
void bookAppointment(int duration) {
    if (duration < 30 || duration > 120) {
        cout << "Invalid duration! (30-120 mins allowed)\n";
        return;
    }

    int s, e;
    cout << "Enter start time (HH MM, 24hr format): ";
    int hr, min;
    cin >> hr >> min;
    s = (hr - 9) * 60 + min;
    e = s + duration;

    if (s < 0 || e > 480) {
        cout << "Out of working hours (9:00-17:00)!\n";
        return;
    }

    if (!isAvailable(s, e)) {
        cout << "Slot overlaps with existing appointment!\n";
        return;
    }

    Appointment* temp = new Appointment;
    temp->start = s;
    temp->end = e;
    temp->next = head;
    head = temp;

    cout << "Appointment booked.\n";
}

void cancelAppointment() {
    cout << "Enter start time of appointment to cancel (HH MM): ";
    int hr, min;
    cin >> hr >> min;
    int s = (hr - 9) * 60 + min;

    Appointment* temp = head;
    Appointment* prev = NULL;

    while (temp != NULL && temp->start != s) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Appointment not found!\n";
        return;
    }

    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }
    delete temp;
    cout << "Appointment cancelled.\n";
}

// sort by swapping data
void sortByTime() {
    if (head == NULL) return;
    for (Appointment* i = head; i->next != NULL; i = i->next) {
        for (Appointment* j = i->next; j != NULL; j = j->next) {
            if (i->start > j->start) {
                swap(i->start, j->start);
                swap(i->end, j->end);
            }
        }
    }
    cout << "Sorted by time (data swap).\n";
}

// sort using pointer manipulation (without data swap)
void sortByPointer() {
    if (head == NULL || head->next == NULL) return;

    Appointment* sorted = NULL;

    while (head != NULL) {
        Appointment* curr = head;
        head = head->next;

        if (sorted == NULL || curr->start < sorted->start) {
            curr->next = sorted;
            sorted = curr;
        } else {
            Appointment* t = sorted;
            while (t->next != NULL && t->next->start < curr->start) {
                t = t->next;
            }
            curr->next = t->next;
            t->next = curr;
        }
    }
    head = sorted;
    cout << "Sorted by pointer manipulation.\n";
}

int main() {
    int choice, duration;
    while (true) {
        cout << "\n===== Appointment Scheduler =====\n";
        cout << "1. Display booked appointments\n";
        cout << "2. Display available slots\n";
        cout << "3. Book appointment\n";
        cout << "4. Cancel appointment\n";
        cout << "5. Sort by time (swap data)\n";
        cout << "6. Sort by time (pointer manipulation)\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: displayAppointments(); break;
            case 2: displayAvailable(); break;
            case 3:
                cout << "Enter duration in minutes (30-120): ";
                cin >> duration;
                bookAppointment(duration);
                break;
            case 4: cancelAppointment(); break;
            case 5: sortByTime(); break;
            case 6: sortByPointer(); break;
            case 7: cout << "Exiting...\n"; return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}
