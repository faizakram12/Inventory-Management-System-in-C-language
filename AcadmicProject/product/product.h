# ifndef  PRODUCT_H
#define PRODUCT_H

struct Product{
    int productID;
    char productName[50];
    int quantity;
    float price;
    int supplierID;
};

void addProduct();
void viewProducts();
void searchProductByID();
void searchProductByName();
void updateProduct();
void deleteProduct();
void displayProductsAscendingByID();
void viewProductsBySupplier(int supplierID);


#endif