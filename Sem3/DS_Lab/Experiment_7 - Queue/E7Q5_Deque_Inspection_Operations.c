#include <stdio.h>
#include <stdbool.h>

void printHeader() {
    printf("===================================================\n");
    printf("  Name   : Ishan Patel                             \n");
    printf("  Roll No: 25BCP113                                \n");
    printf("===================================================\n\n");
}

#define SIZE 5

int deque[SIZE];
int front = -1;
int rear = -1;

// c. isEmpty(): Checks whether Deque is empty or not
bool isEmpty() {
    return (front == -1);
}

// d. isFull(): Checks whether Deque is full or not
bool isFull() {
    return ((front == 0 && rear == SIZE - 1) || (front == rear + 1));
}

// a. getFront(): Gets the front item from the queue
int getFront() {
    if (isEmpty()) {
        printf(">> Deque is Empty!\n");
        return -1;
    }
    return deque[front];
}

// b. getRear(): Gets the last item from queue
int getRear() {
    if (isEmpty()) {
        printf(">> Deque is Empty!\n");
        return -1;
    }
    return deque[rear];
}

void insertRear(int val) {
    if (isFull()) {
        printf(">> [Overflow] Deque is Full!\n");
        return;
    }
    if (front == -1) {
        front = rear = 0;
    } else if (rear == SIZE - 1) {
        rear = 0;
    } else {
        rear++;
    }
    deque[rear] = val;
    printf(">> Inserted [%d] at Rear\n", val);
}

void deleteFront() {
    if (isEmpty()) {
        printf(">> [Underflow] Deque is Empty!\n");
        return;
    }
    int val = deque[front];
    if (front == rear) {
        front = rear = -1;
    } else if (front == SIZE - 1) {
        front = 0;
    } else {
        front++;
    }
    printf(">> Removed [%d] from Front\n", val);
}

int main() {
    printHeader();

    printf("--- Initial State Check ---\n");
    printf("  isEmpty() : %s\n", isEmpty() ? "True" : "False");
    printf("  isFull()  : %s\n\n", isFull() ? "True" : "False");

    printf("--- Inserting 5 Elements to Fill Deque ---\n");
    insertRear(100);
    insertRear(200);
    insertRear(300);
    insertRear(400);
    insertRear(500);

    printf("\n--- State Check After 5 Insertions ---\n");
    printf("  isEmpty()  : %s\n", isEmpty() ? "True" : "False");
    printf("  isFull()   : %s\n", isFull() ? "True" : "False");
    printf("  getFront() : %d\n", getFront());
    printf("  getRear()  : %d\n\n", getRear());

    printf("--- Deleting 1 Element from Front ---\n");
    deleteFront();
    printf("  getFront() : %d (Updated)\n", getFront());
    printf("  getRear()  : %d\n", getRear());
    printf("  isFull()   : %s\n", isFull() ? "True" : "False");

    // Interactive inspection mode
    printf("\n--- Interactive Inspection Mode ---\n");
    printf("Would you like to test interactive Deque inspection? (1: Yes, 0: No): ");
    int choice;
    if (scanf("%d", &choice) == 1 && choice == 1) {
        int opt, val;
        do {
            printf("\nOptions: 1: Insert Rear | 2: Delete Front | 3: Get Front | 4: Get Rear | 5: isEmpty | 6: isFull | 7: Exit\n");
            printf("Enter option (1-7): ");
            if (scanf("%d", &opt) != 1) break;

            switch (opt) {
                case 1:
                    printf("Enter value: ");
                    scanf("%d", &val);
                    insertRear(val);
                    break;
                case 2:
                    deleteFront();
                    break;
                case 3:
                    printf("Front: %d\n", getFront());
                    break;
                case 4:
                    printf("Rear: %d\n", getRear());
                    break;
                case 5:
                    printf("isEmpty: %s\n", isEmpty() ? "True" : "False");
                    break;
                case 6:
                    printf("isFull: %s\n", isFull() ? "True" : "False");
                    break;
                case 7:
                    printf("Exiting interactive inspection.\n");
                    break;
                default:
                    printf("Invalid option.\n");
            }
        } while (opt != 7);
    }

    printf("============================================================\n");
    return 0;
}
