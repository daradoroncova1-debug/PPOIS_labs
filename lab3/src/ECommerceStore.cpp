#include "ecommerce/ECommerceStore.h"
#include "ecommerce/exceptions.h"
#include "ecommerce/ecommerce.h"

namespace ecommerce {

void ECommerceStore::registerCustomer(Customer* c) {
    if (c == nullptr) throw UserNotFoundException("null customer"); customers_.push_back(c);
}

void ECommerceStore::addProduct(Product* p, Seller* s) {
    if (p == nullptr) throw ProductNotFoundException("null product"); if (s == nullptr) throw UserNotFoundException("null seller"); p->setSeller(s); s->addProduct(p); products_.push_back(p);
}

Order* ECommerceStore::placeOrder(Customer* c, Cart* cart) {
    if (c == nullptr) throw UserNotFoundException("null customer"); if (cart == nullptr) throw CartEmptyException("null cart"); cart->setCustomer(c); Order* o = c->placeOrder(cart); orders_.push_back(o); return o;
}

Payment* ECommerceStore::processPayment(Order* o, PaymentMethod* pm) {
    if (o == nullptr) throw OrderNotFoundException("null order"); if (pm == nullptr) throw InvalidPaymentException("null payment method"); if (!pm->validate()) throw PaymentDeclinedException("payment method invalid"); long long amt = o->getTotalAmount().getAmountMinor(); if (!pm->charge(amt)) throw PaymentDeclinedException("charge failed"); auto* p = new Payment(); p->setAmount(o->getTotalAmount()); p->setMethod(pm->getType()); p->setOrderId(o->getId()); p->process(); return p;
}

void ECommerceStore::manageReturns(ReturnRequest* req, Manager* m) {
    if (req == nullptr) throw ECommerceException("null request"); if (m == nullptr) throw UserNotFoundException("null manager"); m->approveRefund(req); req->processRefund();
}

std::string ECommerceStore::generateReport() const {
    return name_ + " [customers=" + std::to_string(customers_.size()) + ",sellers=" + std::to_string(sellers_.size()) + ",products=" + std::to_string(products_.size()) + ",orders=" + std::to_string(orders_.size()) + "]";
}

std::vector<Product*> ECommerceStore::listProducts() const {
    return products_;
}

} // namespace ecommerce
