# Project 144 - Laundry Service Order Manager

**Course:** CS212 - Data Structures

Our project is about a laundry service that is open to everyone, not just a specific group of people. It offers many services that save people time and effort, at prices that are affordable for everyone.

This program is written in C++ and works through a menu that lets the employee take orders from customers. The employee can add services, receive orders, and classify each order as normal or urgent. They can also mark whether the customer wants the order delivered to a specific place or will pick it up themselves.

## Team Members

| Name | Student ID |
| --- | --- |
| Habiba Hany Muhamed | 200067935 |
| Farah Ashraf Ahmed | 200077105 |
| Lujain Karam | 200083643 |
| Shrouq Mustafa | 200067689 |
| Menna Hani | 200072044 |
| Retaj Mohamed | 200080457 |

Practical Section CRN: 7204

## Project Files

- `Full_Code/` – this folder contains the full code in one file (the final result of our project).
- `Source_Code/` – contains the same code split into files: `main.cpp`, `LinkedList.h`, `Stack.h`, `Queue.h`, `BST.h`, `Order.h`, `Validation.h`, and `LaundrySystem.h`.

**Note:** `Full_Code.cpp` contains all the code, including `main`. So use only one of them, either `Full_Code` or `Source_Code`, not both in the same project, to prevent any errors.

## How to Run

1. Open Visual Studio and create a new project of type **Empty Project (C++)**.
2. In **Solution Explorer**, right-click on **Source Files** → **Add** → **Existing Item**, then choose the files you want (either `Full_Code.cpp` or all the files inside `Source_Code/`).
3. Click the green ▶ **Local Windows Debugger** button, or press **Ctrl + F5** to run the program.

## Data Structures Used

- **Queue:** two queues, one for urgent orders and one for normal orders. Urgent orders are processed first, and each queue follows FIFO.
- **Linked List:** stores the list of services and their prices, and the garments of each order, which are used to calculate the order price.
- **Stack:** stores the completed orders, so the last completed order is always on top (LIFO). If we undo processing an order, it is popped from the stack and returned to the waiting queue.
- **BST:** stores all orders by order ID, so we can search, update, and delete orders, and show them in inorder and preorder.

## Menu Options

| Option | Description |
| --- | --- |
| 1 | Add a new service with its ID, name, and price |
| 2 | Delete a service by its ID |
| 3 | Show all available services and their prices |
| 4 | Receive a new order: customer name, garments, urgent or normal, and delivery or pickup |
| 5 | Process the next order (urgent orders first) |
| 6 | Undo the last action |
| 7 | Search for an order by its ID |
| 8 | Update an existing order |
| 9 | Delete an order by its ID |
| 10 | Show all orders (inorder and preorder) |
| 11 | Show the number of orders |
| 12 | Sort services by price |
| 0 | Exit the program |

**Note:** When receiving a new order (option 4):
- If the order is classified as urgent, it costs 20 more.
- If the order is added to delivery, it costs 30 more.

## Limitations

- After undoing a delete, the order returns to the end of the queue, not to its original position. This is because the queue follows FIFO (First In, First Out).
