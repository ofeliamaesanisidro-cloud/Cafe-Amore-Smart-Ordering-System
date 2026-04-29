#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

// ================= MENU =================
typedef struct {
    int id;
    char name[50];
    float price;
} MenuItem;

MenuItem menu[MAX] = {
    {1, "Coffee", 50},
    {2, "Latte", 70},
    {3, "Cappuccino", 80},
    {4, "Espresso", 60},
    {5, "Sandwich", 90}
};

int menuSize = 5;

// ================= ORDER QUEUE =================
typedef struct {
    int itemID;
    int quantity;
} Order;

Order queue[MAX];
int front = -1, rear = -1;

// ================= HISTORY =================
typedef struct Node {
    Order order;
    struct Node* next;
} Node;

Node* history = NULL;

// ================= QUEUE FUNCTIONS =================
int isFull() {
    return rear == MAX - 1;
}

int isEmpty() {
    return front == -1 || front > rear;
}

void enqueue(Order o) {
    if (isFull()) {
        printf("Queue is full!\n");
        return;
    }
    if (front == -1) front = 0;
    queue[++rear] = o;
    printf("Added to order queue!\n");
}

Order dequeue() {
    Order o = {-1, 0};

    if (isEmpty()) {
        printf("No orders to process!\n");
        return o;
    }

    return queue[front++];
}

// ================= HISTORY =================
void addToHistory(Order o) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->order = o;
    newNode->next = history;
    history = newNode;
}

// ================= SEARCH =================
int searchMenu(int id) {
    for (int i = 0; i < menuSize; i++) {
        if (menu[i].id == id)
            return i;
    }
    return -1;
}

// ================= DISPLAY MENU =================
void displayMenu() {
    printf("\n========== MENU ==========\n");
    printf("%-10s %-20s %-10s\n", "ItemID", "Item", "Price");
    printf("------------------------------------------\n");

    for (int i = 0; i < menuSize; i++) {
        printf("%-10d %-20s %-10.2f\n",
               menu[i].id,
               menu[i].name,
               menu[i].price);
    }
}

// ================= ADD MENU ITEM =================
void addMenuItem() {
    if (menuSize >= MAX) {
        printf("Menu is full!\n");
        return;
    }

    MenuItem newItem;

    printf("Enter Item ID: ");
    scanf("%d", &newItem.id);

    if (searchMenu(newItem.id) != -1) {
        printf("Item already exists!\n");
        return;
    }

    printf("Enter Item Name: ");
    scanf(" %[^\n]", newItem.name);

    printf("Enter Price: ");
    scanf("%f", &newItem.price);

    menu[menuSize++] = newItem;

    printf("Item added successfully!\n");
}

// ================= REMOVE MENU ITEM =================
void removeMenuItem() {
    int id;
    printf("Enter Item ID to remove: ");
    scanf("%d", &id);

    int index = searchMenu(id);

    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    for (int i = index; i < menuSize - 1; i++) {
        menu[i] = menu[i + 1];
    }

    menuSize--;

    printf("Item removed successfully!\n");
}

// ================= ORDER ITEMS =================
void orderItems() {
    char choice;

    do {
        Order o;
        MenuItem newItem;

        displayMenu();

        printf("\nEnter Item ID: ");
        scanf("%d", &o.itemID);

        int index = searchMenu(o.itemID);

        if (index != -1) {
            printf("Item: %s | Price: %.2f\n",
                   menu[index].name,
                   menu[index].price);
        } else {
            if (menuSize >= MAX) {
                printf("Menu is full!\n");
                return;
            }

            printf("New item detected!\n");

            newItem.id = o.itemID;

            printf("Enter Item Name: ");
            scanf(" %[^\n]", newItem.name);

            printf("Enter Price: ");
            scanf("%f", &newItem.price);

            menu[menuSize++] = newItem;

            printf("Item added to menu!\n");
        }

        printf("Enter Quantity: ");
        scanf("%d", &o.quantity);

        enqueue(o);

        printf("Add another item? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');
}

// ================= PROCESS ORDER =================
void processOrder() {
    if (isEmpty()) {
        printf("No orders to process!\n");
        return;
    }

    float totalAll = 0;

    printf("\n===== RECEIPT =====\n");

    while (!isEmpty()) {
        Order o = dequeue();
        int index = searchMenu(o.itemID);

        if (index == -1)
            continue;

        float total = menu[index].price * o.quantity;
        totalAll += total;

        printf("%s x%d = PHP %.2f\n",
               menu[index].name,
               o.quantity,
               total);

        addToHistory(o);
    }

    printf("----------------------\n");
    printf("TOTAL: PHP %.2f\n", totalAll);
}

// ================= VIEW HISTORY =================
void viewHistory() {
    Node* temp = history;

    if (temp == NULL) {
        printf("No history found!\n");
        return;
    }

    printf("\n===== ORDER HISTORY =====\n");

    while (temp != NULL) {
        int index = searchMenu(temp->order.itemID);

        if (index != -1) {
            printf("%s x%d\n",
                   menu[index].name,
                   temp->order.quantity);
        } else {
            printf("Unknown Item x%d\n", temp->order.quantity);
        }

        temp = temp->next;
    }
}

// ================= MAIN =================
int main() {
    int choice;

    do {
        printf("\n===== Cafe Amore System =====\n");
        printf("1. Display Menu\n");
        printf("2. Add Menu Item\n");
        printf("3. Order Items\n");
        printf("4. Process Order\n");
        printf("5. View History\n");
        printf("6. Remove Menu Item\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayMenu(); break;
            case 2: addMenuItem(); break;
            case 3: orderItems(); break;
            case 4: processOrder(); break;
            case 5: viewHistory(); break;
            case 6: removeMenuItem(); break;
            case 7: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}
