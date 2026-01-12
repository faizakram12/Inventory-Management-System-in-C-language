#ifndef STOCK_H
#define STOCK_H

struct StockTransaction {
    int transactionID;
    int productID;
    char transactionType[20]; // Purchase, Sale, Return
    int quantity;
    float amount;
    char date[20];
    int performedBy;
};

void addStock();   // Purchase
void reduceStock(); // Sale

#endif
