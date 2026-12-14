#include "kmeans.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <limits>
#include <map>
#include <numeric>
#include <unordered_set>

std::vector<double> KMeansModel::vectorize(const Product& product) const {
    double maxPrice = 1.0;
    double maxReviews = 1.0;
    for (const auto& item : products) {
        maxPrice = std::max(maxPrice, item.price);
        maxReviews = std::max(maxReviews, static_cast<double>(item.reviewCount));
    }

    std::vector<double> point{
        product.price / maxPrice,
        product.rating / 5.0,
        product.reviewCount / maxReviews,
        product.popularity / 100.0
    };
    for (const auto& category : categories) {
        point.push_back(product.category == category ? 1.0 : 0.0);
    }
    return point;
}

int KMeansModel::nearestCentroid(const std::vector<double>& point) const {
    int nearest = 0;
    double bestDistance = std::numeric_limits<double>::max();
    for (size_t i = 0; i < centroids.size(); ++i) {
        double distance = 0.0;
        for (size_t j = 0; j < point.size(); ++j) {
            double delta = point[j] - centroids[i][j];
            distance += delta * delta;
        }
        if (distance < bestDistance) {
            bestDistance = distance;
            nearest = static_cast<int>(i);
        }
    }
    return nearest;
}

void KMeansModel::fit(const std::vector<Product>& dataset, int clusterCount, int maxIterations) {
    products = dataset;
    features.clear();
    centroids.clear();
    assignments.clear();
    categories.clear();
    for (const auto& product : products) categories.push_back(product.category);
    std::sort(categories.begin(), categories.end());
    categories.erase(std::unique(categories.begin(), categories.end()), categories.end());
    for (const auto& product : products) features.push_back(vectorize(product));
    if (features.empty()) return;

    clusterCount = std::max(1, std::min(clusterCount, static_cast<int>(features.size())));
    centroids.assign(features.begin(), features.begin() + clusterCount);
    assignments.assign(features.size(), -1);
    for (int iteration = 0; iteration < maxIterations; ++iteration) {
        bool changed = false;
        for (size_t i = 0; i < features.size(); ++i) {
            int cluster = nearestCentroid(features[i]);
            if (assignments[i] != cluster) {
                assignments[i] = cluster;
                changed = true;
            }
        }
        std::vector<std::vector<double>> next(clusterCount, std::vector<double>(features[0].size(), 0.0));
        std::vector<int> counts(clusterCount, 0);
        for (size_t i = 0; i < features.size(); ++i) {
            int cluster = assignments[i];
            ++counts[cluster];
            for (size_t j = 0; j < features[i].size(); ++j) next[cluster][j] += features[i][j];
        }
        for (int cluster = 0; cluster < clusterCount; ++cluster) {
            if (counts[cluster] == 0) next[cluster] = centroids[cluster];
            else for (double& value : next[cluster]) value /= counts[cluster];
        }
        centroids = next;
        if (!changed) break;
    }
}

std::vector<ClusterInfo> KMeansModel::getClusters() const {
    std::vector<ClusterInfo> result(centroids.size());
    for (size_t i = 0; i < result.size(); ++i) result[i].id = static_cast<int>(i);
    for (size_t i = 0; i < products.size(); ++i) result[assignments[i]].productIds.push_back(products[i].id);
    for (auto& cluster : result) {
        std::map<std::string, int> counts;
        for (int id : cluster.productIds) {
            auto it = std::find_if(products.begin(), products.end(), [id](const Product& p) { return p.id == id; });
            if (it != products.end()) ++counts[it->category];
        }
        if (!counts.empty()) cluster.category = std::max_element(counts.begin(), counts.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; })->first;
    }
    return result;
}

int KMeansModel::getUserCluster(const std::vector<int>& productIds, const std::vector<std::string>& searchHistory) const {
    if (!isTrained()) return -1;
    std::vector<double> profile(features[0].size(), 0.0);
    int count = 0;
    std::unordered_set<int> ids(productIds.begin(), productIds.end());
    for (size_t i = 0; i < products.size(); ++i) {
        bool historyMatch = false;
        for (const auto& term : searchHistory) {
            std::string lowerName = products[i].name;
            std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            std::string lowerTerm = term;
            std::transform(lowerTerm.begin(), lowerTerm.end(), lowerTerm.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            if (!lowerTerm.empty() && lowerName.find(lowerTerm) != std::string::npos) historyMatch = true;
        }
        if (ids.count(products[i].id) || historyMatch) {
            for (size_t j = 0; j < profile.size(); ++j) profile[j] += features[i][j];
            ++count;
        }
    }
    if (count == 0) return 0;
    for (double& value : profile) value /= count;
    return nearestCentroid(profile);
}

std::vector<Product> KMeansModel::getPersonalizedProducts(const std::vector<int>& productIds,
                                                            const std::vector<std::string>& searchHistory,
                                                            int limit) const {
    std::vector<Product> result;
    if (!isTrained() || limit <= 0) return result;
    int cluster = getUserCluster(productIds, searchHistory);
    std::unordered_set<int> seen(productIds.begin(), productIds.end());
    for (size_t i = 0; i < products.size(); ++i) {
        if (assignments[i] == cluster && !seen.count(products[i].id)) result.push_back(products[i]);
    }
    std::sort(result.begin(), result.end(), [](const Product& a, const Product& b) { return a.popularity > b.popularity; });
    if (static_cast<int>(result.size()) > limit) result.resize(limit);
    return result;
}