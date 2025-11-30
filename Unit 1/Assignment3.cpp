#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter size of square matrix (n x n): ";
    cin >> n;

    int A[50][50], B[50][50], C[50][50];

    cout << "Enter elements of matrix A:" << endl;
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            cin >> A[i][j];
        }
    }

    cout << "Enter elements of matrix B:" << endl;
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            cin >> B[i][j];
        }
    }

    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            C[i][j] = 0;
            for(int k=0; k<n; k++) {
                // Row-wise access
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    cout << "\nResult (Row-Major Order):" << endl;
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            cout << C[i][j] << " ";
        }
        cout << endl;
    }

    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            C[i][j] = 0;
            for(int k=0; k<n; k++) {
                // Column-wise access
                C[i][j] += A[i][k] * B[j][k];
            }
        }
    }

    cout << "\nResult (Column-Major Order):" << endl;
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            cout << C[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}
