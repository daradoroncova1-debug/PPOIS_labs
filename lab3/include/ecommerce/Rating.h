#ifndef ECOMMERCE_RATING_H
#define ECOMMERCE_RATING_H

#include <ctime>
#include <string>
#include <vector>


namespace ecommerce {

// Класс Rating
class Rating {
public:
    Rating() = default;
    virtual ~Rating() = default;
    void update(int newScore);
    double getAverage() const;
    std::string describe() const;
    const std::string& getProductId() const { return productId_; }
    std::string& getProductId() { return productId_; }
    void setProductId(const std::string& v) { productId_ = v; }
    const double& getAverageScore() const { return averageScore_; }
    double& getAverageScore() { return averageScore_; }
    void setAverageScore(const double& v) { averageScore_ = v; }
    const long long& getTotalVotes() const { return totalVotes_; }
    long long& getTotalVotes() { return totalVotes_; }
    void setTotalVotes(const long long& v) { totalVotes_ = v; }
    const std::vector<int>& getDistribution() const { return distribution_; }
    std::vector<int>& getDistribution() { return distribution_; }
    void setDistribution(const std::vector<int>& v) { distribution_ = v; }
    const long long& getLastUpdated() const { return lastUpdated_; }
    long long& getLastUpdated() { return lastUpdated_; }
    void setLastUpdated(const long long& v) { lastUpdated_ = v; }

protected:
    std::string productId_; // товар
    double averageScore_ = 0.0; // средний балл
    long long totalVotes_ = 0; // всего голосов
    std::vector<int> distribution_; // распределение по звёздам
    long long lastUpdated_ = 0; // обновлён
};

} // namespace ecommerce

#endif // ECOMMERCE_RATING_H
