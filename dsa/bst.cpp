#include "bst.h"

PriceBST::PriceBST() : root(nullptr) {}

PriceBST::~PriceBST() {
    clear();
}

void PriceBST::clear() {
    delete root;
    root = nullptr;
}

BSTNode* PriceBST::insertHelper(BSTNode* node, double price, int productId) {
    if (!node) {
        return new BSTNode(price, productId);
    }

    if (price < node->price) {
        node->left = insertHelper(node->left, price, productId);
    } else if (price > node->price) {
        node->right = insertHelper(node->right, price, productId);
    } else {
        node->productIds.push_back(productId); // Duplicate price: attach ID to list
    }
    return node;
}

void PriceBST::insert(double price, int productId) {
    root = insertHelper(root, price, productId);
}

void PriceBST::rangeSearchHelper(BSTNode* node, double minPrice, double maxPrice, std::vector<int>& result) const {
    if (!node) return;

    // In-order traversal optimization for BST range query
    if (minPrice < node->price) {
        rangeSearchHelper(node->left, minPrice, maxPrice, result);
    }

    if (node->price >= minPrice && node->price <= maxPrice) {
        for (int id : node->productIds) {
            result.push_back(id);
        }
    }

    if (maxPrice > node->price) {
        rangeSearchHelper(node->right, minPrice, maxPrice, result);
    }
}

std::vector<int> PriceBST::getProductsInPriceRange(double minPrice, double maxPrice) const {
    std::vector<int> result;
    rangeSearchHelper(root, minPrice, maxPrice, result);
    return result;
}
