#include <stdio.h>
#include "stock.h"

void addStock() {
    FILE *fp, *temp, *log;
    int pid, qty;
    char name[50];
    float price;

    struct StockTransaction t;

    fp = fopen("product.txt", "r");
    temp = fopen("temp.txt", "w");
    log = fopen("stock.txt", "a");

    if (fp == NULL || temp == NULL || log == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &t.productID);

    printf("Enter Quantity to ADD: ");
    scanf("%d", &t.quantity);

    while (fscanf(fp, "%d %s %d %f",
                  &pid, name, &qty, &price) != EOF) {

        if (pid == t.productID) {
            qty = qty + t.quantity;

            // log transaction
            printf("Enter Transaction ID: ");
            scanf("%d", &t.transactionID);

            printf("Enter Date: ");
            scanf("%s", t.date);

            printf("Enter Staff ID: ");
            scanf("%d", &t.performedBy);

            fprintf(log, "%d %d Purchase %d %.2f %s %d\n",
                    t.transactionID,
                    t.productID,
                    t.quantity,
                    t.quantity * price,
                    t.date,
                    t.performedBy);
        }

        fprintf(temp, "%d %s %d %.2f\n",
                pid, name, qty, price);
    }

    fclose(fp);
    fclose(temp);
    fclose(log);

    remove("product.txt");
    rename("temp.txt", "product.txt");

    printf("Stock added successfully.\n");
}


void reduceStock() {
    FILE *fp, *temp, *log;
    int pid, qty;
    char name[50];
    float price;

    struct StockTransaction t;
    int found = 0;

    fp = fopen("product.txt", "r");
    temp = fopen("temp.txt", "w");
    log = fopen("stock.txt", "a");

    if (fp == NULL || temp == NULL || log == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &t.productID);

    printf("Enter Quantity to SELL: ");
    scanf("%d", &t.quantity);

    while (fscanf(fp, "%d %s %d %f",
                  &pid, name, &qty, &price) != EOF) {

        if (pid == t.productID) {
            found = 1;

            if (qty >= t.quantity) {
                qty = qty - t.quantity;

                // Transaction details
                printf("Enter Transaction ID: ");
                scanf("%d", &t.transactionID);

                printf("Enter Date: ");
                scanf("%s", t.date);

                printf("Enter Staff ID: ");
                scanf("%d", &t.performedBy);

                fprintf(log, "%d %d Sale %d %.2f %s %d\n",
                        t.transactionID,
                        t.productID,
                        t.quantity,
                        t.quantity * price,
                        t.date,
                        t.performedBy);
            } else {
                printf("Not enough stock available!\n");
            }
        }

        fprintf(temp, "%d %s %d %.2f\n",
                pid, name, qty, price);
    }

    fclose(fp);
    fclose(temp);
    fclose(log);

    remove("product.txt");
    rename("temp.txt", "product.txt");

    if (found)
        printf("Stock reduced successfully.\n");
    else
        printf("Product not found.\n");
}


void returnStock() {
    FILE *fp, *temp, *log;
    int pid, qty;
    char name[50];
    float price;

    struct StockTransaction t;
    int found = 0;

    fp = fopen("product/output/product.txt", "r");
    temp = fopen("temp.txt", "w");
    log = fopen("stock.txt", "a");

    

    printf("Enter Product ID: ");
    scanf("%d", &t.productID);

    printf("Enter Quantity to RETURN: ");
    scanf("%d", &t.quantity);

    while (fscanf(fp, "%d %s %d %f",
                  &pid, name, &qty, &price) != EOF) {

        if (pid == t.productID) {
            found = 1;

            qty = qty + t.quantity;

            // Transaction details
            printf("Enter Transaction ID: ");
            scanf("%d", &t.transactionID);

            printf("Enter Date: ");
            scanf("%s", t.date);

            printf("Enter Staff ID: ");
            scanf("%d", &t.performedBy);

            fprintf(log, "%d %d Return %d %.2f %s %d\n",
                    t.transactionID,
                    t.productID,
                    t.quantity,
                    t.quantity * price,
                    t.date,
                    t.performedBy);
        }

        fprintf(temp, "%d %s %d %.2f\n",
                pid, name, qty, price);
    }

    fclose(fp);
    fclose(temp);
    fclose(log);

    remove("product/product.txt");
    rename("temp.txt", "product/product.txt");

    if (found)
        printf("Stock returned successfully.\n");
    else
        printf("Product not found.\n");
}

void viewStockTransactions() {
    FILE *fp;
    struct StockTransaction t;

    fp = fopen("stock.txt", "r");

    if (fp == NULL) {
        printf("No transaction record found.\n");
        return;
    }

    printf("\n--- STOCK TRANSACTION HISTORY ---\n");
    printf("ID  PID  Type      Qty   Amount   Date        Staff\n");
    printf("-----------------------------------------------------\n");

    while (fscanf(fp, "%d %d %s %d %f %s %d",
                  &t.transactionID,
                  &t.productID,
                  t.transactionType,
                  &t.quantity,
                  &t.amount,
                  t.date,
                  &t.performedBy) != EOF) {

        printf("%-3d %-4d %-9s %-5d %-8.2f %-10s %-5d\n",
               t.transactionID,
               t.productID,
               t.transactionType,
               t.quantity,
               t.amount,
               t.date,
               t.performedBy);
    }

    fclose(fp);
}
