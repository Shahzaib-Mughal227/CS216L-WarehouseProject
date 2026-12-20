================================================================================
              WAREHOUSE INVENTORY & ORDER MANAGEMENT SYSTEM
                          CS 216L — Final Submission
================================================================================

GROUP MEMBERS
-------------
1. Name: [Member 1 Muhammad Shahzaib ] — Group Leader    Reg ID: [Member 1 2501808]
2. Name: [Member 2 Abdul Haseeb]                   Reg ID: [Member 2 2504496]
3. Name: [Member 3 Iqra Malik]                   Reg ID: [Member 3 2501785================================================================================
TEAM MEMBERS & BALANCED WORK DISTRIBUTION
================================================================================
Course : CS 216L - Data Structures and Algorithms Lab
Project: WarehouseProject

1. Muhammad Shahzaib (Reg ID: 2501808) - Group Leader
   - Data Structures : AVLTree (balanced index), Stack (LIFO undo history)
   - Files & Modules : include/AVLTree.h, src/AVLTree.cpp,
                       include/Stack.h, src/Stack.cpp,
                       src/main.cpp (menu & input validation),
                       data/ (dataset setup), README.txt
   - Focus Areas     : AVL rotations & deletion, LIFO undo logic, console UI,
                       input validation, repository setup & documentation

2. Abdul Haseeb (Reg ID: 2504496)
   - Data Structures : HashTable (fast lookup w/ rehashing), Queue (FIFO orders)
   - Files & Modules : include/HashTable.h, src/HashTable.cpp,
                       include/Queue.h, src/Queue.cpp,
                       include/WarehouseSystem.h, src/WarehouseSystem.cpp,
                       shared header/struct files (if separate)
   - Focus Areas     : Hash function, collision handling & dynamic rehashing,
                       FIFO order/backorder processing, file I/O & integration

3. Iqra Malik (Reg ID: 2501785)
   - Data Structures : MinHeap (low-stock priority),
                       DoublyLinkedList (Option 14: Completed Order History)
   - Files & Modules : include/MinHeap.h, src/MinHeap.cpp,
                       include/DoublyLinkedList.h, src/DoublyLinkedList.cpp,
                       include/Utils.h, src/Utils.cpp,
                       test.cpp, docs/Report.pdf
   - Focus Areas     : Heapify & heapIndex synchronization, bi-directional
                       history traversal/undo, utility helpers, automated
                       edge-case testing, and final report compilation

Note: Each member also documents their two assigned data structures in the
final project report and prepares to defend them during the oral viva.
================================================================================

PROJECT LINKS
-------------
  GitHub Repository : https://github.com/Shahzaib-Mughal227/CS216L-WarehouseProject
  Demo Video Link   : [Paste Demo Video URL Here]

================================================================================
PROJECT OVERVIEW
================================================================================

A fully from-scratch C++17 warehouse inventory and order management system that
implements and integrates all 6 required data structures. No STL containers
(<vector>, <list>, <map>, <queue>, <stack>, <algorithm>, <sstream>, etc.) are
used anywhere. Only 6 standard headers are permitted across the entire codebase:
<iostream>, <fstream>, <string>, <cmath>, <ctime>, <cstdlib>.

================================================================================
DATA STRUCTURES IMPLEMENTED
================================================================================

1. AVL Tree (Self-Balancing BST)
   - File: include/AVLTree.h, src/AVLTree.cpp
   - Stores all 1,000+ products sorted by Product ID.
   - Guarantees O(log n) insert, search, and delete via automatic rotations
     (LL, RR, LR, RL). Used for searchByID() and sorted catalog display.

2. Hash Table (Separate Chaining)
   - File: include/HashTable.h, src/HashTable.cpp
   - Maps SKU strings to Product pointers for O(1) average lookup.
   - Polynomial rolling hash (multiplier 31), load-factor threshold 0.75,
     dynamic rehash (capacity * 2 + 1). Used for searchBySKU() and restock.

3. Min-Heap (Array-Based Binary Heap)
   - File: include/MinHeap.h, src/MinHeap.cpp
   - Tracks the lowest-stock product at the heap root for O(log n) insert,
     extract-min, and stock updates. Each Product stores its own heapIndex
     for O(log n) random removal and O(1) index lookups.

4. Queue (Linked-List FIFO)
   - File: include/Queue.h, src/Queue.cpp
   - Manages the incoming customer order queue and the backorder waitlist.
     O(1) enqueue at rear, O(1) dequeue from front, O(1) priority enqueue
     at front (enqueueFront) for undo restoring a cancelled order.

5. Stack (Linked-List LIFO)
   - File: include/Stack.h, src/Stack.cpp
   - Stores UndoAction snapshots for single-level undo of add, update,
     delete, restock, and dispatch operations. O(1) push and pop.

6. Doubly Linked List (Bidirectional)
   - File: include/DoublyLinkedList.h, src/DoublyLinkedList.cpp
   - Maintains the completed order history in chronological order.
     O(1) append at tail (pushBack), O(1) removal from tail (removeBack,
     used by undo), and bidirectional traversal (oldest-to-newest and
     newest-to-oldest via Option 14).

================================================================================
PROJECT STRUCTURE
================================================================================

  include/
    Product.h            Inventory item struct (id, sku, name, price, stock,
                         heapIndex)
    Order.h              Customer order struct (orderID, customerName, sku,
                         quantity, status)
    Utils.h              Utility functions: trim, isValidInt, isValidDouble,
                         toInt, toDouble, formatDouble, formatColumn,
                         printSeparator
    AVLTree.h            AVL Tree class declaration
    HashTable.h          Hash Table class declaration (separate chaining)
    MinHeap.h            Min-Heap class declaration (array-based)
    Queue.h              FIFO Queue class declaration (linked-list)
    Stack.h              LIFO Stack + UndoAction struct declaration
    DoublyLinkedList.h   Doubly Linked List class declaration
    WarehouseSystem.h    Top-level coordinator class declaration

  src/
    AVLTree.cpp          AVL Tree implementation (4 rotations, in-order write)
    HashTable.cpp        Hash Table implementation (rolling hash, rehash)
    MinHeap.cpp          Min-Heap implementation (heapIndex sync, resize)
    Queue.cpp            Queue implementation (enqueue, enqueueFront, dequeue)
    Stack.cpp            Stack implementation (push, pop, peek)
    DoublyLinkedList.cpp Doubly Linked List implementation (pushBack,
                         removeBack, printForward, printBackward)
    Utils.cpp            Utility implementations (no <iomanip> or <sstream>)
    WarehouseSystem.cpp  Business logic + file I/O for all 6 data structures
    main.cpp             Interactive CLI menu (Options 0–14), input validation,
                         startup auto-load

  data/
    generator.cpp        Generates 1,000 products and 1,200 orders (no STL)
    products.txt         1,000 pipe-delimited product records (auto-generated)
    orders.txt           1,200 pipe-delimited order records (auto-generated)

  test.cpp               Stand-alone comprehensive test suite (202 assertions,
                         0 failures), writes only to data/test_*.txt paths
  docs/                  Project documentation and report

================================================================================
BUILD & COMPILE INSTRUCTIONS
================================================================================

PREREQUISITE: g++ (MinGW-w64 or equivalent) with C++17 support installed.
  On this machine: C:\mingw64\bin\g++

---- Compile warehouse.exe ----

  Option A — Wildcard (Linux / macOS / Git Bash / MSYS2):
    g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o warehouse.exe

  Option B — Explicit (Windows PowerShell, REQUIRED because PowerShell does
  not expand *.cpp wildcards in external commands):
    C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -Iinclude `
      src/AVLTree.cpp `
      src/DoublyLinkedList.cpp `
      src/HashTable.cpp `
      src/MinHeap.cpp `
      src/Queue.cpp `
      src/Stack.cpp `
      src/Utils.cpp `
      src/WarehouseSystem.cpp `
      src/main.cpp `
      -o warehouse.exe

  One-liner PowerShell version (copy-paste ready):
    C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -Iinclude src/AVLTree.cpp src/DoublyLinkedList.cpp src/HashTable.cpp src/MinHeap.cpp src/Queue.cpp src/Stack.cpp src/Utils.cpp src/WarehouseSystem.cpp src/main.cpp -o warehouse.exe

---- Compile test.exe ----

    C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra -Iinclude src/AVLTree.cpp src/DoublyLinkedList.cpp src/HashTable.cpp src/MinHeap.cpp src/Queue.cpp src/Stack.cpp src/Utils.cpp src/WarehouseSystem.cpp test.cpp -o test.exe

---- Regenerate the 1,000-product / 1,200-order dataset ----

    C:\mingw64\bin\g++ -std=c++17 -Wall -Wextra data/generator.cpp -o data/generator.exe
    .\data\generator.exe

================================================================================
STEP-BY-STEP RUN INSTRUCTIONS
================================================================================

1. Open a PowerShell terminal and navigate to the WarehouseProject folder:
     cd "C:\Users\EURO COMPUTERS\Desktop\New folder\WarehouseProject\WarehouseProject"

2. Compile using the explicit PowerShell command above (Option B).

3. Run the warehouse application:
     .\warehouse.exe

4. On startup the program automatically loads data/products.txt (1,000 items)
   and data/orders.txt (1,200 pending orders) if they are present.
   If the files are absent it starts with an empty warehouse — no crash.

5. Navigate the menu using numeric choices 0–14:

   Option  1 — Load Dataset from Files
               Enter custom product and order file paths, or press Enter to
               use the defaults (data/products.txt, data/orders.txt).
               Clears and reloads all 6 data structures cleanly.

   Option  2 — Add New Product
               Prompts for ID, SKU, name, price, and stock. Rejects
               duplicates, non-numeric input, blank fields, and '|' chars.

   Option  3 — Search Product (by ID or SKU)
               Searches AVL Tree by Product ID in O(log n), or Hash Table
               by SKU in O(1) average. Prints full product details.

   Option  4 — Update or Delete Product
               Update name/price/stock (undo-able), or delete a product
               and remove it from all 3 indexes (AVL, HashTable, MinHeap).

   Option  5 — Display Full Sorted Catalog (AVL In-Order)
               Prints all products sorted by Product ID via AVL in-order
               traversal.

   Option  6 — View Top-K Lowest Stock Alerts (Min-Heap)
               Extracts the K lowest-stock products from the Min-Heap,
               prints them ranked, then re-inserts them.

   Option  7 — Restock Product (Auto-Fulfills Backorders)
               Increases stock for a SKU, then scans the backorder queue
               and auto-fulfills any waiting orders (FIFO) that can now
               be satisfied.

   Option  8 — Place New Customer Order (FIFO Queue)
               Enqueues a new order at the rear of the incoming queue.

   Option  9 — Process Next or All Pending Orders
               Dequeues one (or all) orders, deducts stock if sufficient,
               or moves the order to the backorder queue if not.

   Option 10 — View Active Backorder Waitlist
               Prints the backorder queue (orders waiting for restock).

   Option 11 — Undo Last Action (Stack)
               Reverses the most recent add, update, delete, restock, or
               dispatch using the LIFO undo stack.

   Option 12 — Run 1,000-Order Batch Simulation
               Processes all 1,200 incoming orders in one pass, runs
               periodic restocks via Min-Heap, and prints a full analytics
               report (fill rate, backorder rate, avg wait cycles, Top-5
               stock-out SKUs).

   Option 13 — Save Current Data to Files
               Writes inventory (AVL in-order), incoming + backorders
               (Queue), to pipe-delimited text files.

   Option 14 — View Completed Order History (Doubly Linked List)
               Displays the history of all filled orders, selectable as
               oldest-to-newest (forward traversal from head) or
               newest-to-oldest (backward traversal from tail).

   Option  0 — Exit
               Cleanly deallocates all 6 data structures and exits.

================================================================================
RUNNING THE TEST SUITE
================================================================================

    .\test.exe

Expected output:
    Passed: 202
    Failed: 0
    (Process exits with code 0)

The test suite covers: empty-state guards on all 6 structures, all 4 AVL
rotations, HashTable collision handling and rehash, MinHeap heapIndex sync,
Queue FIFO and enqueueFront, Stack LIFO, DoublyLinkedList bidirectional ops,
WarehouseSystem CRUD, undo, backorder auto-fulfillment, file save/load, and
the 1,200-order batch simulation.

================================================================================
