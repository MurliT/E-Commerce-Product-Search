#include "../include/dsa_engine.h"
#include <algorithm>
#include <cmath>

using std::chrono::high_resolution_clock;
using std::chrono::duration_cast;
using std::chrono::microseconds;

void DSAEngine::loadDataset(const std::vector<Product>& products) {
    allProducts = products;

    trie.clear();
    invertedIndex.clear();
    productMap.clear();
    priceBst.clear();

    std::vector<int> productIds;
    std::unordered_map<int, std::pair<std::string, std::vector<std::string>>> metaMap;

    for (const auto& p : products) {
        // 1. Insert into Custom HashMap
        productMap.put(p.id, p);

        // 2. Insert product tags and name words into Trie
        std::vector<std::string> words = invertedIndex.tokenize(p.name + " " + p.category);
        for (const auto& tag : p.tags) words.push_back(tag);
        for (const auto& w : words) {
            trie.insert(w, p.popularity);
        }

        // 3. Insert into Inverted Index
        std::string fullText = p.name + " " + p.description + " " + p.category;
        for (const auto& t : p.tags) fullText += " " + t;
        invertedIndex.addDocument(p.id, fullText);

        // 4. Insert into Price BST
        priceBst.insert(p.price, p.id);

        // Meta for Graph
        productIds.push_back(p.id);
        metaMap[p.id] = {p.category, p.tags};
    }

    // 5. Build Recommendation Graph
    recommendationGraph.buildGraphFromProducts(productIds, metaMap);
    kMeans.fit(products);
}

std::vector<std::string> DSAEngine::getAutocomplete(const std::string& prefix, double& timeUs) {
    auto start = high_resolution_clock::now();
    std::vector<std::string> result = trie.getAutocompleteSuggestions(prefix, 6);
    auto end = high_resolution_clock::now();
    timeUs = duration_cast<microseconds>(end - start).count();
    return result;
}

SearchResult DSAEngine::executeSearchPipeline(const SearchQuery& query) {
    SearchResult result;
    PerformanceMetrics& metrics = result.metrics;
    auto pipelineStart = high_resolution_clock::now();

    // Step 1: Inverted Index Keyword Lookup
    auto startStep = high_resolution_clock::now();
    std::unordered_map<int, double> relevanceMap;
    bool hasKeyword = !query.query.empty();
    if (hasKeyword) {
        relevanceMap = invertedIndex.search(query.query);
    }
    auto endStep = high_resolution_clock::now();
    metrics.invertedIndexSearchUs = duration_cast<microseconds>(endStep - startStep).count();

    // Step 2: BST Price Range Query
    startStep = high_resolution_clock::now();
    std::vector<int> bstMatchedIds = priceBst.getProductsInPriceRange(query.minPrice, query.maxPrice);
    std::unordered_set<int> bstSet(bstMatchedIds.begin(), bstMatchedIds.end());
    endStep = high_resolution_clock::now();
    metrics.bstPriceFilterUs = duration_cast<microseconds>(endStep - startStep).count();

    // Step 3 & 4: HashMap Retrieval + Category / Rating Filtering + Composite Ranking
    startStep = high_resolution_clock::now();
    struct Candidate {
        Product product;
        double compositeScore;
    };
    std::vector<Candidate> candidates;

    // Fast O(1) HashMap lookup for candidate items
    auto lookupStart = high_resolution_clock::now();
    for (const auto& p : allProducts) {
        // If keyword exists, must be in relevance map
        if (hasKeyword && relevanceMap.find(p.id) == relevanceMap.end()) {
            continue;
        }

        // Must match BST price filter
        if (bstSet.find(p.id) == bstSet.end()) {
            continue;
        }

        // Must match Category filter
        if (!query.category.empty() && query.category != "All" && p.category != query.category) {
            continue;
        }

        // Must match Rating filter
        if (p.rating < query.minRating) {
            continue;
        }

        Product prod;
        if (productMap.get(p.id, prod)) {
            double relScore = hasKeyword ? relevanceMap[p.id] : 1.0;
            RankingFactors factors{
                relScore,
                prod.rating,
                prod.popularity,
                prod.price,
                query.minPrice,
                query.maxPrice
            };
            double composite = RankingEngine::calculateCompositeScore(factors);
            candidates.push_back({prod, composite});
        }
    }
    auto lookupEnd = high_resolution_clock::now();
    metrics.hashMapLookupUs = duration_cast<microseconds>(lookupEnd - lookupStart).count();
    endStep = high_resolution_clock::now();
    metrics.compositeRankingUs = duration_cast<microseconds>(endStep - lookupStart).count();

    metrics.candidatesFound = candidates.size();

    // Step 5: Sorting / Top-K Extraction
    startStep = high_resolution_clock::now();
    if (query.sortBy == "relevance") {
        metrics.sortMethod = "MergeSort (Composite Rank)";
        Sorter<Candidate>::mergeSort(candidates, [](const Candidate& a, const Candidate& b) {
            if (std::abs(a.compositeScore - b.compositeScore) > 1e-6) {
                return a.compositeScore > b.compositeScore;
            }
            return a.product.id < b.product.id;
        });
    } else if (query.sortBy == "price_asc") {
        metrics.sortMethod = "QuickSort (Price Low-High)";
        Sorter<Candidate>::quickSort(candidates, [](const Candidate& a, const Candidate& b) {
            if (std::abs(a.product.price - b.product.price) > 1e-6) {
                return a.product.price < b.product.price;
            }
            return a.product.id < b.product.id;
        });
    } else if (query.sortBy == "price_desc") {
        metrics.sortMethod = "QuickSort (Price High-Low)";
        Sorter<Candidate>::quickSort(candidates, [](const Candidate& a, const Candidate& b) {
            if (std::abs(a.product.price - b.product.price) > 1e-6) {
                return a.product.price > b.product.price;
            }
            return a.product.id < b.product.id;
        });
    } else if (query.sortBy == "rating") {
        metrics.sortMethod = "MergeSort (Rating)";
        Sorter<Candidate>::mergeSort(candidates, [](const Candidate& a, const Candidate& b) {
            if (std::abs(a.product.rating - b.product.rating) > 1e-6) {
                return a.product.rating > b.product.rating;
            }
            return a.product.reviewCount > b.product.reviewCount;
        });
    } else if (query.sortBy == "popularity") {
        metrics.sortMethod = "MaxHeap Top-K (Popularity)";
        MaxHeap heap;
        for (const auto& c : candidates) {
            heap.push(c.product.id, c.product.popularity);
        }
        std::vector<HeapItem> topItems = heap.extractTopK(static_cast<int>(candidates.size()));
        std::vector<Candidate> sortedCandidates;
        for (const auto& item : topItems) {
            Product p;
            if (productMap.get(item.productId, p)) {
                sortedCandidates.push_back({p, item.score});
            }
        }
        candidates = sortedCandidates;
    }
    endStep = high_resolution_clock::now();
    metrics.sortAlgorithmUs = duration_cast<microseconds>(endStep - startStep).count();

    // Step 6: Pagination
    result.totalCount = static_cast<int>(candidates.size());
    result.pageSize = query.pageSize > 0 ? query.pageSize : 6;
    result.totalPages = (result.totalCount + result.pageSize - 1) / result.pageSize;
    result.page = std::min(std::max(1, query.page), std::max(1, result.totalPages));

    int startIndex = (result.page - 1) * result.pageSize;
    for (int i = startIndex; i < startIndex + result.pageSize && i < result.totalCount; ++i) {
        result.products.push_back(candidates[i].product);
    }

    auto pipelineEnd = high_resolution_clock::now();
    metrics.totalPipelineUs = duration_cast<microseconds>(pipelineEnd - pipelineStart).count();

    return result;
}

std::vector<Product> DSAEngine::getTopKProducts(int k, double& timeUs) {
    auto start = high_resolution_clock::now();
    MaxHeap heap;
    for (const auto& p : allProducts) {
        RankingFactors factors{1.0, p.rating, p.popularity, p.price, 0.0, 10000.0};
        double score = RankingEngine::calculateCompositeScore(factors);
        heap.push(p.id, score);
    }

    std::vector<HeapItem> topItems = heap.extractTopK(k);
    std::vector<Product> topProducts;
    for (const auto& item : topItems) {
        Product p;
        if (productMap.get(item.productId, p)) {
            topProducts.push_back(p);
        }
    }
    auto end = high_resolution_clock::now();
    timeUs = duration_cast<microseconds>(end - start).count();
    return topProducts;
}

std::vector<Product> DSAEngine::getTrendingProducts(int count, double& timeUs) {
    auto start = high_resolution_clock::now();
    MaxHeap heap;
    for (const auto& p : allProducts) {
        // Trending score combines popularity + reviewCount
        double trendScore = (p.popularity * 0.7) + (p.reviewCount * 0.3);
        heap.push(p.id, trendScore);
    }

    std::vector<HeapItem> topItems = heap.extractTopK(count);
    std::vector<Product> trending;
    for (const auto& item : topItems) {
        Product p;
        if (productMap.get(item.productId, p)) {
            trending.push_back(p);
        }
    }
    auto end = high_resolution_clock::now();
    timeUs = duration_cast<microseconds>(end - start).count();
    return trending;
}

std::vector<Product> DSAEngine::getRecommendations(int productId, int limit, double& timeUs) {
    auto start = high_resolution_clock::now();
    std::vector<int> recIds = recommendationGraph.getRecommendationsBFS(productId, limit);
    std::vector<Product> recProducts;
    for (int id : recIds) {
        Product p;
        if (productMap.get(id, p)) {
            recProducts.push_back(p);
        }
    }
    auto end = high_resolution_clock::now();
    timeUs = duration_cast<microseconds>(end - start).count();
    return recProducts;
}

bool DSAEngine::getProductById(int id, Product& outProduct) const {
    return productMap.get(id, outProduct);
}

int DSAEngine::getUserCluster(const std::vector<int>& productIds, const std::vector<std::string>& searchHistory) const {
    return kMeans.getUserCluster(productIds, searchHistory);
}

std::vector<Product> DSAEngine::getPersonalizedProducts(const std::vector<int>& productIds,
                                                         const std::vector<std::string>& searchHistory,
                                                         int limit) const {
    return kMeans.getPersonalizedProducts(productIds, searchHistory, limit);
}
