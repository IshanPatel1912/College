#include <stdio.h>

#define MAX_ORGS 10
#define MAX_EMPS 20
#define DEFAULT_ORGS 2
#define DEFAULT_EMPS 2

void printHeader() {
    printf("===================================================\n");
    printf("  Name   : Ishan Patel                             \n");
    printf("  Roll No: 25BCP113                                \n");
    printf("===================================================\n\n");
}

struct Employee {
    char empID[20];
    float salary;
    char empName[50];
};

struct Organization {
    char orgName[50];
    int orgID;
    int numEmployees;
    struct Employee emp[MAX_EMPS];
};

int main() {
    printHeader();

    int numOrgs;
    printf("Enter number of organizations (press 0 for default %d): ", DEFAULT_ORGS);
    if (scanf("%d", &numOrgs) != 1 || numOrgs <= 0) {
        numOrgs = DEFAULT_ORGS;
    }
    if (numOrgs > MAX_ORGS) {
        numOrgs = MAX_ORGS;
    }

    struct Organization org[numOrgs];

    //-------- Input loop for Organizations and Employees -------------
    for (int i = 0; i < numOrgs; i++) {
        printf("\n============================================================\n");
        printf("  Enter Details for Organization %d\n", i + 1);
        printf("============================================================\n");
        printf("Enter Organization Name : ");
        scanf(" %[^\n]", org[i].orgName);
        printf("Enter Organization ID   : ");
        scanf("%d", &org[i].orgID);

        int empCount;
        printf("Enter number of employees in %s (press 0 for default %d): ", org[i].orgName, DEFAULT_EMPS);
        if (scanf("%d", &empCount) != 1 || empCount <= 0) {
            empCount = DEFAULT_EMPS;
        }
        if (empCount > MAX_EMPS) {
            empCount = MAX_EMPS;
        }
        org[i].numEmployees = empCount;

        for (int j = 0; j < empCount; j++) {
            printf("\n  -- Enter Details for Employee %d of %s --\n", j + 1, org[i].orgName);
            printf("  Enter Employee Name   : ");
            scanf(" %[^\n]", org[i].emp[j].empName);
            printf("  Enter Employee ID     : ");
            scanf(" %[^\n]", org[i].emp[j].empID);
            printf("  Enter Monthly Salary  : ");
            scanf("%f", &org[i].emp[j].salary);
        }
    }

    //-------- Output Loop ------------
    printf("\n============================================================\n");
    printf("              ORGANIZATION & EMPLOYEE RECORDS               \n");
    printf("============================================================\n");
    for (int i = 0; i < numOrgs; i++) {
        printf("\nOrganization %d: %s (ID: %d)\n", i + 1, org[i].orgName, org[i].orgID);
        printf("------------------------------------------------------------\n");

        for (int j = 0; j < org[i].numEmployees; j++) {
            printf("  Employee %d:\n", j + 1);
            printf("    Name   : %s\n", org[i].emp[j].empName);
            printf("    ID     : %s\n", org[i].emp[j].empID);
            printf("    Salary : Rs. %.2f\n", org[i].emp[j].salary);
        }
        printf("------------------------------------------------------------\n");
    }

    return 0;
}
