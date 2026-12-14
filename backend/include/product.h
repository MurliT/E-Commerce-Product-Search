#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <vector>
#include "json.hpp"

using json = nlohmann::json;

struct Product {
    int id;
    std::string name;
    std::string description;
    std::string category;
    double price;
    double rating;
    int reviewCount;
    int popularity;
    std::vector<std::string> tags;
    std::string image;
    int stock;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Product, id, name, description, category, price, rating, reviewCount, popularity, tags, image, stock)
};

struct Review {
    int productId;
    std::string user;
    int rating;
    std::string comment;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Review, productId, user, rating, comment)
};

struct CartItem {
    int productId;
    int quantity;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CartItem, productId, quantity)
};

struct PerformanceMetrics {
    double trieAutocompleteUs;
    double invertedIndexSearchUs;
    double hashMapLookupUs;
    double bstPriceFilterUs;
    double compositeRankingUs;
    double heapTopKUs;
    double sortAlgorithmUs;
    double graphRecommendationUs;
    double totalPipelineUs;
    std::string sortMethod;
    size_t candidatesFound;

    json to_json() const {
        return json{
            {"trieAutocompleteUs", trieAutocompleteUs},
            {"invertedIndexSearchUs", invertedIndexSearchUs},
            {"hashMapLookupUs", hashMapLookupUs},
            {"bstPriceFilterUs", bstPriceFilterUs},
            {"compositeRankingUs", compositeRankingUs},
            {"heapTopKUs", heapTopKUs},
            {"sortAlgorithmUs", sortAlgorithmUs},
            {"graphRecommendationUs", graphRecommendationUs},
            {"totalPipelineUs", totalPipelineUs},
            {"sortMethod", sortMethod},
            {"candidatesFound", candidatesFound}
        };
    }
};

#endif // PRODUCT_H
