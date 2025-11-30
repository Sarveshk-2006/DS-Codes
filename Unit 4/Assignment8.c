#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Employee node structure
struct Employee {
    int empid;
    char name[50];
    float salary;
    struct Employee* left;
    struct Employee* right;
};

// Create a new employee node
struct Employee* createEmployee(int empid, char name[], float salary) {
    struct Employee* newEmp = (struct Employee*)malloc(sizeof(struct Employee));
    newEmp->empid = empid;
    strcpy(newEmp->name, name);
    newEmp->salary = salary;
    newEmp->left = newEmp->right = NULL;
    return newEmp;
}

struct Employee* insert(struct Employee* root, int empid, char name[], float salary) {
    if (root == NULL)
        return createEmployee(empid, name, salary);

    if (empid < root->empid)
        root->left = insert(root->left, empid, name, salary);
    else if (empid > root->empid)
        root->right = insert(root->right, empid, name, salary);

    return root;
}

struct Employee* search(struct Employee* root, int empid) {
    if (root == NULL || root->empid == empid)
        return root;

    if (empid < root->empid)
        return search(root->left, empid);
    else
        return search(root->right, empid);
}

void inorder(struct Employee* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("EmpID: %d | Name: %s | Salary: %.2f\n", root->empid, root->name, root->salary);
    inorder(root->right);
}

// Main function
int main() {
    struct Employee* root = NULL;
    int n, empid, choice;
    char name[50];
    float salary;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nEnter Employee ID: ");
        scanf("%d", &empid);
        printf("Enter Name: ");
        scanf("%s", name);
        printf("Enter Salary: ");
        scanf("%f", &salary);
        root = insert(root, empid, name, salary);
    }

    while (1) {
        printf("\n--- Employee BST Menu ---\n");
        printf("1. Display All Records (Sorted by EmpID)\n");
        printf("2. Search Employee by EmpID\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nEmployee Records (Sorted by EmpID):\n");
                inorder(root);
                break;

            case 2:
                printf("Enter Employee ID to search: ");
                scanf("%d", &empid);
                struct Employee* found = search(root, empid);
                if (found != NULL)
                    printf("Found: EmpID: %d | Name: %s | Salary: %.2f\n", found->empid, found->name, found->salary);
                else
                    printf("Employee with ID %d not found.\n", empid);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
