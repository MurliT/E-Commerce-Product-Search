#ifndef RANKING_H
#define RANKING_H

#include <vector>
#include <cmath>
#include <algorithm>

struct RankingFactors {
    double relevanceScore; // From Inverted Index
    double rating;         // 0.0 - 5.0
    int popularity;        // 0 - 100
    double price;          // Price in $
    double targetMinPrice; // User filter min
    double targetMaxPrice; // User filter max
};

class RankingEngine {
public:
    static double calculateCompositeScore(const RankingFactors& factors) {
        // 1. Normalized Relevance (assumed input 0 to ~10, mapped via sigmoid/min-max)
        double normRelevance = factors.relevanceScore > 0 ? (factors.relevanceScore / (factors.relevanceScore + 2.0)) : 0.0;

        // 2. Normalized Rating (0.0 - 1.0)
        double normRating = factors.rating / 5.0;

        // 3. Normalized Popularity (0.0 - 1.0)
        double normPopularity = factors.popularity / 100.0;

        // 4. Price Alignment Score (higher score if close to middle of user's price preference)
        double normPriceMatch = 1.0;
        if (factors.targetMaxPrice > factors.targetMinPrice && factors.targetMaxPrice > 0) {
            double priceMid = (factors.targetMinPrice + factors.targetMaxPrice) / 2.0;
            double diff = std::abs(factors.price - priceMid);
            double maxDiff = (factors.targetMaxPrice - factors.targetMinPrice) / 2.0;
            if (maxDiff > 0) {
                normPriceMatch = std::max(0.0, 1.0 - (diff / maxDiff));
            }
        }

        // Weighted composite formula:
        // Relevance: 45%, Rating: 25%, Popularity: 20%, Price Alignment: 10%
        double finalScore = (0.45 * normRelevance) + 
                            (0.25 * normRating) + 
                            (0.20 * normPopularity) + 
                            (0.10 * normPriceMatch);

        return finalScore;
    }
};

#endif // RANKING_H
