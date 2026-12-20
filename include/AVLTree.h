#ifndef AVLTREE_H
#define AVLTREE_H

#include "Product.h"
#include <fstream>

// Node used inside the AVL Tree
struct AVLNode {
    Product* data;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(Product* product)
        : data(product), left(nullptr), right(nullptr), height(1) {}
};

// Self-balancing Binary Search Tree ordered by Product ID
class AVLTree {
private:
    AVLNode* root;
    int nodeCount;
    bool ownsProducts; // If true, destructor and remove() delete Product* memory

    // Helper functions for AVL balancing and recursion
    int getNodeHeight(AVLNode* node) const;
    int getBalanceFactor(AVLNode* node) const;
    int maxInt(int a, int b) const;

    AVLNode* rightRotate(AVLNode* y);
    AVLNode* leftRotate(AVLNode* x);

    AVLNode* insertNode(AVLNode* node, Product* product, bool& inserted);
    AVLNode* minValueNode(AVLNode* node) const;
    AVLNode* removeNode(AVLNode* node, int productId, bool& removed, bool deleteProduct);
    AVLNode* searchNode(AVLNode* node, int productId) const;

    void inOrderPrint(AVLNode* node) const;
    void inOrderWrite(AVLNode* node, std::ofstream& out) const;
    void destroyTree(AVLNode* node);

public:
    AVLTree(bool ownsProducts = true);
    ~AVLTree();

    // Prevent shallow copies that could cause double-delete errors
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    // Core operations
    bool insert(Product* product);
    bool remove(int productId);
    Product* search(int productId) const;
    void printInOrder() const;
    void writeInOrder(std::ofstream& out) const;
    void clear();

    // Utility getters
    int getSize() const;
    int getHeight() const;
    bool isEmpty() const;
};

#endif
