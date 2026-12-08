#include "LaundrySystem.h"

int main() {
    services.InsertService(1, "Wash", 15);
    services.InsertService(2, "Dry Clean", 40);
    services.InsertService(3, "Iron", 10);

    int choice;
    do {
        cout << "\n===== Laundry Service Order Manager =====\n";
        cout << " 1. Add Service\n";
        cout << " 2. Delete Service\n";
        cout << " 3. Show Services\n";
        cout << " 4. Receive New Order\n";
        cout << " 5. Process Next Order\n";
        cout << " 6. Undo Last Action\n";
        cout << " 7. Search Order by ID\n";
        cout << " 8. Update Order\n";
        cout << " 9. Delete Order\n";
        cout << "10. Show All Orders\n";
        cout << "11. Show Counts\n";
        cout << "12. Sort Services by Price\n";
        cout << " 0. Exit\n";
        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:  addService();          break;
        case 2:  deleteService();       break;
        case 3:  services.DisplayService(); break;
        case 4:  receiveOrder();        break;
        case 5:  processNextOrder();    break;
        case 6:  undoLastAction();      break;
        case 7:  searchOrder();         break;
        case 8:  updateOrder();         break;
        case 9:  deleteOrder();         break;
        case 10: showAllOrders();       break;
        case 11: showCounts();          break;
        case 12: services.SortByPrice(); services.DisplayService(); break;
        case 0:  cout << "Goodbye!\n";  break;
        default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    if (lastAction == "DELETE") {
        freeItems(deletedBackup.items);
    }

    return 0;
}
