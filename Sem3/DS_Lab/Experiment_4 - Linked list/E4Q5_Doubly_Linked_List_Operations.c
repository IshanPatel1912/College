#include <stdio.h>
#include <stdlib.h>

void printHeader() {
    printf("===================================================\n");
    printf("  Name   : Ishan Patel                             \n");
    printf("  Roll No: 25BCP113                                \n");
    printf("===================================================\n\n");
}

struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

void insertAtFront(struct Node** head_ref, int new_data) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    if (new_node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    new_node->data = new_data;
    new_node->prev = NULL;
    new_node->next = *head_ref;

    if (*head_ref != NULL) {
        (*head_ref)->prev = new_node;
    }
    *head_ref = new_node;
    printf(">> Inserted [%d] at Front.\n", new_data);
}

void insertAfter(struct Node* prev_node, int new_data) {
    if (prev_node == NULL) {
        printf("Given previous node cannot be NULL!\n");
        return;
    }
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    if (new_node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    new_node->data = new_data;
    new_node->next = prev_node->next;
    prev_node->next = new_node;
    new_node->prev = prev_node;

    if (new_node->next != NULL) {
        new_node->next->prev = new_node;
    }
    printf(">> Inserted [%d] after [%d].\n", new_data, prev_node->data);
}

void insertAtEnd(struct Node** head_ref, int new_data) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    if (new_node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    new_node->data = new_data;
    new_node->next = NULL;

    if (*head_ref == NULL) {
        new_node->prev = NULL;
        *head_ref = new_node;
        printf(">> Inserted [%d] as first node.\n", new_data);
        return;
    }

    struct Node* last = *head_ref;
    while (last->next != NULL) {
        last = last->next;
    }

    last->next = new_node;
    new_node->prev = last;
    printf(">> Inserted [%d] at End.\n", new_data);
}

void deleteNode(struct Node** head_ref, struct Node* del_node) {
    if (*head_ref == NULL || del_node == NULL) return;

    if (*head_ref == del_node) {
        *head_ref = del_node->next;
    }

    if (del_node->next != NULL) {
        del_node->next->prev = del_node->prev;
    }

    if (del_node->prev != NULL) {
        del_node->prev->next = del_node->next;
    }

    printf(">> Deleted node [%d].\n", del_node->data);
    free(del_node);
}

void printList(struct Node* head) {
    struct Node* last = NULL;
    struct Node* curr = head;

    printf("  Forward  : NULL <-> ");
    while (curr != NULL) {
        printf("[%d] <-> ", curr->data);
        last = curr;
        curr = curr->next;
    }
    printf("NULL\n");

    printf("  Backward : NULL <-> ");
    while (last != NULL) {
        printf("[%d] <-> ", last->data);
        last = last->prev;
    }
    printf("NULL\n");
}

void freeList(struct Node* head) {
    struct Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    printHeader();

    struct Node* head = NULL;

    printf("--- Demonstration: Doubly Linked List Operations ---\n");
    printf("--- 1. Insertions ---\n");
    insertAtFront(&head, 20);
    insertAtFront(&head, 10);
    insertAtEnd(&head, 40);
    insertAfter(head->next, 30); // Insert 30 after 20
    insertAtEnd(&head, 50);

    printf("\n--- Traversal after Insertions ---\n");
    printList(head);

    printf("\n--- 2. Deletions ---\n");
    printf("Deleting head node (10):\n");
    deleteNode(&head, head);
    printList(head);

    printf("\nDeleting middle node (30):\n");
    deleteNode(&head, head->next); // points to 30
    printList(head);

    printf("------------------------------------------------------------\n");

    // Dynamic operations mode
    printf("\n--- Interactive Doubly Linked List Mode ---\n");
    printf("Would you like to perform custom operations? (1: Yes, 0: No): ");
    int choice;
    if (scanf("%d", &choice) == 1 && choice == 1) {
        int opt, val;
        do {
            printf("\nOptions: 1: Insert Front | 2: Insert End | 3: Display | 4: Finish\n");
            printf("Enter option (1-4): ");
            if (scanf("%d", &opt) != 1) break;

            switch (opt) {
                case 1:
                    printf("Enter value to insert at front: ");
                    scanf("%d", &val);
                    insertAtFront(&head, val);
                    break;
                case 2:
                    printf("Enter value to insert at end: ");
                    scanf("%d", &val);
                    insertAtEnd(&head, val);
                    break;
                case 3:
                    printList(head);
                    break;
                case 4:
                    printf("Exiting interactive mode.\n");
                    break;
                default:
                    printf("Invalid option.\n");
            }
        } while (opt != 4);

        printf("\nFinal Doubly Linked List:\n");
        printList(head);
    }

    printf("============================================================\n");
    freeList(head);
    return 0;
}
