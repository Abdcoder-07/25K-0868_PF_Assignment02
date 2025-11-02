#include <stdio.h>
#include <string.h>

// Product data
int productCode[] = {1, 2, 3, 4};
int quantityInStock[] = {50, 10, 20, 8};
int pricePerProduct[] = {100, 200, 300, 150};
int totalProducts = 4;

// Cart data
int cartCode[100];
int cartQty[100];
int cartCount = 0;

// Customer info
char custName[50];
char custCNIC[20];

void getCustomerInfo() {
    printf("\nEnter customer name: ");
    scanf(" %[^\n]", custName);
    printf("Enter CNIC number: ");
    scanf(" %[^\n]", custCNIC);
    printf("\nCustomer info saved successfully!\n");
}

void displayInventory(int total) {
    printf("\n----------------------------------------------------------\n");
    printf("Product Code\tQuantity in Stock\tPrice per Product\n");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%03d\t\t%d\t\t\t%d\n", productCode[i], quantityInStock[i], pricePerProduct[i]);
    }
    printf("----------------------------------------------------------\n");
}

int findProduct(int code, int total) {
    for (int i = 0; i < total; i++) {
        if (productCode[i] == code)
            return i;
    }
    return -1;
}

void updateInventory(int code, int qty, int total) {
    int idx = findProduct(code, total);
    if (idx != -1) {
        if (qty <= quantityInStock[idx])
            quantityInStock[idx] -= qty;
    }
}

void addToCart(int total) {
    int code, qty, i;
    displayInventory(total);
    printf("\nEnter product code: ");
    scanf("%d", &code);

    i = findProduct(code, total);
    if (i == -1) {
        printf("Invalid product code!\n");
        return;
    }

    printf("Enter quantity: ");
    scanf("%d", &qty);

    if (qty > quantityInStock[i]) {
        printf("Not enough stock available!\n");
        return;
    }

    // Add to cart
    cartCode[cartCount] = code;
    cartQty[cartCount] = qty;
    cartCount++;

    // Update stock
    updateInventory(code, qty, total);

    printf("Item added to cart successfully!\n");
}

float calculateBill(int total) {
    float sum = 0;
    for (int i = 0; i < cartCount; i++) {
        int idx = findProduct(cartCode[i], total);
        if (idx != -1) {
            sum += pricePerProduct[idx] * cartQty[i];
        }
    }
    return sum;
}

void displayTotalBill(int total) {
    if (cartCount == 0) {
        printf("\nYour cart is empty!\n");
        return;
    }

    float bill = calculateBill(total);
    printf("\nTotal bill (without discount): %.2f\n", bill);

    char promo[20];
    printf("Do you have a promo code? (Eid2025 for 25%% off): ");
    scanf("%s", promo);

    if (strcmp(promo, "Eid2025") == 0) {
        float discount = bill * 0.25;
        float newTotal = bill - discount;
        printf("Promo code applied! You saved %.2f\n", discount);
        printf("Total after discount: %.2f\n", newTotal);
    } else {
        printf("No valid promo code applied.\n");
    }
}

void showInvoice(int total) {
    if (cartCount == 0) {
        printf("\nNo items purchased yet.\n");
        return;
    }

    printf("\n----------- CUSTOMER INVOICE -----------\n");
    printf("Customer Name: %s\n", custName);
    printf("CNIC: %s\n", custCNIC);
    printf("----------------------------------------\n");
    printf("Code\tQty\tPrice\tSubtotal\n");

    float totalBill = 0;
    for (int i = 0; i < cartCount; i++) {
        int i = findProduct(cartCode[i], total);
        if (i != -1) {
            float sub = pricePerProduct[i] * cartQty[i];
            totalBill += sub;
            printf("%03d\t%d\t%d\t%.2f\n", productCode[i], cartQty[i], pricePerProduct[i], sub);
        }
    }

    printf("----------------------------------------\n");
    printf("Total without discount: %.2f\n", totalBill);

    char promo[20];
    printf("Enter promo code to apply discount or no to skip: ");
    scanf("%s", promo);

    if (strcmp(promo, "Eid2025") == 0) {
        float discount = totalBill * 0.25;
        float finalTotal = totalBill - discount;
        printf("Discount Applied: %.2f\n", discount);
        printf("Final Bill: %.2f\n", finalTotal);
    } else {
        printf("No discount applied.\n");
        printf("Final Bill: %.2f\n", totalBill);
    }

    printf("----------------------------------------\n");
    printf("Thank you for chosing us!\n");
}

int main() {
    int choice;
    int totalItems = 4;

    printf("========= Supermarket Inventory System =========\n");

    while (1) {
        printf("\n1. Enter Customer Info");
        printf("\n2. Display Inventory");
        printf("\n3. Add Item to Cart");
        printf("\n4. Display Total Bill");
        printf("\n5. Show Invoice");
        printf("\n6. Exit");
        printf("\nChoose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: getCustomerInfo(); break;
            case 2: displayInventory(totalItems); break;
            case 3: addToCart(totalItems); break;
            case 4: displayTotalBill(totalItems); break;
            case 5: showInvoice(totalItems); break;
            case 6: printf("\nExiting program. Goodbye!\n"); return 0;
            default: printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
