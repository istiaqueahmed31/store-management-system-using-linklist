#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MaxSizeOfStack 100

struct Tool {
    char name[50];
    int price;
    char com[50];
};

struct ListNode {
    struct Tool item;
    struct ListNode *next;
};

struct ListNode *head = NULL;

void initializeList() {
    head = NULL;
}

void insertItem(struct Tool *item) {
    struct ListNode *newNode = (struct ListNode *)malloc(sizeof(struct ListNode));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    newNode->item = *item;
    newNode->next = head;
    head = newNode;
}

struct ListNode *searchItem(const char *itemName) {
    struct ListNode *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->item.name, itemName) == 0)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

void deleteProduct(const char *productName) {
    struct ListNode *prev = NULL;
    struct ListNode *curr = head;


    while (curr != NULL && strcmp(curr->item.name, productName) != 0) {
        prev = curr;
        curr = curr->next;
    }


    if (curr != NULL) {
        printf("Product found:\n");
        printf("Name: %s, Price: %d, Category: %s\n", curr->item.name, curr->item.price, curr->item.com);

        char confirm[10];
        printf("Do you want to delete this product? (yes/no): ");
        fgets(confirm, sizeof(confirm), stdin);

        if (strcmp(confirm, "yes") == 0 || strcmp(confirm, "Yes") == 0 || strcmp(confirm, "y") == 0 || strcmp(confirm, "Y") == 0) {

            if (prev == NULL) {

                head = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            printf("Product '%s' deleted successfully.\n", productName);
        } else {
            printf("Deletion cancelled.\n");
        }
    } else {
        printf("Product '%s' not found.\n", productName);
    }
}

void displayUnits(const char *productName) {
    int count = 0;
    struct ListNode *current = head;
    while (current != NULL) {
        if (strcmp(current->item.name, productName) == 0) {
            count++;
        }
        current = current->next;
    }

    if (count > 0) {
        printf("Units available for '%s': %d\n", productName, count);
    } else {
        printf("No units available for '%s'.\n", productName);
    }
}

int displayMenu() {
    printf("\nMenu\n");
    printf("1: Add Product\n");
    printf("2: See Products\n");
    printf("3: Search\n");
    printf("4: Delete Product\n");
    printf("5: Take Order\n");
    printf("6: Manage Stock\n");
    printf("7: Display Units of a Product\n");
    printf("8: Exit\n");
    printf("Enter your choice: ");

    int choice;
    scanf("%d", &choice);
    getchar();

    return choice;
}

void takeOrder() {
    char productName[50];
    printf("Enter product name to order: ");
    fgets(productName, sizeof(productName), stdin);
    struct ListNode *foundItem = searchItem(productName);
    if (foundItem != NULL) {
        printf("Product found:\n");
        printf("Name: %s, Price: %d, Category: %s\n", foundItem->item.name, foundItem->item.price, foundItem->item.com);
        char confirm[10];
        printf("Do you want to buy this product? (yes/no): ");
        fgets(confirm, sizeof(confirm), stdin);
        if (strcmp(confirm, "yes") == 0 || strcmp(confirm, "Yes") == 0 || strcmp(confirm, "y") == 0 || strcmp(confirm, "Y") == 0) {
            printf("Order confirmed.\nReceipt:\n");
            printf("Product: %s\nPrice: %d\n", foundItem->item.name, foundItem->item.price);
        } else {
            printf("Order cancelled.\n");
        }
    } else {
        printf("Product not found.\n");
    }
}

void manageStock() {
    struct Tool newProduct;
    char productName[50];
    int quantity;

    printf("\nManage Stock\n");
    printf("1: Add Stock\n");
    printf("2: Remove Stock\n");
    printf("Enter your choice: ");

    int choice;
    scanf("%d", &choice);
    getchar();

    switch (choice) {
        case 1:
            printf("Enter product name to add: ");
            fgets(newProduct.name, sizeof(newProduct.name), stdin);
            printf("Enter quantity to add: ");
            scanf("%d", &quantity);
            getchar();
            newProduct.price = 0;
            strcpy(newProduct.com, "Stock");
            for (int i = 0; i < quantity; i++) {
                insertItem(&newProduct);
            }
            printf("%d units of %s added to stock.\n", quantity, newProduct.name);
            break;
        case 2:
            printf("Enter product name to remove: ");
            fgets(productName, sizeof(productName), stdin);
            printf("Enter quantity to remove: ");
            scanf("%d", &quantity);
            getchar();
            printf("Removing %d units of %s from stock:\n", quantity, productName);
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }
}

int main() {
    initializeList();
    int choice;
    do {
        choice = displayMenu();

        switch (choice) {
            case 1: {
                struct Tool newProduct;
                printf("Enter product name: ");
                fgets(newProduct.name, sizeof(newProduct.name), stdin);
                printf("Enter price in Taka: ");
                scanf("%d", &newProduct.price);
                getchar();
                printf("Enter the type of product: ");
                fgets(newProduct.com, sizeof(newProduct.com), stdin);
                insertItem(&newProduct);
                printf("Product added successfully.\n");
                break;
            }
            case 2: {
                printf("Products:\n");
                struct ListNode *current = head;
                while (current != NULL) {
                    printf("Name: %s, Price: %d, Category: %s\n", current->item.name, current->item.price, current->item.com);
                    current = current->next;
                }
                break;
            }
            case 3: {
                char searchName[50];
                printf("Enter product name to search: ");
                fgets(searchName, sizeof(searchName), stdin);
                struct ListNode *foundItem = searchItem(searchName);
                if (foundItem != NULL) {
                    printf("Product found:\n");
                    printf("Name: %s, Price: %d, Category: %s\n", foundItem->item.name, foundItem->item.price, foundItem->item.com);
                } else {
                    printf("Product not found.\n");
                }
                break;
            }
            case 4: {
                char deleteName[50];
                printf("Enter product name to delete: ");
                fgets(deleteName, sizeof(deleteName), stdin);
                deleteProduct(deleteName);
                break;
            }
            case 5: {
                takeOrder();
                break;
            }
            case 6: {
                manageStock();
                break;
            }
            case 7: {
                char productName[50];
                printf("Enter product name to check units: ");
                fgets(productName, sizeof(productName), stdin);
                displayUnits(productName);
                break;
            }
            case 8: {
                printf("Exiting the program.\n");
                break;
            }
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }

    } while (choice != 8);

    return 0;
}

