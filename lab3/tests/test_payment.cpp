// Модульные тесты для Payment, PaymentMethod, CreditCard, PayPal, CryptoPayment, Wallet.
#include <catch2/catch_all.hpp>
#include "ecommerce/ecommerce.h"

#include <ctime>

using namespace ecommerce;

// ---------------------------------------------------------------------------
// Вспомогательные функции
// ---------------------------------------------------------------------------
static Address makeAddr() {
    return Address("BY", "Minsk region", "Minsk", "Lenina", "12", "41",
                   ZipCode("220001", "BY", "NNNNNN"),
                   GPSPosition(53.9, 27.56, 5.0, 0));
}

static CreditCard* makeValidCard() {
    auto* c = new CreditCard();
    c->setId("CC-1");
    c->setCardNumber("4111111111111111"); // 16 digits
    c->setExpiry("12/30");
    c->setCvv("123");
    c->setHolder("Ivan Petrov");
    c->setBillingAddress(makeAddr());
    c->setType("CreditCard");
    return c;
}

static PayPal* makeValidPayPal() {
    auto* p = new PayPal();
    p->setId("PP-1");
    p->setEmail("user@example.com");
    p->setToken("tok-1");
    p->setVerified(true);
    p->setType("PayPal");
    return p;
}

static CryptoPayment* makeValidCrypto() {
    auto* c = new CryptoPayment();
    c->setId("CR-1");
    c->setWalletAddress("0xabc123");
    c->setNetwork("ETH");
    c->setConfirmations(3);
    c->setType("Crypto");
    return c;
}

static Wallet* makeValidWallet() {
    auto* w = new Wallet();
    w->setId("W-1");
    w->setCurrency("USD");
    w->setBalanceMinor(100000);
    w->setType("Wallet");
    return w;
}

// ---------------------------------------------------------------------------
// Payment
// ---------------------------------------------------------------------------
TEST_CASE("Payment behaviours", "[payment][payment]") {
    SECTION("process succeeds on positive amount and sets status") {
        Payment p;
        p.setAmount(Money(5000, "USD", 2));
        p.setMethod("CreditCard");
        p.process();
        REQUIRE(p.getStatus() == "processed");
        REQUIRE_FALSE(p.getTransactionId().empty());
        REQUIRE(p.getTimestamp() > 0);
    }
    SECTION("process throws on non-positive amount") {
        Payment p;
        p.setAmount(Money(0, "USD", 2));
        REQUIRE_THROWS_AS(p.process(), InvalidPaymentException);
    }
    SECTION("refund transitions processed to refunded") {
        Payment p;
        p.setAmount(Money(5000, "USD", 2));
        p.process();
        p.refund();
        REQUIRE(p.getStatus() == "refunded");
    }
    SECTION("refund throws before processing") {
        Payment p;
        p.setAmount(Money(5000, "USD", 2));
        REQUIRE_THROWS_AS(p.refund(), ECommerceException);
    }
    SECTION("verify returns true only after processing") {
        Payment p;
        p.setAmount(Money(5000, "USD", 2));
        REQUIRE_FALSE(p.verify());
        p.process();
        REQUIRE(p.verify());
    }
    SECTION("isSuccess mirrors processed status") {
        Payment p;
        p.setAmount(Money(5000, "USD", 2));
        REQUIRE_FALSE(p.isSuccess());
        p.process();
        REQUIRE(p.isSuccess());
    }
    SECTION("describe mentions amount, method, status") {
        Payment p;
        p.setAmount(Money(5000, "USD", 2));
        p.setMethod("CreditCard");
        p.process();
        std::string s = p.describe();
        REQUIRE(s.find("USD") != std::string::npos);
        REQUIRE(s.find("CreditCard") != std::string::npos);
        REQUIRE(s.find("processed") != std::string::npos);
    }
}

// ---------------------------------------------------------------------------
// CreditCard
// ---------------------------------------------------------------------------
TEST_CASE("CreditCard behaviours", "[payment][creditcard]") {
    SECTION("validate accepts well-formed card") {
        auto* c = makeValidCard();
        REQUIRE(c->validate());
        delete c;
    }
    SECTION("validate throws on empty card number") {
        CreditCard c;
        c.setCardNumber("");
        c.setCvv("123");
        c.setExpiry("12/30");
        REQUIRE_THROWS_AS(c.validate(), InvalidPaymentException);
    }
    SECTION("validate throws on bad cvv") {
        CreditCard c;
        c.setCardNumber("4111111111111111");
        c.setCvv("12"); // too short
        c.setExpiry("12/30");
        REQUIRE_THROWS_AS(c.validate(), InvalidPaymentException);
    }
    SECTION("validate throws on empty expiry") {
        CreditCard c;
        c.setCardNumber("4111111111111111");
        c.setCvv("123");
        c.setExpiry("");
        REQUIRE_THROWS_AS(c.validate(), InvalidPaymentException);
    }
    SECTION("charge succeeds on valid card with reasonable amount") {
        auto* c = makeValidCard();
        REQUIRE(c->charge(5000));
        delete c;
    }
    SECTION("charge throws when over limit") {
        auto* c = makeValidCard();
        REQUIRE_THROWS_AS(c->charge(20000000), PaymentDeclinedException);
        delete c;
    }
    SECTION("charge throws on non-positive amount") {
        auto* c = makeValidCard();
        REQUIRE_THROWS_AS(c->charge(0), InvalidPaymentException);
        REQUIRE_THROWS_AS(c->charge(-1), InvalidPaymentException);
        delete c;
    }
    SECTION("charge throws when card fields missing") {
        CreditCard c; // no fields set
        REQUIRE_THROWS_AS(c.charge(5000), InvalidPaymentException);
    }
    SECTION("refund succeeds on positive amount") {
        auto* c = makeValidCard();
        REQUIRE(c->refund(5000));
        delete c;
    }
    SECTION("refund throws on non-positive amount") {
        auto* c = makeValidCard();
        REQUIRE_THROWS_AS(c->refund(0), InvalidPaymentException);
        delete c;
    }
    SECTION("describe mentions CreditCard and last4") {
        auto* c = makeValidCard();
        std::string s = c->describe();
        REQUIRE(s.find("CreditCard") != std::string::npos);
        REQUIRE(s.find("1111") != std::string::npos);
        delete c;
    }
}

// ---------------------------------------------------------------------------
// PayPal
// ---------------------------------------------------------------------------
TEST_CASE("PayPal behaviours", "[payment][paypal]") {
    SECTION("validate returns true for verified account") {
        auto* p = makeValidPayPal();
        REQUIRE(p->validate());
        delete p;
    }
    SECTION("validate throws on empty email or token") {
        PayPal p;
        REQUIRE_THROWS_AS(p.validate(), InvalidPaymentException);
    }
    SECTION("validate returns false when unverified") {
        PayPal p;
        p.setEmail("user@example.com");
        p.setToken("tok-1");
        p.setVerified(false);
        REQUIRE_FALSE(p.validate());
    }
    SECTION("charge succeeds for verified account") {
        auto* p = makeValidPayPal();
        REQUIRE(p->charge(5000));
        delete p;
    }
    SECTION("charge throws when paypal unverified") {
        PayPal p;
        p.setEmail("user@example.com");
        p.setToken("tok-1");
        p.setVerified(false); // validate() returns false → PaymentDeclined
        REQUIRE_THROWS_AS(p.charge(5000), PaymentDeclinedException);
    }
    SECTION("charge throws when paypal fields missing") {
        PayPal p; // empty email and token
        REQUIRE_THROWS_AS(p.charge(5000), InvalidPaymentException);
    }
    SECTION("charge throws on non-positive amount") {
        auto* p = makeValidPayPal();
        REQUIRE_THROWS_AS(p->charge(0), InvalidPaymentException);
        delete p;
    }
    SECTION("refund succeeds on positive amount") {
        auto* p = makeValidPayPal();
        REQUIRE(p->refund(5000));
        delete p;
    }
    SECTION("refund throws on non-positive amount") {
        auto* p = makeValidPayPal();
        REQUIRE_THROWS_AS(p->refund(-1), InvalidPaymentException);
        delete p;
    }
    SECTION("describe mentions PayPal and email") {
        auto* p = makeValidPayPal();
        std::string s = p->describe();
        REQUIRE(s.find("PayPal") != std::string::npos);
        REQUIRE(s.find("user@example.com") != std::string::npos);
        delete p;
    }
}

// ---------------------------------------------------------------------------
// CryptoPayment
// ---------------------------------------------------------------------------
TEST_CASE("CryptoPayment behaviours", "[payment][crypto]") {
    SECTION("validate returns true when confirmations >= 3") {
        auto* c = makeValidCrypto();
        REQUIRE(c->validate());
        delete c;
    }
    SECTION("validate returns false when not enough confirmations") {
        CryptoPayment c;
        c.setWalletAddress("0xabc");
        c.setNetwork("ETH");
        c.setConfirmations(1);
        REQUIRE_FALSE(c.validate());
    }
    SECTION("validate throws on empty wallet or network") {
        CryptoPayment c;
        REQUIRE_THROWS_AS(c.validate(), InvalidPaymentException);
    }
    SECTION("charge succeeds on confirmed crypto") {
        auto* c = makeValidCrypto();
        REQUIRE(c->charge(5000));
        delete c;
    }
    SECTION("charge throws when crypto unconfirmed") {
        CryptoPayment c;
        c.setWalletAddress("0xabc");
        c.setNetwork("ETH");
        c.setConfirmations(1);
        REQUIRE_THROWS_AS(c.charge(5000), PaymentDeclinedException);
    }
    SECTION("charge throws on non-positive amount") {
        auto* c = makeValidCrypto();
        REQUIRE_THROWS_AS(c->charge(0), InvalidPaymentException);
        delete c;
    }
    SECTION("refund succeeds on positive amount") {
        auto* c = makeValidCrypto();
        REQUIRE(c->refund(5000));
        delete c;
    }
    SECTION("refund throws on non-positive amount") {
        auto* c = makeValidCrypto();
        REQUIRE_THROWS_AS(c->refund(-1), InvalidPaymentException);
        delete c;
    }
    SECTION("describe mentions Crypto and network") {
        auto* c = makeValidCrypto();
        std::string s = c->describe();
        REQUIRE(s.find("Crypto") != std::string::npos);
        REQUIRE(s.find("ETH") != std::string::npos);
        delete c;
    }
}

// ---------------------------------------------------------------------------
// Wallet
// ---------------------------------------------------------------------------
TEST_CASE("Wallet behaviours", "[payment][wallet]") {
    SECTION("validate returns true with non-negative balance and currency set") {
        auto* w = makeValidWallet();
        REQUIRE(w->validate());
        delete w;
    }
    SECTION("validate returns false when currency missing") {
        Wallet w;
        w.setBalanceMinor(100);
        REQUIRE_FALSE(w.validate());
    }
    SECTION("topUp increases balance") {
        auto* w = makeValidWallet();
        w->topUp(5000);
        REQUIRE(w->getBalanceMinor() == 105000);
        delete w;
    }
    SECTION("topUp throws on non-positive amount") {
        auto* w = makeValidWallet();
        REQUIRE_THROWS_AS(w->topUp(0), InvalidPaymentException);
        REQUIRE_THROWS_AS(w->topUp(-1), InvalidPaymentException);
        delete w;
    }
    SECTION("charge decreases balance when enough funds") {
        auto* w = makeValidWallet();
        REQUIRE(w->charge(5000));
        REQUIRE(w->getBalanceMinor() == 95000);
        delete w;
    }
    SECTION("charge throws on insufficient balance") {
        auto* w = makeValidWallet();
        w->setBalanceMinor(100);
        REQUIRE_THROWS_AS(w->charge(5000), InsufficientFundsException);
        delete w;
    }
    SECTION("charge throws on non-positive amount") {
        auto* w = makeValidWallet();
        REQUIRE_THROWS_AS(w->charge(0), InvalidPaymentException);
        delete w;
    }
    SECTION("charge respects frozen amount") {
        auto* w = makeValidWallet();
        w->setFrozenAmount(50000); // only 50000 available
        REQUIRE(w->charge(40000));
        REQUIRE_THROWS_AS(w->charge(20000), InsufficientFundsException);
        delete w;
    }
    SECTION("refund increases balance") {
        auto* w = makeValidWallet();
        w->refund(5000);
        REQUIRE(w->getBalanceMinor() == 105000);
        delete w;
    }
    SECTION("refund throws on non-positive amount") {
        auto* w = makeValidWallet();
        REQUIRE_THROWS_AS(w->refund(0), InvalidPaymentException);
        delete w;
    }
    SECTION("describe mentions Wallet currency and balance") {
        auto* w = makeValidWallet();
        std::string s = w->describe();
        REQUIRE(s.find("Wallet") != std::string::npos);
        REQUIRE(s.find("USD") != std::string::npos);
        REQUIRE(s.find("100000") != std::string::npos);
        delete w;
    }
}
