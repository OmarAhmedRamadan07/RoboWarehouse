// warehouse.h - RoboWarehouse (CET211)
// Owner: Member 1 (Team Leader)
// Shared header: structs, constants and ALL function prototypes.
// Do NOT change a signature without telling the team first.
#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <string>

// ---------- Constants ----------
const int QUEUE_CAPACITY = 20;   // max pending tasks
const int LOG_CAPACITY   = 5;    // last 5 results
const int NUM_PRODUCTS   = 3;    // A, B, C
const int INITIAL_STOCK  = 10;   // starting stock for each product

// ---------- Structs ----------
struct Task {
    int         id;         // unique task ID
    std::string type;       // "PICK" or "RESTOCK"
    char        product;    // 'A', 'B' or 'C'
    int         quantity;   // > 0
};

// Circular array FIFO queue
struct TaskQueue {
    Task items[QUEUE_CAPACITY];
    int  front;   // index of first task
    int  rear;    // index where the next task will be inserted
    int  count;   // number of tasks currently in the queue
};

struct ResultRecord {
    int         taskId;
    std::string status;     // "SUCCESS" or "FAILED"
};

struct ResultLog {
    ResultRecord records[LOG_CAPACITY];
    int          count;     // 0..5 (oldest removed when full)
};

// ---------- stock.cpp (Member 1) ----------
void initStock(int stock[]);              // sets A,B,C to INITIAL_STOCK
void showStock(const int stock[]);        // prints A, B, C balances
int  getProductIndex(char product);       // 'A'->0, 'B'->1, 'C'->2, else -1

// ---------- queue.cpp (Member 2) ----------
void initQueue(TaskQueue &q);
bool isQueueEmpty(const TaskQueue &q);
bool isQueueFull(const TaskQueue &q);
bool addTask(TaskQueue &q, const Task &t);   // false if full (no overflow)
bool dequeueTask(TaskQueue &q, Task &out);   // false if empty
void showPending(const TaskQueue &q);        // prints in FIFO order

// ---------- log_search.cpp (Member 3) ----------
void initLog(ResultLog &log);
void recordResult(ResultLog &log, int taskId, const std::string &status);
void showRecent(const ResultLog &log);
int  findTask(const TaskQueue &q, int taskId);  // position in queue, or -1

// ---------- execution.cpp (Member 4) ----------
// Dequeues next task and executes it. Returns false if the queue was empty.
bool executeNext(TaskQueue &q, int stock[], ResultLog &log);

// ---------- validation.cpp (Member 4) ----------
int  readValidInt(const std::string &prompt);     // keeps asking until a number
bool isValidType(const std::string &type);        // PICK or RESTOCK only
bool isValidProduct(char product);                // A, B or C only
bool isDuplicateId(const TaskQueue &q, int taskId);

#endif
