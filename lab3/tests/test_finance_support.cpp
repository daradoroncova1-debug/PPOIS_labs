// Модульные тесты для Transaction, Tax, Currency, Ticket, Feedback, FAQ.
#include <catch2/catch_all.hpp>
#include "ecommerce/ecommerce.h"

#include <ctime>

using namespace ecommerce;
using Catch::Approx;

// ---------------------------------------------------------------------------
// Вспомогательные функции
// ---------------------------------------------------------------------------
static Customer* makeCustomer() {
    auto* c = new Customer();
    c->setId("C-1");
    c->setFirstName("Ivan");
    c->setLastName("Petrov");
    c->setEmail("c@example.com");
    c->setAddress(Address("BY", "r", "Minsk", "Lenina", "12", "41",
                          ZipCode("220001", "BY", "NNNNNN"),
                          GPSPosition(53.9, 27.56, 5.0, 0)));
    return c;
}

// ---------------------------------------------------------------------------
// Transaction
// ---------------------------------------------------------------------------
TEST_CASE("Transaction behaviours", "[finance][transaction]") {
    SECTION("execute succeeds on positive amount") {
        Transaction t;
        t.setAmount(Money(5000, "USD", 2));
        t.setType("payment");
        t.execute();
        REQUIRE(t.getStatus() == "executed");
        REQUIRE_FALSE(t.getId().empty());
        REQUIRE(t.getTimestamp() > 0);
    }
    SECTION("execute throws on non-positive amount") {
        Transaction t;
        t.setAmount(Money(0, "USD", 2));
        REQUIRE_THROWS_AS(t.execute(), ECommerceException);
        Transaction t2;
        t2.setAmount(Money(-1, "USD", 2));
        REQUIRE_THROWS_AS(t2.execute(), ECommerceException);
    }
    SECTION("reverse transitions executed to reversed") {
        Transaction t;
        t.setAmount(Money(5000, "USD", 2));
        t.execute();
        t.reverse();
        REQUIRE(t.getStatus() == "reversed");
    }
    SECTION("reverse throws before execution") {
        Transaction t;
        t.setAmount(Money(5000, "USD", 2));
        REQUIRE_THROWS_AS(t.reverse(), ECommerceException);
    }
    SECTION("isSuccess mirrors executed status") {
        Transaction t;
        t.setAmount(Money(5000, "USD", 2));
        REQUIRE_FALSE(t.isSuccess());
        t.execute();
        REQUIRE(t.isSuccess());
    }
    SECTION("describe mentions id, amount, type and status") {
        Transaction t;
        t.setId("TX-1");
        t.setAmount(Money(5000, "USD", 2));
        t.setType("payment");
        t.setStatus("executed");
        std::string s = t.describe();
        REQUIRE(s.find("TX-1") != std::string::npos);
        REQUIRE(s.find("USD") != std::string::npos);
        REQUIRE(s.find("payment") != std::string::npos);
        REQUIRE(s.find("executed") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Tax
// ---------------------------------------------------------------------------
TEST_CASE("Tax behaviours", "[finance][tax]") {
    Tax t;
    t.setType("VAT");
    t.setJurisdiction("BY");
    t.setRate(0.20);
    t.setThreshold(1000);

    SECTION("calculate returns amount times rate when above threshold") {
        REQUIRE(t.calculate(10000) == 2000);
    }
    SECTION("calculate returns 0 when below threshold") {
        REQUIRE(t.calculate(500) == 0);
    }
    SECTION("calculate throws on negative amount") {
        REQUIRE_THROWS_AS(t.calculate(-1), ECommerceException);
    }
    SECTION("describe mentions type, jurisdiction and rate percent") {
        std::string s = t.describe();
        REQUIRE(s.find("VAT") != std::string::npos);
        REQUIRE(s.find("BY") != std::string::npos);
        REQUIRE(s.find("20") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Currency
// ---------------------------------------------------------------------------
TEST_CASE("Currency behaviours", "[finance][currency]") {
    Currency usd;
    usd.setCode("USD");
    usd.setSymbol("$");
    usd.setExchangeRate(1.0);
    Currency byn;
    byn.setCode("BYN");
    byn.setSymbol("Br");
    byn.setExchangeRate(0.31);

    SECTION("convert returns Money in target currency") {
        Money m(1000, "USD", 2);
        Money out = usd.convert(m, byn);
        REQUIRE(out.getCurrencyCode() == "BYN");
        REQUIRE(out.getAmountMinor() > 0);
    }
    SECTION("convert throws on bad rate") {
        Currency bad;
        bad.setExchangeRate(0.0);
        Money m(1000, "USD", 2);
        REQUIRE_THROWS_AS(bad.convert(m, byn), ECommerceException);
    }
    SECTION("format renders symbol and amount") {
        std::string s = usd.format(12345);
        REQUIRE(s.find("$") != std::string::npos);
        REQUIRE(s.find("123.45") != std::string::npos);
    }
    SECTION("describe mentions code, symbol and rate") {
        std::string s = usd.describe();
        REQUIRE(s.find("USD") != std::string::npos);
        REQUIRE(s.find("$") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Ticket
// ---------------------------------------------------------------------------
TEST_CASE("Ticket state transitions", "[support][ticket]") {
    SECTION("open sets status and assigns id") {
        Ticket t;
        t.setCustomer(makeCustomer());
        t.setSubject("Order missing");
        t.open();
        REQUIRE(t.getStatus() == "open");
        REQUIRE_FALSE(t.getId().empty());
        REQUIRE(t.getCreatedAt() > 0);
    }
    SECTION("open throws on null customer") {
        Ticket t;
        t.setSubject("subject");
        REQUIRE_THROWS_AS(t.open(), UserNotFoundException);
    }
    SECTION("open throws on empty subject") {
        Ticket t;
        t.setCustomer(makeCustomer());
        REQUIRE_THROWS_AS(t.open(), ECommerceException);
    }
    SECTION("respond appends message to open ticket") {
        Ticket t;
        t.setCustomer(makeCustomer());
        t.setSubject("subject");
        t.open();
        t.respond("hello");
        REQUIRE(t.getMessages().size() == 1);
    }
    SECTION("respond throws on empty message") {
        Ticket t;
        t.setStatus("open");
        REQUIRE_THROWS_AS(t.respond(""), ECommerceException);
    }
    SECTION("respond throws when ticket closed") {
        Ticket t;
        t.setStatus("closed");
        REQUIRE_THROWS_AS(t.respond("msg"), ECommerceException);
    }
    SECTION("close transitions open to closed") {
        Ticket t;
        t.setStatus("open");
        t.close();
        REQUIRE(t.getStatus() == "closed");
    }
    SECTION("close throws when already closed") {
        Ticket t;
        t.setStatus("closed");
        REQUIRE_THROWS_AS(t.close(), ECommerceException);
    }
    SECTION("escalate transitions open to escalated and sets priority") {
        Ticket t;
        t.setStatus("open");
        t.escalate();
        REQUIRE(t.getStatus() == "escalated");
        REQUIRE(t.getPriority() == "high");
    }
    SECTION("escalate throws when not open") {
        Ticket t;
        t.setStatus("closed");
        REQUIRE_THROWS_AS(t.escalate(), ECommerceException);
    }
    SECTION("describe mentions id, subject and status") {
        Ticket t;
        t.setId("TKT-1");
        t.setSubject("Issue");
        t.setStatus("open");
        std::string s = t.describe();
        REQUIRE(s.find("TKT-1") != std::string::npos);
        REQUIRE(s.find("Issue") != std::string::npos);
        REQUIRE(s.find("open") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// Feedback
// ---------------------------------------------------------------------------
TEST_CASE("Feedback behaviours", "[support][feedback]") {
    SECTION("submit sets id and status for valid feedback") {
        Feedback f;
        f.setCustomer(makeCustomer());
        f.setMessage("Great service");
        f.setRating(5);
        f.submit();
        REQUIRE_FALSE(f.getId().empty());
        REQUIRE(f.getSubmittedAt() > 0);
    }
    SECTION("submit throws on null customer") {
        Feedback f;
        f.setMessage("x");
        f.setRating(3);
        REQUIRE_THROWS_AS(f.submit(), UserNotFoundException);
    }
    SECTION("submit throws on empty message") {
        Feedback f;
        f.setCustomer(makeCustomer());
        f.setRating(3);
        REQUIRE_THROWS_AS(f.submit(), ECommerceException);
    }
    SECTION("submit throws on bad rating") {
        Feedback f;
        f.setCustomer(makeCustomer());
        f.setMessage("x");
        f.setRating(0);
        REQUIRE_THROWS_AS(f.submit(), InvalidReviewException);
        f.setRating(6);
        REQUIRE_THROWS_AS(f.submit(), InvalidReviewException);
    }
    SECTION("respond marks feedback as responded") {
        Feedback f;
        f.respond("thanks for your feedback");
        REQUIRE(f.getResponded());
    }
    SECTION("respond throws on empty message") {
        Feedback f;
        REQUIRE_THROWS_AS(f.respond(""), ECommerceException);
    }
    SECTION("archive marks feedback as responded") {
        Feedback f;
        f.archive();
        REQUIRE(f.getResponded());
    }
    SECTION("describe mentions id and rating") {
        Feedback f;
        f.setId("FB-1");
        f.setRating(4);
        std::string s = f.describe();
        REQUIRE(s.find("FB-1") != std::string::npos);
        REQUIRE(s.find("4/5") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// FAQ
// ---------------------------------------------------------------------------
TEST_CASE("FAQ behaviours", "[support][faq]") {
    SECTION("update sets question and answer with timestamp") {
        FAQ f;
        f.update("How to track my order?", "Go to My Orders page");
        REQUIRE(f.getQuestion() == "How to track my order?");
        REQUIRE(f.getAnswer() == "Go to My Orders page");
        REQUIRE(f.getLastUpdated() > 0);
    }
    SECTION("update throws on empty question") {
        FAQ f;
        REQUIRE_THROWS_AS(f.update("", "answer"), ECommerceException);
    }
    SECTION("update throws on empty answer") {
        FAQ f;
        REQUIRE_THROWS_AS(f.update("question", ""), ECommerceException);
    }
    SECTION("markHelpful increments counter") {
        FAQ f;
        REQUIRE(f.getHelpfulCount() == 0);
        f.markHelpful();
        f.markHelpful();
        REQUIRE(f.getHelpfulCount() == 2);
    }
    SECTION("describe mentions question and helpful count") {
        FAQ f;
        f.setQuestion("How to pay?");
        f.setHelpfulCount(7);
        std::string s = f.describe();
        REQUIRE(s.find("How to pay?") != std::string::npos);
        REQUIRE(s.find("helpful=7") != std::string::npos);
    }
}
