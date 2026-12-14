#include "../include/product.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>

class StorageManager {
public:
    static std::vector<Product> loadProducts(const std::string& filepath) {
        std::vector<Product> products;
        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "[StorageManager] Could not open " << filepath << std::endl;
            return products;
        }
        try {
            json j;
            file >> j;
            products = j.get<std::vector<Product>>();
        } catch (const std::exception& e) {
            std::cerr << "[StorageManager] JSON parse error in products: " << e.what() << std::endl;
        }
        return products;
    }

    static std::vector<Review> loadReviews(const std::string& filepath) {
        std::vector<Review> reviews;
        std::ifstream file(filepath);
        if (!file.is_open()) return reviews;
        try {
            json j;
            file >> j;
            reviews = j.get<std::vector<Review>>();
        } catch (...) {}
        return reviews;
    }

    static std::vector<CartItem> loadCart(const std::string& filepath) {
        std::vector<CartItem> cart;
        std::ifstream file(filepath);
        if (!file.is_open()) return cart;
        try {
            json j;
            file >> j;
            cart = j.get<std::vector<CartItem>>();
        } catch (...) {}
        return cart;
    }

    static bool saveCart(const std::string& filepath, const std::vector<CartItem>& cart) {
        std::ofstream file(filepath);
        if (!file.is_open()) return false;
        json j = cart;
        file << j.dump(2);
        return true;
    }

    static std::vector<int> loadWishlist(const std::string& filepath) {
        std::vector<int> wishlist;
        std::ifstream file(filepath);
        if (!file.is_open()) return wishlist;
        try {
            json j;
            file >> j;
            wishlist = j.get<std::vector<int>>();
        } catch (...) {}
        return wishlist;
    }

    static bool saveWishlist(const std::string& filepath, const std::vector<int>& wishlist) {
        std::ofstream file(filepath);
        if (!file.is_open()) return false;
        json j = wishlist;
        file << j.dump(2);
        return true;
    }

    static std::vector<std::string> loadSearchHistory(const std::string& filepath) {
        std::vector<std::string> history;
        std::ifstream file(filepath);
        if (!file.is_open()) return history;
        try {
            json j;
            file >> j;
            history = j.get<std::vector<std::string>>();
        } catch (...) {}
        return history;
    }

    static bool saveSearchHistory(const std::string& filepath, const std::vector<std::string>& history) {
        std::ofstream file(filepath);
        if (!file.is_open()) return false;
        json j = history;
        file << j.dump(2);
        return true;
    }
};
