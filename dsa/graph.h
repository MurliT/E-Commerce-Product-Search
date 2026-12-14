#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <string>

struct Edge {
    int targetId;
    double weight; // Similarity score
};

class ProductGraph {
private:
    // ProductID -> List of Edges
    std::unordered_map<int, std::vector<Edge>> adjList;

public:
    ProductGraph() = default;
    ~ProductGraph() = default;

    void addEdge(int u, int v, double weight);
    void buildGraphFromProducts(const std::vector<int>& productIds,
                                const std::unordered_map<int, std::pair<std::string, std::vector<std::string>>>& productMeta);
    
    std::vector<int> getRecommendationsBFS(int startProductId, int maxResults = 4);
    std::vector<int> getRecommendationsDFS(int startProductId, int maxResults = 4);
    void clear();
};

#endif // GRAPH_H
