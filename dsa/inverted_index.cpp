#include "inverted_index.h"
#include <sstream>
#include <cctype>
#include <algorithm>
#include <cmath>

std::string InvertedIndex::sanitizeToken(const std::string& token) {
    std::string clean = "";
    for (char c : token) {
        if (std::isalnum(static_cast<unsigned char>(c))) {
            clean += std::tolower(static_cast<unsigned char>(c));
        }
    }
    return clean;
}

std::vector<std::string> InvertedIndex::tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::stringstream ss(text);
    std::string word;
    while (ss >> word) {
        std::string clean = sanitizeToken(word);
        if (!clean.empty() && clean.length() > 1) { // Ignore single char noise
            tokens.push_back(clean);
        }
    }
    return tokens;
}

void InvertedIndex::addDocument(int productId, const std::string& text) {
    std::vector<std::string> tokens = tokenize(text);
    std::unordered_map<std::string, int> freqMap;
    for (const auto& token : tokens) {
        freqMap[token]++;
    }

    for (const auto& pair : freqMap) {
        index[pair.first].push_back({productId, pair.second});
    }
}

std::unordered_map<int, double> InvertedIndex::search(const std::string& query) {
    std::vector<std::string> queryTokens = tokenize(query);
    std::unordered_map<int, double> productScores;

    if (queryTokens.empty()) return productScores;

    for (const auto& token : queryTokens) {
        if (index.find(token) != index.end()) {
            const auto& postings = index[token];
            // TF score weight
            for (const auto& posting : postings) {
                // Simple TF weighting: 1 + log(tf)
                double tfScore = 1.0 + std::log(posting.termFrequency);
                productScores[posting.productId] += tfScore;
            }
        }
    }

    return productScores;
}

void InvertedIndex::clear() {
    index.clear();
}
