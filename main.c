#include <stdio.h>
#include <stdlib.h>

#define N 5

// Linked List
struct Product {
    int id, price;
    char name[20];
    struct Product *next;
};

struct Product *head = NULL;

// Circular Queue
int q[N], front = -1, rear = -1;

// Add product
void addProduct(int id, char name[], int price) {
    struct Product *p = malloc(sizeof(struct Product));
    p->id = id;
    p->price = price;
    snprintf(p->name, sizeof(p->name), "%s", name);
    p->next = head;
    head = p;
}

// Display products
void display() {
    struct Product *p = head;
    while (p != NULL) {
        printf("%d. %s - Rs.%d\n", p->id, p->name, p->price);
        p = p->next;
    }
}

// Place order (Enqueue)
void placeOrder() {
    int id;
    struct Product *p = head;

    display();
    printf("Enter product ID: ");
    scanf("%d", &id);

    while (p != NULL && p->id != id)
        p = p->next;

    if (p == NULL) {
        printf("Invalid product!\n");
        return;
    }

    if ((rear + 1) % N == front) {
        printf("Order queue is full!\n");
        return;
    }

    if (front == -1) front = 0;
    rear = (rear + 1) % N;
    q[rear] = id;

    printf("Order placed successfully!\n");
}

// Process order (Dequeue)
void processOrder() {
    if (front == -1) {
        printf("No pending orders!\n");
        return;
    }

    printf("Order processed: Product ID %d\n", q[front]);

    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % N;
}

int main() {
    int ch;

    addProduct(1, "Laptop", 50000);
    addProduct(2, "Mobile", 20000);
    addProduct(3, "Headphones", 2000);

    do {
        printf("\n--- ONLINE SHOPPING SYSTEM ---\n");
        printf("1. View Products\n");
        printf("2. Place Order\n");
        printf("3. Process Order\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1: display(); break;
            case 2: placeOrder(); break;
            case 3: processOrder(); break;
            case 4: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(ch != 4);

    return 0;
}