#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct items {
    char name[20];
    float price;
    int quantity;
} item;

typedef struct customer {
    char name[25];
    char date[20];
    int numOfItems;
    item itm[50];
} cust;

void generateBillHeader(char name[25], char date[20]) {
    printf("\n\n");
    printf("\t\tAdv. RESTAURANT");
    printf("\n--------------------------------------");
    printf("\nDate : %s", date);
    printf("\nInvoice to : %s", name);
    printf("\n--------------------------------------");
    printf("\nItems");
    printf("\t     Quantity");
    printf("\t\tTotal");
    printf("\n--------------------------------------\n\n");
}

void generateBillBody(char item[25], int quantity, float price) {
    printf("%s", item);
    printf("\t\t%d", quantity);
    printf("\t\t%.2f\n", quantity * price);
}

void generateBillFooter(float total) {
    float dis = 0.1 * total;
    float netTotal = total - dis;
    float cgst = 0.09 * netTotal;
    float grandTotal = netTotal + 2 * cgst;
    printf("\n--------------------------------------\n");
    printf("Subtotal\t\t\t%.2f", total);
    printf("\nDiscount @10%s\t\t\t%.2f", "%", dis);
    printf("\n\t\t\t\t-------");
    printf("\nNet Total\t\t\t%.2f", netTotal);
    printf("\nCGST @9%s\t\t\t%.2f", "%", cgst);
    printf("\nSGST @9%s\t\t\t%.2f", "%", cgst);
    printf("\n---------------------------------------");
    printf("\nGrand Total\t\t\t%.2f", grandTotal);
    printf("\n---------------------------------------\n");
}

// Save invoice to file
void saveInvoice(cust c) {
    FILE *fp = fopen("invoices.dat", "ab"); // append in binary
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }
    fwrite(&c, sizeof(cust), 1, fp);
    fclose(fp);
}

// Show all invoices
void showInvoices() {
    FILE *fp = fopen("invoices.dat", "rb");
    cust c;
    float total;
    if (!fp) {
        printf("No invoices found!\n");
        return;
    }
    while (fread(&c, sizeof(cust), 1, fp)) {
        total = 0;
        generateBillHeader(c.name, c.date);
        for (int i = 0; i < c.numOfItems; i++) {
            generateBillBody(c.itm[i].name, c.itm[i].quantity, c.itm[i].price);
            total += c.itm[i].quantity * c.itm[i].price;
        }
        generateBillFooter(total);
    }
    fclose(fp);
}

// Search invoice by customer name
void searchInvoice(char name[25]) {
    FILE *fp = fopen("invoices.dat", "rb");
    cust c;
    int found = 0;
    float total;
    if (!fp) {
        printf("No invoices found!\n");
        return;
    }
    while (fread(&c, sizeof(cust), 1, fp)) {
        if (strcmp(c.name, name) == 0) {
            total = 0;
            generateBillHeader(c.name, c.date);
            for (int i = 0; i < c.numOfItems; i++) {
                generateBillBody(c.itm[i].name, c.itm[i].quantity, c.itm[i].price);
                total += c.itm[i].quantity * c.itm[i].price;
            }
            generateBillFooter(total);
            found = 1;
        }
    }
    if (!found) printf("\nInvoice for %s not found!\n", name);
    fclose(fp);
}

int main() {
    int opt, n;
    cust cust1;

    while (1) {
        printf("\n\n\t==========Adv. RESTAURANT==========");
        printf("\n\nPlease select your preferred operation");
        printf("\n1. Generate Invoice");
        printf("\n2. Show All Invoices");
        printf("\n3. Search Invoice");
        printf("\n4. Exit");
        printf("\n\nYour choice :\t");
        scanf("%d", &opt);
        fgetc(stdin);

        switch (opt) {
        case 1:
            printf("\nPlease enter the name of the customer :\t");
            fgets(cust1.name, 25, stdin);
            cust1.name[strlen(cust1.name) - 1] = 0;
            strcpy(cust1.date, __DATE__);

            printf("Please enter the number of items :\t");
            scanf("%d", &n);
            cust1.numOfItems = n;

            float total = 0;
            for (int i = 0; i < n; i++) {
                fgetc(stdin);
                printf("\nItem %d name :\t", i + 1);
                fgets(cust1.itm[i].name, 20, stdin);
                cust1.itm[i].name[strlen(cust1.itm[i].name) - 1] = 0;
                printf("Quantity :\t");
                scanf("%d", &cust1.itm[i].quantity);
                printf("Unit price :\t");
                scanf("%f", &cust1.itm[i].price);
                total += cust1.itm[i].quantity * cust1.itm[i].price;
            }

            generateBillHeader(cust1.name, cust1.date);
            for (int i = 0; i < cust1.numOfItems; i++) {
                generateBillBody(cust1.itm[i].name, cust1.itm[i].quantity, cust1.itm[i].price);
            }
            generateBillFooter(total);

            saveInvoice(cust1);
            break;

        case 2:
            showInvoices();
            break;

        case 3: {
            char searchName[25];
            printf("\nEnter customer name to search:\t");
            fgets(searchName, 25, stdin);
            searchName[strlen(searchName) - 1] = 0;
            searchInvoice(searchName);
            break;
        }

        case 4:
            printf("\nExiting...\n");
            exit(0);

        default:
            printf("Invalid option!\n");
        }
    }
    return 0;
}
