#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "product.h"

// add product:

void addProduct()
{
    struct Product p;
    FILE *fp;
    fp = fopen("product.txt", "a");

    printf("Enter product ID:");
    scanf("%d", &p.productID);

    printf("Enter product Name:");
    scanf("%s", p.productName);

    printf("Enter Quantity:");
    scanf("%f", p.price);

    fprintf(fp, "%d %s %d %.2f\n",
            p.productID,
            p.productName,
            p.quantity,
            p.price);

    fclose(fp);
    printf("Product added successfully\n");

}

// view product

void viewProducts() {
    struct Product p;
    FILE *fp = fopen("product.txt", "r");

    printf("\nID\tName\tQty\tPrice\n");

    while (fscanf(fp, "%d %s %d %f",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price) != EOF) {

        printf("%d  %s %d %.2f\n",
               p.productID,
               p.productName,
               p.quantity,
               p.price);
    }

    fclose(fp);
}

// view product by ID

void searchProductByID() {
    struct Product p;
    int searchID, found = 0;
    FILE *fp = fopen("product.txt", "r");

    printf("Enter Product ID to search: ");
    scanf("%d", &searchID);

    while (fscanf(fp, "%d %s %d %f",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price) != EOF) {

        if (p.productID == searchID) {
            printf("\nProduct Found!\n");
            printf("ID     : %d\n", p.productID);
            printf("Name   : %s\n", p.productName);
            printf("Qty    : %d\n", p.quantity);
            printf("Price  : %.2f\n", p.price);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nProduct not found!\n");
    }

    fclose(fp);
}


// search product by Name:

#include <string.h>

void searchProductByName() {
    struct Product p;
    char searchName[50];
    int found = 0;
    FILE *fp = fopen("product.txt", "r");

    printf("Enter Product Name to search: ");
    scanf("%s", searchName);

    while (fscanf(fp, "%d %s %d %f",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price) != EOF) {

        if (strcmp(p.productName, searchName) == 0) {
            printf("\nProduct Found!\n");
            printf("ID     : %d\n", p.productID);
            printf("Name   : %s\n", p.productName);
            printf("Qty    : %d\n", p.quantity);
            printf("Price  : %.2f\n", p.price);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nProduct not found!\n");
    }

    fclose(fp);
}


void updateProductByID() {
    struct Product p;
    int searchID, found = 0;
    FILE *fp, *temp;

    fp = fopen("product.txt", "r");
    temp = fopen("temp.txt", "w");

    printf("Enter Product ID to update: ");
    scanf("%d", &searchID);

    while (fscanf(fp, "%d %s %d %f",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price)!= EOF) {

        if (p.productID == searchID) {
            printf("\nProduct Found! Enter new details:\n");

            printf("Enter New Product Name: ");
            scanf("%s", p.productName);

            printf("Enter New Quantity: ");
            scanf("%d", &p.quantity);

            printf("Enter New Price: ");
            scanf("%f", &p.price);

            found = 1;
        }

        fprintf(temp, "%d %s %d %.2f\n",
                p.productID,
                p.productName,
                p.quantity,
                p.price);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("product.txt");
        rename("temp.txt", "product.txt");
        printf("\nProduct updated successfully!\n");
    } else {
        remove("temp.txt");
        printf("\nProduct ID not found!\n");
    }
}


void deleteProductByID() {
    struct Product p;
    int searchID, found = 0;
    FILE *fp, *temp;

    fp = fopen("product.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Product ID to delete: ");
    scanf("%d", &searchID);

    while (fscanf(fp, "%d %s %d %f",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price) != EOF) {

        if (p.productID == searchID) {
            found = 1;      // product mil gaya
            continue;       // is record ko skip kar do
        }

        fprintf(temp, "%d %s %d %.2f\n",
                p.productID,
                p.productName,
                p.quantity,
                p.price);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("product.txt");
        rename("temp.txt", "product.txt");
        printf("\nProduct deleted successfully!\n");
    } else {
        remove("temp.txt");
        printf("\nProduct ID not found!\n");
    }
}

