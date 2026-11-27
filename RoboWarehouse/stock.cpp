// stock.cpp - inventory functions
// Owner: Member 1 (Team Leader)
#include <iostream>
#include "warehouse.h"
using namespace std;

void initStock(int stock[]) {
    for (int i = 0; i < NUM_PRODUCTS; i++) {
        stock[i] = INITIAL_STOCK;
    }
}

int getProductIndex(char product) {
    if (product == 'A') return 0;
    if (product == 'B') return 1;
    if (product == 'C') return 2;
    return -1;   // invalid product
}

void showStock(const int stock[]) {
    cout << "\n--- Inventory ---\n";
    for (int i = 0; i < NUM_PRODUCTS; i++) {
        cout << "Product " << char('A' + i) << ": " << stock[i] << "\n";
    }
}
//hkljklvnjlhj