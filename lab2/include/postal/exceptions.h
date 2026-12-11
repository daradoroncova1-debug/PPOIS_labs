#ifndef POSTAL_EXCEPTIONS_H
#define POSTAL_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace postal {

// Базовый класс всех почтовых исключений
class PostalException : public std::runtime_error {
public:
    explicit PostalException(const std::string& msg) : std::runtime_error(msg) {}
    explicit PostalException(const char* msg) : std::runtime_error(msg) {}
};

// Некорректный или неполный адрес
class InvalidAddressException : public PostalException {
public:
    explicit InvalidAddressException(const std::string& msg) : PostalException(msg) {}
    explicit InvalidAddressException(const char* msg) : PostalException(msg) {}
};

// Недостаточно марок/оплаченного тарифа
class InsufficientPostageException : public PostalException {
public:
    explicit InsufficientPostageException(const std::string& msg) : PostalException(msg) {}
    explicit InsufficientPostageException(const char* msg) : PostalException(msg) {}
};

// Доставка не удалась
class MailNotDeliveredException : public PostalException {
public:
    explicit MailNotDeliveredException(const std::string& msg) : PostalException(msg) {}
    explicit MailNotDeliveredException(const char* msg) : PostalException(msg) {}
};

// Отправление утеряно
class MailLostException : public PostalException {
public:
    explicit MailLostException(const std::string& msg) : PostalException(msg) {}
    explicit MailLostException(const char* msg) : PostalException(msg) {}
};

// Таможня задержала отправление
class CustomsHeldException : public PostalException {
public:
    explicit CustomsHeldException(const std::string& msg) : PostalException(msg) {}
    explicit CustomsHeldException(const char* msg) : PostalException(msg) {}
};

// Превышен допустимый вес посылки
class OverweightParcelException : public PostalException {
public:
    explicit OverweightParcelException(const std::string& msg) : PostalException(msg) {}
    explicit OverweightParcelException(const char* msg) : PostalException(msg) {}
};

// Неверный формат трек-номера
class InvalidTrackingNumberException : public PostalException {
public:
    explicit InvalidTrackingNumberException(const std::string& msg) : PostalException(msg) {}
    explicit InvalidTrackingNumberException(const char* msg) : PostalException(msg) {}
};

// Получатель не найден / не проживает
class RecipientNotFoundException : public PostalException {
public:
    explicit RecipientNotFoundException(const std::string& msg) : PostalException(msg) {}
    explicit RecipientNotFoundException(const char* msg) : PostalException(msg) {}
};

// Запрещённое к пересылке вложение
class ProhibitedItemException : public PostalException {
public:
    explicit ProhibitedItemException(const std::string& msg) : PostalException(msg) {}
    explicit ProhibitedItemException(const char* msg) : PostalException(msg) {}
};

// Отделение закрыто в данный момент
class PostOfficeClosedException : public PostalException {
public:
    explicit PostOfficeClosedException(const std::string& msg) : PostalException(msg) {}
    explicit PostOfficeClosedException(const char* msg) : PostalException(msg) {}
};

// Сумма страховки превышает лимит
class InsuranceExceededException : public PostalException {
public:
    explicit InsuranceExceededException(const std::string& msg) : PostalException(msg) {}
    explicit InsuranceExceededException(const char* msg) : PostalException(msg) {}
};

// Некорректные данные отправления
class InvalidMailDataException : public PostalException {
public:
    explicit InvalidMailDataException(const std::string& msg) : PostalException(msg) {}
    explicit InvalidMailDataException(const char* msg) : PostalException(msg) {}
};

// Нет свободного почтальона
class PostmanNotAvailableException : public PostalException {
public:
    explicit PostmanNotAvailableException(const std::string& msg) : PostalException(msg) {}
    explicit PostmanNotAvailableException(const char* msg) : PostalException(msg) {}
};

} // namespace postal

#endif // POSTAL_EXCEPTIONS_H
