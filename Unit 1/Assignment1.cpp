#include <iostream>
using namespace std;

int main() {
    char str1[100], str2[100], str3[200];
    int choice, i, j, len;

    cout << "Enter first string: ";
    cin.getline(str1, 100);
    cout << "Enter second string: ";
    cin.getline(str2, 100);

    do {
        cout << "\n1. Find Length of Strings";
        cout << "\n2. Copy String";
        cout << "\n3. Reverse String";
        cout << "\n4. Concatenate Strings";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: 
                len = 0; i = 0;
                while (str1[i] != '\0') { 
                    len++; i++;
                 }
                cout << "Length of first string = " << len;

                len = 0; i = 0;
                while (str2[i] != '\0') {
                     len++; i++;
                     }
                cout << "\nLength of second string = " << len;
                break;

            case 2: 
                i = 0;
                while (str1[i] != '\0') {
                    str3[i] = str1[i];
                    i++;
                }
                str3[i] = '\0';
                cout << "Copied string (str1 -> str3): " << str3;
                break;

            case 3: 
                len = 0;
                while (str1[len] != '\0') {
                     len++; 
                    }
                for (i = 0, j = len - 1; i < j; i++, j--) {
                    char temp = str1[i];
                    str1[i] = str1[j];
                    str1[j] = temp;
                }
                cout << "Reversed first string: " << str1;
                break;

            case 4: 
                i = 0;
                while (str1[i] != '\0') { str3[i] = str1[i]; i++; }
                j = 0;
                while (str2[j] != '\0') {
                    str3[i] = str2[j];
                    i++; j++;
                }
                str3[i] = '\0';
                cout << "Concatenated string: " << str3;
                break;

            case 5:
                cout << "Exiting program...";
                break;

            default:
                cout << "Invalid choice! Try again.";
        }
    } while (choice != 5);

    return 0;
}
