// log_search.cpp - last-5 result log + linear search in the queue
// Owner: Member 3  | Branch: feat/log-search
// TODO: replace each stub with the real implementation.
#include <iostream>
#include "warehouse.h"
using namespace std;

void initLog(ResultLog &log)                                  { /* TODO */ }
void recordResult(ResultLog &log, int taskId, const string &status) { /* TODO */ }
void showRecent(const ResultLog &log)                         { /* TODO */ }
int  findTask(const TaskQueue &q, int taskId)                 { /* TODO */ return -1; }
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



#include <iostream>
#include <string>
#include "warehouse.h"

using namespace std;

// 1. Initialize the fixed-size ResultLog structure
void initLog(ResultLog &log) {
    log.count = 0;
    for (int i = 0; i < LOG_CAPACITY; i++) {
        log.records[i].taskId = -1;
        log.records[i].status = "";
    }
}

// 2. Record a task execution result ("SUCCESS" or "FAILED")
// Keeps only the most recent LOG_CAPACITY records by shifting out the oldest when full
void recordResult(ResultLog &log, int taskId, const string &status) {
    if (log.count == LOG_CAPACITY) {
        // Shift elements left to discard the oldest record at index 0
        for (int i = 0; i < LOG_CAPACITY - 1; i++) {
            log.records[i] = log.records[i + 1];
        }
        log.records[LOG_CAPACITY - 1].taskId = taskId;
        log.records[LOG_CAPACITY - 1].status = status;
    } else {
        log.records[log.count].taskId = taskId;
        log.records[log.count].status = status;
        log.count++;
    }
}

// 3. Display the last executed task IDs and their statuses
void showRecent(const ResultLog &log) {
    cout << "\n--- Recent Task Execution Log (Last " << LOG_CAPACITY << ") ---\n";
    if (log.count == 0) {
        cout << "No tasks have been executed yet.\n";
        return;
    }

    for (int i = 0; i < log.count; i++) {
        cout << (i + 1) << ". Task ID: " << log.records[i].taskId
             << " | Status: " << log.records[i].status << "\n";
    }
}

// 4. Linear search for targetId inside the circular FIFO pending queue
// Returns the 0-based logical position in the queue if found, or -1 if not found
int findTask(const TaskQueue &q, int targetId) {
    if (q.count == 0) {
        return -1;
    }

    for (int i = 0; i < q.count; i++) {
        int actualIndex = (q.front + i) % QUEUE_CAPACITY;
        if (q.items[actualIndex].id == targetId) {
            return i;
        }
    }

    return -1;
}
