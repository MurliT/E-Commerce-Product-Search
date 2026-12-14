#ifndef BST_H
#define BST_H

#include <vector>

struct BSTNode {
    double price;
    std::vector<int> productIds;
    BSTNode* left;
    BSTNode* right;

    BSTNode(double p, int id) : price(p), left(nullptr), right(nullptr) {
        productIds.push_back(id);
    }
    ~BSTNode() {
        delete left;
        delete right;
    }
};

class PriceBST {
private:
    BSTNode* root;

    BSTNode* insertHelper(BSTNode* node, double price, int productId);
    void rangeSearchHelper(BSTNode* node, double minPrice, double maxPrice, std::vector<int>& result) const;
    void destroyTree(BSTNode* node);

public:
    PriceBST();
    ~PriceBST();

    void insert(double price, int productId);
    std::vector<int> getProductsInPriceRange(double minPrice, double maxPrice) const;
    void clear();
};

#endif // BST_H
