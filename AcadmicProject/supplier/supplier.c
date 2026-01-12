#include <stdio.h>
#include "../product/product.txt"
#include "../product/product.h"
#include "supplier.h"
FILE *fp;

void addSupplier() {
    struct Supplier s;

    fp = fopen("supplier/supplier.txt", "a");
    if (fp == NULL) {
        printf("File not found\n");
        return;
    }

    printf("Enter Supplier ID: ");
    scanf("%d", &s.supplierID);

    printf("Enter Supplier Name: ");
    scanf(" %[^\n]", s.supplierName);

    printf("Enter Contact Person: ");
    scanf(" %[^\n]", s.contactPerson);

    printf("Enter Phone: ");
    scanf(" %[^\n]", s.phone);

    printf("Enter Email: ");
    scanf(" %[^\n]", s.email);

    printf("Enter Address: ");
    scanf(" %[^\n]", s.address);

    fprintf(fp, "%d|%s|%s|%s|%s|%s\n",
            s.supplierID,
            s.supplierName,
            s.contactPerson,
            s.phone,
            s.email,
            s.address);

    fclose(fp);

    printf("Supplier added successfully\n");
}

void viewSuppliers() {
    struct Supplier s;

    fp = fopen("supplier/supplier.txt", "r");
    if (fp == NULL) {
        printf("No supplier records found\n");
        return;
    }

    printf("\nID\tName\tContact\tPhone\tEmail\tAddress\n");
    printf("--------------------------------------------------------\n");

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                  &s.supplierID,
                  s.supplierName,
                  s.contactPerson,
                  s.phone,
                  s.email,
                  s.address) != EOF) {

        printf("%d\t%s\t%s\t%s\t%s\t%s\n",
               s.supplierID,
               s.supplierName,
               s.contactPerson,
               s.phone,
               s.email,
               s.address);
    }

    fclose(fp);
}


void searchSupplierByID() {
    struct Supplier s;
    int id, found = 0;

    printf("Enter Supplier ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                  &s.supplierID,
                  s.supplierName,
                  s.contactPerson,
                  s.phone,
                  s.email,
                  s.address) != EOF) {

        if (s.supplierID == id) {
            printf("\nSupplier Found:\n");
            printf("Name: %s\n", s.supplierName);
            printf("Contact: %s\n", s.contactPerson);
            printf("Phone: %s\n", s.phone);
            printf("Email: %s\n", s.email);
            printf("Address: %s\n", s.address);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Supplier not found\n");
}


void deleteSupplier() {
    FILE *fp, *temp;
    struct Supplier s;
    int deleteID;
    int found = 0;

    fp = fopen("data/supplier.txt", "r");
    temp = fopen("data/temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Supplier ID to delete: ");
    scanf("%d", &deleteID);

    while (fscanf(fp, "%d %s %s %s",
                  &s.supplierID,
                  s.supplierName,
                  s.phone,
                  s.email) != EOF) {

        if (s.supplierID == deleteID) {
            found = 1;   
        } else {
            fprintf(temp, "%d %s %s %s\n",
                    s.supplierID,
                    s.supplierName,
                    s.phone,
                    s.email);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("data/supplier.txt");
    rename("data/temp.txt", "data/supplier.txt");

    if (found)
        printf("Supplier deleted successfully.\n");
    else
        printf("Supplier ID not found.\n");
}


void updateSupplier() {
    struct Supplier s;
    int id, found = 0;
    FILE *temp;

    fp = fopen("supplier/supplier.txt", "r");
    temp = fopen("supplier/temp.txt", "w");

    printf("Enter Supplier ID to update: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                  &s.supplierID,
                  s.supplierName,
                  s.contactPerson,
                  s.phone,
                  s.email,
                  s.address) != EOF) {

        if (s.supplierID == id) {
            printf("Enter new Supplier Name: ");
            scanf(" %[^\n]", s.supplierName);
            printf("Enter new Contact Person: ");
            scanf(" %[^\n]", s.contactPerson);
            printf("Enter new Phone: ");
            scanf(" %[^\n]", s.phone);
            printf("Enter new Email: ");
            scanf(" %[^\n]", s.email);
            printf("Enter new Address: ");
            scanf(" %[^\n]", s.address);
            found = 1;
        }

        fprintf(temp, "%d|%s|%s|%s|%s|%s\n",
                s.supplierID,
                s.supplierName,
                s.contactPerson,
                s.phone,
                s.email,
                s.address);
    }

    fclose(fp);
    fclose(temp);

    if (!found) {
        printf("Supplier not found\n");
        remove("supplier/temp.txt");
        return;
    }

    remove("supplier/supplier.txt");
    rename("supplier/temp.txt", "supplier/supplier.txt");

    printf("Supplier updated successfully\n");
}




void searchProductsBySupplierID() {
    int supplierID;
    printf("\nEnter Supplier ID: ");
    scanf("%d", &supplierID);

    viewProductsBySupplier(supplierID);
}

