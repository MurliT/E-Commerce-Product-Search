#ifndef KMEANS_H
#define KMEANS_H

#include "../backend/include/product.h"
#include <string>
#include <vector>

struct ClusterInfo {
    int id;
    std::vector<int> productIds;
    std::string category;
};

class KMeansModel {
private:
    std::vector<Product> products;
    std::vector<std::vector<double>> features;
    std::vector<std::vector<double>> centroids;
    std::vector<int> assignments;
    std::vector<std::string> categories;

    std::vector<double> vectorize(const Product& product) const;
    int nearestCentroid(const std::vector<double>& point) const;

public:
    void fit(const std::vector<Product>& dataset, int clusterCount = 3, int maxIterations = 50);
    bool isTrained() const { return !centroids.empty(); }
    std::vector<ClusterInfo> getClusters() const;
    int getUserCluster(const std::vector<int>& productIds, const std::vector<std::string>& searchHistory) const;
    std::vector<Product> getPersonalizedProducts(const std::vector<int>& productIds,
                                                  const std::vector<std::string>& searchHistory,
                                                  int limit) const;
};

#endif