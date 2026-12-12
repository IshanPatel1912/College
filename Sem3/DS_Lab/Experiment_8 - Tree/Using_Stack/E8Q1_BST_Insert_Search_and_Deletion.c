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

// Stack for Tree Nodes (Used for non-recursive operations)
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

// Create a new BST node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// 1. Iterative Insert (No recursion)
struct Node* insert(struct Node* root, int value) {
    if (root == NULL) {
        return createNode(value);
    }

    struct Node* current = root;
    struct Node* parent = NULL;

    while (current != NULL) {
        parent = current;
        if (value < current->data) {
            current = current->left;
        } else if (value > current->data) {
            current = current->right;
        } else {
            printf("  [Notice] Duplicate key %d ignored.\n", value);
            return root;
        }
    }

    if (value < parent->data) {
        parent->left = createNode(value);
    } else {
        parent->right = createNode(value);
    }

    return root;
}

// 2. Iterative Search (No recursion)
bool search(struct Node* root, int key) {
    struct Node* current = root;
    while (current != NULL) {
        if (current->data == key) {
            return true;
        }
        if (key < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return false;
}

// 3. Iterative Delete (No recursion)
struct Node* deleteNode(struct Node* root, int key) {
    struct Node* current = root;
    struct Node* parent = NULL;

    // Search for the key and keep track of its parent
    while (current != NULL && current->data != key) {
        parent = current;
        if (key < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    if (current == NULL) {
        printf("  [Notice] Key %d not found in tree.\n", key);
        return root;
    }

    // Case 1 & Case 2: Node has 0 or 1 child
    if (current->left == NULL || current->right == NULL) {
        struct Node* child = (current->left != NULL) ? current->left : current->right;

        if (parent == NULL) {
            // Deleting root node
            free(current);
            return child;
        }

        if (parent->left == current) {
            parent->left = child;
        } else {
            parent->right = child;
        }
        free(current);
    } else {
        // Case 3: Node has 2 children
        // Find inorder successor (smallest node in right subtree)
        struct Node* succParent = current;
        struct Node* succ = current->right;
        while (succ->left != NULL) {
            succParent = succ;
            succ = succ->left;
        }

        // Copy successor value to current node
        current->data = succ->data;

        // Delete the successor node (it has at most 1 right child)
        if (succParent->left == succ) {
            succParent->left = succ->right;
        } else {
            succParent->right = succ->right;
        }
        free(succ);
    }

    return root;
}

// 4. Inorder Traversal using Stack (Strictly non-recursive)
void inorder(struct Node* root) {
    if (root == NULL) return;

    struct Stack s;
    initStack(&s);
    struct Node* current = root;

    while (current != NULL || !isStackEmpty(&s)) {
        // Reach the leftmost node of current subtree
        while (current != NULL) {
            push(&s, current);
            current = current->left;
        }

        // Current must be NULL here, pop top item
        current = pop(&s);
        printf("%d ", current->data);

        // Visited current and left subtree; now visit right subtree
        current = current->right;
    }
}

// 5. Free Tree using 2 Stacks (Iterative Postorder, no recursion)
void freeTree(struct Node* root) {
    if (root == NULL) return;

    struct Stack s1, s2;
    initStack(&s1);
    initStack(&s2);

    push(&s1, root);
    while (!isStackEmpty(&s1)) {
        struct Node* current = pop(&s1);
        push(&s2, current);
        if (current->left != NULL) push(&s1, current->left);
        if (current->right != NULL) push(&s1, current->right);
    }

    while (!isStackEmpty(&s2)) {
        struct Node* current = pop(&s2);
        free(current);
    }
}

int main() {
    printHeader();

    struct Node* root = NULL;

    // 1. Insertion
    printf("--- 1. Inserting Elements: 50, 30, 20, 40, 70, 60, 80 ---\n");
    int elements[] = {50, 30, 20, 40, 70, 60, 80};
    int n = sizeof(elements) / sizeof(elements[0]);

    for (int i = 0; i < n; i++) {
        root = insert(root, elements[i]);
    }

    printf("Inorder Traversal (Sorted, using Stack): ");
    inorder(root);
    printf("\n\n");

    // 2. Searching
    printf("--- 2. Searching Elements (Iterative) ---\n");
    int keysToSearch[] = {40, 99};
    for (int i = 0; i < 2; i++) {
        int k = keysToSearch[i];
        if (search(root, k)) {
            printf("  -> Element %d is PRESENT in the BST.\n", k);
        } else {
            printf("  -> Element %d is NOT PRESENT in the BST.\n", k);
        }
    }

    // 3. Deletion
    printf("\n--- 3. Deleting Elements (Iterative) ---\n");
    printf("a) Deleting leaf node (20):\n");
    root = deleteNode(root, 20);
    printf("   Inorder: "); inorder(root); printf("\n");

    printf("b) Deleting node with single child (30):\n");
    root = deleteNode(root, 30);
    printf("   Inorder: "); inorder(root); printf("\n");

    printf("c) Deleting node with two children (50 - Root):\n");
    root = deleteNode(root, 50);
    printf("   Inorder: "); inorder(root); printf("\n");

    printf("============================================================\n");
    freeTree(root);
    return 0;
}
