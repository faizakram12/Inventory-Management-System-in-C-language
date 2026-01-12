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

    printf("Enter Supplier ID:");
    scanf("%d", &p.supplierID);

    fprintf(fp, "%d %s %d %.2f %d\n",
            p.productID,
            p.productName,
            p.quantity,
            p.price),
            p.supplierID;

    fclose(fp);
    printf("Product added successfully\n");

}

// view product

void viewProducts() {
    struct Product p;
    FILE *fp = fopen("product.txt", "r");

    printf("\nID\tName\tQty\tPrice\n");

    while (fscanf(fp, "%d %s %d %f %d ",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price,
                  &p.supplierID) != EOF) {

        printf("%d  %s %d %.2f %d \n",
               p.productID,
               p.productName,
               p.quantity,
               p.price,
               p.supplierID);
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

    while (fscanf(fp, "%d %s %d %f %d",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price,
                  &p.supplierID) != EOF) {

        if (p.productID == searchID) {
            printf("\nProduct Found!\n");
            printf("ID     : %d\n", p.productID);
            printf("Name   : %s\n", p.productName);
            printf("Qty    : %d\n", p.quantity);
            printf("Price  : %.2f\n", p.price);
            printf("Supplier ID     : %d\n", p.supplierID);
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



void searchProductByName() {
    struct Product p;
    char searchName[50];
    int found = 0;
    FILE *fp = fopen("product.txt", "r");

    printf("Enter Product Name to search: ");
    scanf("%s", searchName);

    while (fscanf(fp, "%d %s %d %f %d",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price,
                  &p.supplierID) != EOF) {

        if (strcmp(p.productName, searchName) == 0) {
            printf("\nProduct Found!\n");
            printf("ID     : %d\n", p.productID);
            printf("Name   : %s\n", p.productName);
            printf("Qty    : %d\n", p.quantity);
            printf("Price  : %.2f\n", p.price);
            printf("Supplier ID     : %d\n", p.supplierID);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nProduct not found!\n");
    }

    fclose(fp);
}


void updateProduct() {
    struct Product p;
    int searchID, found = 0;
    FILE *fp, *temp;

    fp = fopen("product.txt", "r");
    temp = fopen("temp.txt", "w");

    printf("Enter Product ID to update: ");
    scanf("%d", &searchID);

    while (fscanf(fp, "%d %s %d %f %d",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price,
                  &p.supplierID)!= EOF) {

        if (p.productID == searchID) {
            printf("\nProduct Found! Enter new details:\n");

            printf("Enter New Product Name: ");
            scanf("%s", p.productName);

            printf("Enter New Quantity: ");
            scanf("%d", &p.quantity);

            printf("Enter New Price: ");
            scanf("%f", &p.price);

            printf("Enter New Suplier ID: ");
            scanf("%s", p.supplierID);

            found = 1;
        }

        fprintf(temp, "%d %s %d %.2f %d\n",
                p.productID,
                p.productName,
                p.quantity,
                p.price,
                &p.supplierID);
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


void deleteProduct() {
    struct Product p;
    int searchID, found = 0;
    FILE *fp, *temp;

    fp = fopen("product.txt", "r");
    temp = fopen("temp.txt", "w");

    printf("Enter Product ID to delete: ");
    scanf("%d", &searchID);

    while (fscanf(fp, "%d %s %d %f %d",
                  &p.productID,
                  p.productName,
                  &p.quantity,
                  &p.price,
                  &p.supplierID) != EOF) {

        if (p.productID == searchID) {
            found = 1;      // product mil gaya
            continue;       // is record ko skip kar do
        }

        fprintf(temp, "%d %s %d %.2f\n",
                p.productID,
                p.productName,
                p.quantity,
                p.price,
                p.supplierID);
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

void displayProductsAscendingByID() {
    struct Product p[100];
    FILE *fp;
    int count = 0;
    int i, j;

    while (fscanf(fp, "%d %s %d %f",
                  &p[count].productID,
                  p[count].productName,
                  &p[count].quantity,
                  &p[count].price) != EOF) {
        count++;
    }

    fclose(fp);

    if (count == 0) {
        printf("No products to display\n");
        return;
    }

 
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (p[i].productID > p[j].productID) {
                struct Product temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    
    printf("\nID\tName\tQuantity\tPrice\n");
    printf("----------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%d\t%s\t%d\t\t%.2f\n",
               p[i].productID,
               p[i].productName,
               p[i].quantity,
               p[i].price);
    }
}

void viewProductsBySupplier(int supplierID) {
    FILE *fp;
    struct Product p;
    int found = 0;

    fp = fopen("product.txt", "r");

    printf("\nProducts of Supplier ID %d:\n", supplierID);
    printf("ID\tName\tQty\tPrice\n");
    printf("---------------------------------\n");

    while (fscanf(fp, "%d %d %s %d %f",
                  &p.productID,
                  &p.supplierID,
                  p.productName,
                  &p.quantity,
                  &p.price) != EOF) {

        if (p.supplierID == supplierID) {
            printf("%d\t%s\t%d\t%.2f\n",
                   p.productID,
                   p.productName,
                   p.quantity,
                   p.price);
            found = 1;
        }
    }

    if (!found) {
        printf("No products found for this supplier\n");
    }

    fclose(fp);
}




