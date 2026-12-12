#ifndef ECOMMERCE_FAQ_H
#define ECOMMERCE_FAQ_H

#include <ctime>
#include <string>


namespace ecommerce {

// Класс FAQ
class FAQ {
public:
    FAQ() = default;
    virtual ~FAQ() = default;
    void update(const std::string& question, const std::string& answer);
    void markHelpful();
    std::string describe() const;
    const std::string& getId() const { return id_; }
    std::string& getId() { return id_; }
    void setId(const std::string& v) { id_ = v; }
    const std::string& getQuestion() const { return question_; }
    std::string& getQuestion() { return question_; }
    void setQuestion(const std::string& v) { question_ = v; }
    const std::string& getAnswer() const { return answer_; }
    std::string& getAnswer() { return answer_; }
    void setAnswer(const std::string& v) { answer_ = v; }
    const std::string& getCategory() const { return category_; }
    std::string& getCategory() { return category_; }
    void setCategory(const std::string& v) { category_ = v; }
    const long long& getHelpfulCount() const { return helpfulCount_; }
    long long& getHelpfulCount() { return helpfulCount_; }
    void setHelpfulCount(const long long& v) { helpfulCount_ = v; }
    const long long& getLastUpdated() const { return lastUpdated_; }
    long long& getLastUpdated() { return lastUpdated_; }
    void setLastUpdated(const long long& v) { lastUpdated_ = v; }

protected:
    std::string id_; // идентификатор
    std::string question_; // вопрос
    std::string answer_; // ответ
    std::string category_; // категория
    long long helpfulCount_ = 0; // отметок «полезно»
    long long lastUpdated_ = 0; // обновлён
};

} // namespace ecommerce

#endif // ECOMMERCE_FAQ_H
