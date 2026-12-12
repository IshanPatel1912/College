#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STUDENTS 1000
#define DEFAULT_STUDENTS 100

// Generate random marks (0 to 100) using standard C library
void generateMarks(int arr[], int n) {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 101; // Marks from 0 to 100
    }
}

int main() {
    int n;
    printf("Enter number of students (press 0 for default %d): ", DEFAULT_STUDENTS);
    if (scanf("%d", &n) != 1 || n <= 0) {
        n = DEFAULT_STUDENTS;
    }
    if (n > MAX_STUDENTS) {
        n = MAX_STUDENTS;
    }

    int arr[n];
    generateMarks(arr, n);

    // Calculate class average
    int sum = 0;
    int freq[101] = {0};

    for (int i = 0; i < n; i++) {
        sum += arr[i];
        freq[arr[i]]++;
    }

    float avg = (float)sum / n;
    printf("\nTotal Students: %d\n", n);
    printf("Class Average : %.2f\n", avg);

    // Count students scoring above and below average
    int above_avg = 0, below_avg = 0, equal_avg = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] > avg) {
            above_avg++;
        } else if (arr[i] < avg) {
            below_avg++;
        } else {
            equal_avg++;
        }
    }

    printf("Above Average : %d students\n", above_avg);
    printf("Below Average : %d students\n", below_avg);
    if (equal_avg > 0) {
        printf("Equal to Avg  : %d students\n", equal_avg);
    }

    // Dynamic search for specific marks
    int target;
    printf("\nEnter marks to search (0-100): ");
    if (scanf("%d", &target) == 1 && target >= 0 && target <= 100) {
        int foundCount = 0;
        printf("Searching for students with marks = %d:\n", target);
        for (int i = 0; i < n; i++) {
            if (arr[i] == target) {
                printf("  -> Student #%d scored %d\n", i + 1, target);
                foundCount++;
            }
        }
        if (foundCount == 0) {
            printf("  -> No student scored %d marks.\n", target);
        } else {
            printf("  Total students with %d marks: %d\n", target, foundCount);
        }
    }

    // Frequency display of all marks present
    printf("\n--- Frequency of Marks ---\n");
    for (int i = 0; i <= 100; i++) {
        if (freq[i] > 0) {
            printf("Marks %3d: %d student(s)\n", i, freq[i]);
        }
    }

    return 0;
}
