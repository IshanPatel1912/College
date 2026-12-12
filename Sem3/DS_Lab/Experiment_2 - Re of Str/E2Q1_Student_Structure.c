#include <stdio.h>
#include <string.h>

void printHeader() {
    printf("===================================================\n");
    printf("  Name   : Ishan Patel                             \n");
    printf("  Roll No: 25BCP113                                \n");
    printf("===================================================\n\n");
}

struct student {
    char name[50];
    int rollnum;
    char add[100];
};

int main() {
    printHeader();

    struct student s1;
    char buffer[100];

    printf("--- Enter Student Details ---\n");
    printf("Enter Name (press Enter for default 'Ishan Patel'): ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strlen(buffer) > 0) {
            strncpy(s1.name, buffer, sizeof(s1.name) - 1);
            s1.name[sizeof(s1.name) - 1] = '\0';
        } else {
            strcpy(s1.name, "Ishan Patel");
        }
    } else {
        strcpy(s1.name, "Ishan Patel");
    }

    printf("Enter Roll Number (enter 0 for default 113): ");
    if (scanf("%d", &s1.rollnum) != 1 || s1.rollnum <= 0) {
        s1.rollnum = 113;
    }
    // Consume newline left in input stream
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    printf("Enter Address (press Enter for default 'Sec 2C, Gan'): ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strlen(buffer) > 0) {
            strncpy(s1.add, buffer, sizeof(s1.add) - 1);
            s1.add[sizeof(s1.add) - 1] = '\0';
        } else {
            strcpy(s1.add, "Sec 2C, Gan");
        }
    } else {
        strcpy(s1.add, "Sec 2C, Gan");
    }

    printf("\n============================================================\n");
    printf("                 STUDENT DETAILS DISPLAY                    \n");
    printf("============================================================\n");
    printf("Name     : %s\n", s1.name);
    printf("Roll No. : %d\n", s1.rollnum);
    printf("Address  : %s\n", s1.add);
    printf("============================================================\n");

    return 0;
}
