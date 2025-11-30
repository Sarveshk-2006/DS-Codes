#include <iostream>
using namespace std;

struct Student {
    char name[50];
    int rollNo;
    float totalMarks;
};

void bubbleSort(Student arr[], int n, int &swaps) {
    swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].rollNo > arr[j + 1].rollNo) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
    }
}

int partition(Student arr[], int low, int high, int &swaps) {
    int pivot = arr[high].rollNo;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j].rollNo < pivot) {
            i++;
            Student temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            swaps++;
        }
    }
    Student temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    swaps++;
    return i + 1;
}

void quickSort(Student arr[], int low, int high, int &swaps) {
    if (low < high) {
        int pi = partition(arr, low, high, swaps);
        quickSort(arr, low, pi - 1, swaps);
        quickSort(arr, pi + 1, high, swaps);
    }
}

void display(Student arr[], int n) {
    cout << "\nRollNo\tName\tMarks\n";
    for (int i = 0; i < n; i++) {
        cout << arr[i].rollNo << "\t" << arr[i].name << "\t" << arr[i].totalMarks << endl;
    }
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student s1[100], s2[100];
    cout << "Enter details (Name RollNo Marks):\n";
    for (int i = 0; i < n; i++) {
        cin >> s1[i].name >> s1[i].rollNo >> s1[i].totalMarks;
        s2[i] = s1[i]; 
    }

    int bubbleSwaps, quickSwaps = 0;

    bubbleSort(s1, n, bubbleSwaps);
    cout << "\nAfter Bubble Sort:";
    display(s1, n);
    cout << "Swaps in Bubble Sort: " << bubbleSwaps << endl;

    quickSort(s2, 0, n - 1, quickSwaps);
    cout << "\nAfter Quick Sort:";
    display(s2, n);
    cout << "Swaps in Quick Sort: " << quickSwaps << endl;

    return 0;
}
