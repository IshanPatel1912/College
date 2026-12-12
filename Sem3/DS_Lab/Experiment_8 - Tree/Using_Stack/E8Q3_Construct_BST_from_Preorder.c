#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void printHeader() {
    printf("===================================================\n");
    printf("  Name   : Ishan Patel                             \n");
    printf("  Roll No: 25BCP113                                \n");
    printf("===================================================\n\n");
}

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

#define MAX_STACK 100

// Stack implementation for Node pointers
struct Stack {
    struct Node* items[MAX_STACK];
    int top;
};

void initStack(struct Stack* s) {
    s->top = -1;
}

bool isStackEmpty(struct Stack* s) {
    return s->top == -1;
}

void push(struct Stack* s, struct Node* node) {
    if (s->top < MAX_STACK - 1) {
        s->items[++(s->top)] = node;
    }
}

struct Node* pop(struct Stack* s) {
    if (!isStackEmpty(s)) {
        return s->items[(s->top)--];
    }
    return NULL;
}

struct Node* peek(struct Stack* s) {
    if (!isStackEmpty(s)) {
        return s->items[s->top];
    }
    return NULL;
}

struct Node* newNode(int data) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    temp->data = data;
    temp->left = temp->right = NULL;
    return temp;
}

// O(N) iterative function to construct BST from preorder traversal using an explicit Stack
struct Node* constructBST(int pre[], int size) {
    if (size <= 0) {
        return NULL;
    }

    struct Stack s;
    initStack(&s);

    // The first element of preorder is always the root
    struct Node* root = newNode(pre[0]);
    push(&s, root);

    // Iterate through the rest of the elements
    for (int i = 1; i < size; i++) {
        struct Node* temp = NULL;

        // Keep popping while the next element is greater than the stack's top node
        while (!isStackEmpty(&s) && pre[i] > peek(&s)->data) {
            temp = pop(&s);
        }

        // If we popped nodes, make pre[i] the right child of the last popped node
        if (temp != NULL) {
            temp->right = newNode(pre[i]);
            push(&s, temp->right);
        } else {
            // Else make pre[i] the left child of the node on top of the stack
            peek(&s)->left = newNode(pre[i]);
            push(&s, peek(&s)->left);
        }
    }

    return root;
}

// Inorder traversal using Stack (for verification)
void printInorder(struct Node* root) {
    if (root == NULL) return;

    struct Stack s;
    initStack(&s);
    struct Node* curr = root;

    while (curr != NULL || !isStackEmpty(&s)) {
        while (curr != NULL) {
            push(&s, curr);
            curr = curr->left;
        }

        curr = pop(&s);
        printf("%d ", curr->data);
        curr = curr->right;
    }
}

// Preorder traversal using Stack (for verification)
void printPreorder(struct Node* root) {
    if (root == NULL) return;

    struct Stack s;
    initStack(&s);
    push(&s, root);

    while (!isStackEmpty(&s)) {
        struct Node* curr = pop(&s);
        printf("%d ", curr->data);

        if (curr->right != NULL) push(&s, curr->right);
        if (curr->left != NULL) push(&s, curr->left);
    }
}

// Free tree using 2 Stacks (Iterative Postorder)
void freeTree(struct Node* root) {
    if (root == NULL) return;

    struct Stack s1, s2;
    initStack(&s1);
    initStack(&s2);

    push(&s1, root);
    while (!isStackEmpty(&s1)) {
        struct Node* curr = pop(&s1);
        push(&s2, curr);
        if (curr->left != NULL) push(&s1, curr->left);
        if (curr->right != NULL) push(&s1, curr->right);
    }

    while (!isStackEmpty(&s2)) {
        struct Node* curr = pop(&s2);
        free(curr);
    }
}

int main() {
    printHeader();

    // Example preorder sequence
    int pre[] = {10, 5, 1, 7, 40, 50};
    int size = sizeof(pre) / sizeof(pre[0]);

    printf("Input Preorder Sequence: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", pre[i]);
    }
    printf("\n------------------------------------------------------------\n");

    printf("Constructing Binary Search Tree (using Stack)...\n");
    struct Node* root = constructBST(pre, size);
    printf(">> BST successfully constructed!\n\n");

    printf("Verification Traversal Results:\n");
    printf("  1. Inorder Traversal (using Stack - strictly sorted): \n     ");
    printInorder(root);
    printf("\n\n");

    printf("  2. Preorder of Constructed BST (using Stack - matches input): \n     ");
    printPreorder(root);
    printf("\n");

    printf("============================================================\n");
    freeTree(root);
    return 0;
}
