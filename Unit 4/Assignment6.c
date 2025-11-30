#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for student node
struct Student {
    char name[50];
    int marks;
    struct Student* left;
    struct Student* right;
};

// Create a new student node
struct Student* createNode(char name[], int marks) {
    struct Student* newNode = (struct Student*)malloc(sizeof(struct Student));
    strcpy(newNode->name, name);
    newNode->marks = marks;
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct Student* insert(struct Student* root, char name[], int marks) {
    if (root == NULL) 
        return createNode(name, marks);
    if (marks < root->marks)
        root->left = insert(root->left, name, marks);
    else
        root->right = insert(root->right, name, marks);
    return root;
}
int roll = 1;

void assignRollNos(struct Student* root) {
    if (root == NULL)
        return;
    assignRollNos(root->right);  // Visit higher marks first
    printf("Roll No: %d | Name: %s | Marks: %d\n", roll, root->name, root->marks);
    roll++;
    assignRollNos(root->left);   // Visit lower marks
}

int main() {
    struct Student* root = NULL;
    int n, marks;
    char name[50];

    printf("Enter number of students: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nEnter name of student %d: ", i + 1);
        scanf("%s", name);
        printf("Enter marks of %s: ", name);
        scanf("%d", &marks);
        root = insert(root, name, marks);
    }

    printf("\nAssigned Roll Numbers (Topper gets Roll No. 1):\n");
    assignRollNos(root);

    return 0;
}
