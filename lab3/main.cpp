#include "ecommerce/ecommerce.h"

#include <iostream>
#include <memory>
#include <ctime>
#include <string>
#include <vector>
#include <functional>

using namespace ecommerce;

// ---------------------------------------------------------------------------
// Helpers — keep scenarios short and focused on object model behaviour.
// ---------------------------------------------------------------------------
static Address makeAddr(const std::string& zip, const std::string& street = "Lenina",
                        const std::string& house = "12") {
    return Address("BY","Minsk region","Minsk",street,house,"",
                   ZipCode(zip,"BY","NNNNNN"),
                   GPSPosition(53.9023,27.5623,5,0));
}

static Customer* makeCustomer(const std::string& id, const std::string& first,
                              const std::string& last) {
    auto* c = new Customer();
    c->setId(id); c->setFirstName(first); c->setLastName(last);
    c->setEmail(first + "." + last + "@example.com");
    c->setPasswordHash("hash:secret123");
    c->setActive(true);
    c->setDefaultShippingAddress(makeAddr("220001"));
    c->setDefaultBillingAddress(makeAddr("220001"));
    return c;
}

static Seller* makeSeller(const std::string& id, const std::string& store) {
    auto* s = new Seller();
    s->setId(id); s->setFirstName("Shop"); s->setLastName("Owner");
    s->setStoreName(store); s->setVerified(true);
    s->setActive(true);
    return s;
}

static PhysicalProduct* makePhysical(const std::string& id, const std::string& name,
                                     long long priceMinor, long long stock) {
    auto* p = new PhysicalProduct();
    p->setId(id); p->setName(name);
    p->setPrice(Money(priceMinor,"BYN",2));
    p->setInStock(stock);
    p->setWeightGrams(800);
    p->setDimensions("30x20x15");
    p->setShippingClass("standard");
    p->setRequiresAssembly(false);
    p->setCountryOfOrigin("BY");
    return p;
}

static DigitalProduct* makeDigital(const std::string& id, const std::string& name,
                                   long long priceMinor) {
    auto* p = new DigitalProduct();
    p->setId(id); p->setName(name);
    p->setPrice(Money(priceMinor,"BYN",2));
    p->setInStock(1000);
    p->setDownloadUrl("https://shop.example.com/download/" + id);
    p->setFileSizeMB(50.0);
    p->setLicense("standard");
    p->setFormat("pdf");
    return p;
}

static SubscriptionProduct* makeSubscription(const std::string& id, const std::string& name,
                                             long long priceMinor) {
    auto* p = new SubscriptionProduct();
    p->setId(id); p->setName(name);
    p->setPrice(Money(priceMinor,"BYN",2));
    p->setInStock(99999);
    p->setBillingCycleDays(30);
    p->setTrialPeriodDays(14);
    p->setAutoRenew(true);
    return p;
}

static CreditCard* makeCard() {
    auto* card = new CreditCard();
    card->setId("PM-1");
    card->setCardNumber("4111111111111111");
    card->setExpiry("12/30");
    card->setCvv("123");
    card->setHolder("Ivan Petrov");
    card->setBillingAddress(makeAddr("220001"));
    card->setType("credit-card");
    return card;
}

static ECommerceStore* makeStore() {
    auto* store = new ECommerceStore("Online Shop", "BYN");
    store->setPaymentProcessor("internal");
    return store;
}

// ---------------------------------------------------------------------------
// Scenarios
// ---------------------------------------------------------------------------

static void scenario1_RegisterAndPurchase() {
    std::cout << "[1] Регистрация клиента и покупка товара\n";
    auto* store = makeStore();
    auto* seller = makeSeller("S-1","Tech Store");
    auto* product = makePhysical("P-1","Wireless Headphones", 15000, 10);
    store->addProduct(product, seller);

    auto* customer = makeCustomer("C-1","Ivan","Petrov");
    store->registerCustomer(customer);
    std::cout << "  Клиент: " << customer->getFullName() << "\n";
    std::cout << "  Адрес: " << customer->getDefaultShippingAddress().format() << "\n";

    auto* cart = new Cart();
    cart->setCurrency("BYN");
    cart->addItem(product, 2);
    std::cout << "  Товар добавлен: " << product->describe() << "\n";
    std::cout << "  Подытог: " << cart->getSubtotalMinor() << " коп.\n";

    Order* order = store->placeOrder(customer, cart);
    std::cout << "  Заказ: " << order->describe() << "\n";
}

static void scenario2_CouponAndDiscount() {
    std::cout << "[2] Применение купона и скидки\n";
    auto* seller = makeSeller("S-2","Book Store");
    auto* product = makePhysical("P-2","Programming Book", 5000, 20);

    auto* cart = new Cart();
    cart->setCurrency("BYN");
    cart->addItem(product, 3);
    std::cout << "  Подытог без скидки: " << cart->getSubtotalMinor() << " коп.\n";

    auto* discount = new PercentageDiscount();
    discount->setPercent(15);
    discount->setMaxAmountMinor(5000);
    discount->setCode("SAVE15");
    discount->setValidUntil(0);

    auto* coupon = new Coupon();
    coupon->setCode("SAVE15");
    coupon->setDiscount(discount);
    coupon->setUsageLimit(100);
    coupon->setUsedCount(0);
    coupon->setExpiresAt(0);
    coupon->setActive(true);

    cart->applyCoupon(coupon);
    std::cout << "  Купон применён: " << coupon->getCode() << "\n";
    std::cout << "  Скидка: " << cart->getDiscountAppliedMinor() << " коп.\n";
    std::cout << "  Итого: " << cart->calculateTotal() << " коп.\n";
}

static void scenario3_CreditCardPayment() {
    std::cout << "[3] Оплата кредитной картой\n";
    auto* customer = makeCustomer("C-3","Anna","Kozlova");
    auto* card = makeCard();

    std::cout << "  Карта: " << card->describe() << "\n";
    bool ok = card->validate();
    std::cout << "  Валидация карты: " << (ok ? "успешна" : "ошибка") << "\n";

    long long amount = 25000;
    bool charged = card->charge(amount);
    std::cout << "  Списание " << amount << " коп.: " << (charged ? "успешно" : "отклонено") << "\n";

    auto* payment = new Payment();
    payment->setAmount(Money(amount,"BYN",2));
    payment->setMethod("credit-card");
    payment->setOrderId("ORD-3");
    payment->process();
    std::cout << "  Платёж: " << payment->describe() << "\n";

    auto* order = new Order();
    order->setId("ORD-3");
    order->setTotalAmount(Money(amount,"BYN",2));
    auto* receipt = new Receipt();
    receipt->setOrder(order);
    receipt->setAmount(Money(amount,"BYN",2));
    receipt->setPaymentMethod("credit-card");
    receipt->generate();
    std::cout << "  Чек: " << receipt->format() << "\n";
}

static void scenario4_ReturnAndRefund() {
    std::cout << "[4] Возврат товара и возврат средств\n";
    auto* customer = makeCustomer("C-4","Oleg","Belenko");
    auto* product = makePhysical("P-4","Bluetooth Speaker", 8000, 5);

    auto* order = new Order();
    order->setId("ORD-4");
    order->setStatus("delivered");
    order->setTotalAmount(Money(8000,"BYN",2));
    order->setShippingAddress(makeAddr("220002"));

    auto* oi = new OrderItem();
    oi->setProduct(product);
    oi->setQuantity(1);
    oi->setUnitPriceMinor(8000);
    oi->calculateTotal();

    std::vector<OrderItem*> items = {oi};
    ReturnRequest* req = order->requestReturn(items);
    req->setReason("defective");
    std::cout << "  Запрос на возврат: " << req->describe() << "\n";

    auto* manager = new Manager();
    manager->setId("M-1"); manager->setFirstName("Mary"); manager->setLastName("Smith");
    manager->setDepartment("returns");
    manager->setActive(true);
    manager->approveRefund(req);
    std::cout << "  Статус после одобрения: " << req->getStatus() << "\n";

    long long refunded = req->processRefund();
    std::cout << "  Возвращено: " << refunded << " коп.\n";
}

static void scenario5_Polymorphism() {
    std::cout << "[5] Полиморфизм: разные типы товаров\n";
    std::vector<Product*> products;
    products.push_back(makePhysical("P-5a","Mechanical Keyboard", 12000, 7));
    products.push_back(makeDigital("P-5b","E-Book: C++ Guide", 3000));
    products.push_back(makeSubscription("P-5c","Cloud Storage Pro", 5000));

    for (auto* p : products) {
        std::cout << "  " << p->describe()
                  << " -> final: " << p->calculateFinalPrice().format() << "\n";
    }
}

static void scenario6_Exceptions() {
    std::cout << "[6] Демонстрация исключений\n";
    auto run = [](const std::string& tag, std::function<void()> fn) {
        try { fn(); std::cout << "  [" << tag << "] нет исключения (неожиданно)\n"; }
        catch (const ECommerceException& e) { std::cout << "  [" << tag << "] " << e.what() << "\n"; }
        catch (const std::exception& e) { std::cout << "  [" << tag << "] std::exception: " << e.what() << "\n"; }
    };

    run("неверные учётные данные", [&]() {
        auto* c = makeCustomer("C-6","X","Y");
        c->setPasswordHash("hash:correct");
        c->changePassword("wrong", "newpassword");
    });

    run("товара нет в наличии", [&]() {
        auto* p = makePhysical("P-6","Gadget", 1000, 2);
        auto* cart = new Cart();
        cart->setCurrency("BYN");
        cart->addItem(p, 5);
    });

    run("платёж отклонён", [&]() {
        auto* card = new CreditCard();
        card->setCardNumber("4111111111111111");
        card->setCvv("123");
        card->setExpiry("12/30");
        card->charge(20000000);
    });

    run("недействительный купон", [&]() {
        auto* coupon = new Coupon();
        coupon->setActive(false);
        coupon->setUsageLimit(1);
        coupon->setUsedCount(1);
        auto* cart = new Cart();
        cart->setCurrency("BYN");
        cart->applyCoupon(coupon);
    });

    run("корзина пуста", [&]() {
        auto* cart = new Cart();
        cart->setCurrency("BYN");
        cart->calculateTotal();
    });

    run("некорректный адрес", [&]() {
        Address bad; bad.setCountry(""); bad.setCity(""); bad.setStreet("");
        Order o; o.setStatus("created"); o.setShippingAddress(bad);
        o.confirm();
    });
}

// ---------------------------------------------------------------------------
// Main menu
// ---------------------------------------------------------------------------
int main() {
    const std::vector<std::pair<std::string, std::function<void()>>> scenarios = {
        {"Регистрация клиента и покупка товара",     scenario1_RegisterAndPurchase},
        {"Применение купона и скидки",               scenario2_CouponAndDiscount},
        {"Оплата кредитной картой",                  scenario3_CreditCardPayment},
        {"Возврат товара и возврат средств",         scenario4_ReturnAndRefund},
        {"Полиморфизм (разные типы товаров)",        scenario5_Polymorphism},
        {"Демонстрация исключений",                  scenario6_Exceptions},
    };

    while (true) {
        std::cout << "\n=== Интернет-магазин — демонстрация ООП ===\n";
        for (size_t i = 0; i < scenarios.size(); ++i)
            std::cout << "  " << (i + 1) << ". " << scenarios[i].first << "\n";
        std::cout << "  0. Выход\n> ";

        int choice = -1;
        std::cin >> choice;
        if (!std::cin || choice == 0) break;
        if (choice < 1 || choice > static_cast<int>(scenarios.size())) {
            std::cout << "Неверный пункт меню.\n";
            continue;
        }
        std::cout << "\n";
        scenarios[choice - 1].second();
        std::cout << "[сценарий завершён]\n";
    }
    std::cout << "До свидания.\n";
    return 0;
}
