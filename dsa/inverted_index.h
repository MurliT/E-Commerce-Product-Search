#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

struct Posting {
    int productId;
    int termFrequency;
};

class InvertedIndex {
private:
    // Term -> list of Postings
    std::unordered_map<std::string, std::vector<Posting>> index;
    std::string sanitizeToken(const std::string& token);

public:
    InvertedIndex() = default;
    ~InvertedIndex() = default;

    std::vector<std::string> tokenize(const std::string& text);
    void addDocument(int productId, const std::string& text);
    std::unordered_map<int, double> search(const std::string& query);
    void clear();
};

#endif // INVERTED_INDEX_H
