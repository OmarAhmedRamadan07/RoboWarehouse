// queue.cpp - Circular FIFO task queue (capacity 20)
// Owner: Member 2  | Branch: feat/queue
// TODO: replace each stub with the real implementation.
#include <iostream>
#include "warehouse.h"
using namespace std;

// Reset the queue to an empty state.
void initQueue(TaskQueue& q) {
    q.front = 0;   // index of the oldest task
    q.rear = 0;   // index where the next task will be inserted
    q.count = 0;   // number of tasks currently stored
}

bool isQueueEmpty(const TaskQueue& q) {
    return q.count == 0;
}

bool isQueueFull(const TaskQueue& q) {
    return q.count == QUEUE_CAPACITY;
}

// Insert a task at the rear.
// Returns false (queue unchanged) if full; the caller prints the message.
bool addTask(TaskQueue& q, const Task& t) {
    if (isQueueFull(q)) {
        return false;
    }
    q.items[q.rear] = t;
    q.rear = (q.rear + 1) % QUEUE_CAPACITY;   // wrap around
    q.count++;
    return true;
}

// Remove the oldest task and return it through 'out'.
// Returns false (and leaves 'out' untouched) if the queue is empty.
bool dequeueTask(TaskQueue& q, Task& out) {
    if (isQueueEmpty(q)) {
        return false;   // caller decides what message to print
    }
    out = q.items[q.front];
    q.front = (q.front + 1) % QUEUE_CAPACITY; // wrap around
    q.count--;
    return true;
}

// Print pending tasks from oldest to newest, without removing them.
void showPending(const TaskQueue& q) {
    if (isQueueEmpty(q)) {
        cout << "No pending tasks.\n";
        return;
    }
    cout << "\n--- Pending Tasks (" << q.count << ") ---\n";
    for (int i = 0; i < q.count; i++) {
        int idx = (q.front + i) % QUEUE_CAPACITY;
        const Task& t = q.items[idx];
        cout << i + 1 << ") ID: " << t.id
            << " | " << t.type
            << " | Product " << t.product
            << " | Qty: " << t.quantity << "\n";
    }
} 