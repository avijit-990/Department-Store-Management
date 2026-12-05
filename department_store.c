#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define NAME_LENGTH 50
#define FILE_NAME "products.dat"

// Structure to store product information
struct Product {
    char name[NAME_LENGTH];
    double price;
    int quantity;
};

// Function declarations
int loadProducts(struct Product products[]);
int saveProducts(struct Product products[], int count);
int addProduct(struct Product products[], int *count);
void displayProducts(struct Product products[], int count);
int updateStock(struct Product products[], int count);
int generateBill(struct Product products[], int count);

// Function to read integer input
int readInt(char message[]) {
    char input[100];
    int value;
    char extra;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            exit(0);
        }

        if (sscanf(input, "%d %c", &value, &extra) == 1) {
            return value;
        }

        printf("Invalid input! Enter a number.\n");
    }
}

// Function to read price
double readDouble(char message[]) {
    char input[100];
    double value;
    char extra;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            exit(0);
        }

        if (sscanf(input, "%lf %c", &value, &extra) == 1) {
            return value;
        }

        printf("Invalid price! Try again.\n");
    }
}

// Function to read product name
void readName(char name[]) {
    printf("Enter product name: ");

    if (fgets(name, NAME_LENGTH, stdin) == NULL) {
        exit(0);
    }

    name[strcspn(name, "\n")] = '\0';
}

// Function to load products from file
int loadProducts(struct Product products[]) {

    FILE *fp;
    int count;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        return 0;
    }

    if (fread(&count, sizeof(int), 1, fp) != 1 ||
        count < 0 || count > MAX_PRODUCTS) {

        printf("Invalid data file. Starting with empty inventory.\n");
        fclose(fp);
        return 0;
    }

    if (fread(products, sizeof(struct Product),
              count, fp) != (size_t)count) {

        printf("Could not read product records.\n");
        fclose(fp);
        return 0;
    }

    fclose(fp);

    return count;
}

// Function to save products into file
int saveProducts(struct Product products[], int count) {

    FILE *fp;

    fp = fopen(FILE_NAME, "wb");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return 0;
    }

    if (fwrite(&count, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (count > 0) {

        if (fwrite(products, sizeof(struct Product),
                   count, fp) != (size_t)count) {

            fclose(fp);
            return 0;
        }
    }

    if (fclose(fp) != 0) {
        return 0;
    }

    return 1;
}

// Function to add new products
int addProduct(struct Product products[], int *count) {

    if (*count >= MAX_PRODUCTS) {
        printf("\nProduct storage is full!\n");
        return 0;
    }

    printf("\n===== ADD NEW PRODUCT =====\n");

    readName(products[*count].name);

    while (strlen(products[*count].name) == 0) {
        printf("Product name cannot be empty!\n");
        readName(products[*count].name);
    }

    do {
        products[*count].price =
            readDouble("Enter product price: ");

        if (products[*count].price <= 0) {
            printf("Price must be greater than zero!\n");
        }

    } while (products[*count].price <= 0);

    do {
        products[*count].quantity =
            readInt("Enter product quantity: ");

        if (products[*count].quantity < 0) {
            printf("Quantity cannot be negative!\n");
        }

    } while (products[*count].quantity < 0);

    (*count)++;

    printf("\nProduct added successfully!\n");

    return 1;
}

// Function to display all products
void displayProducts(struct Product products[], int count) {

    int i;

    printf("\n========== PRODUCT INVENTORY ==========\n");

    if (count == 0) {
        printf("No products available!\n");
        return;
    }

    printf("%-8s %-25s %-12s %-10s\n",
           "ID", "Product Name", "Price", "Quantity");

    printf("-------------------------------------------------------\n");

    for (i = 0; i < count; i++) {

        printf("%-8d %-25s %-12.2f %-10d\n",
               i + 1,
               products[i].name,
               products[i].price,
               products[i].quantity);
    }

    printf("-------------------------------------------------------\n");
}

// Function to update stock quantity
int updateStock(struct Product products[], int count) {

    int id;
    int newQuantity;

    if (count == 0) {
        printf("\nNo products available to update!\n");
        return 0;
    }

    printf("\n===== UPDATE PRODUCT STOCK =====\n");

    displayProducts(products, count);

    id = readInt("\nEnter product ID (0 to cancel): ");

    if (id == 0) {
        return 0;
    }

    if (id < 1 || id > count) {
        printf("Invalid product ID!\n");
        return 0;
    }

    newQuantity = readInt("Enter new stock quantity: ");

    if (newQuantity < 0) {
        printf("Quantity cannot be negative!\n");
        return 0;
    }

    products[id - 1].quantity = newQuantity;

    printf("\nStock updated successfully!\n");

    return 1;
}

// Function to generate sales bill
int generateBill(struct Product products[], int count) {

    int cart[MAX_PRODUCTS] = {0};

    int id, quantity;
    int i, hasItems = 0;

    double total = 0;

    if (count == 0) {
        printf("\nNo products available for sale!\n");
        return 0;
    }

    printf("\n===== GENERATE SALES BILL =====\n");

    // Select products for customer bill
    while (1) {

        displayProducts(products, count);

        id = readInt("\nEnter product ID (0 to finish): ");

        if (id == 0) {
            break;
        }

        if (id < 1 || id > count) {
            printf("Invalid product ID!\n");
            continue;
        }

        quantity = readInt("Enter purchase quantity: ");

        if (quantity <= 0) {
            printf("Quantity must be greater than zero!\n");
            continue;
        }

        // Check available stock
        if (quantity > products[id - 1].quantity - cart[id - 1]) {

            printf("Not enough stock available!\n");
            continue;
        }

        cart[id - 1] += quantity;

        printf("Product added to bill successfully!\n");
    }

    // Check if any product was selected
    for (i = 0; i < count; i++) {

        if (cart[i] > 0) {
            hasItems = 1;
            break;
        }
    }

    if (!hasItems) {
        printf("\nNo products selected. Bill cancelled.\n");
        return 0;
    }

    // Print customer bill
    printf("\n\n");
    printf("============================================\n");
    printf("           DEPARTMENT STORE                 \n");
    printf("                SALES BILL                  \n");
    printf("============================================\n");

    printf("%-20s %-8s %-10s %-10s\n",
           "Product", "Qty", "Price", "Total");

    printf("--------------------------------------------\n");

    for (i = 0; i < count; i++) {

        if (cart[i] > 0) {

            double subtotal =
                cart[i] * products[i].price;

            printf("%-20s %-8d %-10.2f %-10.2f\n",
                   products[i].name,
                   cart[i],
                   products[i].price,
                   subtotal);

            total += subtotal;
        }
    }

    printf("--------------------------------------------\n");

    printf("GRAND TOTAL: %.2f\n", total);

    printf("============================================\n");
    printf("        THANK YOU FOR SHOPPING!             \n");
    printf("============================================\n");

    // Deduct sold products from stock
    for (i = 0; i < count; i++) {
        products[i].quantity -= cart[i];
    }

    printf("\nSales completed successfully!\n");

    return 1;
}

// Main function
int main() {

    struct Product products[MAX_PRODUCTS];

    int count;
    int choice;

    // Load previously saved products
    count = loadProducts(products);

    printf("\n====================================\n");
    printf("    DEPARTMENT STORE MANAGEMENT    \n");
    printf("====================================\n");

    printf("Loaded %d product(s) from file.\n", count);

    // Main menu
    while (1) {

        printf("\n========== MAIN MENU ==========\n");

        printf("1. Add New Product\n");
        printf("2. Update Stock Quantity\n");
        printf("3. Display All Products\n");
        printf("4. Generate Sales Bill\n");
        printf("5. Save and Exit\n");

        printf("===============================\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {

            case 1:

                if (addProduct(products, &count)) {

                    if (saveProducts(products, count)) {
                        printf("Product records saved successfully!\n");
                    } else {
                        printf("Error saving product records!\n");
                    }
                }

                break;

            case 2:

                if (updateStock(products, count)) {

                    if (saveProducts(products, count)) {
                        printf("Stock records saved successfully!\n");
                    } else {
                        printf("Error saving stock records!\n");
                    }
                }

                break;

            case 3:

                displayProducts(products, count);

                break;

            case 4:

                if (generateBill(products, count)) {

                    if (saveProducts(products, count)) {
                        printf("Updated inventory saved successfully!\n");
                    } else {
                        printf("Error saving inventory!\n");
                    }
                }

                break;

            case 5:

                if (saveProducts(products, count)) {
                    printf("\nAll records saved successfully!\n");
                } else {
                    printf("\nError saving records!\n");
                }

                printf("Thank you for using the system!\n");

                return 0;

            default:

                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}
