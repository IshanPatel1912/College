#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_DEPTS 10
#define MAX_PATIENTS 20
#define DEFAULT_DEPTS 2
#define DEFAULT_PATIENTS 2

struct patient {
    int p_id;
    char p_name[50];
    int p_age;
    char gender[10];
    char contactNumber[15];
    char disease[50];
    char admissionStatus[15];
};

struct department {
    int d_id;
    char d_name[50];
    struct patient patients[MAX_PATIENTS];
    int currentPatientCount;
};

// Check if department ID is already taken
int isDuplicateDeptId(struct department depts[], int count, int idToCheck) {
    for (int i = 0; i < count; i++) {
        if (depts[i].d_id == idToCheck) {
            return 1;
        }
    }
    return 0;
}

// Check if patient ID is already taken across all departments
int isDuplicatePatientId(struct department depts[], int deptCount, int idToCheck) {
    for (int i = 0; i < deptCount; i++) {
        for (int j = 0; j < depts[i].currentPatientCount; j++) {
            if (depts[i].patients[j].p_id == idToCheck) {
                return 1;
            }
        }
    }
    return 0;
}

// 1. Enter details of departments and patients
void getData(struct department depts[], int* deptCount) {
    int numDepts;
    printf("\nEnter number of departments to configure (press 0 for default %d): ", DEFAULT_DEPTS);
    if (scanf("%d", &numDepts) != 1 || numDepts <= 0) {
        numDepts = DEFAULT_DEPTS;
    }
    if (numDepts > MAX_DEPTS) {
        numDepts = MAX_DEPTS;
    }
    *deptCount = numDepts;

    for (int i = 0; i < numDepts; i++) {
        printf("\n=== Enter Details for Department %d ===\n", i + 1);
        printf("Enter Department Name: ");
        scanf(" %[^\n]", depts[i].d_name);

        int tempDeptId;
        do {
            printf("Enter Department ID: ");
            scanf("%d", &tempDeptId);
            if (isDuplicateDeptId(depts, i, tempDeptId)) {
                printf("Error: Department ID %d already exists! Please try a different ID.\n", tempDeptId);
            }
        } while (isDuplicateDeptId(depts, i, tempDeptId));
        depts[i].d_id = tempDeptId;

        int numPatients;
        printf("Enter number of patients for %s (press 0 for default %d): ", depts[i].d_name, DEFAULT_PATIENTS);
        if (scanf("%d", &numPatients) != 1 || numPatients <= 0) {
            numPatients = DEFAULT_PATIENTS;
        }
        if (numPatients > MAX_PATIENTS) {
            numPatients = MAX_PATIENTS;
        }
        depts[i].currentPatientCount = numPatients;

        for (int j = 0; j < numPatients; j++) {
            printf("\n  -- Patient %d Details (%s Department) --\n", j + 1, depts[i].d_name);
            int tempPatientId;
            do {
                printf("  Enter Patient ID: ");
                scanf("%d", &tempPatientId);
                if (isDuplicatePatientId(depts, i + 1, tempPatientId)) {
                    printf("  Error: Patient ID %d already exists! Try another ID.\n", tempPatientId);
                }
            } while (isDuplicatePatientId(depts, i + 1, tempPatientId));

            depts[i].patients[j].p_id = tempPatientId;

            printf("  Enter Patient Name: ");
            scanf(" %[^\n]", depts[i].patients[j].p_name);

            printf("  Enter Patient Age: ");
            scanf("%d", &depts[i].patients[j].p_age);

            printf("  Enter Gender (Male/Female/Other): ");
            scanf(" %[^\n]", depts[i].patients[j].gender);

            printf("  Enter Contact Number: ");
            scanf(" %[^\n]", depts[i].patients[j].contactNumber);

            printf("  Enter Diagnosis/Disease: ");
            scanf(" %[^\n]", depts[i].patients[j].disease);

            printf("  Enter Admission Status (Admitted/Discharged/OPD): ");
            scanf(" %[^\n]", depts[i].patients[j].admissionStatus);
        }
    }
    printf("\n>> All department and patient records saved successfully!\n");
}

// 2. Display all departments and patients
void dispData(struct department depts[], int deptCount) {
    if (deptCount == 0) {
        printf("\n[Notice] No records available. Please enter details first (Option 1).\n");
        return;
    }

    printf("\n============================================================\n");
    printf("                 HOSPITAL PATIENT DIRECTORY                 \n");
    printf("============================================================\n");

    for (int i = 0; i < deptCount; i++) {
        printf("\nDepartment: %s (ID: %d) | Total Patients: %d\n",
               depts[i].d_name, depts[i].d_id, depts[i].currentPatientCount);
        printf("------------------------------------------------------------\n");
        printf("%-5s | %-16s | %-4s | %-7s | %-10s | %-12s\n",
               "ID", "Name", "Age", "Gender", "Disease", "Status");
        printf("------------------------------------------------------------\n");

        for (int j = 0; j < depts[i].currentPatientCount; j++) {
            struct patient p = depts[i].patients[j];
            printf("%-5d | %-16s | %-4d | %-7s | %-10s | %-12s\n",
                   p.p_id, p.p_name, p.p_age, p.gender, p.disease, p.admissionStatus);
        }
    }
    printf("============================================================\n");
}

// 3. Search patient by ID
void searchP(struct department depts[], int deptCount) {
    if (deptCount == 0) {
        printf("\n[Notice] No records available to search.\n");
        return;
    }

    int pid;
    printf("\nEnter Patient ID to search: ");
    if (scanf("%d", &pid) != 1) return;

    for (int i = 0; i < deptCount; i++) {
        for (int j = 0; j < depts[i].currentPatientCount; j++) {
            if (depts[i].patients[j].p_id == pid) {
                struct patient p = depts[i].patients[j];
                printf("\n>> Patient Found:\n");
                printf("  Department     : %s (ID %d)\n", depts[i].d_name, depts[i].d_id);
                printf("  Patient ID     : %d\n", p.p_id);
                printf("  Name           : %s\n", p.p_name);
                printf("  Age / Gender   : %d / %s\n", p.p_age, p.gender);
                printf("  Contact        : %s\n", p.contactNumber);
                printf("  Disease        : %s\n", p.disease);
                printf("  Status         : %s\n", p.admissionStatus);
                return;
            }
        }
    }
    printf(">> Patient with ID %d not found in any department.\n", pid);
}

// 4. Display admitted patients in a particular department
void displayAdmittedInDept(struct department depts[], int deptCount) {
    if (deptCount == 0) {
        printf("\n[Notice] No records available.\n");
        return;
    }

    int targetDeptId;
    printf("\nEnter Department ID: ");
    if (scanf("%d", &targetDeptId) != 1) return;

    for (int i = 0; i < deptCount; i++) {
        if (depts[i].d_id == targetDeptId) {
            printf("\n--- Admitted Patients in %s (ID: %d) ---\n", depts[i].d_name, depts[i].d_id);
            int count = 0;
            for (int j = 0; j < depts[i].currentPatientCount; j++) {
                struct patient p = depts[i].patients[j];
                if (strcasecmp(p.admissionStatus, "Admitted") == 0) {
                    printf("  ID: %-5d | Name: %-16s | Age: %-3d | Disease: %s\n",
                           p.p_id, p.p_name, p.p_age, p.disease);
                    count++;
                }
            }
            if (count == 0) {
                printf("  No currently admitted patients in this department.\n");
            }
            return;
        }
    }
    printf(">> Department with ID %d not found.\n", targetDeptId);
}

// 5. Find the oldest patient in the hospital
void findOldestPatient(struct department depts[], int deptCount) {
    if (deptCount == 0) {
        printf("\n[Notice] No records available.\n");
        return;
    }

    int maxAge = -1;
    int oldestDept = -1, oldestIdx = -1;

    for (int i = 0; i < deptCount; i++) {
        for (int j = 0; j < depts[i].currentPatientCount; j++) {
            if (depts[i].patients[j].p_age > maxAge) {
                maxAge = depts[i].patients[j].p_age;
                oldestDept = i;
                oldestIdx = j;
            }
        }
    }

    if (oldestIdx != -1) {
        struct patient p = depts[oldestDept].patients[oldestIdx];
        printf("\n=============================================\n");
        printf("           OLDEST PATIENT RECORD             \n");
        printf("=============================================\n");
        printf("  Name       : %s\n", p.p_name);
        printf("  Age        : %d\n", p.p_age);
        printf("  Department : %s\n", depts[oldestDept].d_name);
        printf("  Disease    : %s\n", p.disease);
        printf("  Status     : %s\n", p.admissionStatus);
        printf("=============================================\n");
    } else {
        printf("\nNo patients recorded.\n");
    }
}

// 6. Count total admitted patients
void countTotalAdmittedPatients(struct department depts[], int deptCount) {
    int total = 0;
    for (int i = 0; i < deptCount; i++) {
        for (int j = 0; j < depts[i].currentPatientCount; j++) {
            if (strcasecmp(depts[i].patients[j].admissionStatus, "Admitted") == 0) {
                total++;
            }
        }
    }
    printf("\n[Hospital Summary] Total Admitted Patients across all departments: %d\n", total);
}

int main() {
    struct department hospitalDepts[MAX_DEPTS];
    int deptCount = 0;
    int choice;

    do {
        printf("\n================ HOSPITAL MANAGEMENT MENU ================\n");
        printf("  1. Enter Details of Departments and Patients\n");
        printf("  2. Display Complete Details of All Departments\n");
        printf("  3. Search Patient using Patient ID\n");
        printf("  4. Display All Patients Admitted in a Particular Department\n");
        printf("  5. Find the Oldest Patient in the Hospital\n");
        printf("  6. Count Total Number of Admitted Patients\n");
        printf("  7. Exit\n");
        printf("Enter your choice (1-7): ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                getData(hospitalDepts, &deptCount);
                break;
            case 2:
                dispData(hospitalDepts, deptCount);
                break;
            case 3:
                searchP(hospitalDepts, deptCount);
                break;
            case 4:
                displayAdmittedInDept(hospitalDepts, deptCount);
                break;
            case 5:
                findOldestPatient(hospitalDepts, deptCount);
                break;
            case 6:
                countTotalAdmittedPatients(hospitalDepts, deptCount);
                break;
            case 7:
                printf("\nExiting Hospital Management System. Goodbye!\n");
                break;
            default:
                printf("\nInvalid choice! Please select an option between 1 and 7.\n");
        }
    } while (choice != 7);

    return 0;
}
