#ifndef DSA_ENGINE_H
#define DSA_ENGINE_H

#include "product.h"
#include "../../dsa/trie.h"
#include "../../dsa/inverted_index.h"
#include "../../dsa/hash_map.h"
#include "../../dsa/bst.h"
#include "../../dsa/heap.h"
#include "../../dsa/graph.h"
#include "../../dsa/sorter.h"
#include "../../dsa/ranking.h"
#include "../../dsa/kmeans.h"
#include <chrono>

struct SearchQuery {
    std::string query;
    std::string category;
    double minPrice = 0.0;
    double maxPrice = 10000.0;
    double minRating = 0.0;
    std::string sortBy = "relevance"; // relevance, price_asc, price_desc, rating, popularity
    int page = 1;
    int pageSize = 6;
};

struct SearchResult {
    std::vector<Product> products;
    int totalCount;
    int page;
    int pageSize;
    int totalPages;
    PerformanceMetrics metrics;
};

class DSAEngine {
private:
    Trie trie;
    InvertedIndex invertedIndex;
    CustomHashMap<int, Product> productMap;
    PriceBST priceBst;
    ProductGraph recommendationGraph;
    KMeansModel kMeans;
    std::vector<Product> allProducts;

public:
    DSAEngine() = default;
    ~DSAEngine() = default;

    void loadDataset(const std::vector<Product>& products);

    std::vector<std::string> getAutocomplete(const std::string& prefix, double& timeUs);
    SearchResult executeSearchPipeline(const SearchQuery& query);
    std::vector<Product> getTopKProducts(int k, double& timeUs);
    std::vector<Product> getTrendingProducts(int count, double& timeUs);
    std::vector<Product> getRecommendations(int productId, int limit, double& timeUs);
    std::vector<ClusterInfo> getProductClusters() const { return kMeans.getClusters(); }
    int getUserCluster(const std::vector<int>& productIds, const std::vector<std::string>& searchHistory) const;
    std::vector<Product> getPersonalizedProducts(const std::vector<int>& productIds,
                                                  const std::vector<std::string>& searchHistory,
                                                  int limit) const;
    
    bool getProductById(int id, Product& outProduct) const;
    const std::vector<Product>& getAllProducts() const { return allProducts; }
};

#endif // DSA_ENGINE_H
