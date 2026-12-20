#include "AVLTree.h"
#include "Utils.h"
#include <iostream>

AVLTree::AVLTree(bool ownsProducts)
    : root(nullptr), nodeCount(0), ownsProducts(ownsProducts) {}

AVLTree::~AVLTree() {
    clear();
}

void AVLTree::clear() {
    destroyTree(root);
    root = nullptr;
    nodeCount = 0;
}

void AVLTree::destroyTree(AVLNode* node) {
    if (node == nullptr) {
        return;
    }
    // Post-order traversal ensures children are deleted before the parent
    destroyTree(node->left);
    destroyTree(node->right);

    if (ownsProducts && node->data != nullptr) {
        delete node->data;
    }
    delete node;
}

int AVLTree::getNodeHeight(AVLNode* node) const {
    if (node == nullptr) {
        return 0;
    }
    return node->height;
}

int AVLTree::getBalanceFactor(AVLNode* node) const {
    if (node == nullptr) {
        return 0;
    }
    return getNodeHeight(node->left) - getNodeHeight(node->right);
}

int AVLTree::maxInt(int a, int b) const {
    return (a > b) ? a : b;
}

// Performs a right rotation to fix a Left-Heavy imbalance
AVLNode* AVLTree::rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    // Rotate pointers
    x->right = y;
    y->left = T2;

    // Update heights (y must be updated first since it is now below x)
    y->height = 1 + maxInt(getNodeHeight(y->left), getNodeHeight(y->right));
    x->height = 1 + maxInt(getNodeHeight(x->left), getNodeHeight(x->right));

    return x; // New subtree root
}

// Performs a left rotation to fix a Right-Heavy imbalance
AVLNode* AVLTree::leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    // Rotate pointers
    y->left = x;
    x->right = T2;

    // Update heights (x must be updated first since it is now below y)
    x->height = 1 + maxInt(getNodeHeight(x->left), getNodeHeight(x->right));
    y->height = 1 + maxInt(getNodeHeight(y->left), getNodeHeight(y->right));

    return y; // New subtree root
}

bool AVLTree::insert(Product* product) {
    if (product == nullptr) {
        return false;
    }
    bool inserted = false;
    root = insertNode(root, product, inserted);
    if (inserted) {
        nodeCount++;
    }
    return inserted;
}

AVLNode* AVLTree::insertNode(AVLNode* node, Product* product, bool& inserted) {
    // 1. Standard BST insertion
    if (node == nullptr) {
        inserted = true;
        return new AVLNode(product);
    }

    if (product->id < node->data->id) {
        node->left = insertNode(node->left, product, inserted);
    } else if (product->id > node->data->id) {
        node->right = insertNode(node->right, product, inserted);
    } else {
        // Duplicate Product IDs are not allowed
        inserted = false;
        return node;
    }

    // 2. Update height of this ancestor node
    node->height = 1 + maxInt(getNodeHeight(node->left), getNodeHeight(node->right));

    // 3. Check balance factor and rebalance if needed (4 cases)
    int balance = getBalanceFactor(node);

    // Left-Left Case
    if (balance > 1 && product->id < node->left->data->id) {
        return rightRotate(node);
    }

    // Right-Right Case
    if (balance < -1 && product->id > node->right->data->id) {
        return leftRotate(node);
    }

    // Left-Right Case
    if (balance > 1 && product->id > node->left->data->id) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right-Left Case
    if (balance < -1 && product->id < node->right->data->id) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

AVLNode* AVLTree::minValueNode(AVLNode* node) const {
    AVLNode* current = node;
    while (current != nullptr && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

bool AVLTree::remove(int productId) {
    bool removed = false;
    root = removeNode(root, productId, removed, true);
    if (removed) {
        nodeCount--;
    }
    return removed;
}

AVLNode* AVLTree::removeNode(AVLNode* node, int productId, bool& removed, bool deleteProduct) {
    // 1. Standard BST deletion
    if (node == nullptr) {
        return nullptr;
    }

    if (productId < node->data->id) {
        node->left = removeNode(node->left, productId, removed, deleteProduct);
    } else if (productId > node->data->id) {
        node->right = removeNode(node->right, productId, removed, deleteProduct);
    } else {
        // Found the node to delete
        removed = true;

        // Case A: Node has 0 or 1 child
        if (node->left == nullptr || node->right == nullptr) {
            AVLNode* child = (node->left != nullptr) ? node->left : node->right;
            if (deleteProduct && ownsProducts && node->data != nullptr) {
                delete node->data;
            }
            delete node;
            return child;
        }

        // Case B: Node has 2 children
        // Replace with in-order successor (smallest node in right subtree)
        AVLNode* successor = minValueNode(node->right);
        Product* oldProduct = node->data;
        node->data = successor->data;

        // Remove the successor node without deleting its Product* (now owned by 'node')
        bool dummyRemoved = false;
        node->right = removeNode(node->right, successor->data->id, dummyRemoved, false);

        if (deleteProduct && ownsProducts && oldProduct != nullptr) {
            delete oldProduct;
        }
    }

    // 2. Update height of the current node
    node->height = 1 + maxInt(getNodeHeight(node->left), getNodeHeight(node->right));

    // 3. Rebalance if this node became unbalanced
    int balance = getBalanceFactor(node);

    // Left-Left Case
    if (balance > 1 && getBalanceFactor(node->left) >= 0) {
        return rightRotate(node);
    }

    // Left-Right Case
    if (balance > 1 && getBalanceFactor(node->left) < 0) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right-Right Case
    if (balance < -1 && getBalanceFactor(node->right) <= 0) {
        return leftRotate(node);
    }

    // Right-Left Case
    if (balance < -1 && getBalanceFactor(node->right) > 0) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

Product* AVLTree::search(int productId) const {
    AVLNode* found = searchNode(root, productId);
    if (found != nullptr) {
        return found->data;
    }
    return nullptr;
}

AVLNode* AVLTree::searchNode(AVLNode* node, int productId) const {
    if (node == nullptr) {
        return nullptr;
    }
    if (productId == node->data->id) {
        return node;
    }
    if (productId < node->data->id) {
        return searchNode(node->left, productId);
    }
    return searchNode(node->right, productId);
}

void AVLTree::printInOrder() const {
    if (root == nullptr) {
        std::cout << "Inventory is empty.\n";
        return;
    }

    Utils::printSeparator('-', 72);
    std::cout << Utils::formatColumn("ID", 8)
              << Utils::formatColumn("SKU", 14)
              << Utils::formatColumn("Name", 26)
              << Utils::formatColumn("Price", 12, true)
              << Utils::formatColumn("Stock", 12, true) << "\n";
    Utils::printSeparator('-', 72);

    inOrderPrint(root);
    Utils::printSeparator('-', 72);
}

void AVLTree::inOrderPrint(AVLNode* node) const {
    if (node == nullptr) {
        return;
    }
    inOrderPrint(node->left);

    Product* p = node->data;
    std::cout << Utils::formatColumn(std::to_string(p->id), 8)
              << Utils::formatColumn(p->sku, 14)
              << Utils::formatColumn(p->name, 26)
              << Utils::formatColumn("$" + Utils::formatDouble(p->price, 2), 12, true)
              << Utils::formatColumn(std::to_string(p->stockQuantity), 12, true) << "\n";

    inOrderPrint(node->right);
}

void AVLTree::writeInOrder(std::ofstream& out) const {
    inOrderWrite(root, out);
}

void AVLTree::inOrderWrite(AVLNode* node, std::ofstream& out) const {
    if (node == nullptr) {
        return;
    }
    inOrderWrite(node->left, out);

    Product* p = node->data;
    out << p->id << "|"
        << p->sku << "|"
        << p->name << "|"
        << Utils::formatDouble(p->price, 2) << "|"
        << p->stockQuantity << "\n";

    inOrderWrite(node->right, out);
}

int AVLTree::getSize() const {
    return nodeCount;
}

int AVLTree::getHeight() const {
    return getNodeHeight(root);
}

bool AVLTree::isEmpty() const {
    return nodeCount == 0;
}
