#Inventory and Stock Management System

A simple menu-driven C project for a second-year programming/DSA assignment.

##Features

1. Add a new item.
2. Display all items.
3. Update an item's name, price and reorder level.
4. Delete an item.
5. Increase stock when new items are purchased.
6. Decrease stock when items are sold. The program does not allow negative stock.
7. Search for an item by code or name.
8. Display items that have reached or fallen below their reorder level.
9. Sort items by name, quantity or price.
10. Display the inventory report and total stock value. DSA concepts used

- Array: All items are stored in an array of structures with a maximum of 100 items.
- Linear Search: The program checks the array one item at a time to find an item code or name.
- Bubble Sort: The program sorts items by comparing adjacent elements and swapping them when needed.
- Array insertion: A new item is stored at the next empty array position.
- Array deletion: After deleting an item, the later elements are shifted one position to the left.
