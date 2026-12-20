#include "WarehouseSystem.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <string>

// Safely reads one line from standard input and trims whitespace.
// Returns false on EOF so the program exits cleanly if input stream closes.
bool readLine(const std::string& prompt, std::string& outText) {
    std::cout << prompt;
    if (!std::getline(std::cin, outText)) {
        return false;
    }
    outText = Utils::trim(outText);
    return true;
}

// Helper to check if a file exists before attempting startup auto-load
bool fileExists(const std::string& path) {
    std::ifstream file(path.c_str());
    return file.is_open();
}

// Prints a single Product record cleanly
void printProductDetails(const Product* p) {
    if (p == nullptr) {
        return;
    }
    Utils::printSeparator('-', 50);
    std::cout << "  Product ID : " << p->id << "\n";
    std::cout << "  SKU        : " << p->sku << "\n";
    std::cout << "  Name       : " << p->name << "\n";
    std::cout << "  Price      : $" << Utils::formatDouble(p->price, 2) << "\n";
    std::cout << "  Stock Qty  : " << p->stockQuantity << "\n";
    Utils::printSeparator('-', 50);
}

void printMenu(const WarehouseSystem& ws) {
    std::cout << "\n";
    Utils::printSeparator('=', 72);
    std::cout << "             WAREHOUSE INVENTORY & ORDER MANAGEMENT SYSTEM\n";
    Utils::printSeparator('=', 72);
    std::cout << "  [Products: " << ws.getProductCount()
              << " | Pending: " << ws.getIncomingOrderCount()
              << " | Backorders: " << ws.getBackorderCount()
              << " | History: " << ws.getCompletedHistoryCount()
              << " | Undo: " << ws.getUndoCount() << "]\n";
    Utils::printSeparator('-', 72);
    std::cout << "   1. Load Dataset from Files\n";
    std::cout << "   2. Add New Product\n";
    std::cout << "   3. Search Product (by ID or SKU)\n";
    std::cout << "   4. Update or Delete Product\n";
    std::cout << "   5. Display Full Sorted Product Catalog (AVL In-Order)\n";
    std::cout << "   6. View Top-K Lowest Stock Alerts (Min-Heap)\n";
    std::cout << "   7. Restock Product (Auto-Fulfills Backorders)\n";
    std::cout << "   8. Place New Customer Order (FIFO Queue)\n";
    std::cout << "   9. Process Next Pending Order (or All Pending Orders)\n";
    std::cout << "  10. View Active Backorder Waitlist\n";
    std::cout << "  11. Undo Last Action (Stack)\n";
    std::cout << "  12. Run 1,000-Order Batch Simulation & Analytics Report\n";
    std::cout << "  13. Save Current Data to Files\n";
    std::cout << "  14. View Completed Order History (Doubly Linked List)\n";
    std::cout << "   0. Exit\n";
    Utils::printSeparator('=', 72);
}

int main() {
    WarehouseSystem ws;

    std::cout << "Starting Warehouse Inventory & Order Management System...\n";
    if (fileExists("data/products.txt") && fileExists("data/orders.txt")) {
        if (ws.loadFromFiles("data/products.txt", "data/orders.txt")) {
            std::cout << "Startup auto-load complete: "
                      << ws.getProductCount() << " products and "
                      << ws.getIncomingOrderCount() << " pending orders loaded.\n";
        }
    } else {
        std::cout << "Default dataset files not found. Starting with an empty warehouse.\n";
    }

    std::string input;
    while (true) {
        printMenu(ws);
        if (!readLine("Enter your choice (0-14): ", input)) {
            std::cout << "\nInput stream closed. Exiting...\n";
            break;
        }

        if (!Utils::isValidInt(input)) {
            std::cout << "Invalid input. Please enter a number between 0 and 14.\n";
            continue;
        }

        int choice = Utils::toInt(input);
        if (choice < 0 || choice > 14) {
            std::cout << "Invalid choice. Please select an option from 0 to 14.\n";
            continue;
        }

        if (choice == 1) {
            // 1. Load Dataset from Files
            std::string prodPath, ordPath;
            if (!readLine("Products file path (press Enter for data/products.txt): ", prodPath)) break;
            if (!readLine("Orders file path (press Enter for data/orders.txt): ", ordPath)) break;

            if (prodPath.empty()) prodPath = "data/products.txt";
            if (ordPath.empty()) ordPath = "data/orders.txt";

            if (ws.loadFromFiles(prodPath, ordPath)) {
                std::cout << "Successfully loaded " << ws.getProductCount()
                          << " products, " << ws.getIncomingOrderCount()
                          << " pending orders, and " << ws.getBackorderCount()
                          << " backorders.\n";
            } else {
                std::cout << "Failed to load dataset. Please check the file paths.\n";
            }

        } else if (choice == 2) {
            // 2. Add New Product
            std::string idStr, sku, name, priceStr, stockStr;
            if (!readLine("Enter Product ID (positive integer): ", idStr)) break;
            if (!Utils::isValidInt(idStr) || Utils::toInt(idStr) <= 0) {
                std::cout << "Invalid Product ID. Must be a positive integer.\n";
                continue;
            }
            int id = Utils::toInt(idStr);

            if (ws.searchByID(id) != nullptr) {
                std::cout << "Error: A product with ID " << id << " already exists.\n";
                continue;
            }

            if (!readLine("Enter SKU (e.g., SKU-2001): ", sku)) break;
            if (sku.empty() || sku.find('|') != std::string::npos) {
                std::cout << "Invalid SKU. SKU cannot be blank or contain '|'.\n";
                continue;
            }

            if (ws.searchBySKU(sku) != nullptr) {
                std::cout << "Error: A product with SKU '" << sku << "' already exists.\n";
                continue;
            }

            if (!readLine("Enter Product Name: ", name)) break;
            if (name.empty() || name.find('|') != std::string::npos) {
                std::cout << "Invalid name. Name cannot be blank or contain '|'.\n";
                continue;
            }

            if (!readLine("Enter Price: ", priceStr)) break;
            if (!Utils::isValidDouble(priceStr) || Utils::toDouble(priceStr) < 0.0) {
                std::cout << "Invalid price. Must be a non-negative number.\n";
                continue;
            }
            double price = Utils::toDouble(priceStr);

            if (!readLine("Enter Initial Stock Quantity: ", stockStr)) break;
            if (!Utils::isValidInt(stockStr) || Utils::toInt(stockStr) < 0) {
                std::cout << "Invalid stock quantity. Must be 0 or greater.\n";
                continue;
            }
            int stock = Utils::toInt(stockStr);

            if (ws.addProduct(id, sku, name, price, stock)) {
                std::cout << "Product '" << name << "' (" << sku << ") added successfully.\n";
            } else {
                std::cout << "Could not add product. Check for duplicate ID/SKU.\n";
            }

        } else if (choice == 3) {
            // 3. Search Product (by ID or SKU)
            std::string modeStr;
            if (!readLine("Search by (1) Product ID or (2) SKU: ", modeStr)) break;
            if (!Utils::isValidInt(modeStr)) {
                std::cout << "Invalid selection. Enter 1 or 2.\n";
                continue;
            }

            int mode = Utils::toInt(modeStr);
            if (mode == 1) {
                std::string idStr;
                if (!readLine("Enter Product ID: ", idStr)) break;
                if (!Utils::isValidInt(idStr) || Utils::toInt(idStr) <= 0) {
                    std::cout << "Invalid Product ID.\n";
                    continue;
                }
                Product* found = ws.searchByID(Utils::toInt(idStr));
                if (found != nullptr) {
                    printProductDetails(found);
                } else {
                    std::cout << "No product found with ID " << idStr << ".\n";
                }
            } else if (mode == 2) {
                std::string sku;
                if (!readLine("Enter SKU: ", sku)) break;
                if (sku.empty()) {
                    std::cout << "SKU cannot be blank.\n";
                    continue;
                }
                Product* found = ws.searchBySKU(sku);
                if (found != nullptr) {
                    printProductDetails(found);
                } else {
                    std::cout << "No product found with SKU '" << sku << "'.\n";
                }
            } else {
                std::cout << "Invalid selection. Enter 1 or 2.\n";
            }

        } else if (choice == 4) {
            // 4. Update or Delete Product
            std::string actionStr, idStr;
            if (!readLine("Choose action: (1) Update Product or (2) Delete Product: ", actionStr)) break;
            if (!Utils::isValidInt(actionStr)) {
                std::cout << "Invalid selection. Enter 1 or 2.\n";
                continue;
            }
            int action = Utils::toInt(actionStr);
            if (action != 1 && action != 2) {
                std::cout << "Invalid selection. Enter 1 or 2.\n";
                continue;
            }

            if (!readLine("Enter Product ID: ", idStr)) break;
            if (!Utils::isValidInt(idStr) || Utils::toInt(idStr) <= 0) {
                std::cout << "Invalid Product ID.\n";
                continue;
            }
            int id = Utils::toInt(idStr);

            Product* target = ws.searchByID(id);
            if (target == nullptr) {
                std::cout << "Product with ID " << id << " not found.\n";
                continue;
            }

            if (action == 1) {
                printProductDetails(target);
                std::string newName, newPriceStr, newStockStr;
                if (!readLine("Enter New Name: ", newName)) break;
                if (newName.empty() || newName.find('|') != std::string::npos) {
                    std::cout << "Invalid name. Name cannot be blank or contain '|'.\n";
                    continue;
                }

                if (!readLine("Enter New Price: ", newPriceStr)) break;
                if (!Utils::isValidDouble(newPriceStr) || Utils::toDouble(newPriceStr) < 0.0) {
                    std::cout << "Invalid price. Must be a non-negative number.\n";
                    continue;
                }

                if (!readLine("Enter New Stock Quantity: ", newStockStr)) break;
                if (!Utils::isValidInt(newStockStr) || Utils::toInt(newStockStr) < 0) {
                    std::cout << "Invalid stock quantity. Must be 0 or greater.\n";
                    continue;
                }

                if (ws.updateProduct(id, newName, Utils::toDouble(newPriceStr),
                                     Utils::toInt(newStockStr))) {
                    std::cout << "Product ID " << id << " updated successfully.\n";
                } else {
                    std::cout << "Failed to update product.\n";
                }
            } else {
                if (ws.deleteProduct(id)) {
                    std::cout << "Product ID " << id << " deleted successfully.\n";
                } else {
                    std::cout << "Failed to delete product.\n";
                }
            }

        } else if (choice == 5) {
            // 5. Display Full Sorted Product Catalog
            ws.displayAllProducts();

        } else if (choice == 6) {
            // 6. View Top-K Lowest Stock Alerts
            std::string kStr;
            if (!readLine("How many lowest-stock items to view (K)? ", kStr)) break;
            if (!Utils::isValidInt(kStr) || Utils::toInt(kStr) <= 0) {
                std::cout << "Invalid number. Please enter a positive integer.\n";
                continue;
            }
            ws.showLowStockAlerts(Utils::toInt(kStr));

        } else if (choice == 7) {
            // 7. Restock Product
            std::string sku, qtyStr;
            if (!readLine("Enter SKU to restock: ", sku)) break;
            if (sku.empty()) {
                std::cout << "SKU cannot be blank.\n";
                continue;
            }
            if (ws.searchBySKU(sku) == nullptr) {
                std::cout << "Product with SKU '" << sku << "' not found.\n";
                continue;
            }

            if (!readLine("Enter quantity to add: ", qtyStr)) break;
            if (!Utils::isValidInt(qtyStr) || Utils::toInt(qtyStr) <= 0) {
                std::cout << "Invalid quantity. Must be a positive integer.\n";
                continue;
            }

            int fulfilled = 0;
            if (ws.restockProduct(sku, Utils::toInt(qtyStr), true, false, &fulfilled)) {
                Product* updated = ws.searchBySKU(sku);
                std::cout << "Restocked " << sku << ". Current stock: "
                          << updated->stockQuantity << " (Backorders auto-fulfilled: "
                          << fulfilled << ").\n";
            } else {
                std::cout << "Restock failed.\n";
            }

        } else if (choice == 8) {
            // 8. Place New Customer Order
            std::string customer, sku, qtyStr;
            if (!readLine("Enter Customer Name: ", customer)) break;
            if (customer.empty() || customer.find('|') != std::string::npos) {
                std::cout << "Invalid customer name. Cannot be blank or contain '|'.\n";
                continue;
            }

            if (!readLine("Enter Product SKU: ", sku)) break;
            if (sku.empty() || sku.find('|') != std::string::npos) {
                std::cout << "Invalid SKU. Cannot be blank or contain '|'.\n";
                continue;
            }

            if (!readLine("Enter Order Quantity: ", qtyStr)) break;
            if (!Utils::isValidInt(qtyStr) || Utils::toInt(qtyStr) <= 0) {
                std::cout << "Invalid quantity. Must be a positive integer.\n";
                continue;
            }

            if (ws.placeOrder(customer, sku, Utils::toInt(qtyStr))) {
                std::cout << "Order placed in incoming FIFO queue.\n";
            } else {
                std::cout << "Could not place order.\n";
            }

        } else if (choice == 9) {
            // 9. Process Next Pending Order (or All Pending Orders)
            if (ws.getIncomingOrderCount() == 0) {
                std::cout << "No pending orders in the incoming queue.\n";
                continue;
            }

            std::string modeStr;
            if (!readLine("Choose: (1) Process Next Order or (2) Process All Pending Orders: ", modeStr)) break;
            if (!Utils::isValidInt(modeStr)) {
                std::cout << "Invalid selection. Enter 1 or 2.\n";
                continue;
            }
            int mode = Utils::toInt(modeStr);

            if (mode == 1) {
                ws.processNextOrder(false);
            } else if (mode == 2) {
                int total = 0;
                int filled = 0;
                int backordered = 0;
                int skipped = 0;
                while (ws.getIncomingOrderCount() > 0) {
                    bool sentToBackorder = false;
                    total++;
                    if (ws.processNextOrder(true, &sentToBackorder)) {
                        if (sentToBackorder) {
                            backordered++;
                        } else {
                            filled++;
                        }
                    } else {
                        skipped++;
                    }
                }
                std::cout << "Processed " << total << " pending orders: "
                          << filled << " filled, "
                          << backordered << " sent to backorder, "
                          << skipped << " skipped (invalid SKU).\n";
            } else {
                std::cout << "Invalid selection. Enter 1 or 2.\n";
            }

        } else if (choice == 10) {
            // 10. View Active Backorder Waitlist
            ws.displayBackorders();

        } else if (choice == 11) {
            // 11. Undo Last Action
            ws.undoLastAction();

        } else if (choice == 12) {
            // 12. Run 1,000-Order Batch Simulation & Analytics Report
            ws.runBatchSimulation();

        } else if (choice == 13) {
            // 13. Save Current Data to Files
            std::string prodPath, ordPath;
            if (!readLine("Save products to (press Enter for data/products.txt): ", prodPath)) break;
            if (!readLine("Save orders to (press Enter for data/orders.txt): ", ordPath)) break;

            if (prodPath.empty()) prodPath = "data/products.txt";
            if (ordPath.empty()) ordPath = "data/orders.txt";

            if (ws.saveToFiles(prodPath, ordPath)) {
                std::cout << "Saved data to '" << prodPath << "' and '" << ordPath << "'.\n";
            } else {
                std::cout << "Error saving data to files.\n";
            }

        } else if (choice == 14) {
            // 14. View Completed Order History (Doubly Linked List)
            if (ws.getCompletedHistoryCount() == 0) {
                std::cout << "No completed orders in history yet.\n";
                continue;
            }

            std::string dirStr;
            if (!readLine("View order: (1) Oldest to Newest or (2) Newest to Oldest: ", dirStr)) break;
            if (!Utils::isValidInt(dirStr)) {
                std::cout << "Invalid selection. Enter 1 or 2.\n";
                continue;
            }

            int dir = Utils::toInt(dirStr);
            if (dir == 1) {
                std::cout << "\nCompleted Order History (Oldest to Newest):\n";
                ws.displayCompletedHistory(false);
            } else if (dir == 2) {
                std::cout << "\nCompleted Order History (Newest to Oldest):\n";
                ws.displayCompletedHistory(true);
            } else {
                std::cout << "Invalid selection. Enter 1 or 2.\n";
            }

        } else if (choice == 0) {
            // 0. Exit Program (cleanly runs all destructors)
            std::cout << "Exiting Warehouse System. Cleaning up memory...\n";
            break;
        }
    }

    return 0;
}
