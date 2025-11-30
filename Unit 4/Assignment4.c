#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Create new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert into Binary Tree (Level-wise)
struct Node* insert(struct Node* root, int data) {
    struct Node* newNode = createNode(data);

    if (root == NULL)
        return newNode;

    // Simple queue for level-order insertion
    struct Node* queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        struct Node* temp = queue[front++];

        if (temp->left == NULL) {
            temp->left = newNode;
            return root;
        } else {
            queue[rear++] = temp->left;
        }

        if (temp->right == NULL) {
            temp->right = newNode;
            return root;
        } else {
            queue[rear++] = temp->right;
        }
    }
    return root;
}

// Non-recursive Inorder Traversal
void inorder(struct Node* root) {
    struct Node* stack[100];
    int top = -1;
    struct Node* curr = root;

    printf("Inorder Traversal: ");
    while (curr != NULL || top != -1) {
        while (curr != NULL) {
            stack[++top] = curr;
            curr = curr->left;
        }
        curr = stack[top--];
        printf("%d ", curr->data);
        curr = curr->right;
    }
    printf("\n");
}

// Non-recursive Preorder Traversal
void preorder(struct Node* root) {
    if (root == NULL) return;

    struct Node* stack[100];
    int top = -1;
    stack[++top] = root;

    printf("Preorder Traversal: ");
    while (top != -1) {
        struct Node* curr = stack[top--];
        printf("%d ", curr->data);

        if (curr->right != NULL) stack[++top] = curr->right;
        if (curr->left != NULL) stack[++top] = curr->left;
    }
    printf("\n");
}

// Count Leaf Nodes
int countLeafNodes(struct Node* root) {
    if (root == NULL) return 0;

    int count = 0;
    struct Node* stack[100];
    int top = -1;
    stack[++top] = root;

    while (top != -1) {
        struct Node* curr = stack[top--];

        if (curr->left == NULL && curr->right == NULL)
            count++;
        if (curr->right != NULL) stack[++top] = curr->right;
        if (curr->left != NULL) stack[++top] = curr->left;
    }
    return count;
}

// Mirror Image of Binary Tree
void mirror(struct Node* root) {
    if (root == NULL) return;

    struct Node* stack[100];
    int top = -1;
    stack[++top] = root;

    while (top != -1) {
        struct Node* curr = stack[top--];

        // Swap left and right
        struct Node* temp = curr->left;
        curr->left = curr->right;
        curr->right = temp;

        if (curr->left != NULL) stack[++top] = curr->left;
        if (curr->right != NULL) stack[++top] = curr->right;
    }
    printf("Mirror Image created!\n");
}

// Main Function
int main() {
    struct Node* root = NULL;
    int choice, val;

    while (1) {
        printf("\n--- Binary Tree Operations ---\n");
        printf("1. Insert Node\n2. Inorder Traversal (Non-recursive)\n");
        printf("3. Preorder Traversal (Non-recursive)\n4. Count Leaf Nodes\n");
        printf("5. Mirror Image\n6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &val);
                root = insert(root, val);
                break;

            case 2:
                inorder(root);
                break;

            case 3:
                preorder(root);
                break;

            case 4:
                printf("Number of Leaf Nodes = %d\n", countLeafNodes(root));
                break;

            case 5:
                mirror(root);
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
