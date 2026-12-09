# RoboWarehouse — Robot Task Manager

**CET211 Data Structures and Algorithms · Fall 2026**
Elsewedy University of Technology (SUTech) — Polytechnic of Egypt

## About the project

A C++ console program that simulates one warehouse robot handling **PICK** and **RESTOCK** tasks for three products (A, B, C). Tasks are queued and executed one at a time in FIFO order. Each execution is recorded as `SUCCESS` or `FAILED`, and the stock never becomes negative.

## Team members (in order of work)

### 1. Omar Ahmed Ramadan — Team Leader

- Created the GitHub repository and the project structure.
- `warehouse.h`: constants, structs (`Task`, `TaskQueue`, `ResultRecord`, `ResultLog`) and the prototypes of all team functions.
- `stock.cpp`: `initStock`, `showStock`, `getProductIndex`.
- Reviewed the team's code, small fixes in `validation.cpp` (input buffer cleanup) and `execution.cpp` (insufficient-stock message).

### 2. Abanoub Reda Abdelsayed

- `queue.cpp`: circular FIFO task queue (capacity 20).
- `initQueue`, `isQueueEmpty`, `isQueueFull`, `addTask`, `dequeueTask`, `showPending`.

### 3. Ahmed Shafiq Ragab Shafiq

- `log_search.cpp`: result log of the last 5 executed tasks and search.
- `initLog`, `recordResult` (drops the oldest result when full), `showRecent`, `findTask` (linear search in the pending queue).

### 4. Mohamed Nabile Arafa

- `execution.cpp`: `executeNext` (FIFO execution, stock update, SUCCESS or FAILED result).
- `validation.cpp`: `readValidInt`, `isValidType`, `isValidProduct`, `isDuplicateId`.

### 5. Ahmed Mohamed Fathy

- `main.cpp`: numbered menu, reading and validating a new task, searching a task by ID, connecting all team functions.
- Testing: 14 test cases with screenshots and a test report PDF (folder `screenshot/`).

## Data structures

| Structure | Implementation |
|---|---|
| FIFO task queue | Circular array of 20 tasks (`front`, `rear`, `count`) |
| Inventory | Fixed array of 3 integers (A, B, C), 10 units each |
| Result log | Fixed array of 5 records (task ID and SUCCESS/FAILED) |
| Searching | Linear search by task ID in the pending queue |

## Project files (folder `RoboWarehouse/`)

| File | Purpose |
|---|---|
| `warehouse.h` | Shared constants, structs and prototypes |
| `stock.cpp` | Inventory functions |
| `queue.cpp` | Circular FIFO queue |
| `log_search.cpp` | Result log and task search |
| `execution.cpp` | Task execution |
| `validation.cpp` | Input checks |
| `main.cpp` | Menu and program entry |

## How to compile

Open a terminal in the `RoboWarehouse` folder (the one containing the `.cpp` files) and run:

```
g++ main.cpp stock.cpp queue.cpp log_search.cpp execution.cpp validation.cpp -o warehouse
```

Or open `RoboWarehouse.slnx` in Visual Studio and press `Ctrl+F5`.

## How to run

- Windows: `warehouse.exe`
- Linux / Mac: `./warehouse`

## Menu commands

| Option | Command |
|---|---|
| 1 | Add task (PICK / RESTOCK) |
| 2 | Show pending tasks |
| 3 | Execute next task |
| 4 | Show inventory |
| 5 | Show last 5 results |
| 6 | Search pending task by ID |
| 0 | Exit |

## Rules

- Task ID must be a positive number and not already pending.
- Type must be `PICK` or `RESTOCK`; product must be `A`, `B` or `C` (lower case is accepted); quantity must be greater than 0.
- Queue capacity is 20 pending tasks.
- A PICK with not enough stock is removed from the queue, recorded as `FAILED`, and the stock stays unchanged. RESTOCK increases the stock.

## Sample run

The menu is printed before every `Choose an option` prompt; it is shown only once here to keep the sample short.

```
========== RoboWarehouse ==========
1. Add task (PICK / RESTOCK)
2. Show pending tasks
3. Execute next task
4. Show inventory
5. Show last 5 results
6. Search pending task by ID
0. Exit
===================================
Choose an option: 1
Enter task ID: 101
Enter type (PICK / RESTOCK): restock
Enter product (A / B / C): A
Enter quantity: 5
Task 101 added to the queue.

[menu is shown again]
Choose an option: 1
Enter task ID: 102
Enter type (PICK / RESTOCK): PICK
Enter product (A / B / C): B
Enter quantity: 4
Task 102 added to the queue.

[menu is shown again]
Choose an option: 1
Enter task ID: 103
Enter type (PICK / RESTOCK): PICK
Enter product (A / B / C): C
Enter quantity: 50
Task 103 added to the queue.

[menu is shown again]
Choose an option: 2

--- Pending Tasks (3) ---
1) ID: 101 | RESTOCK | Product A | Qty: 5
2) ID: 102 | PICK | Product B | Qty: 4
3) ID: 103 | PICK | Product C | Qty: 50

[menu is shown again]
Choose an option: 3
Task 101 executed: SUCCESS

[menu is shown again]
Choose an option: 3
Task 102 executed: SUCCESS

[menu is shown again]
Choose an option: 3
Insufficient stock for product C.
Task 103 executed: FAILED

[menu is shown again]
Choose an option: 4

--- Inventory ---
Product A: 15
Product B: 6
Product C: 10

[menu is shown again]
Choose an option: 5

--- Recent Task Execution Log (Last 5) ---
1. Task ID: 101 | Status: SUCCESS
2. Task ID: 102 | Status: SUCCESS
3. Task ID: 103 | Status: FAILED

[menu is shown again]
Choose an option: 6
Enter task ID to search: 999
Task 999 was not found in the pending queue.

[menu is shown again]
Choose an option: 0
Goodbye!
```
