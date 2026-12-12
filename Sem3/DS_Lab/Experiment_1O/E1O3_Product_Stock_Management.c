#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define DEFAULT_PRODUCTS 5

struct Product {
    int id;
    char name[50];
    int qty;
};

// 1. Search product by ID
void searchProduct(struct Product items[], int n) {
    int target;
    printf("\nEnter Product ID to search: ");
    if (scanf("%d", &target) != 1) return;

    for (int i = 0; i < n; i++) {
        if (items[i].id == target) {
            printf(">> Product Found:\n");
            printf("   ID   : %d\n", items[i].id);
            printf("   Name : %s\n", items[i].name);
            printf("   Stock: %d\n", items[i].qty);
            return;
        }
    }
    printf(">> Product with ID %d not found.\n", target);
}

// 2. Identify max and min stock
void findMaxMin(struct Product items[], int n) {
    if (n <= 0) return;
    int maxIdx = 0, minIdx = 0;

    for (int i = 1; i < n; i++) {
        if (items[i].qty > items[maxIdx].qty) maxIdx = i;
        if (items[i].qty < items[minIdx].qty) minIdx = i;
    }

    printf("\n>> Maximum Stock: ID %d | %s | Qty: %d\n",
           items[maxIdx].id, items[maxIdx].name, items[maxIdx].qty);
    printf(">> Minimum Stock: ID %d | %s | Qty: %d\n",
           items[minIdx].id, items[minIdx].name, items[minIdx].qty);
}

// 3. Update stock quantity
void updateStock(struct Product items[], int n) {
    int id;
    printf("\nEnter Product ID to update stock: ");
    if (scanf("%d", &id) != 1) return;

    for (int i = 0; i < n; i++) {
        if (items[i].id == id) {
            printf("Current stock for '%s' (ID %d) is %d. Enter new stock: ",
                   items[i].name, items[i].id, items[i].qty);
            scanf("%d", &items[i].qty);
            printf(">> Stock updated successfully!\n");
            return;
        }
    }
    printf(">> Product with ID %d not found.\n", id);
}

// 4. Sort products by stock quantity (Bubble Sort)
void printInOrder(struct Product items[], int n) {
    // Work on a copy so original order can be preserved if desired
    struct Product sorted[n];
    for (int i = 0; i < n; i++) {
        sorted[i] = items[i];
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (sorted[j].qty > sorted[j + 1].qty) {
                struct Product temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("\n--- Products Sorted by Stock (Ascending) ---\n");
    for (int i = 0; i < n; i++) {
        printf("  ID: %-5d | Name: %-20s | Stock: %d\n",
               sorted[i].id, sorted[i].name, sorted[i].qty);
    }
}

// 5. Stock threshold alert
void stockAlert(struct Product items[], int n, int threshold) {
    printf("\n--- Stock Alert (Items with Stock <= %d) ---\n", threshold);
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (items[i].qty <= threshold) {
            printf("  [ALERT] ID: %-5d | Name: %-20s | Stock: %d\n",
                   items[i].id, items[i].name, items[i].qty);
            count++;
        }
    }
    if (count == 0) {
        printf("  All items have stock above the threshold.\n");
    }
}

int main() {
    int n;
    printf("Enter number of products to manage (press 0 for default %d): ", DEFAULT_PRODUCTS);
    if (scanf("%d", &n) != 1 || n <= 0) {
        n = DEFAULT_PRODUCTS;
    }
    if (n > MAX_PRODUCTS) {
        n = MAX_PRODUCTS;
    }

    struct Product items[n];

    printf("\n=== Enter Details for %d Products ===\n", n);
    for (int i = 0; i < n; i++) {
        items[i].id = 101 + i;
        printf("\nProduct #%d (ID: %d):\n", i + 1, items[i].id);
        printf("  Enter Name: ");
        scanf(" %[^\n]", items[i].name);
        printf("  Enter Stock Quantity: ");
        scanf("%d", &items[i].qty);
    }

    int alert_qty;
    printf("\nEnter initial stock alert threshold: ");
    if (scanf("%d", &alert_qty) != 1) {
        alert_qty = 10;
    }

    int choice;
    do {
        printf("\n================ RETAIL SYSTEM MENU ================\n");
        printf("  1. Search Product by ID\n");
        printf("  2. Find Maximum & Minimum Stock\n");
        printf("  3. Update Stock Quantity\n");
        printf("  4. Display Products Sorted by Stock\n");
        printf("  5. Check Low Stock Alert\n");
        printf("  6. Exit\n");
        printf("Enter your choice (1-6): ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                searchProduct(items, n);
                break;
            case 2:
                findMaxMin(items, n);
                break;
            case 3:
                updateStock(items, n);
                break;
            case 4:
                printInOrder(items, n);
                break;
            case 5:
                stockAlert(items, n, alert_qty);
                break;
            case 6:
                printf("\nExiting inventory system. Goodbye!\n");
                break;
            default:
                printf("\nInvalid option! Please select between 1 and 6.\n");
        }
    } while (choice != 6);

    return 0;
}
