# Laundry Service Order Manager — Project 144

CS212 — Data Structures | C++17

A console application for managing laundry services, customer orders, waiting orders and completed orders. It uses manually implemented linked-node data structures, without ready-made STL containers for the assessed structures.

## Build and run

Requirements: a C++17-compatible compiler (GCC or Microsoft Visual C++). Keep all eight source and header files in the same directory.

### GCC / MinGW

Open a terminal in the repository directory:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o Laundry
```

Run `./Laundry` on Linux/macOS or `.\Laundry.exe` in Windows PowerShell.

### Visual Studio

1. Create an empty C++ console project.
2. Add `main.cpp` and the seven header files from this repository, keeping them together.
3. Set the C++ language standard to C++17 or later.
4. Build and run (Ctrl+F5). Do not add a second main function.

## Source files

| File | Purpose |
| --- | --- |
| main.cpp | Main menu and program entry point |
| Models.h | Service, garment and order records |
| LinkedList.h | Service list, garment list helpers and Bubble Sort |
| BST.h | Order storage, unique ID lookup, insertion, deletion and traversals |
| Queue.h | Normal and urgent waiting queues |
| Stack.h | Completed order history |
| Validation.h | Input validation |
| LaundrySystem.h | Order workflow, billing, integration and undo |

## Data structures and justification

| Structure | Application role | Required operations |
| --- | --- | --- |
| Stack | Most recently completed orders; LIFO history and undo | push, pop, peek, isEmpty, size |
| Queue | Waiting orders; FIFO within normal and urgent queues, with urgent orders processed first | enqueue, dequeue, peek (front), isEmpty, size |
| Linked List | Dynamic service catalog and garment items | insertion, deletion, search, traversal (service catalog) |
| BST | Customer orders indexed by unique positive order ID | insert, delete, search, inorder, preorder |

The stack exposes the latest completion first. The queue preserves arrival order within each priority group. Linked lists allow records to grow dynamically without fixed capacity. The BST provides ordered display and key-based lookup.

## Menu and workflow

| Option | Operation |
| --- | --- |
| 1–3 | Add, delete and display services |
| 4 | Receive a new order, choose garment quantities and services, calculate the bill and enqueue the order |
| 5 | Process the next waiting order; update the BST and push its ID onto the completed stack |
| 6 | Undo the last successful order receive, process, update or delete |
| 7–10 | Search, update, delete and display orders |
| 11 | Display waiting/completed counts and next/latest IDs |
| 12 | Sort and display services by price |
| 0 | Exit |

Default services: Wash (15 EGP), Dry Clean (40 EGP), Iron (10 EGP). Urgent fee: 20 EGP; delivery fee: 30 EGP.

Two nontrivial scenarios:
- Urgent order processing: urgent orders are processed before normal orders, preserving FIFO within each queue.
- Undo: reverse the last order action and restore its queue/stack position or its previous order data.

## Searching and sorting

Service lookup uses a linear search through the linked list. Order lookup uses BST search by ID. The separately named sorting operation, `SortByPrice()`, implements Bubble Sort directly: adjacent service records are compared and swapped when out of order, repeating until no swaps occur. This is simple to explain and suitable for the small service catalog.

## Time complexity (Big-O)

Let s = number of services, n = number of orders, h = BST height, q = size of one waiting queue, c = completed stack size, and g = number of garments in an order.

| Operation | Time complexity |
| --- | --- |
| Stack push, pop, peek, isEmpty | O(1) |
| Stack size, display, remove/restore by position | O(c) worst case |
| Queue enqueue, dequeue, peek, size, isEmpty | O(1) |
| Queue remove/restore by position | O(q) worst case |
| Service insertion, deletion, search, display | O(s) worst case |
| Bubble Sort | O(s) best case; O(s²) average/worst case; O(1) auxiliary space |
| BST lookup, insertion, structural deletion | O(h): O(log n) if balanced, O(n) worst case |
| BST delete including garment cleanup | O(h + g) |
| BST traversal (nodes only) | O(n) |
| Printing an order's garments with service lookup | O(g × s) worst case |
| Copy/free garment list | O(g) |

The BST is not self-balancing. Displaying all orders also includes the cost of printing their garments and looking up services. Appending a garment by traversing the list costs O(g); receiving an order with g garments costs O(g² + g × s + h), ignoring interactive input time. Linked-node storage grows with the number of stored records and IDs.

## Testing evidence

Source baseline: commit `21bd3463154897667988894a38d74586387b7ae8`. The eight tested source blobs match this commit. Local GCC compilation with C++17, `-Wall -Wextra -Wpedantic` succeeded without diagnostics. Each case below ran in a fresh process, used the normal console menu and checked actual output. These are focused smoke/edge-case tests, not exhaustive testing.

| Test | Input / action | Expected output | Actual output | Result |
| --- | --- | --- | --- | --- |
| T01 Empty states | Process, undo, counts, display, search/delete ID 99 with no orders | Safe empty/not-found messages | No orders waiting; nothing to undo; counts 0; order not found | Pass |
| T02 Billing | Receive ID 1, 2 Wash items, urgent and delivery | 30 + 20 + 30 = 80 EGP | Total: 80 EGP; Waiting | Pass |
| T03 Priority | Receive normal ID 1, urgent ID 2; process | ID 2 completed first | Order 2 is done; next order 1 | Pass |
| T04 Undo process | Receive normal IDs 1, 2; process; undo | ID 1 restored to front | Next order 1; completed count 0 | Pass |
| T05 Undo waiting deletion | Receive IDs 1, 2, 3; delete 2; undo; process | ID 2 next after processing ID 1 | Next order 2; waiting count 2 | Pass |
| T06 Undo completed deletion | Complete IDs 1, 2, 3; delete 2; undo | Stack top-to-bottom 3, 2, 1 | Completed count 3; 3 2 1 | Pass |
| T07 Undo update | ID 1: 2 Wash items; change name and add 1 Dry Clean item; undo | Total 70 then 30; original name restored | Customer Omar / 70 EGP; Customer Ali / 30 EGP | Pass |
| T08 Completed update | Complete ID 1; update customer name | Name updated without adding new garments | Customer Omar; Done; 30 EGP | Pass |
| T09 Duplicate order | Receive ID 1 twice | Reject duplicate, retain one waiting order | Duplicate order ID; waiting count 1 | Pass |
| T10 Validation | Invalid menu input, invalid ID/name/price, price 12 with trailing spaces | Reject invalid entries; accept valid price | Validation messages; Steam service at 12 EGP | Pass |
| T11 Sorting | Select menu 12 with default services | Prices 10, 15, 40 in ascending order | Iron 10; Wash 15; Dry Clean 40 | Pass |
| T12 BST deletion | Insert IDs 2, 1, 3; delete 2; search all | IDs 1 and 3 found, 2 absent | IDs 1 and 3 displayed; order not found for 2 | Pass |
| L01 Known limitation | Receive order using Wash; delete Wash; search order | Historical name ideally retained | Unknown service; total remains 30 EGP | Known limitation (not a pass) |

## Scope and limitations

- Console application; data is stored in memory for the current session only.
- Undo supports the most recent order action, not a history of multiple actions.
- Deleting a service used by an existing order can cause that order to display Unknown service. Reusing its ID may change the displayed service name. The recorded total remains stored. This behavior is retained for the small coursework scope.
- The BST is not self-balancing; worst-case lookup can be linear.
- Visual Studio compilation and live demonstration should be checked by the team on the actual presentation laptop.

## Submission checklist

This README supplies build instructions, technical notes, complexity analysis and tested cases. It is not a substitute for the required PDF/DOCX project report. The team must complete the official report with verified member names/IDs, practical section and actual contributions, code excerpts and annotated execution screenshots; upload it to the original shared project; prepare the matching printed copy; and submit the individual link files through E-Learning.
