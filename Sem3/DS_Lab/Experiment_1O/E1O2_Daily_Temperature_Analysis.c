#include <stdio.h>

#define MAX_DAYS 365
#define DEFAULT_DAYS 30

// Function to sort temperatures in ascending order (Bubble Sort)
void bubbleSort(float arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                float temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Binary search on sorted array
int binarySearch(float arr[], int n, float target) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        // Compare with tolerance for floating point
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] > target) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}

int main() {
    int n;
    printf("Enter number of days to analyze (press 0 for default %d): ", DEFAULT_DAYS);
    if (scanf("%d", &n) != 1 || n <= 0) {
        n = DEFAULT_DAYS;
    }
    if (n > MAX_DAYS) {
        n = MAX_DAYS;
    }

    float temp[n];

    // Temperature input
    printf("\nEnter temperature for %d days:\n", n);
    for (int i = 0; i < n; i++) {
        printf("  Day %d: ", i + 1);
        scanf("%f", &temp[i]);
    }

    // Identify hottest and coldest day
    int hottest_day = 1, coldest_day = 1;
    float hot_value = temp[0], cold_value = temp[0];
    float sum = temp[0];

    for (int i = 1; i < n; i++) {
        sum += temp[i];
        if (temp[i] > hot_value) {
            hot_value = temp[i];
            hottest_day = i + 1;
        }
        if (temp[i] < cold_value) {
            cold_value = temp[i];
            coldest_day = i + 1;
        }
    }

    printf("\n================ TEMPERATURE ANALYSIS ================\n");
    printf("  Hottest Day: Day %d (%.2f deg C)\n", hottest_day, hot_value);
    printf("  Coldest Day: Day %d (%.2f deg C)\n", coldest_day, cold_value);

    // Finding longest continuous streak of increasing temperature
    int max_streak = 0;
    int current_streak = 0;
    int streak_end_day = 0;

    for (int i = 1; i < n; i++) {
        if (temp[i] > temp[i - 1]) {
            current_streak++;
            if (current_streak > max_streak) {
                max_streak = current_streak;
                streak_end_day = i + 1;
            }
        } else {
            current_streak = 0;
        }
    }

    int total_streak_days = max_streak > 0 ? max_streak + 1 : 0;
    int streak_start_day = streak_end_day - max_streak;

    if (total_streak_days > 0) {
        printf("  Longest Increasing Streak: %d days (From Day %d to Day %d)\n",
               total_streak_days, streak_start_day, streak_end_day);
    } else {
        printf("  Longest Increasing Streak: None (no continuous rise observed)\n");
    }

    // Average temperature calculation
    float avg = sum / n;
    int days_above_avg = 0;
    for (int i = 0; i < n; i++) {
        if (temp[i] > avg) {
            days_above_avg++;
        }
    }
    printf("  Average Temperature      : %.2f deg C\n", avg);
    printf("  Days warmer than average : %d day(s)\n", days_above_avg);

    // Copy array for sorting
    float sortedTemp[n];
    for (int i = 0; i < n; i++) {
        sortedTemp[i] = temp[i];
    }
    bubbleSort(sortedTemp, n);

    printf("\nSorted Temperatures: ");
    for (int i = 0; i < n; i++) {
        printf("%.2f ", sortedTemp[i]);
    }
    printf("\n");

    // Dynamic search using Binary Search
    float target;
    printf("\nEnter a temperature value to search: ");
    if (scanf("%f", &target) == 1) {
        int idx = binarySearch(sortedTemp, n, target);
        if (idx != -1) {
            printf("  -> Found %.2f deg C at index %d in sorted records.\n", target, idx);
        } else {
            printf("  -> %.2f deg C not found in records.\n", target);
        }
    }

    printf("======================================================\n");
    return 0;
}
