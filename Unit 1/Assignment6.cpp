#include <iostream>
using namespace std;

struct Student {
    string year;    
    char division;   
    string name;     
    int rollNo;      
};
int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;
    Student students[n];
    cout << "Enter details (Year Division Name RollNo):\n";
    for (int i = 0; i < n; i++) {
        cin >> students[i].year >> students[i].division 
            >> students[i].name >> students[i].rollNo;
    }
    string searchYear = "SY";
    char searchDiv = 'B';
    string searchName = "Virat";
    int searchRoll = 18;

    int flag = 0;
    for (int i = 0; i < n; i++) {
        if (students[i].year == searchYear &&
            students[i].division == searchDiv &&
            students[i].name == searchName &&
            students[i].rollNo == searchRoll) {
            
            cout << "\nStudent Found at index " << i << ":\n";
            cout << students[i].year << " " << students[i].division << " "
                 << students[i].name << " " << students[i].rollNo << endl;
            
            flag = 1;
            break;
        }
    }
    if (flag == 0) {
        cout << "\nStudent not found!\n";
    }
    return 0;
}
