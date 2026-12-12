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

bool isFull() {
    return ((front == 0 && rear == SIZE - 1) || (front == rear + 1));
}

bool isEmpty() {
    return (front == -1);
}

// a. insertFront(): Adds an item at the front of Deque
void insertFront(int val) {
    if (isFull()) {
        printf(">> [Overflow] Deque is Full! Cannot insert %d at front.\n", val);
        return;
    }
    if (front == -1) {
        front = 0;
        rear = 0;
    } else if (front == 0) {
        front = SIZE - 1;
    } else {
        front--;
    }
    deque[front] = val;
    printf(">> Inserted [%d] at Front. (Front: %d, Rear: %d)\n", val, front, rear);
}

// b. insertLast(): Adds an item at the rear of Deque
void insertLast(int val) {
    if (isFull()) {
        printf(">> [Overflow] Deque is Full! Cannot insert %d at rear.\n", val);
        return;
    }
    if (front == -1) {
        front = 0;
        rear = 0;
    } else if (rear == SIZE - 1) {
        rear = 0;
    } else {
        rear++;
    }
    deque[rear] = val;
    printf(">> Inserted [%d] at Rear.  (Front: %d, Rear: %d)\n", val, front, rear);
}

// c. deleteFront(): Deletes an item from the front of Deque
int deleteFront() {
    if (isEmpty()) {
        printf(">> [Underflow] Deque is Empty! Cannot delete from front.\n");
        return -1;
    }
    int val = deque[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else if (front == SIZE - 1) {
        front = 0;
    } else {
        front++;
    }
    printf(">> Deleted [%d] from Front.\n", val);
    return val;
}

// d. deleteLast(): Deletes an item from the rear of Deque
int deleteLast() {
    if (isEmpty()) {
        printf(">> [Underflow] Deque is Empty! Cannot delete from rear.\n");
        return -1;
    }
    int val = deque[rear];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else if (rear == 0) {
        rear = SIZE - 1;
    } else {
        rear--;
    }
    printf(">> Deleted [%d] from Rear.\n", val);
    return val;
}

void display() {
    if (isEmpty()) {
        printf(">> Deque is Empty.\n");
        return;
    }
    printf(">> Deque Elements: ");
    int i = front;
    while (true) {
        printf("[%d] ", deque[i]);
        if (i == rear) break;
        i = (i + 1) % SIZE;
    }
    printf(" (Front: %d, Rear: %d)\n", front, rear);
}

int main() {
    printHeader();

    printf("--- Demonstration: Deque Operations ---\n");
    printf("--- 1. Testing insertFront and insertLast ---\n");
    insertLast(10);
    insertLast(20);
    insertFront(5);
    insertLast(30);
    insertFront(1);
    display();

    printf("\n--- 2. Testing Overflow ---\n");
    insertLast(40); // Overflow test

    printf("\n--- 3. Testing deleteFront and deleteLast ---\n");
    deleteFront();
    deleteLast();
    display();

    printf("\n--- 4. Wrapping around circular buffer ---\n");
    insertFront(99);
    display();

    // Interactive testing option
    printf("\n--- Interactive Dynamic Deque Mode ---\n");
    printf("Would you like to perform custom Deque operations? (1: Yes, 0: No): ");
    int choice;
    if (scanf("%d", &choice) == 1 && choice == 1) {
        int opt, val;
        do {
            printf("\nOptions: 1: Insert Front | 2: Insert Last | 3: Delete Front | 4: Delete Last | 5: Display | 6: Exit\n");
            printf("Enter option (1-6): ");
            if (scanf("%d", &opt) != 1) break;

            switch (opt) {
                case 1:
                    printf("Enter value for Front: ");
                    scanf("%d", &val);
                    insertFront(val);
                    break;
                case 2:
                    printf("Enter value for Last: ");
                    scanf("%d", &val);
                    insertLast(val);
                    break;
                case 3:
                    deleteFront();
                    break;
                case 4:
                    deleteLast();
                    break;
                case 5:
                    display();
                    break;
                case 6:
                    printf("Exiting interactive Deque.\n");
                    break;
                default:
                    printf("Invalid option.\n");
            }
        } while (opt != 6);
    }

    printf("============================================================\n");
    return 0;
}
