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

// Convert date string to time_t
time_t dateToTime(char date[]) {
    struct tm tmDate = {0};
    sscanf(date, "%d/%d/%d", &tmDate.tm_mday, &tmDate.tm_mon, &tmDate.tm_year);
    tmDate.tm_mon -= 1;
    tmDate.tm_year -= 1900;
    return mktime(&tmDate);
}

// Inorder traversal to display inventory
void inorder(struct Product* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("Code: %s | Name: %s | Price: %.2f | Qty: %d | Received: %s | Expiry: %s\n",
           root->code, root->name, root->price, root->quantity, root->dateReceived, root->expirationDate);
    inorder(root->right);
}

// Find minimum node (used in deletion)
struct Product* findMin(struct Product* root) {
    while (root && root->left != NULL)
        root = root->left;
    return root;
}

// Delete product by name (BST deletion utility)
struct Product* deleteByName(struct Product* root, char name[]) {
    if (root == NULL) return NULL;

    if (strcmp(name, root->name) < 0)
        root->left = deleteByName(root->left, name);
    else if (strcmp(name, root->name) > 0)
        root->right = deleteByName(root->right, name);
    else {
        // Node found
        if (root->left == NULL) {
            struct Product* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Product* temp = root->left;
            free(root);
            return temp;
        } else {
            struct Product* temp = findMin(root->right);
            // Copy data
            strcpy(root->code, temp->code);
            strcpy(root->name, temp->name);
            root->price = temp->price;
            root->quantity = temp->quantity;
            strcpy(root->dateReceived, temp->dateReceived);
            strcpy(root->expirationDate, temp->expirationDate);
            root->right = deleteByName(root->right, temp->name);
        }
    }
    return root;
}

// Delete product by unique code
struct Product* deleteByCode(struct Product* root, char code[]) {
    if (root == NULL) return NULL;

    if (strcmp(code, root->code) < 0)
        root->left = deleteByCode(root->left, code);
    else if (strcmp(code, root->code) > 0)
        root->right = deleteByCode(root->right, code);
    else {
        // Node found
        if (root->left == NULL) {
            struct Product* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Product* temp = root->left;
            free(root);
            return temp;
        } else {
            struct Product* temp = findMin(root->right);
            // Copy data
            strcpy(root->code, temp->code);
            strcpy(root->name, temp->name);
            root->price = temp->price;
            root->quantity = temp->quantity;
            strcpy(root->dateReceived, temp->dateReceived);
            strcpy(root->expirationDate, temp->expirationDate);
            root->right = deleteByCode(root->right, temp->code);
        }
    }
    return root;
}

// Delete all expired products
struct Product* deleteExpired(struct Product* root) {
    if (root == NULL) return NULL;

    root->left = deleteExpired(root->left);
    root->right = deleteExpired(root->right);

    time_t now;
    time(&now);

    if (dateToTime(root->expirationDate) < now) {
        printf("Deleting expired product: %s (%s)\n", root->name, root->code);
        root = deleteByName(root, root->name);
    }

    return root;
}

// Main function
int main() {
    struct Product* root = NULL;
    int choice, quantity;
    float price;
    char code[20], name[50], dateReceived[12], expirationDate[12];

    while (1) {
        printf("\n--- Product Inventory Menu ---\n");
        printf("1. Insert Product\n2. Display Inventory\n");
        printf("3. Delete Product by Code\n4. Delete All Expired Products\n5. Exit\n");
        printf("Enter your choice: ");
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
                printf("\n--- Inventory (Inorder) ---\n");
                inorder(root);
                break;

            case 3:
                printf("Enter Product Code to delete: ");
                scanf("%s", code);
                root = deleteByCode(root, code);
                break;

            case 4:
                root = deleteExpired(root);
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
