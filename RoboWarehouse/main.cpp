// main.cpp - menu + program entry
// Owner: Member 5  | Branch: feat/main-menu
// TODO: build showMenu() and the full menu loop (6 commands + Exit).
#include <iostream>
#include "warehouse.h"
using namespace std;

int main() {
    TaskQueue queue;
    int       stock[NUM_PRODUCTS];
    ResultLog log;

    initQueue(queue);
    initStock(stock);
    initLog(log);

    cout << "RoboWarehouse starter - menu not implemented yet.\n";
    showStock(stock);
    return 0;
}
