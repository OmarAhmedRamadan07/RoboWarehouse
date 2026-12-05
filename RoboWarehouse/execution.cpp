// execution.cpp - task execution and stock updates
// Owner: Member 4 | Branch: feat/exec-validation
#include <iostream>
#include <string>
#include "warehouse.h"
using namespace std;

bool executeNext(TaskQueue &q, int stock[], ResultLog &log) {
    Task currentTask;

    if (!dequeueTask(q, currentTask)) {
        cout << "No pending tasks to execute.\n";
        return false;
    }

    int idx = getProductIndex(currentTask.product);
    bool success = false;

    if (idx != -1 && currentTask.quantity > 0) {
        if (currentTask.type == "PICK") {
            if (stock[idx] >= currentTask.quantity) {
                stock[idx] -= currentTask.quantity;
                success = true;
            } else {
                cout << "Insufficient stock for product " << currentTask.product << ".\n";
            }
        } else if (currentTask.type == "RESTOCK") {
            stock[idx] += currentTask.quantity;
            success = true;
        }
    }

    if (success) {
        recordResult(log, currentTask.id, "SUCCESS");
        cout << "Task " << currentTask.id << " executed: SUCCESS\n";
    } else {
        recordResult(log, currentTask.id, "FAILED");
        cout << "Task " << currentTask.id << " executed: FAILED\n";
    }

    return true;
}
