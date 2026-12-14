#include "../include/httplib.h"
#include "../include/json.hpp"
#include "../include/product.h"
#include "../include/dsa_engine.h"
#include "storage_manager.cpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using json = nlohmann::json;

// Paths relative to project root
const std::string PRODUCTS_PATH = "data/products.json";
const std::string REVIEWS_PATH = "data/reviews.json";
const std::string CART_PATH = "data/cart.json";
const std::string WISHLIST_PATH = "data/wishlist.json";
const std::string HISTORY_PATH = "data/search_history.json";

int main() {
    std::cout << "==========================================================" << std::endl;
    std::cout << "  E-Commerce Product Search & Ranking Backend (C++ REST)  " << std::endl;
    std::cout << "==========================================================" << std::endl;

    DSAEngine dsaEngine;

    // Load initial datasets
    std::vector<Product> products = StorageManager::loadProducts(PRODUCTS_PATH);
    std::vector<Review> reviews = StorageManager::loadReviews(REVIEWS_PATH);
    std::vector<CartItem> cart = StorageManager::loadCart(CART_PATH);
    std::vector<int> wishlist = StorageManager::loadWishlist(WISHLIST_PATH);
    std::vector<std::string> searchHistory = StorageManager::loadSearchHistory(HISTORY_PATH);

    std::cout << "[Backend] Loaded " << products.size() << " products." << std::endl;
    dsaEngine.loadDataset(products);

    httplib::Server svr;

    // CORS Headers middleware
    svr.set_post_routing_handler([](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
    });

    // OPTIONS handler for CORS pre-flight
    svr.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
        res.status = 200;
    });

    // 1. Static Assets Server
    svr.set_mount_point("/", "./frontend");
    svr.set_mount_point("/images", "./images");

    // 2. Autocomplete Endpoint (Trie)
    svr.Get("/api/autocomplete", [&](const httplib::Request& req, httplib::Response& res) {
        std::string query = req.get_param_value("q");
        double timeUs = 0.0;
        std::vector<std::string> suggestions = dsaEngine.getAutocomplete(query, timeUs);

        json j = {
            {"query", query},
            {"suggestions", suggestions},
            {"executionTimeUs", timeUs}
        };
        res.set_content(j.dump(), "application/json");
    });

    // 3. Search Endpoint (Pipeline: Inverted Index, BST, HashMap, Composite Rank, Sorter)
    svr.Get("/api/search", [&](const httplib::Request& req, httplib::Response& res) {
        SearchQuery sq;
        sq.query = req.get_param_value("q");
        sq.category = req.get_param_value("category");
        
        if (req.has_param("min_price")) {
            try { sq.minPrice = std::stod(req.get_param_value("min_price")); } catch(...) {}
        }
        if (req.has_param("max_price")) {
            try { sq.maxPrice = std::stod(req.get_param_value("max_price")); } catch(...) {}
        }
        if (req.has_param("min_rating")) {
            try { sq.minRating = std::stod(req.get_param_value("min_rating")); } catch(...) {}
        }
        if (req.has_param("sort")) {
            sq.sortBy = req.get_param_value("sort");
        }
        if (req.has_param("page")) {
            try { sq.page = std::stoi(req.get_param_value("page")); } catch(...) {}
        }

        SearchResult result = dsaEngine.executeSearchPipeline(sq);

        json jProducts = json::array();
        for (const auto& p : result.products) {
            json item = p;
            jProducts.push_back(item);
        }

        json response = {
            {"products", jProducts},
            {"totalCount", result.totalCount},
            {"page", result.page},
            {"pageSize", result.pageSize},
            {"totalPages", result.totalPages},
            {"metrics", result.metrics.to_json()}
        };

        res.set_content(response.dump(), "application/json");
    });

    // 4. Top-K Products Endpoint (MaxHeap)
    svr.Get("/api/top-k", [&](const httplib::Request& req, httplib::Response& res) {
        int k = 6;
        if (req.has_param("k")) {
            try { k = std::stoi(req.get_param_value("k")); } catch(...) {}
        }

        double timeUs = 0.0;
        std::vector<Product> topK = dsaEngine.getTopKProducts(k, timeUs);

        json jList = topK;
        json response = {
            {"products", jList},
            {"executionTimeUs", timeUs}
        };

        res.set_content(response.dump(), "application/json");
    });

    // 5. Trending Products Endpoint (MaxHeap)
    svr.Get("/api/trending", [&](const httplib::Request& req, httplib::Response& res) {
        int count = 5;
        double timeUs = 0.0;
        std::vector<Product> trending = dsaEngine.getTrendingProducts(count, timeUs);

        json response = {
            {"products", trending},
            {"executionTimeUs", timeUs}
        };

        res.set_content(response.dump(), "application/json");
    });

    // 6. Similar Recommendations Endpoint (Graph BFS)
    svr.Get("/api/recommendations", [&](const httplib::Request& req, httplib::Response& res) {
        int productId = 1;
        if (req.has_param("id")) {
            try { productId = std::stoi(req.get_param_value("id")); } catch(...) {}
        }

        double timeUs = 0.0;
        std::vector<Product> recs = dsaEngine.getRecommendations(productId, 4, timeUs);

        json response = {
            {"productId", productId},
            {"recommendations", recs},
            {"executionTimeUs", timeUs}
        };

        res.set_content(response.dump(), "application/json");
    });

    // 7. K-Means product and user clustering endpoints
    svr.Get("/api/clusters", [&](const httplib::Request&, httplib::Response& res) {
        json clusters = json::array();
        for (const auto& cluster : dsaEngine.getProductClusters()) {
            clusters.push_back({{"id", cluster.id}, {"category", cluster.category}, {"productIds", cluster.productIds}});
        }
        res.set_content(json{{"clusters", clusters}}.dump(), "application/json");
    });

    svr.Get("/api/personalized", [&](const httplib::Request&, httplib::Response& res) {
        double timeUs = 0.0;
        auto start = std::chrono::high_resolution_clock::now();
        std::vector<int> activityIds = wishlist;
        for (const auto& item : cart) activityIds.push_back(item.productId);
        std::vector<Product> products = dsaEngine.getPersonalizedProducts(activityIds, searchHistory, 6);
        auto end = std::chrono::high_resolution_clock::now();
        timeUs = std::chrono::duration<double, std::micro>(end - start).count();
        res.set_content(json{{"userCluster", dsaEngine.getUserCluster(activityIds, searchHistory)},
                             {"products", products}, {"executionTimeUs", timeUs}}.dump(), "application/json");
    });

    // 8. Cart Endpoints (HashMap backend)
    svr.Get("/api/cart", [&](const httplib::Request&, httplib::Response& res) {
        json jCart = json::array();
        double totalAmount = 0.0;

        for (const auto& item : cart) {
            Product p;
            if (dsaEngine.getProductById(item.productId, p)) {
                json ci = {
                    {"product", p},
                    {"quantity", item.quantity},
                    {"itemTotal", p.price * item.quantity}
                };
                jCart.push_back(ci);
                totalAmount += p.price * item.quantity;
            }
        }

        json response = {
            {"items", jCart},
            {"totalAmount", totalAmount},
            {"itemCount", cart.size()}
        };

        res.set_content(response.dump(), "application/json");
    });

    svr.Post("/api/cart/add", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            json body = json::parse(req.body);
            int productId = body.value("productId", 0);
            int qty = body.value("quantity", 1);

            bool found = false;
            for (auto& item : cart) {
                if (item.productId == productId) {
                    item.quantity += qty;
                    found = true;
                    break;
                }
            }
            if (!found) {
                cart.push_back({productId, qty});
            }

            StorageManager::saveCart(CART_PATH, cart);
            res.set_content(json{{"success", true}}.dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });

    svr.Post("/api/cart/update", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            json body = json::parse(req.body);
            int productId = body.value("productId", 0);
            int qty = body.value("quantity", 1);

            for (auto it = cart.begin(); it != cart.end(); ++it) {
                if (it->productId == productId) {
                    if (qty <= 0) {
                        cart.erase(it);
                    } else {
                        it->quantity = qty;
                    }
                    break;
                }
            }

            StorageManager::saveCart(CART_PATH, cart);
            res.set_content(json{{"success", true}}.dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });

    svr.Post("/api/cart/remove", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            json body = json::parse(req.body);
            int productId = body.value("productId", 0);

            cart.erase(std::remove_if(cart.begin(), cart.end(), [productId](const CartItem& item) {
                return item.productId == productId;
            }), cart.end());

            StorageManager::saveCart(CART_PATH, cart);
            res.set_content(json{{"success", true}}.dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });

    // 8. Wishlist Endpoints (HashMap)
    svr.Get("/api/wishlist", [&](const httplib::Request&, httplib::Response& res) {
        json jWishlist = json::array();
        for (int id : wishlist) {
            Product p;
            if (dsaEngine.getProductById(id, p)) {
                jWishlist.push_back(p);
            }
        }
        json response = {
            {"products", jWishlist},
            {"wishlistIds", wishlist}
        };
        res.set_content(response.dump(), "application/json");
    });

    svr.Post("/api/wishlist/toggle", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            json body = json::parse(req.body);
            int productId = body.value("productId", 0);

            auto it = std::find(wishlist.begin(), wishlist.end(), productId);
            bool isWishlisted = false;

            if (it != wishlist.end()) {
                wishlist.erase(it);
                isWishlisted = false;
            } else {
                wishlist.push_back(productId);
                isWishlisted = true;
            }

            StorageManager::saveWishlist(WISHLIST_PATH, wishlist);
            res.set_content(json{{"success", true}, {"isWishlisted", isWishlisted}}.dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });

    // 9. Search History Endpoints
    svr.Get("/api/history", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(json{{"history", searchHistory}}.dump(), "application/json");
    });

    svr.Post("/api/history/add", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            json body = json::parse(req.body);
            std::string q = body.value("query", "");
            if (!q.empty()) {
                // Remove duplicate if exists
                searchHistory.erase(std::remove(searchHistory.begin(), searchHistory.end(), q), searchHistory.end());
                searchHistory.insert(searchHistory.begin(), q); // Add to top
                if (searchHistory.size() > 10) searchHistory.pop_back();

                StorageManager::saveSearchHistory(HISTORY_PATH, searchHistory);
            }
            res.set_content(json{{"success", true}}.dump(), "application/json");
        } catch (...) {
            res.status = 400;
        }
    });

    svr.Delete("/api/history", [&](const httplib::Request&, httplib::Response& res) {
        searchHistory.clear();
        StorageManager::saveSearchHistory(HISTORY_PATH, searchHistory);
        res.set_content(json{{"success", true}}.dump(), "application/json");
    });

    // 10. Product Categories Endpoint
    svr.Get("/api/categories", [&](const httplib::Request&, httplib::Response& res) {
        std::set<std::string> cats;
        for (const auto& p : products) {
            cats.insert(p.category);
        }
        std::vector<std::string> catList = {"All"};
        for (const auto& c : cats) {
            catList.push_back(c);
        }
        res.set_content(json{{"categories", catList}}.dump(), "application/json");
    });

    std::cout << "[Backend] Server listening on http://localhost:8080" << std::endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}
