
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int rollNo;
    char name[50];
    float marks;
    struct Node *left;
    struct Node *right;
};

struct Node *root = NULL;

/* Create a new student node */
struct Node *createNode(int rollNo, const char name[], float marks) {
    struct Node *newNode = malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->rollNo = rollNo;
    strcpy(newNode->name, name);
    newNode->marks = marks;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

/* Insert a student into the BST */
struct Node *insert(struct Node *node, int rollNo,
                    const char name[], float marks) {
    if (node == NULL)
        return createNode(rollNo, name, marks);

    if (rollNo < node->rollNo)
        node->left = insert(node->left, rollNo, name, marks);
    else if (rollNo > node->rollNo)
        node->right = insert(node->right, rollNo, name, marks);
    else
        printf("Roll number already exists!\n");

    return node;
}

/* Search for a student */
struct Node *search(struct Node *node, int rollNo) {
    if (node == NULL || node->rollNo == rollNo)
        return node;

    if (rollNo < node->rollNo)
        return search(node->left, rollNo);

    return search(node->right, rollNo);
}

/* Display records in ascending roll number order */
void display(struct Node *node) {
    if (node == NULL)
        return;

    display(node->left);

    printf("Roll No: %d | Name: %s | Marks: %.2f\n",
           node->rollNo, node->name, node->marks);

    display(node->right);
}

/* Display the tree structure */
void showTree(struct Node *node, int level) {
    if (node == NULL)
        return;

    showTree(node->right, level + 1);

    for (int i = 0; i < level; i++)
        printf("    ");

    printf("%d (%s)\n", node->rollNo, node->name);

    showTree(node->left, level + 1);
}

int main() {
    int choice, rollNo;
    char name[50];
    float marks;

    while (1) {
        printf("\n--- Student Record Management (BST) ---\n");
        printf("1. Add Student\n");
        printf("2. Search Student\n");
        printf("3. Display All Students (Sorted)\n");
        printf("4. Display Tree Structure\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
            break;

        if (choice == 1) {
            printf("Enter Roll Number: ");
            if (scanf("%d", &rollNo) != 1)
                break;

            printf("Enter Student Name: ");
            scanf(" %49[^\n]", name);

            printf("Enter Marks: ");
            if (scanf("%f", &marks) != 1)
                break;

            if (marks < 0 || marks > 100) {
                printf("Marks must be between 0 and 100!\n");
                continue;
            }

            root = insert(root, rollNo, name, marks);

        } else if (choice == 2) {
            printf("Enter Roll Number to Search: ");
            if (scanf("%d", &rollNo) != 1)
                break;

            struct Node *found = search(root, rollNo);

            if (found != NULL) {
                printf("Student Found!\n");
                printf("Name: %s\n", found->name);
                printf("Marks: %.2f\n", found->marks);
            } else {
                printf("Student not found!\n");
            }

        } else if (choice == 3) {
            if (root == NULL)
                printf("No student records available.\n");
            else
                display(root);

        } else if (choice == 4) {
            if (root == NULL)
                printf("Tree is empty.\n");
            else
                showTree(root, 0);

        } else if (choice == 5) {
            printf("Exiting program.\n");
            break;

        } else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

