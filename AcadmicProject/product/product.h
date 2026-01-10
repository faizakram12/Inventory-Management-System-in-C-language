# ifndef  PRODUCT_H
#define PRODUCT_H

struct Product{
    int productID;
    char productName[50];
    int quantity;
    float price;
};

void addProduct();
void viewProduct();
void searchProductByID();
void updateProduct();
void deleteProduct();

#endif