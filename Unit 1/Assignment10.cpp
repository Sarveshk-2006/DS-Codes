#include <iostream>
using namespace std;

struct Employee {
    char name[50];
    float height;
    float weight;
    float avg; 
};

void printEmployees(Employee emp[], int n) {
    for (int i = 0; i < n; i++) {
        cout << emp[i].name << "  Height: " << emp[i].height 
             << "  Weight: " << emp[i].weight 
             << "  Avg: " << emp[i].avg << endl;
    }
    cout << endl;
}
void selectionSort(Employee emp[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (emp[j].avg < emp[minIndex].avg) {
                minIndex = j;
            }
        }
        // swap
        Employee temp = emp[i];
        emp[i] = emp[minIndex];
        emp[minIndex] = temp;
    }
}
void merge(Employee emp[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Employee left[50], right[50]; // temporary arrays

    for (int i = 0; i < n1; i++)
        left[i] = emp[l + i];
    for (int j = 0; j < n2; j++)
        right[j] = emp[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (left[i].avg <= right[j].avg) {
            emp[k] = left[i];
            i++;
        } else {
            emp[k] = right[j];
            j++;
        }
        k++;
    }
    while (i < n1) {
        emp[k++] = left[i++];
    }
    while (j < n2) {
        emp[k++] = right[j++];
    }
}

void mergeSort(Employee emp[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(emp, l, m);
        mergeSort(emp, m + 1, r);
        merge(emp, l, m, r);
    }
}
int main() {
    int n;
    cout << "Enter number of employees: ";
    cin >> n;

    Employee emp[50];

    cout << "Enter employee details (Name Height Weight):\n";
    for (int i = 0; i < n; i++) {
        cin >> emp[i].name >> emp[i].height >> emp[i].weight;
        emp[i].avg = (emp[i].height + emp[i].weight) / 2.0;
    }

    cout << "\nOriginal List:\n";
    printEmployees(emp, n);

    // Selection Sort
    Employee emp1[50];
    for (int i = 0; i < n; i++) emp1[i] = emp[i];

    selectionSort(emp1, n);
    cout << "Sorted using Selection Sort:\n";
    printEmployees(emp1, n);
    // Merge Sort
    Employee emp2[50];
    for (int i = 0; i < n; i++) emp2[i] = emp[i];

    mergeSort(emp2, 0, n - 1);
    cout << "Sorted using Merge Sort:\n";
    printEmployees(emp2, n);

    cout << "\n--- Time Complexity Analysis ---\n";
    cout << "Selection Sort: O(n^2) (worst, average, best)\n";
    cout << "Merge Sort: O(n log n) (worst, average, best)\n";
    cout << "Conclusion: Merge Sort is more efficient for large n,\n";
    cout << "but for very small n, Selection Sort can be simpler.\n";
    return 0;
}
