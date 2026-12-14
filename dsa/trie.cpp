#include "trie.h"
#include <algorithm>
#include <cctype>

TrieNode::~TrieNode() {
    for (auto& pair : children) {
        delete pair.second;
    }
}

Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    delete root;
}

void Trie::clear() {
    delete root;
    root = new TrieNode();
}

void Trie::insert(const std::string& word, int frequency) {
    if (word.empty()) return;
    
    TrieNode* curr = root;
    for (char c : word) {
        char lowerC = std::tolower(static_cast<unsigned char>(c));
        if (curr->children.find(lowerC) == curr->children.end()) {
            curr->children[lowerC] = new TrieNode();
        }
        curr = curr->children[lowerC];
    }
    curr->isEndOfWord = true;
    curr->frequency += frequency;
    curr->fullWord = word;
}

void Trie::collectWords(TrieNode* node, std::vector<std::pair<std::string, int>>& results) {
    if (!node) return;
    
    if (node->isEndOfWord) {
        results.push_back({node->fullWord, node->frequency});
    }
    
    for (auto& pair : node->children) {
        collectWords(pair.second, results);
    }
}

std::vector<std::string> Trie::getAutocompleteSuggestions(const std::string& prefix, int limit) {
    std::vector<std::string> suggestions;
    if (prefix.empty()) return suggestions;

    TrieNode* curr = root;
    for (char c : prefix) {
        char lowerC = std::tolower(static_cast<unsigned char>(c));
        if (curr->children.find(lowerC) == curr->children.end()) {
            return suggestions; // Prefix not found
        }
        curr = curr->children[lowerC];
    }

    std::vector<std::pair<std::string, int>> wordFreqPairs;
    collectWords(curr, wordFreqPairs);

    // Sort suggestions by frequency descending
    std::sort(wordFreqPairs.begin(), wordFreqPairs.end(),
              [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                  return a.second > b.second;
              });

    for (size_t i = 0; i < wordFreqPairs.size() && i < static_cast<size_t>(limit); ++i) {
        suggestions.push_back(wordFreqPairs[i].first);
    }

    return suggestions;
}
