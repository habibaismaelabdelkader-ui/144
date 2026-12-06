#include "LaundrySystem.h"

int main() {
    services.InsertService(1, "Wash", 15);
    services.InsertService(2, "Dry Clean", 40);
    services.InsertService(3, "Iron", 10);
    int choice;
    do {
        cout << "\n===== Laundry Service Order Manager =====\n"
             << "1. Add Service\n2. Delete Service\n3. Show Services\n"
             << "4. Receive New Order\n5. Process Next Order\n6. Undo Last Action\n"
             << "7. Search Order by ID\n8. Update Order\n9. Delete Order\n"
             << "10. Show All Orders\n11. Show Counts\n12. Sort Services by Price\n0. Exit\n";
        choice = readInt("Enter choice: ");
        switch (choice) {
        case 1: addService(); break;
        case 2: deleteService(); break;
        case 3: services.DisplayService(); break;
        case 4: receiveOrder(); break;
        case 5: processNextOrder(); break;
        case 6: undoLastAction(); break;
        case 7: searchOrder(); break;
        case 8: updateOrder(); break;
        case 9: deleteOrder(); break;
        case 10: showAllOrders(); break;
        case 11: showCounts(); break;
        case 12: services.SortByPrice(); services.DisplayService(); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    freeItems(backup.items);
    return 0;
}
