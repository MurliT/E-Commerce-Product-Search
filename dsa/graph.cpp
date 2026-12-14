#include "graph.h"
#include <queue>
#include <stack>
#include <algorithm>

void ProductGraph::addEdge(int u, int v, double weight) {
    adjList[u].push_back({v, weight});
    adjList[v].push_back({u, weight});
}

void ProductGraph::clear() {
    adjList.clear();
}

void ProductGraph::buildGraphFromProducts(
    const std::vector<int>& productIds,
    const std::unordered_map<int, std::pair<std::string, std::vector<std::string>>>& productMeta) 
{
    clear();
    size_t n = productIds.size();
    for (size_t i = 0; i < n; ++i) {
        int idA = productIds[i];
        if (productMeta.find(idA) == productMeta.end()) continue;

        const auto& catA = productMeta.at(idA).first;
        const auto& tagsA = productMeta.at(idA).second;

        for (size_t j = i + 1; j < n; ++j) {
            int idB = productIds[j];
            if (productMeta.find(idB) == productMeta.end()) continue;

            const auto& catB = productMeta.at(idB).first;
            const auto& tagsB = productMeta.at(idB).second;

            double weight = 0.0;
            if (catA == catB) weight += 2.0;

            // Tag overlap
            std::unordered_set<std::string> setA(tagsA.begin(), tagsA.end());
            for (const auto& tag : tagsB) {
                if (setA.count(tag)) weight += 1.0;
            }

            if (weight > 0) {
                addEdge(idA, idB, weight);
            }
        }
    }
}

std::vector<int> ProductGraph::getRecommendationsBFS(int startProductId, int maxResults) {
    std::vector<int> recommendations;
    if (adjList.find(startProductId) == adjList.end()) return recommendations;

    std::unordered_set<int> visited;
    std::queue<int> q;

    visited.insert(startProductId);
    q.push(startProductId);

    while (!q.empty() && recommendations.size() < static_cast<size_t>(maxResults)) {
        int curr = q.front();
        q.pop();

        // Sort neighbors by weight descending
        std::vector<Edge> neighbors = adjList[curr];
        std::sort(neighbors.begin(), neighbors.end(), [](const Edge& a, const Edge& b) {
            return a.weight > b.weight;
        });

        for (const auto& edge : neighbors) {
            if (visited.find(edge.targetId) == visited.end()) {
                visited.insert(edge.targetId);
                recommendations.push_back(edge.targetId);
                q.push(edge.targetId);
                if (recommendations.size() >= static_cast<size_t>(maxResults)) break;
            }
        }
    }

    return recommendations;
}

std::vector<int> ProductGraph::getRecommendationsDFS(int startProductId, int maxResults) {
    std::vector<int> recommendations;
    if (adjList.find(startProductId) == adjList.end()) return recommendations;

    std::unordered_set<int> visited;
    std::stack<int> s;

    s.push(startProductId);

    while (!s.empty() && recommendations.size() < static_cast<size_t>(maxResults)) {
        int curr = s.top();
        s.pop();

        if (visited.find(curr) == visited.end()) {
            visited.insert(curr);
            if (curr != startProductId) {
                recommendations.push_back(curr);
            }

            for (const auto& edge : adjList[curr]) {
                if (visited.find(edge.targetId) == visited.end()) {
                    s.push(edge.targetId);
                }
            }
        }
    }

    return recommendations;
}
