#ifndef SUPPLIER_H
#define SUPPLIER_H

struct Supplier {
    int supplierID;
    char supplierName[50];
    char contactPerson[50];
    char phone[15];
    char email[50];
    char address[100];
};

void addSupplier();
void viewSuppliers();
void searchSupplierByID();
void updateSupplier();
void deleteSupplier();
void searchProductBySupplierID(int supplierID);
#endif
