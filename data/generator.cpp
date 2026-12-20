#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>

// Formats cents (integer) as a clean 2-decimal price string without <iomanip>
std::string formatPrice(int priceInCents) {
    int dollars = priceInCents / 100;
    int cents = priceInCents % 100;
    std::string centsStr = (cents < 10) ? ("0" + std::to_string(cents)) : std::to_string(cents);
    return std::to_string(dollars) + "." + centsStr;
}

int main() {
    // Fixed seed can be swapped with std::time(nullptr), using time-based seed here
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    const int PRODUCT_COUNT = 1000;
    const int ORDER_COUNT = 1200;

    const char* adjectives[] = {
        "Heavy-Duty", "Precision", "Industrial", "Compact", "Stainless",
        "Reinforced", "Digital", "Hydraulic", "Carbon", "Modular",
        "Thermal", "Acoustic", "Magnetic", "Galvanized", "High-Speed",
        "Waterproof", "Portable", "Ergonomic", "Commercial", "Universal"
    };
    const int adjCount = 20;

    const char* nouns[] = {
        "Bolt Set", "Ball Bearing", "Gate Valve", "Cable Reel", "Safety Gloves",
        "Servo Motor", "Gearbox", "Conveyor Belt", "Laser Sensor", "Power Supply",
        "Filter Cartridge", "Steel Bracket", "Pressure Gauge", "LED Floodlight", "Pallet Jack",
        "Circuit Breaker", "Cooling Fan", "Pipe Fitting", "Torque Wrench", "Storage Bin",
        "Drive Shaft", "Pump Assembly", "Switch Panel", "Seal Kit", "Clamp Pack"
    };
    const int nounCount = 25;

    const char* customers[] = {
        "Apex Logistics", "Vertex Manufacturing", "Summit Retail", "Metro Hardware",
        "Horizon Builders", "Titan Industrial", "BlueWave Supply", "Pioneer Tech",
        "NorthStar Freight", "Silverline Corp", "Crescent Engineering", "Atlas Distributors",
        "Dynamic Robotics", "PrimeWare Co", "Keystone Parts", "Vanguard Works"
    };
    const int customerCount = 16;

    // 1. Generate data/products.txt (1,000 realistic items)
    std::ofstream prodFile("data/products.txt");
    if (!prodFile.is_open()) {
        std::cout << "Error: Could not open data/products.txt for writing.\n";
        return 1;
    }

    for (int i = 0; i < PRODUCT_COUNT; i++) {
        int id = 1001 + i;
        std::string sku = "SKU-" + std::to_string(id);

        // Combine adjective + noun + series tag for realistic, varied product names
        int adjIdx = i % adjCount;
        int nounIdx = (i / adjCount) % nounCount;
        int series = (i / (adjCount * nounCount)) + 1;
        std::string name = std::string(adjectives[adjIdx]) + " " +
                           std::string(nouns[nounIdx]) + " S" + std::to_string(series);

        // Price between $4.50 and $299.99
        int priceCents = 450 + (std::rand() % 29550);
        // Stock quantity between 5 and 65
        int stock = 5 + (std::rand() % 61);

        prodFile << id << "|" << sku << "|" << name << "|"
                 << formatPrice(priceCents) << "|" << stock << "\n";
    }
    prodFile.close();

    // 2. Generate data/orders.txt (1,200 orders, ~20% larger orders for backorders)
    std::ofstream ordFile("data/orders.txt");
    if (!ordFile.is_open()) {
        std::cout << "Error: Could not open data/orders.txt for writing.\n";
        return 1;
    }

    for (int i = 1; i <= ORDER_COUNT; i++) {
        std::string customer = customers[std::rand() % customerCount];

        // 35% of orders target top 40 high-demand SKUs so repeat stock-outs occur naturally
        int targetIndex = 0;
        if ((std::rand() % 100) < 35) {
            targetIndex = std::rand() % 40;
        } else {
            targetIndex = std::rand() % PRODUCT_COUNT;
        }
        std::string sku = "SKU-" + std::to_string(1001 + targetIndex);

        // ~20% larger orders (35 to 90 units), ~80% normal orders (1 to 15 units)
        int qty = 0;
        if ((std::rand() % 100) < 20) {
            qty = 35 + (std::rand() % 56);
        } else {
            qty = 1 + (std::rand() % 15);
        }

        ordFile << i << "|" << customer << "|" << sku << "|" << qty << "|PENDING\n";
    }
    ordFile.close();

    std::cout << "Generated " << PRODUCT_COUNT << " products in data/products.txt\n";
    std::cout << "Generated " << ORDER_COUNT << " orders in data/orders.txt\n";
    return 0;
}
