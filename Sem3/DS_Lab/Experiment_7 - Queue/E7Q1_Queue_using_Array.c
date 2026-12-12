#include <stdio.h>
#include <stdbool.h>

void printHeader() {
    printf("===================================================\n");
    printf("  Name   : Ishan Patel                             \n");
    printf("  Roll No: 25BCP113                                \n");
    printf("===================================================\n\n");
}

#define SIZE 5

int queue[SIZE];
int front = -1;
int rear = -1;

bool isFull() {
    return rear == SIZE - 1;
}

bool isEmpty() {
    return (front == -1 || front > rear);
}

void enqueue(int val) {
    if (isFull()) {
        printf(">> [Overflow] Queue is full! Cannot insert %d.\n", val);
        return;
    }
    if (front == -1) {
        front = 0;
    }
    queue[++rear] = val;
    printf(">> Enqueued: %d (Front: %d, Rear: %d)\n", val, front, rear);
}

int dequeue() {
    if (isEmpty()) {
        printf(">> [Underflow] Queue is empty!\n");
        return -1;
    }
    int val = queue[front++];
    printf(">> Dequeued: %d\n", val);
    if (front > rear) {
        front = rear = -1; // Reset queue
    }
    return val;
}

int getFront() {
    if (isEmpty()) {
        printf(">> Queue is empty!\n");
        return -1;
    }
    return queue[front];
}

int getRear() {
    if (isEmpty()) {
        printf(">> Queue is empty!\n");
        return -1;
    }
    return queue[rear];
}

void display() {
    if (isEmpty()) {
        printf(">> Queue is empty.\n");
        return;
    }
    printf(">> Queue Elements: ");
    for (int i = front; i <= rear; i++) {
        printf("[%d] ", queue[i]);
    }
    printf("\n");
}

int main() {
    printHeader();

    printf("--- Demonstration: Queue Operations ---\n");
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);
    enqueue(50);
    enqueue(60); // Test Overflow
    display();

    printf("\nFront Element : %d\n", getFront());
    printf("Rear Element  : %d\n\n", getRear());

    dequeue();
    dequeue();
    display();

    printf("\n--- Interactive Dynamic Queue Mode ---\n");
    printf("Would you like to test interactive queue operations? (1: Yes, 0: No): ");
    int choice;
    if (scanf("%d", &choice) == 1 && choice == 1) {
        int opt, val;
        do {
            printf("\nOptions: 1: Enqueue | 2: Dequeue | 3: Get Front | 4: Get Rear | 5: Display | 6: Exit\n");
            printf("Enter option (1-6): ");
            if (scanf("%d", &opt) != 1) break;

            switch (opt) {
                case 1:
                    printf("Enter value to enqueue: ");
                    scanf("%d", &val);
                    enqueue(val);
                    break;
                case 2:
                    dequeue();
                    break;
                case 3:
                    printf("Front: %d\n", getFront());
                    break;
                case 4:
                    printf("Rear: %d\n", getRear());
                    break;
                case 5:
                    display();
                    break;
                case 6:
                    printf("Exiting interactive queue.\n");
                    break;
                default:
                    printf("Invalid option.\n");
            }
        } while (opt != 6);
    }

    printf("============================================================\n");
    return 0;
}
