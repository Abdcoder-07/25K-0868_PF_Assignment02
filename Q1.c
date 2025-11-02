#include <stdio.h>
#include <string.h>

int bookISBNs[100];
char bookTitles[100][50];
float bookPrices[100];
int bookQty[100];
int totalBooks = 0;

void addBook() {
    if (totalBooks == 100) {
        printf("No more space to add new books!\n");
        return;
    }

    int newISBN, qty, foundDuplicate;
    float price;

    printf("Enter ISBN: ");
    scanf("%d", &newISBN);

    //to check ISBN is unique
    do {
        foundDuplicate = 0;
        for (int i = 0; i < totalBooks; i++) {
            if (bookISBNs[i] == newISBN) {
                foundDuplicate = 1;
                printf("ISBN already exists! Please enter again: ");
                scanf("%d", &newISBN);
                break;
            }
        }
    } while (foundDuplicate);

    printf("Enter Book Title: ");
    scanf(" %[^\n]", bookTitles[totalBooks]); //includes spaces

    printf("Enter Price: ");
    scanf("%f", &price);

    printf("Enter Quantity: ");
    scanf("%d", &qty);

    bookISBNs[totalBooks] = newISBN;
    bookPrices[totalBooks] = price;
    bookQty[totalBooks] = qty;
    totalBooks++;

    printf("Book added to inventory successfully!\n");
}

void recordSale() {
    int isbn, soldQty, found = 0;

    printf("Enter ISBN of the book: ");
    scanf("%d", &isbn);
    printf("Enter number of copies sold: ");
    scanf("%d", &soldQty);

    for (int i = 0; i < totalBooks; i++) {
        if (bookISBNs[i] == isbn) {
            found = 1;
            if (soldQty > bookQty[i]) {
                printf("Not enough stock available!\n");
            } else {
                bookQty[i] -= soldQty;
                printf("Sale recorded successfully.\n");
            }
            break;
        }
    }

    if (!found) {
        printf("No book found with the given ISBN.\n");
    }
}

void lowStockReport() {
    int hasLowStock = 0;
    printf("\nBooks with quantity less than 5:\n");

    for (int i = 0; i < totalBooks; i++) {
        if (bookQty[i] < 5) {
            printf("ISBN: %d\tTitle: %s\tPrice: %.2f\tQuantity: %d\n",
                   bookISBNs[i], bookTitles[i], bookPrices[i], bookQty[i]);
            hasLowStock = 1;
        }
    }

    if (!hasLowStock) {
        printf("All books are stocked.\n");
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n========== Liberty Books Inventory ==========\n");
        printf("1. Add New Book\n");
        printf("2. Record Sale\n");
        printf("3. View Low Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                recordSale();
                break;
            case 3:
                lowStockReport();
                break;
            case 4:
                printf("Goodbye! Have a nice day.\n");
                return 0;
            default:
                printf("Invalid input. Please choose between 1–4.\n");
        }
    }

    return 0;
}
