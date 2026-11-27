// execution.cpp - executes the next task (FIFO)
// Owner: Member 4  | Branch: feat/exec-validation
// Rules: RESTOCK -> stock += qty, SUCCESS.
//        PICK    -> if stock >= qty: stock -= qty, SUCCESS
//                   else: stock unchanged, FAILED (task is still dequeued).
// TODO: replace the stub with the real implementation.
#include <iostream>
#include "warehouse.h"
using namespace std;

bool executeNext(TaskQueue &q, int stock[], ResultLog &log) { /* TODO */ return false; }
