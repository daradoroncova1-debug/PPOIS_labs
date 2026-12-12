#ifndef ECOMMERCE_EXCEPTIONS_H
#define ECOMMERCE_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace ecommerce {

// Базовый класс всех исключений магазина
class ECommerceException : public std::runtime_error {
public:
    explicit ECommerceException(const std::string& msg) : std::runtime_error(msg) {}
    explicit ECommerceException(const char* msg) : std::runtime_error(msg) {}
};

// Неверный логин/пароль
class InvalidCredentialsException : public ECommerceException {
public:
    explicit InvalidCredentialsException(const std::string& msg) : ECommerceException(msg) {}
    explicit InvalidCredentialsException(const char* msg) : ECommerceException(msg) {}
};

// Пользователь не найден
class UserNotFoundException : public ECommerceException {
public:
    explicit UserNotFoundException(const std::string& msg) : ECommerceException(msg) {}
    explicit UserNotFoundException(const char* msg) : ECommerceException(msg) {}
};

// Товар не найден
class ProductNotFoundException : public ECommerceException {
public:
    explicit ProductNotFoundException(const std::string& msg) : ECommerceException(msg) {}
    explicit ProductNotFoundException(const char* msg) : ECommerceException(msg) {}
};

// Товара нет в наличии
class OutOfStockException : public ECommerceException {
public:
    explicit OutOfStockException(const std::string& msg) : ECommerceException(msg) {}
    explicit OutOfStockException(const char* msg) : ECommerceException(msg) {}
};

// Неверные платёжные данные
class InvalidPaymentException : public ECommerceException {
public:
    explicit InvalidPaymentException(const std::string& msg) : ECommerceException(msg) {}
    explicit InvalidPaymentException(const char* msg) : ECommerceException(msg) {}
};

// Платёж отклонён банком
class PaymentDeclinedException : public ECommerceException {
public:
    explicit PaymentDeclinedException(const std::string& msg) : ECommerceException(msg) {}
    explicit PaymentDeclinedException(const char* msg) : ECommerceException(msg) {}
};

// Купон недействителен
class InvalidCouponException : public ECommerceException {
public:
    explicit InvalidCouponException(const std::string& msg) : ECommerceException(msg) {}
    explicit InvalidCouponException(const char* msg) : ECommerceException(msg) {}
};

// Корзина пуста
class CartEmptyException : public ECommerceException {
public:
    explicit CartEmptyException(const std::string& msg) : ECommerceException(msg) {}
    explicit CartEmptyException(const char* msg) : ECommerceException(msg) {}
};

// Заказ не найден
class OrderNotFoundException : public ECommerceException {
public:
    explicit OrderNotFoundException(const std::string& msg) : ECommerceException(msg) {}
    explicit OrderNotFoundException(const char* msg) : ECommerceException(msg) {}
};

// Недостаточно средств
class InsufficientFundsException : public ECommerceException {
public:
    explicit InsufficientFundsException(const std::string& msg) : ECommerceException(msg) {}
    explicit InsufficientFundsException(const char* msg) : ECommerceException(msg) {}
};

// Некорректный адрес доставки
class InvalidAddressException : public ECommerceException {
public:
    explicit InvalidAddressException(const std::string& msg) : ECommerceException(msg) {}
    explicit InvalidAddressException(const char* msg) : ECommerceException(msg) {}
};

// Некорректная рецензия
class InvalidReviewException : public ECommerceException {
public:
    explicit InvalidReviewException(const std::string& msg) : ECommerceException(msg) {}
    explicit InvalidReviewException(const char* msg) : ECommerceException(msg) {}
};

// Доставка недоступна для региона
class ShippingUnavailableException : public ECommerceException {
public:
    explicit ShippingUnavailableException(const std::string& msg) : ECommerceException(msg) {}
    explicit ShippingUnavailableException(const char* msg) : ECommerceException(msg) {}
};

} // namespace ecommerce

#endif // ECOMMERCE_EXCEPTIONS_H
