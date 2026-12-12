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

// Create a new binary tree node
struct Node* newNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// (a) Pre-order Traversal using Stack: Root -> Left -> Right
void printPreorder(struct Node* root) {
    if (root == NULL) return;

    struct Stack s;
    initStack(&s);
    push(&s, root);

    while (!isStackEmpty(&s)) {
        struct Node* curr = pop(&s);
        printf("%d ", curr->data);

        // Push right child first so left child is processed first (LIFO)
        if (curr->right != NULL) {
            push(&s, curr->right);
        }
        if (curr->left != NULL) {
            push(&s, curr->left);
        }
    }
}

// (b) In-order Traversal using Stack: Left -> Root -> Right
void printInorder(struct Node* root) {
    if (root == NULL) return;

    struct Stack s;
    initStack(&s);
    struct Node* curr = root;

    while (curr != NULL || !isStackEmpty(&s)) {
        // Traverse to leftmost node
        while (curr != NULL) {
            push(&s, curr);
            curr = curr->left;
        }

        // Pop and process node
        curr = pop(&s);
        printf("%d ", curr->data);

        // Visit right subtree
        curr = curr->right;
    }
}

// (c) Post-order Traversal using 2 Stacks: Left -> Right -> Root
void printPostorder(struct Node* root) {
    if (root == NULL) return;

    struct Stack s1, s2;
    initStack(&s1);
    initStack(&s2);

    push(&s1, root);
    while (!isStackEmpty(&s1)) {
        struct Node* curr = pop(&s1);
        push(&s2, curr);

        // Push left and right to s1
        if (curr->left != NULL) {
            push(&s1, curr->left);
        }
        if (curr->right != NULL) {
            push(&s1, curr->right);
        }
    }

    // Pop and print all elements from s2
    while (!isStackEmpty(&s2)) {
        struct Node* curr = pop(&s2);
        printf("%d ", curr->data);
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

    /*
            Constructing following Binary Tree:
                        1
                      /   \
                     2     3
                    / \   / \
                   4   5 6   7
    */
    struct Node* root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->right = newNode(5);
    root->right->left = newNode(6);
    root->right->right = newNode(7);

    printf("--- Tree Structure Constructed ---\n");
    printf("            1          \n");
    printf("          /   \\       \n");
    printf("         2     3       \n");
    printf("        / \\   / \\     \n");
    printf("       4   5 6   7     \n");
    printf("------------------------------------------------------------\n");

    printf("\n(a) Pre-order Traversal (using Stack)  [Root -> Left -> Right]:\n    ");
    printPreorder(root);
    printf("\n");

    printf("\n(b) In-order Traversal (using Stack)   [Left -> Root -> Right]:\n    ");
    printInorder(root);
    printf("\n");

    printf("\n(c) Post-order Traversal (using Stack) [Left -> Right -> Root]:\n    ");
    printPostorder(root);
    printf("\n");

    printf("============================================================\n");
    freeTree(root);
    return 0;
}
