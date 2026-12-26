#include <stdio.h>
#include <string.h>

typedef struct {
    char barcode[4];
    char name[20];
    int price;
    int discount;
} Product;

int main(void)
{
    enum { PRODUCT_COUNT = 4 };

    const Product products[PRODUCT_COUNT] = {
        {{'0', '0', '0', '1'}, "Bread",  60, 10},
        {{'0', '0', '0', '2'}, "Milk",   95,  5},
        {{'0', '0', '0', '3'}, "Cheese", 320, 15},
        {{'0', '0', '0', '4'}, "Apples", 110, 20}
    };
    long long quantity[PRODUCT_COUNT] = {0};
    int scanned = -1;

    while (1) {
        int option;

        puts("\n1 - Scan a product");
        puts("2 - Show the scanned product");
        puts("3 - Add the scanned product to the receipt");
        puts("4 - Print the receipt");
        puts("5 - Show the amount due");
        puts("0 - Exit");
        printf("Choose an option: ");

        if (scanf("%d", &option) != 1 || option == 0) {
            break;
        }
        if (option == 1) {
            char input[32];
            scanned = -1;

            printf("Enter a barcode (0001-0004): ");
            if (scanf("%31s", input) != 1) {
                break;
            }

            if (strlen(input) != 4 || strspn(input, "0123456789") != 4) {
                puts("The barcode must contain exactly four digits.");
                continue;
            }

            for (int i = 0; i < PRODUCT_COUNT; i++) {
                if (memcmp(input, products[i].barcode, 4) == 0) {
                    scanned = i;
                    break;
                }
            }

            if (scanned == -1) {
                puts("Product not found.");
            } else {
                puts("Product scanned.");
            }
        } else if (option == 2) {
            if (scanned == -1) {
                puts("Scan a product first.");
                continue;
            }
            printf("Barcode: %.4s\n", products[scanned].barcode);
            printf("Product: %s\n", products[scanned].name);
            printf("Unit price: %d RUB\n", products[scanned].price);
            printf("Discount: %d%%\n", products[scanned].discount);
        } else if (option == 3) {
            if (scanned == -1) {
                puts("Scan a product first.");
                continue;
            }

            quantity[scanned]++;
            printf("Added: %s\n", products[scanned].name);
            scanned = -1;
        } else if (option == 4 || option == 5) {
            long long total = 0;
            long long total_discount = 0;

            for (int i = 0; i < PRODUCT_COUNT; i++) {
                long long line_total = quantity[i] * products[i].price;
                total += line_total;
                total_discount += (line_total * products[i].discount + 50) / 100;
            }
            if (total == 0) {
                puts("The receipt is empty. Add a product first.");
                continue;
            }

            if (option == 4) {
                puts("\nRECEIPT (RUB)");
                printf("%-12s %10s %8s %12s\n",
                       "Product", "Unit price", "Quantity", "Line total");

                for (int i = 0; i < PRODUCT_COUNT; i++) {
                    if (quantity[i] > 0) {
                        printf("%-12s %10d %8lld %12lld\n",
                               products[i].name,
                               products[i].price,
                               quantity[i],
                               quantity[i] * products[i].price);
                    }
                }

                printf("Subtotal: %lld RUB\n", total);
                printf("Total discount: %lld RUB\n", total_discount);
            }

            printf("Amount due: %lld RUB\n", total - total_discount);
        } else {
            puts("Unknown option.");
        }
    }

    return 0;
}
