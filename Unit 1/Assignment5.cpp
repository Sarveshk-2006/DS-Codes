#include <iostream>
using namespace std;

int main() {
    int m, n;
    cout << "Enter number of rows and columns: ";
    cin >> m >> n;

    int mat[m][n];
    cout << "Enter matrix elements:\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> mat[i][j];
        }
    }

    int nz = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (mat[i][j] != 0) nz++;
        }
    }
    int sparse[nz][3];
    int k = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (mat[i][j] != 0) {
                sparse[k][0] = i;   // row
                sparse[k][1] = j;   // col
                sparse[k][2] = mat[i][j]; // value
                k++;
            }
        }
    }

    cout << "\nOriginal Sparse Matrix (Row Col Value):\n";
    for (int i = 0; i < nz; i++) {
        cout << sparse[i][0] << " " 
             << sparse[i][1] << " " 
             << sparse[i][2] << endl;
    }

    // FAST TRANSPOSE
    int transpose[nz][3];
    int row_terms[n] = {0};  
    int starting_pos[n] = {0};

    for (int i = 0; i < nz; i++) {
        row_terms[sparse[i][1]]++;
    }

    starting_pos[0] = 0;
    for (int i = 1; i < n; i++) {
        starting_pos[i] = starting_pos[i - 1] + row_terms[i - 1];
    }
    for (int i = 0; i < nz; i++) {
        int col = sparse[i][1];
        int pos = starting_pos[col];

        transpose[pos][0] = sparse[i][1]; 
        transpose[pos][1] = sparse[i][0];  
        transpose[pos][2] = sparse[i][2];
        starting_pos[col]++; 
    }

    cout << "\nFast Transpose (Row Col Value):\n";
    for (int i = 0; i < nz; i++) {
        cout << transpose[i][0] << " " 
             << transpose[i][1] << " " 
             << transpose[i][2] << endl;
    }

    return 0;
}
