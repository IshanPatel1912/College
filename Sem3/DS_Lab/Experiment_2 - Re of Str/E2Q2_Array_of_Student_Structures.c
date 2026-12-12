#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 50
#define DEFAULT_STUDENTS 5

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

    int n;
    printf("Enter number of students (press 0 for default %d): ", DEFAULT_STUDENTS);
    if (scanf("%d", &n) != 1 || n <= 0) {
        n = DEFAULT_STUDENTS;
    }
    if (n > MAX_STUDENTS) {
        n = MAX_STUDENTS;
    }

    struct student s[n];

    //------- Taking The data -------
    printf("\n--- Enter Details for %d Students ---\n", n);
    for (int i = 0; i < n; i++) {
        printf("\nStudent %d:\n", i + 1);
        printf("  Enter Name    : ");
        scanf(" %[^\n]", s[i].name);

        printf("  Enter Roll No.: ");
        scanf("%d", &s[i].rollnum);

        printf("  Enter Address : ");
        scanf(" %[^\n]", s[i].add);
    }

    //------- Displaying The Data -------
    printf("\n============================================================\n");
    printf("                 STUDENT RECORDS DISPLAY                    \n");
    printf("============================================================\n");
    for (int i = 0; i < n; i++) {
        printf("Student %d:\n", i + 1);
        printf("  Name    : %s\n", s[i].name);
        printf("  Roll No : %d\n", s[i].rollnum);
        printf("  Address : %s\n", s[i].add);
        printf("------------------------------------------------------------\n");
    }

    return 0;
}
