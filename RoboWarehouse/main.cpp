// main.cpp - menu + program entry
// Owner: Member 5  | Branch: feat/main-menu
// Connects the numbered menu (6 commands + Exit) to the team's functions.
#include <iostream>
#include <string>
#include "warehouse.h"
using namespace std;

// Turn a word to upper case so "pick" and "PICK" are both accepted.
string toUpperWord(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 'a' + 'A';
        }
    }
    return s;
}

// Read one word from a line (ignores spaces before/after it).
string readWord(const string &prompt) {
    string line;
    cout << prompt;
    getline(cin, line);

    int start = 0;
    while (start < (int)line.length() && line[start] == ' ') start++;
    int end = (int)line.length() - 1;
    while (end >= start && line[end] == ' ') end--;

    if (end < start) return "";
    return line.substr(start, end - start + 1);
}

void showMenu() {
    cout << "\n========== RoboWarehouse ==========\n";
    cout << "1. Add task (PICK / RESTOCK)\n";
    cout << "2. Show pending tasks\n";
    cout << "3. Execute next task\n";
    cout << "4. Show inventory\n";
    cout << "5. Show last 5 results\n";
    cout << "6. Search pending task by ID\n";
    cout << "0. Exit\n";
    cout << "===================================\n";
}

// Command 1: read and validate a new task, then add it to the queue.
void addTaskFromUser(TaskQueue &queue) {
    if (isQueueFull(queue)) {
        cout << "Queue is full (" << QUEUE_CAPACITY << " tasks). Execute a task first.\n";
        return;
    }

    Task t;

    // Task ID: must be a positive number and not already pending
    t.id = readValidInt("Enter task ID: ");
    while (t.id <= 0 || isDuplicateId(queue, t.id)) {
        if (t.id <= 0) cout << "ID must be a positive number.\n";
        else           cout << "Task ID " << t.id << " already exists. Enter another ID.\n";
        t.id = readValidInt("Enter task ID: ");
    }

    // Type: PICK or RESTOCK
    t.type = toUpperWord(readWord("Enter type (PICK / RESTOCK): "));
    while (!isValidType(t.type)) {
        cout << "Invalid type. Please enter PICK or RESTOCK.\n";
        t.type = toUpperWord(readWord("Enter type (PICK / RESTOCK): "));
    }

    // Product: A, B or C
    string p = toUpperWord(readWord("Enter product (A / B / C): "));
    while (p.length() != 1 || !isValidProduct(p[0])) {
        cout << "Invalid product. Please enter A, B or C.\n";
        p = toUpperWord(readWord("Enter product (A / B / C): "));
    }
    t.product = p[0];

    // Quantity: must be greater than 0
    t.quantity = readValidInt("Enter quantity: ");
    while (t.quantity <= 0) {
        cout << "Quantity must be greater than 0.\n";
        t.quantity = readValidInt("Enter quantity: ");
    }

    if (addTask(queue, t)) {
        cout << "Task " << t.id << " added to the queue.\n";
    } else {
        cout << "Queue is full. Task was not added.\n";
    }
}

// Command 6: linear search for a task ID inside the pending queue.
void searchTaskFromUser(const TaskQueue &queue) {
    int id = readValidInt("Enter task ID to search: ");
    int pos = findTask(queue, id);

    if (pos == -1) {
        cout << "Task " << id << " was not found in the pending queue.\n";
        return;
    }

    const Task &t = queue.items[(queue.front + pos) % QUEUE_CAPACITY];
    cout << "Task " << id << " found at position " << pos + 1 << " in the queue.\n";
    cout << "  " << t.type << " | Product " << t.product << " | Qty: " << t.quantity << "\n";
}

int main() {
    TaskQueue queue;
    int       stock[NUM_PRODUCTS];
    ResultLog log;

    initQueue(queue);
    initStock(stock);
    initLog(log);

    int choice = -1;
    while (choice != 0) {
        showMenu();
        choice = readValidInt("Choose an option: ");

        switch (choice) {
            case 1: addTaskFromUser(queue);          break;
            case 2: showPending(queue);              break;
            case 3: executeNext(queue, stock, log);  break;
            case 4: showStock(stock);                break;
            case 5: showRecent(log);                 break;
            case 6: searchTaskFromUser(queue);       break;
            case 0: cout << "Goodbye!\n";            break;
            default: cout << "Invalid option. Please choose 0-6.\n";
        }
    }

    return 0;
}
