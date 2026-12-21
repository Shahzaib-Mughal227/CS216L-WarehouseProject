#include "Utils.h"
#include "Product.h"
#include "Order.h"
#include "AVLTree.h"
#include "HashTable.h"
#include "MinHeap.h"
#include "Queue.h"
#include "Stack.h"
#include "DoublyLinkedList.h"
#include "WarehouseSystem.h"

#include <iostream>
#include <string>

static int passedChecks = 0;
static int failedChecks = 0;

void check(bool condition, const std::string& message) {
    if (condition) {
        passedChecks++;
    } else {
        failedChecks++;
        std::cout << "[FAIL] " << message << "\n";
    }
}

int main() {
    std::cout << "=== Running Comprehensive Warehouse Data Structures Tests ===\n\n";

    // -------------------------------------------------------------------------
    // 0. Empty Operations on Every Structure
    // -------------------------------------------------------------------------
    {
        AVLTree emptyTree(true);
        check(emptyTree.isEmpty(), "Empty AVL isEmpty");
        check(emptyTree.getSize() == 0, "Empty AVL getSize is 0");
        check(emptyTree.getHeight() == 0, "Empty AVL getHeight is 0");
        check(emptyTree.search(1) == nullptr, "Empty AVL search returns nullptr");
        check(!emptyTree.remove(1), "Empty AVL remove returns false");
        emptyTree.printInOrder();

        HashTable emptyTable(7);
        check(emptyTable.isEmpty(), "Empty HashTable isEmpty");
        check(emptyTable.getSize() == 0, "Empty HashTable getSize is 0");
        check(emptyTable.search("SKU-X") == nullptr, "Empty HashTable search returns nullptr");
        check(!emptyTable.remove("SKU-X"), "Empty HashTable remove returns false");

        MinHeap emptyHeap(4);
        check(emptyHeap.isEmpty(), "Empty MinHeap isEmpty");
        check(emptyHeap.getSize() == 0, "Empty MinHeap getSize is 0");
        check(emptyHeap.peekMin() == nullptr, "Empty MinHeap peekMin returns nullptr");
        check(emptyHeap.extractMin() == nullptr, "Empty MinHeap extractMin returns nullptr");
        check(!emptyHeap.removeAtIndex(0), "Empty MinHeap removeAtIndex returns false");
        emptyHeap.updateAtIndex(0, 10);

        Queue emptyQueue;
        Order dummyOrd;
        check(emptyQueue.isEmpty(), "Empty Queue isEmpty");
        check(emptyQueue.getSize() == 0, "Empty Queue getSize is 0");
        check(emptyQueue.peek() == nullptr, "Empty Queue peek returns nullptr");
        check(!emptyQueue.dequeue(), "Empty Queue dequeue() returns false");
        check(!emptyQueue.dequeue(dummyOrd), "Empty Queue dequeue(out) returns false");
        emptyQueue.printQueue();

        Stack emptyStack;
        UndoAction dummyAct;
        check(emptyStack.isEmpty(), "Empty Stack isEmpty");
        check(emptyStack.getSize() == 0, "Empty Stack getSize is 0");
        check(emptyStack.peek() == nullptr, "Empty Stack peek returns nullptr");
        check(!emptyStack.pop(), "Empty Stack pop() returns false");
        check(!emptyStack.pop(dummyAct), "Empty Stack pop(out) returns false");

        DoublyLinkedList emptyList;
        check(emptyList.isEmpty(), "Empty DLL isEmpty");
        check(emptyList.size() == 0, "Empty DLL size is 0");
        check(emptyList.peekBack() == nullptr, "Empty DLL peekBack returns nullptr");
        check(!emptyList.removeBack(dummyOrd), "Empty DLL removeBack returns false");
        emptyList.printForward();
        emptyList.printBackward();
        emptyList.clear();

        WarehouseSystem emptyWS;
        check(emptyWS.searchByID(1) == nullptr, "Empty WS searchByID returns nullptr");
        check(emptyWS.searchBySKU("NOPE") == nullptr, "Empty WS searchBySKU returns nullptr");
        check(!emptyWS.deleteProduct(1), "Empty WS deleteProduct returns false");
        check(!emptyWS.updateProduct(1, "X", 1.0, 1), "Empty WS updateProduct returns false");
        check(!emptyWS.restockProduct("NOPE", 5), "Empty WS restockProduct returns false");
        check(!emptyWS.processNextOrder(true), "Empty WS processNextOrder returns false");
        check(!emptyWS.undoLastAction(), "Empty WS undoLastAction returns false");
        emptyWS.displayAllProducts();
        emptyWS.displayIncomingOrders();
        emptyWS.displayBackorders();
        emptyWS.displayCompletedHistory(false);
        emptyWS.displayCompletedHistory(true);
        emptyWS.showLowStockAlerts(5);
    }

    // -------------------------------------------------------------------------
    // 1. Test Utils (including integer overflow rejection)
    // -------------------------------------------------------------------------
    check(Utils::isValidInt("42"), "Utils::isValidInt positive");
    check(Utils::isValidInt(" -15 "), "Utils::isValidInt negative with spaces");
    check(!Utils::isValidInt("12a"), "Utils::isValidInt rejects letters");
    check(!Utils::isValidInt(""), "Utils::isValidInt rejects empty string");
    check(!Utils::isValidInt("999999999999999"), "Utils::isValidInt rejects positive overflow");
    check(!Utils::isValidInt("-999999999999999"), "Utils::isValidInt rejects negative overflow");
    check(Utils::isValidDouble("19.99"), "Utils::isValidDouble valid decimal");
    check(!Utils::isValidDouble("19.9.9"), "Utils::isValidDouble rejects two dots");
    check(!Utils::isValidDouble("."), "Utils::isValidDouble rejects lone dot");
    check(Utils::toInt("105") == 105, "Utils::toInt conversion");
    check(Utils::formatDouble(19.9, 2) == "19.90", "Utils::formatDouble pads trailing zero");
    check(Utils::formatColumn("ABC", 6) == "ABC   ", "Utils::formatColumn left align");

    // -------------------------------------------------------------------------
    // 2. Test AVLTree (single node, all 4 rotations, search, delete, balance)
    // -------------------------------------------------------------------------
    {
        AVLTree single(true);
        single.insert(new Product(1, "S-1", "Only", 5.0, 1));
        check(single.getSize() == 1 && single.getHeight() == 1, "AVL single node insert");
        check(single.search(1) != nullptr, "AVL single node search");
        check(single.remove(1) && single.isEmpty() && single.getHeight() == 0,
              "AVL single node delete returns empty");

        // LL rotation: 30, 20, 10
        AVLTree ll(true);
        ll.insert(new Product(30, "LL-30", "A", 1.0, 1));
        ll.insert(new Product(20, "LL-20", "B", 1.0, 1));
        ll.insert(new Product(10, "LL-10", "C", 1.0, 1));
        check(ll.getHeight() == 2 && ll.getSize() == 3, "AVL LL rotation keeps height 2");

        // RR rotation: 10, 20, 30
        AVLTree rr(true);
        rr.insert(new Product(10, "RR-10", "A", 1.0, 1));
        rr.insert(new Product(20, "RR-20", "B", 1.0, 1));
        rr.insert(new Product(30, "RR-30", "C", 1.0, 1));
        check(rr.getHeight() == 2 && rr.getSize() == 3, "AVL RR rotation keeps height 2");

        // LR rotation: 30, 10, 20
        AVLTree lr(true);
        lr.insert(new Product(30, "LR-30", "A", 1.0, 1));
        lr.insert(new Product(10, "LR-10", "B", 1.0, 1));
        lr.insert(new Product(20, "LR-20", "C", 1.0, 1));
        check(lr.getHeight() == 2 && lr.getSize() == 3, "AVL LR rotation keeps height 2");

        // RL rotation: 10, 30, 20
        AVLTree rl(true);
        rl.insert(new Product(10, "RL-10", "A", 1.0, 1));
        rl.insert(new Product(30, "RL-30", "B", 1.0, 1));
        rl.insert(new Product(20, "RL-20", "C", 1.0, 1));
        check(rl.getHeight() == 2 && rl.getSize() == 3, "AVL RL rotation keeps height 2");
    }

    Product* p1 = new Product(10, "SKU-100", "Keyboard", 49.99, 25);
    Product* p2 = new Product(20, "SKU-200", "Mouse", 19.50, 5);
    Product* p3 = new Product(30, "SKU-300", "Monitor", 199.00, 12);
    Product* p4 = new Product(40, "SKU-400", "USB Hub", 14.99, 40);
    Product* p5 = new Product(25, "SKU-250", "Webcam", 65.00, 8);

    AVLTree tree(true); // tree owns Product* memory
    check(tree.insert(p1), "AVL insert p1");
    check(tree.insert(p2), "AVL insert p2");
    check(tree.insert(p3), "AVL insert p3 (triggers rotation)");
    check(tree.insert(p4), "AVL insert p4");
    check(tree.insert(p5), "AVL insert p5");
    check(!tree.insert(p1), "AVL rejects duplicate ID");
    check(tree.getSize() == 5, "AVL size is 5");
    check(tree.getHeight() <= 3, "AVL height stays balanced");
    check(tree.search(25) == p5, "AVL search finds ID 25");
    check(tree.search(999) == nullptr, "AVL search returns nullptr for missing ID");

    std::cout << "\nAVL Tree In-Order Print:\n";
    tree.printInOrder();

    // -------------------------------------------------------------------------
    // 3. Test HashTable (insert, search, delete, collisions, dynamic resizing)
    // -------------------------------------------------------------------------
    HashTable skuTable(7);
    check(skuTable.insert(p1->sku, p1), "HashTable insert SKU-100");
    check(skuTable.insert(p2->sku, p2), "HashTable insert SKU-200");
    check(skuTable.insert(p3->sku, p3), "HashTable insert SKU-300");
    check(skuTable.insert(p4->sku, p4), "HashTable insert SKU-400");
    check(skuTable.insert(p5->sku, p5), "HashTable insert SKU-250");
    check(!skuTable.insert(p1->sku, p1), "HashTable rejects duplicate SKU");
    check(skuTable.getSize() == 5, "HashTable size is 5");
    check(skuTable.search("SKU-300") == p3, "HashTable search finds SKU-300");
    check(skuTable.search("SKU-999") == nullptr, "HashTable search missing SKU");
    check(skuTable.remove("SKU-400"), "HashTable remove SKU-400");
    check(skuTable.search("SKU-400") == nullptr, "HashTable search after delete returns nullptr");
    check(skuTable.getSize() == 4, "HashTable size is 4 after delete");

    // -------------------------------------------------------------------------
    // 4. Test MinHeap (insert, resize, heapIndex sync, update, remove, extract)
    // -------------------------------------------------------------------------
    MinHeap stockHeap(4);
    check(stockHeap.insert(p1), "MinHeap insert p1 (stock 25)");
    check(stockHeap.insert(p2), "MinHeap insert p2 (stock 5)");
    check(stockHeap.insert(p3), "MinHeap insert p3 (stock 12)");
    check(stockHeap.insert(p4), "MinHeap insert p4 (stock 40)");
    check(stockHeap.insert(p5), "MinHeap insert p5 (stock 8, triggers resize)");
    check(stockHeap.getSize() == 5, "MinHeap size is 5");
    check(stockHeap.peekMin() == p2, "MinHeap peekMin is p2 (stock 5)");
    check(p2->heapIndex == 0, "MinHeap min element has heapIndex 0");
    check(!stockHeap.insert(p1), "MinHeap rejects already-inserted product");

    // Update p4 stock from 40 down to 2 -> should become new min with heapIndex 0
    stockHeap.updateAtIndex(p4->heapIndex, 2);
    check(stockHeap.peekMin() == p4 && p4->heapIndex == 0,
          "MinHeap peekMin after update is p4 (stock 2) at heapIndex 0");

    // Update p4 stock up to 100 -> should sink down and p2 returns to index 0
    stockHeap.updateAtIndex(p4->heapIndex, 100);
    check(stockHeap.peekMin() == p2 && p2->heapIndex == 0,
          "MinHeap sink down restores p2 at heapIndex 0");

    // Remove p4 from heap and AVLTree (already removed from HashTable)
    check(stockHeap.removeAtIndex(p4->heapIndex), "MinHeap removeAtIndex removes p4");
    check(p4->heapIndex == -1, "Removed product heapIndex reset to -1");
    check(p2->heapIndex == 0 && p1->heapIndex >= 0 && p3->heapIndex >= 0 && p5->heapIndex >= 0,
          "Remaining products keep valid heapIndex after remove");
    check(tree.remove(40), "AVL remove ID 40 (also deletes p4 memory)");
    check(tree.search(40) == nullptr, "AVL search ID 40 returns nullptr after delete");

    Product* m1 = stockHeap.extractMin();
    Product* m2 = stockHeap.extractMin();
    Product* m3 = stockHeap.extractMin();
    Product* m4 = stockHeap.extractMin();
    check(m1 == p2 && m2 == p5 && m3 == p3 && m4 == p1,
          "MinHeap extractMin returns items in lowest stock order");
    check(m1->heapIndex == -1 && m2->heapIndex == -1 && m3->heapIndex == -1 && m4->heapIndex == -1,
          "Extracted products have heapIndex reset to -1");
    check(stockHeap.isEmpty(), "MinHeap is empty after extracting all");

    // -------------------------------------------------------------------------
    // 5. Test Queue (FIFO + enqueueFront)
    // -------------------------------------------------------------------------
    Queue orderQueue;
    orderQueue.enqueue(Order(1, "Alice", "SKU-100", 2));
    orderQueue.enqueue(Order(2, "Bob", "SKU-200", 1));
    orderQueue.enqueue(Order(3, "Charlie", "SKU-300", 3));
    check(orderQueue.getSize() == 3, "Queue size is 3");
    check(orderQueue.peek() != nullptr && orderQueue.peek()->orderID == 1,
          "Queue peek shows first order (Alice)");

    std::cout << "\nPending Orders Queue:\n";
    orderQueue.printQueue();

    Order served;
    check(orderQueue.dequeue(served) && served.orderID == 1, "Queue dequeue #1 (Alice)");
    orderQueue.enqueueFront(Order(99, "Priority", "SKU-100", 1));
    check(orderQueue.dequeue(served) && served.orderID == 99, "Queue enqueueFront served first");
    check(orderQueue.dequeue(served) && served.orderID == 2, "Queue dequeue #2 (Bob)");
    check(orderQueue.dequeue(served) && served.orderID == 3, "Queue dequeue #3 (Charlie)");
    check(orderQueue.isEmpty(), "Queue is empty after dequeuing all");
    check(!orderQueue.dequeue(served), "Queue dequeue on empty returns false");

    // -------------------------------------------------------------------------
    // 6. Test Stack (LIFO)
    // -------------------------------------------------------------------------
    Stack undoStack;
    undoStack.push(UndoAction("ADD_PRODUCT", *p1, "Added Keyboard"));
    undoStack.push(UndoAction("UPDATE_STOCK", *p2, "Updated Mouse stock"));
    check(undoStack.getSize() == 2, "Stack size is 2");
    check(undoStack.peek() != nullptr && undoStack.peek()->actionType == "UPDATE_STOCK",
          "Stack peek shows most recent action");

    UndoAction lastAction;
    check(undoStack.pop(lastAction) && lastAction.actionType == "UPDATE_STOCK",
          "Stack pop #1 returns UPDATE_STOCK");
    check(undoStack.pop(lastAction) && lastAction.actionType == "ADD_PRODUCT",
          "Stack pop #2 returns ADD_PRODUCT");
    check(undoStack.isEmpty(), "Stack is empty after popping all");
    check(!undoStack.pop(lastAction), "Stack pop on empty returns false");

    // -------------------------------------------------------------------------
    // 7. Test DoublyLinkedList (single node, multi-node, forward/backward, clear)
    // -------------------------------------------------------------------------
    {
        DoublyLinkedList dll;
        Order out;
        dll.pushBack(Order(10, "Single", "SKU-1", 2, "FILLED"));
        check(!dll.isEmpty() && dll.size() == 1, "DLL single node pushBack");
        check(dll.peekBack() != nullptr && dll.peekBack()->orderID == 10, "DLL single node peekBack");
        check(dll.removeBack(out) && out.orderID == 10, "DLL single node removeBack returns order");
        check(dll.isEmpty() && dll.size() == 0 && dll.peekBack() == nullptr,
              "DLL empty again after single node removeBack");

        dll.pushBack(Order(101, "Alpha", "SKU-10", 1, "FILLED"));
        dll.pushBack(Order(102, "Beta", "SKU-20", 3, "FILLED"));
        dll.pushBack(Order(103, "Gamma", "SKU-30", 5, "FILLED"));
        check(dll.size() == 3, "DLL multi-node size is 3");

        std::cout << "\nDLL Forward Print (Oldest to Newest):\n";
        dll.printForward();
        std::cout << "\nDLL Backward Print (Newest to Oldest):\n";
        dll.printBackward();

        check(dll.removeBack(out) && out.orderID == 103, "DLL removeBack #1 returns 103");
        check(dll.peekBack() != nullptr && dll.peekBack()->orderID == 102,
              "DLL peekBack after removeBack is 102");
        dll.clear();
        check(dll.isEmpty() && dll.size() == 0, "DLL clear empties list");
    }

    // -------------------------------------------------------------------------
    // 8. Test WarehouseSystem (duplicates, CRUD, history, backorder, undo, I/O)
    // -------------------------------------------------------------------------
    WarehouseSystem ws;
    check(ws.addProduct(1, "WS-001", "Test Wrench", 12.50, 10), "WS addProduct WS-001");
    check(ws.addProduct(2, "WS-002", "Test Drill", 89.00, 3), "WS addProduct WS-002");
    check(!ws.addProduct(1, "WS-DUP", "Dup ID", 5.0, 5), "WS rejects duplicate Product ID");
    check(!ws.addProduct(99, "WS-001", "Dup SKU", 5.0, 5), "WS rejects duplicate SKU");
    check(ws.getProductCount() == 2, "WS count unchanged after duplicate rejections");
    check(ws.searchByID(1) != nullptr && ws.searchBySKU("WS-001") != nullptr,
          "WS searchByID and searchBySKU");
    check(ws.searchByID(9999) == nullptr && ws.searchBySKU("MISSING") == nullptr,
          "WS missing ID and SKU lookups return nullptr");

    check(ws.updateProduct(1, "Pro Wrench", 15.00, 10), "WS updateProduct");
    check(ws.searchByID(1)->name == "Pro Wrench", "WS updated product name");
    check(ws.undoLastAction(), "WS undo updateProduct");
    check(ws.searchByID(1)->name == "Test Wrench", "WS reverted product name");

    // Immediate order dispatch -> adds to completedHistory -> undo removes it
    check(ws.placeOrder("Tester A", "WS-001", 4), "WS placeOrder WS-001 x4");
    check(ws.processNextOrder(true), "WS processNextOrder WS-001 x4");
    check(ws.searchBySKU("WS-001")->stockQuantity == 6, "WS stock reduced to 6");
    check(ws.getCompletedHistoryCount() == 1, "WS immediate dispatch added to completedHistory");
    check(ws.undoLastAction(), "WS undo processNextOrder");
    check(ws.searchBySKU("WS-001")->stockQuantity == 10, "WS stock restored to 10");
    check(ws.getIncomingOrderCount() == 1, "WS order re-queued");
    check(ws.getCompletedHistoryCount() == 0, "WS undo removed order from completedHistory");

    // Process it again (history count = 1), then backorder -> auto-fulfill (history count = 2)
    check(ws.processNextOrder(true), "WS processNextOrder WS-001 x4 again");
    check(ws.getCompletedHistoryCount() == 1, "WS history count is 1 after re-dispatch");
    check(ws.placeOrder("Tester B", "WS-002", 8), "WS placeOrder WS-002 x8 (exceeds stock 3)");
    bool sentBackorder = false;
    check(ws.processNextOrder(true, &sentBackorder) && sentBackorder,
          "WS sends insufficient order to backorder");
    check(ws.getBackorderCount() == 1, "WS backorder count is 1");
    check(ws.getCompletedHistoryCount() == 1, "WS backordered order not added to history yet");

    int fulfilled = 0;
    check(ws.restockProduct("WS-002", 10, true, true, &fulfilled) && fulfilled == 1,
          "WS restock auto-fulfills waiting backorder");
    check(ws.getBackorderCount() == 0, "WS backorder count is 0 after restock");
    check(ws.searchBySKU("WS-002")->stockQuantity == 5, "WS stock is 3 + 10 - 8 = 5");
    check(ws.getCompletedHistoryCount() == 2,
          "WS auto-fulfilled backorder added to completedHistory");

    // Undo restock reverts stock to 3
    check(ws.undoLastAction(), "WS undo restock");
    check(ws.searchBySKU("WS-002")->stockQuantity == 3, "WS restock undone");

    // Undo safety: top of undoStack is PROCESS_ORDER #1, but history tail is #2 -> must NOT remove #2
    check(ws.undoLastAction(), "WS undo processNextOrder with different tail in history");
    check(ws.getCompletedHistoryCount() == 2,
          "WS undo safety did NOT remove mismatched orderID from completedHistory");

    // Delete product safely
    check(ws.deleteProduct(2), "WS deleteProduct ID 2");
    check(ws.searchByID(2) == nullptr && ws.searchBySKU("WS-002") == nullptr,
          "WS deleted product absent from AVL and HashTable");

    // Save & Load custom paths INCLUDING history.txt
    check(ws.saveToFiles("data/test_products.txt", "data/test_orders.txt", "data/test_history.txt"),
          "WS saveToFiles with history");
    WarehouseSystem wsLoaded;
    check(wsLoaded.loadFromFiles("data/test_products.txt", "data/test_orders.txt", "data/test_history.txt"),
          "WS loadFromFiles with history");
    check(wsLoaded.getProductCount() == 1, "WS loaded 1 product");
    check(wsLoaded.getCompletedHistoryCount() == 2, "WS loaded 2 completed history entries");

    // Load WITHOUT a history file -> succeeds cleanly with empty history
    check(wsLoaded.loadFromFiles("data/test_products.txt", "data/test_orders.txt", "data/no_such_history_file.txt"),
          "WS loadFromFiles succeeds without history file");
    check(wsLoaded.getCompletedHistoryCount() == 0,
          "WS history cleared to 0 when history file does not exist");

    // Load generated 1,000 products and 1,200 orders twice (verifies clean reload)
    WarehouseSystem sim;
    check(sim.loadFromFiles("data/products.txt", "data/orders.txt", "data/no_such_history_file.txt"),
          "WS load generated 1000 products & 1200 orders (first time)");
    check(sim.loadFromFiles("data/products.txt", "data/orders.txt", "data/no_such_history_file.txt"),
          "WS reload generated 1000 products & 1200 orders (second time)");
    check(sim.getProductCount() == 1000, "WS loaded 1000 products after reload");
    check(sim.getIncomingOrderCount() == 1200, "WS loaded 1200 orders after reload");
    sim.runBatchSimulation();
    check(sim.getIncomingOrderCount() == 0, "Simulation processed all 1200 incoming orders");
    check(sim.getCompletedHistoryCount() == 0,
          "Simulation did NOT pollute live completedHistory");

    // -------------------------------------------------------------------------
    // 9. Test AVL root deletion (2-child, 1-child, 0-child) and HashTable resizing
    // -------------------------------------------------------------------------
    AVLTree rootTest(true);
    rootTest.insert(new Product(20, "RT-20", "Root", 10.0, 5));
    rootTest.insert(new Product(10, "RT-10", "Left", 10.0, 5));
    rootTest.insert(new Product(30, "RT-30", "Right", 10.0, 5));
    check(rootTest.remove(20) && rootTest.getSize() == 2, "AVL delete root with 2 children");
    check(rootTest.search(20) == nullptr && rootTest.search(10) != nullptr && rootTest.search(30) != nullptr,
          "AVL remaining nodes intact after root deletion");
    check(rootTest.remove(30) && rootTest.getSize() == 1, "AVL delete root with 1 child");
    check(rootTest.remove(10) && rootTest.isEmpty(), "AVL delete last root node");

    HashTable rehashTest(7);
    const int rehashCount = 30;
    Product* rehashItems[rehashCount];
    for (int i = 0; i < rehashCount; i++) {
        rehashItems[i] = new Product(500 + i, "RH-" + std::to_string(i), "Item", 1.0, i);
        check(rehashTest.insert(rehashItems[i]->sku, rehashItems[i]), "HashTable insert during rehash");
    }
    check(rehashTest.getSize() == rehashCount, "HashTable size correct after multiple rehashes");
    check(rehashTest.search("RH-15") == rehashItems[15], "HashTable lookup works after rehash");
    check(!rehashTest.insert("RH-15", rehashItems[15]), "HashTable rejects duplicate after rehash");
    rehashTest.clear();
    check(rehashTest.isEmpty(), "HashTable empty after clear");
    for (int i = 0; i < rehashCount; i++) {
        delete rehashItems[i];
    }

    std::cout << "\n=== Test Summary ===\n";
    std::cout << "Passed: " << passedChecks << "\n";
    std::cout << "Failed: " << failedChecks << "\n";

    return (failedChecks == 0) ? 0 : 1;
}
