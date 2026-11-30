#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEMS 100


// ---------------- ITEM STRUCTURE ----------------
typedef struct
{
    int code;
    char name[50];
    int quantity;
    float price;
    int reorderLevel;
} Item;


// ---------------- GLOBAL ARRAYS ----------------
Item items[MAX_ITEMS];
int itemCount = 0;


// ====================================================
//                SEARCHING FUNCTIONS
// ====================================================

// Linear Search for Item by Code
int searchByCode(int code)
{
    for (int i = 0; i < itemCount; i++)
    {
        if (items[i].code == code)
        {
            return i;
        }
    }

    return -1;
}


// ====================================================
//                DISPLAY FUNCTIONS
// ====================================================

void displaySingleItem(int index)
{
    printf("%-10d %-20s %-10d %-10.2f %-12d\n",
           items[index].code,
           items[index].name,
           items[index].quantity,
           items[index].price,
           items[index].reorderLevel);
}


void displayItems()
{
    if (itemCount == 0)
    {
        printf("\nNo items are available!\n");
        return;
    }

    printf("\n================================================================\n");
    printf("%-10s %-20s %-10s %-10s %-12s\n",
           "Code", "Name", "Quantity", "Price", "Reorder Level");
    printf("================================================================\n");

    for (int i = 0; i < itemCount; i++)
    {
        displaySingleItem(i);
    }
}


// ====================================================
//        MODULE 1: ITEM ADDITION AND UPDATE
// ====================================================

void addItem()
{
    if (itemCount >= MAX_ITEMS)
    {
        printf("\nInventory is full!\n");
        return;
    }

    Item newItem;

    printf("\n========== ADD NEW ITEM ==========\n");

    printf("Enter Item Code: ");
    scanf("%d", &newItem.code);

    // Check duplicate item code
    if (searchByCode(newItem.code) != -1)
    {
        printf("\nThis item code already exists!\n");
        return;
    }

    printf("Enter Item Name: ");
    scanf(" %49[^\n]", newItem.name);

    printf("Enter Quantity: ");
    scanf("%d", &newItem.quantity);

    printf("Enter Price: ");
    scanf("%f", &newItem.price);

    printf("Enter Reorder Level: ");
    scanf("%d", &newItem.reorderLevel);

    if (newItem.quantity < 0 || newItem.price < 0 ||
        newItem.reorderLevel < 0)
    {
        printf("\nQuantity, price and reorder level cannot be negative!\n");
        return;
    }

    items[itemCount] = newItem;
    itemCount++;

    printf("\nItem added successfully!\n");
}


// ====================================================
//                UPDATE ITEM DETAILS
// ====================================================

void updateItem()
{
    int code;

    printf("\n========== UPDATE ITEM ==========\n");

    printf("Enter Item Code to Update: ");
    scanf("%d", &code);

    int index = searchByCode(code);

    if (index == -1)
    {
        printf("\nItem not found!\n");
        return;
    }

    printf("Enter New Item Name: ");
    scanf(" %49[^\n]", items[index].name);

    printf("Enter New Price: ");
    scanf("%f", &items[index].price);

    printf("Enter New Reorder Level: ");
    scanf("%d", &items[index].reorderLevel);

    if (items[index].price < 0 || items[index].reorderLevel < 0)
    {
        printf("\nPrice and reorder level cannot be negative!\n");
        return;
    }

    printf("\nItem updated successfully!\n");
}


// ====================================================
//            REMOVE DISCONTINUED ITEM
// ====================================================

void deleteItem()
{
    int code;

    printf("\n========== DELETE ITEM ==========\n");

    printf("Enter Item Code to Delete: ");
    scanf("%d", &code);

    int index = searchByCode(code);

    if (index == -1)
    {
        printf("\nItem not found!\n");
        return;
    }

    for (int i = index; i < itemCount - 1; i++)
    {
        items[i] = items[i + 1];
    }

    itemCount--;

    printf("\nItem deleted successfully!\n");
}


// ====================================================
//        MODULE 2: STOCK IN / STOCK OUT MODULE
// ====================================================

void stockIn()
{
    int code;
    int amount;

    printf("\n========== STOCK IN (PURCHASE) ==========\n");

    printf("Enter Item Code: ");
    scanf("%d", &code);

    int index = searchByCode(code);

    if (index == -1)
    {
        printf("\nItem not found!\n");
        return;
    }

    printf("Enter Quantity to Add: ");
    scanf("%d", &amount);

    if (amount <= 0)
    {
        printf("\nPlease enter a quantity greater than zero!\n");
        return;
    }

    items[index].quantity += amount;

    printf("\nStock updated successfully!\n");

    printf("New Quantity: %d\n", items[index].quantity);
}


// ====================================================
//                  STOCK OUT (SALE)
// ====================================================

void stockOut()
{
    int code;
    int amount;

    printf("\n========== STOCK OUT (SALE) ==========\n");

    printf("Enter Item Code: ");
    scanf("%d", &code);

    int index = searchByCode(code);

    if (index == -1)
    {
        printf("\nItem not found!\n");
        return;
    }

    printf("Enter Quantity Sold: ");
    scanf("%d", &amount);

    if (amount <= 0)
    {
        printf("\nPlease enter a quantity greater than zero!\n");
        return;
    }

    // Prevent negative stock
    if (amount > items[index].quantity)
    {
        printf("\nNot enough stock available! Negative stock is not allowed.\n");
        return;
    }

    items[index].quantity -= amount;

    printf("\nStock updated successfully!\n");

    printf("Remaining Quantity: %d\n", items[index].quantity);
}


// ====================================================
//      MODULE 3: SEARCH AND LOW-STOCK ALERT MODULE
// ====================================================

void searchItem()
{
    int choice;
    int code;
    char name[50];
    int found = 0;

    printf("\n========== SEARCH ITEM ==========\n");

    printf("1. Search by Code\n");
    printf("2. Search by Name\n");

    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter Item Code: ");
        scanf("%d", &code);

        int index = searchByCode(code);

        if (index == -1)
        {
            printf("\nItem not found!\n");
            return;
        }

        printf("\n================================================================\n");
        printf("%-10s %-20s %-10s %-10s %-12s\n",
               "Code", "Name", "Quantity", "Price", "Reorder Level");
        printf("================================================================\n");

        displaySingleItem(index);
    }
    else if (choice == 2)
    {
        printf("Enter Item Name: ");
        scanf(" %49[^\n]", name);

        for (int i = 0; i < itemCount; i++)
        {
            if (strcmp(items[i].name, name) == 0)
            {
                if (!found)
                {
                    printf("\n================================================================\n");
                    printf("%-10s %-20s %-10s %-10s %-12s\n",
                           "Code", "Name", "Quantity", "Price", "Reorder Level");
                    printf("================================================================\n");
                }

                displaySingleItem(i);
                found = 1;
            }
        }

        if (found == 0)
        {
            printf("\nItem not found!\n");
        }
    }
    else
    {
        printf("\nInvalid choice!\n");
    }
}


// ====================================================
//               LOW-STOCK ALERT LIST
// ====================================================

void lowStockItems()
{
    int found = 0;

    printf("\n========== LOW-STOCK ALERT ==========\n");

    for (int i = 0; i < itemCount; i++)
    {
        if (items[i].quantity <= items[i].reorderLevel)
        {
            if (!found)
            {
                printf("\n================================================================\n");
                printf("%-10s %-20s %-10s %-10s %-12s\n",
                       "Code", "Name", "Quantity", "Price", "Reorder Level");
                printf("================================================================\n");
            }

            displaySingleItem(i);
            found = 1;
        }
    }

    if (found == 0)
    {
        printf("\nThere are no low-stock items!\n");
    }
}


// ====================================================
//    MODULE 4: SORTING AND INVENTORY REPORT MODULE
// ====================================================

void sortItems()
{
    if (itemCount == 0)
    {
        printf("\nNo items available!\n");
        return;
    }

    int choice;
    int swapNeeded;
    Item temp;

    printf("\n========== SORT ITEMS ==========\n");

    printf("1. Sort by Name\n");
    printf("2. Sort by Quantity\n");
    printf("3. Sort by Price\n");

    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3)
    {
        printf("\nInvalid choice!\n");
        return;
    }

    for (int i = 0; i < itemCount - 1; i++)
    {
        for (int j = 0; j < itemCount - i - 1; j++)
        {
            swapNeeded = 0;

            if (choice == 1 && strcmp(items[j].name, items[j + 1].name) > 0)
            {
                swapNeeded = 1;
            }
            else if (choice == 2 && items[j].quantity > items[j + 1].quantity)
            {
                swapNeeded = 1;
            }
            else if (choice == 3 && items[j].price > items[j + 1].price)
            {
                swapNeeded = 1;
            }

            if (swapNeeded)
            {
                temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }

    printf("\nItems sorted successfully!\n");

    displayItems();
}


// ====================================================
//             INVENTORY VALUATION REPORT
// ====================================================

void inventoryReport()
{
    int totalQuantity = 0;
    float totalValue = 0.0;

    printf("\n========== INVENTORY VALUATION REPORT ==========\n");

    displayItems();

    for (int i = 0; i < itemCount; i++)
    {
        totalQuantity += items[i].quantity;
        totalValue += items[i].quantity * items[i].price;
    }

    printf("\n----------------------------------------------------------------\n");
    printf("Total Number of Units : %d\n", totalQuantity);
    printf("Total Stock Value     : Rs. %.2f\n", totalValue);
    printf("----------------------------------------------------------------\n");
}


// ====================================================
//                     MAIN FUNCTION
// ====================================================

int main()
{
    int choice;

    do
    {
        printf("\n\n");
        printf("========================================\n");
        printf("    INVENTORY AND STOCK MANAGEMENT\n");
        printf("========================================\n");

        printf("1. Add Item\n");
        printf("2. Display All Items\n");
        printf("3. Update Item\n");
        printf("4. Delete Item\n");
        printf("5. Stock In\n");
        printf("6. Stock Out\n");
        printf("7. Search Item\n");
        printf("8. Show Low-Stock Items\n");
        printf("9. Sort Items\n");
        printf("10. Inventory Report\n");
        printf("0. Exit\n");

        printf("========================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addItem();
                break;

            case 2:
                displayItems();
                break;

            case 3:
                updateItem();
                break;

            case 4:
                deleteItem();
                break;

            case 5:
                stockIn();
                break;

            case 6:
                stockOut();
                break;

            case 7:
                searchItem();
                break;

            case 8:
                lowStockItems();
                break;

            case 9:
                sortItems();
                break;

            case 10:
                inventoryReport();
                break;

            case 0:
                printf("\nThank you for using Inventory and Stock Management System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
