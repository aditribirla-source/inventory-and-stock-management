‎inventory.c‎
+391
Lines changed: 391 additions & 0 deletions
Original file line number	Diff line number	Diff line change
@@ -0,0 +1,391 @@
#include <stdio.h>
#include <string.h>
#define MAX_ITEMS 100
// Each item has a code, name, quantity, price and reorder level.
struct Item {
    int code;
    char name[50];
    int quantity;
    float price;
    int reorderLevel;
};
// Find an item using its code. Returns its position in the array.
// If the item is not found, it returns -1.
int searchByCode(struct Item items[], int count, int code) {
    int i;
    for (i = 0; i < count; i++) {
        if (items[i].code == code) {
            return i;
        }
    }
    return -1;
}
// Display all items stored in the array.
void displayItems(struct Item items[], int count) {
    int i;
    if (count == 0) {
        printf("\nNo items are available.\n");
        return;
    }
    printf("\n%-10s %-20s %-10s %-10s %-12s\n",
           "Code", "Name", "Quantity", "Price", "Reorder Level");
    printf("----------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-10d %-20s %-10d %-10.2f %-12d\n",
               items[i].code,
               items[i].name,
               items[i].quantity,
               items[i].price,
               items[i].reorderLevel);
    }
}
// Add a new item at the next empty position in the array.
int addItem(struct Item items[], int count) {
    int code;
    if (count == MAX_ITEMS) {
        printf("\nInventory is full.\n");
        return count;
    }
    printf("\nEnter item code: ");
    scanf("%d", &code);
    if (searchByCode(items, count, code) != -1) {
        printf("This item code already exists.\n");
        return count;
    }
    items[count].code = code;
    printf("Enter item name: ");
    scanf(" %49[^\n]", items[count].name);
    printf("Enter quantity: ");
    scanf("%d", &items[count].quantity);
    printf("Enter price: ");
    scanf("%f", &items[count].price);
    printf("Enter reorder level: ");
    scanf("%d", &items[count].reorderLevel);
    if (items[count].quantity < 0 || items[count].price < 0 ||
        items[count].reorderLevel < 0) {
        printf("Quantity, price and reorder level cannot be negative.\n");
        return count;
    }
    count++;
    printf("Item added successfully.\n");
    return count;
}
// Update an item's name, price and reorder level.
void updateItem(struct Item items[], int count) {
    int code;
    int position;
    printf("\nEnter item code to update: ");
    scanf("%d", &code);
    position = searchByCode(items, count, code);
    if (position == -1) {
        printf("Item not found.\n");
        return;
    }
    printf("Enter new item name: ");
    scanf(" %49[^\n]", items[position].name);
    printf("Enter new price: ");
    scanf("%f", &items[position].price);
    printf("Enter new reorder level: ");
    scanf("%d", &items[position].reorderLevel);
    printf("Item updated successfully.\n");
}
// Remove an item by shifting the remaining array elements to the left.
int deleteItem(struct Item items[], int count) {
    int code;
    int position;
    int i;
    printf("\nEnter item code to delete: ");
    scanf("%d", &code);
    position = searchByCode(items, count, code);
    if (position == -1) {
        printf("Item not found.\n");
        return count;
    }
    for (i = position; i < count - 1; i++) {
        items[i] = items[i + 1];
    }
    count--;
    printf("Item deleted successfully.\n");
    return count;
}
// Increase the quantity when new stock is purchased.
void stockIn(struct Item items[], int count) {
    int code;
    int amount;
    int position;
    printf("\nEnter item code: ");
    scanf("%d", &code);
    position = searchByCode(items, count, code);
    if (position == -1) {
        printf("Item not found.\n");
        return;
    }
    printf("Enter quantity to add: ");
    scanf("%d", &amount);
    if (amount <= 0) {
        printf("Please enter a quantity greater than zero.\n");
        return;
    }
    items[position].quantity += amount;
    printf("Stock updated. New quantity: %d\n", items[position].quantity);
}
// Decrease the quantity when stock is sold. Negative stock is not allowed.
void stockOut(struct Item items[], int count) {
    int code;
    int amount;
    int position;
    printf("\nEnter item code: ");
    scanf("%d", &code);
    position = searchByCode(items, count, code);
    if (position == -1) {
        printf("Item not found.\n");
        return;
    }
    printf("Enter quantity sold: ");
    scanf("%d", &amount);
    if (amount <= 0) {
        printf("Please enter a quantity greater than zero.\n");
    } else if (amount > items[position].quantity) {
        printf("Not enough stock available.\n");
    } else {
        items[position].quantity -= amount;
        printf("Stock updated. Remaining quantity: %d\n",
               items[position].quantity);
    }
}
// Search for an item by its code or its exact name.
void searchItem(struct Item items[], int count) {
    int choice;
    int code;
    int position;
    int i;
    char name[50];
    int found = 0;
    printf("\n1. Search by code\n");
    printf("2. Search by name\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    if (choice == 1) {
        printf("Enter item code: ");
        scanf("%d", &code);
        position = searchByCode(items, count, code);
        if (position == -1) {
            printf("Item not found.\n");
        } else {
            displayItems(&items[position], 1);
        }
    } else if (choice == 2) {
        printf("Enter item name: ");
        scanf(" %49[^\n]", name);
        for (i = 0; i < count; i++) {
            if (strcmp(items[i].name, name) == 0) {
                displayItems(&items[i], 1);
                found = 1;
            }
        }
        if (!found) {
            printf("Item not found.\n");
        }
    } else {
        printf("Invalid choice.\n");
    }
}
// Show items whose quantity is at or below the reorder level.
void lowStockItems(struct Item items[], int count) {
    int i;
    int found = 0;
    printf("\nItems with low stock:\n");
    for (i = 0; i < count; i++) {
        if (items[i].quantity <= items[i].reorderLevel) {
            displayItems(&items[i], 1);
            found = 1;
        }
    }
    if (!found) {
        printf("There are no low-stock items.\n");
    }
}
// Sort items using Bubble Sort.
// The user can sort by name, quantity or price.
void sortItems(struct Item items[], int count) {
    int choice;
    int i;
    int j;
    int swapNeeded;
    struct Item temp;
    printf("\n1. Sort by name\n");
    printf("2. Sort by quantity\n");
    printf("3. Sort by price\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    if (choice < 1 || choice > 3) {
        printf("Invalid choice.\n");
        return;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            swapNeeded = 0;
            if (choice == 1 && strcmp(items[j].name, items[j + 1].name) > 0) {
                swapNeeded = 1;
            } else if (choice == 2 && items[j].quantity > items[j + 1].quantity) {
                swapNeeded = 1;
            } else if (choice == 3 && items[j].price > items[j + 1].price) {
                swapNeeded = 1;
            }
            if (swapNeeded) {
                temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
    printf("Items sorted successfully.\n");
    displayItems(items, count);
}
// Calculate the total value of all items in stock.
void inventoryReport(struct Item items[], int count) {
    int i;
    int totalQuantity = 0;
    float totalValue = 0;
    displayItems(items, count);
    for (i = 0; i < count; i++) {
        totalQuantity += items[i].quantity;
        totalValue += items[i].quantity * items[i].price;
    }
    printf("\nTotal number of units: %d\n", totalQuantity);
    printf("Total stock value: Rs. %.2f\n", totalValue);
}
int main(void) {
    struct Item items[MAX_ITEMS];
    int count = 0;
    int choice;
    do {
        printf("\n====================================\n");
        printf("   INVENTORY AND STOCK MANAGEMENT\n");
        printf("====================================\n");
        printf("1. Add item\n");
        printf("2. Display all items\n");
        printf("3. Update item\n");
        printf("4. Delete item\n");
        printf("5. Stock In\n");
        printf("6. Stock Out\n");
        printf("7. Search item\n");
        printf("8. Show low-stock items\n");
        printf("9. Sort items\n");
        printf("10. Inventory report\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                count = addItem(items, count);
                break;
            case 2:
                displayItems(items, count);
                break;
            case 3:
                updateItem(items, count);
                break;
            case 4:
                count = deleteItem(items, count);
                break;
            case 5:
                stockIn(items, count);
                break;
            case 6:
                stockOut(items, count);
                break;
            case 7:
                searchItem(items, count);
                break;
            case 8:
                lowStockItems(items, count);
                break;
            case 9:
                sortItems(items, count);
                break;
            case 10:
                inventoryReport(items, count);
                break;
            case 0:
                printf("Thank you for using the system.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
    return 0;
}
