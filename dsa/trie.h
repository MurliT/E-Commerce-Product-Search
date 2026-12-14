#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <unordered_map>

struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEndOfWord;
    int frequency;
    std::string fullWord;

    TrieNode() : isEndOfWord(false), frequency(0) {}
    ~TrieNode();
};

class Trie {
private:
    TrieNode* root;
    void collectWords(TrieNode* node, std::vector<std::pair<std::string, int>>& results);

public:
    Trie();
    ~Trie();

    void insert(const std::string& word, int frequency = 1);
    std::vector<std::string> getAutocompleteSuggestions(const std::string& prefix, int limit = 5);
    void clear();
};

#endif // TRIE_H
