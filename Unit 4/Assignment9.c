#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Product node structure
struct Product {
    char code[20];
    char name[50];
    float price;
    int quantity;
    char dateReceived[12];
    char expirationDate[12];
    struct Product* left;
    struct Product* right;
};

// Create a new product node
struct Product* createProduct(char code[], char name[], float price, int quantity, char dateReceived[], char expirationDate[]) {
    struct Product* newProduct = (struct Product*)malloc(sizeof(struct Product));
    strcpy(newProduct->code, code);
    strcpy(newProduct->name, name);
    newProduct->price = price;
    newProduct->quantity = quantity;
    strcpy(newProduct->dateReceived, dateReceived);
    strcpy(newProduct->expirationDate, expirationDate);
    newProduct->left = newProduct->right = NULL;
    return newProduct;
}

// Insert product into BST (organized by name)
struct Product* insert(struct Product* root, struct Product* newProduct) {
    if (root == NULL)
        return newProduct;

    if (strcmp(newProduct->name, root->name) < 0)
        root->left = insert(root->left, newProduct);
    else
        root->right = insert(root->right, newProduct);

    return root;
}

// Inorder traversal (for displaying all products)
void inorder(struct Product* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("Code: %s | Name: %s | Price: %.2f | Qty: %d | Received: %s | Expiry: %s\n",
           root->code, root->name, root->price, root->quantity, root->dateReceived, root->expirationDate);
    inorder(root->right);
}

// Convert date string to time_t for comparison
time_t dateToTime(char date[]) {
    struct tm tmDate = {0};
    sscanf(date, "%d/%d/%d", &tmDate.tm_mday, &tmDate.tm_mon, &tmDate.tm_year);
    tmDate.tm_mon -= 1;     // tm_mon is 0-11
    tmDate.tm_year -= 1900; // tm_year since 1900
    return mktime(&tmDate);
}

// Preorder traversal to list expired products
void listExpired(struct Product* root) {
    if (root == NULL) return;

    time_t now;
    time(&now);

    if (dateToTime(root->expirationDate) < now)
        printf("EXPIRED -> Code: %s | Name: %s | Expiry: %s\n", root->code, root->name, root->expirationDate);

    listExpired(root->left);
    listExpired(root->right);
}

// Main function
int main() {
    struct Product* root = NULL;
    int choice, quantity;
    float price;
    char code[20], name[50], dateReceived[12], expirationDate[12];

    while (1) {
        printf("\n--- Product Inventory Menu ---\n");
        printf("1. Insert Product\n2. Display Inventory (Inorder)\n3. List Expired Products (Preorder)\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Product Code: ");
                scanf("%s", code);
                printf("Enter Product Name: ");
                scanf("%s", name);
                printf("Enter Price: ");
                scanf("%f", &price);
                printf("Enter Quantity: ");
                scanf("%d", &quantity);
                printf("Enter Date Received (DD/MM/YYYY): ");
                scanf("%s", dateReceived);
                printf("Enter Expiration Date (DD/MM/YYYY): ");
                scanf("%s", expirationDate);

                root = insert(root, createProduct(code, name, price, quantity, dateReceived, expirationDate));
                break;

            case 2:
                printf("\n--- Inventory (Sorted by Name) ---\n");
                inorder(root);
                break;

            case 3:
                printf("\n--- Expired Products (Preorder) ---\n");
                listExpired(root);
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
