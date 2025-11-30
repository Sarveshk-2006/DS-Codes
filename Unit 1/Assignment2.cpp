#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter order of Magic Square (n): ";
    cin >> n;

    int square[50][50] = {0};

    // Odd order (n = 3, 5, 7, ...)
    if (n % 2 == 1) {
        int i = 0, j = n / 2;

        for (int num = 1; num <= n * n;) {
            if (i < 0 && j == n) {
                i += 2; j--;
            }
            if (i < 0) i = n - 1;
            if (j == n) j = 0;

            if (square[i][j] != 0) {
                i += 2; j--;
                continue;
            }
            square[i][j] = num++;
            i--; j++;
        }

        cout << "\nMagic Square of order " << n << ":\n";
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                cout << square[r][c] << "\t";
            }
            cout << endl;
        }
    }

    // Doubly even order (n divisible by 4, like 4, 8, 12...)
    else if (n % 4 == 0) {
        int num = 1;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                square[i][j] = num++;
            }
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if ((i % 4 == j % 4) || ((i % 4 + j % 4) == 3)) {
                    square[i][j] = n * n + 1 - square[i][j];
                }
            }
        }

        cout << "\nMagic Square of order " << n << ":\n";
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                cout << square[r][c] << "\t";
            }
            cout << endl;
        }
    }

    else {
        cout << "Magic Square for singly even order (like 6, 10, 14) is more complex.\n";
    }

    return 0;
}
