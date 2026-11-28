#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct PhoneNode {
    char name[50];
    char phone[20];
    struct PhoneNode *left, *right;
} PhoneNode;

PhoneNode *createNode(const char *name, const char *phone) {
    PhoneNode *node = (PhoneNode *)malloc(sizeof(PhoneNode));
    strcpy(node->name, name);
    strcpy(node->phone, phone);
    node->left = node->right = NULL;
    return node;
}

PhoneNode *insertEntry(PhoneNode *root, const char *name, const char *phone) {
    if (!root) return createNode(name, phone);
    int cmp = strcmp(name, root->name);
    if (cmp < 0) root->left = insertEntry(root->left, name, phone);
    else if (cmp > 0) root->right = insertEntry(root->right, name, phone);
    else strcpy(root->phone, phone);
    return root;
}

PhoneNode *findMin(PhoneNode *node) {
    while (node && node->left) node = node->left;
    return node;
}

PhoneNode *deleteEntry(PhoneNode *root, const char *name) {
    if (!root) return NULL;
    int cmp = strcmp(name, root->name);
    if (cmp < 0) {
        root->left = deleteEntry(root->left, name);
    } else if (cmp > 0) {
        root->right = deleteEntry(root->right, name);
    } else {
        if (!root->left) {
            PhoneNode *temp = root->right;
            free(root);
            return temp;
        }
        if (!root->right) {
            PhoneNode *temp = root->left;
            free(root);
            return temp;
        }
        PhoneNode *succ = findMin(root->right);
        strcpy(root->name, succ->name);
        strcpy(root->phone, succ->phone);
        root->right = deleteEntry(root->right, succ->name);
    }
    return root;
}

PhoneNode *searchEntry(PhoneNode *root, const char *name) {
    if (!root) return NULL;
    int cmp = strcmp(name, root->name);
    if (cmp == 0) return root;
    if (cmp < 0) return searchEntry(root->left, name);
    return searchEntry(root->right, name);
}

void listAscending(PhoneNode *root) {
    if (!root) return;
    listAscending(root->left);
    printf("%-20s : %s\n", root->name, root->phone);
    listAscending(root->right);
}

void listDescending(PhoneNode *root) {
    if (!root) return;
    listDescending(root->right);
    printf("%-20s : %s\n", root->name, root->phone);
    listDescending(root->left);
}

int main(void) {
    PhoneNode *root = NULL;
    int choice;
    char name[50], phone[20];

    while (1) {
        printf("\n--- Phone Book (BST) ---\n");
        printf("1. Add entry\n2. Remove entry\n3. Search number\n");
        printf("4. List ascending\n5. List descending\n0. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1 || choice == 0) break;

        switch (choice) {
            case 1:
                printf("Name & Phone: ");
                scanf("%49s %19s", name, phone);
                root = insertEntry(root, name, phone);
                break;
            case 2:
                printf("Name to remove: ");
                scanf("%49s", name);
                root = deleteEntry(root, name);
                break;
            case 3: {
                printf("Name to search: ");
                scanf("%49s", name);
                PhoneNode *res = searchEntry(root, name);
                if (res) printf("Phone: %s\n", res->phone);
                else printf("Entry not found.\n");
                break;
            }
            case 4:
                printf("\nPhone Book (A-Z):\n");
                listAscending(root);
                break;
            case 5:
                printf("\nPhone Book (Z-A):\n");
                listDescending(root);
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}
