// validation.cpp - input protection
// Owner: Member 4 | Branch: feat/exec-validation
#include <iostream>
#include <limits>
#include "warehouse.h"
using namespace std;

int readValidInt(const string &prompt) {
    int value = 0;

    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            return value;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a valid integer.\n";
    }
}

bool isValidType(const string &type) {
    return type == "PICK" || type == "RESTOCK";
}

bool isValidProduct(char product) {
    return product == 'A' || product == 'B' || product == 'C';
}

bool isDuplicateId(const TaskQueue &q, int taskId) {
    return findTask(q, taskId) != -1;
}
