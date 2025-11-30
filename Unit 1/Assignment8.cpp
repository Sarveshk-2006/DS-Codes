#include <iostream>
using namespace std;

int passNo = 1; // to track passes of Quick Sort


void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int partition(int arr[], int low, int high, int n) {
    int pivot = arr[(low + high) / 2]; // middle element pivot
    int i = low, j = high;

    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            // swap
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    cout << "Pass " << passNo++ << ": ";
    printArray(arr, n);

    return i;
}
void quickSort(int arr[], int low, int high, int n) {
    if (low < high) {
        int index = partition(arr, low, high, n);

        if (low < index - 1)
            quickSort(arr, low, index - 1, n);

        if (index < high)
            quickSort(arr, index, high, n);
    }
}

void findMinMax(int arr[], int low, int high, int &minVal, int &maxVal) {
    if (low == high) {
        if (arr[low] < minVal) minVal = arr[low];
        if (arr[low] > maxVal) maxVal = arr[low];
        return;
    }

    if (high == low + 1) {
        if (arr[low] < arr[high]) {
            if (arr[low] < minVal) minVal = arr[low];
            if (arr[high] > maxVal) maxVal = arr[high];
        } else {
            if (arr[high] < minVal) minVal = arr[high];
            if (arr[low] > maxVal) maxVal = arr[low];
        }
        return;
    }

    int mid = (low + high) / 2;
    findMinMax(arr, low, mid, minVal, maxVal);
    findMinMax(arr, mid + 1, high, minVal, maxVal);
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    int marks[100];
    cout << "Enter marks of students:\n";
    for (int i = 0; i < n; i++) {
        cin >> marks[i];
    }

    cout << "\n--- Quick Sort Process ---\n";
    quickSort(marks, 0, n - 1, n);

    cout << "\nSorted Marks (Ascending Order):\n";
    printArray(marks, n);

    int minVal = 999999, maxVal = -999999;
    findMinMax(marks, 0, n - 1, minVal, maxVal);

    cout << "\nMinimum Marks: " << minVal << endl;
    cout << "Maximum Marks: " << maxVal << endl;

    return 0;
}
