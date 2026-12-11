# Лабораторная работа №2. 

## Предметная область

**Национальная почтовая служба** — письма, посылки, бандероли, почтовые отделения, сортировочные центры, почтальоны, марки, трекинг, таможня для международных отправлений, страховка, наложенный платёж.

## Сборка и запуск

```bash
cd postal-service-cpp
cmake -S . -B build
cmake --build build
./build/postal_demo
```

## Классы — сводная таблица

Формат: `Класс | число полей | число методов | связанные классы`.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Money | 3 | 5 | — |
| Weight | 3 | 5 | — |
| PostalCode | 3 | 4 | — |
| GPSPosition | 4 | 4 | — |
| Address | 8 | 5 | GPSPosition, PostalCode |
| DeliveryStatus | 4 | 5 | TrackingEvent |
| TrackingEvent | 5 | 4 | DeliveryStatus |
| TrackingNumber | 4 | 4 | — |
| MailCategory | 4 | 4 | — |
| DeliveryZone | 4 | 4 | — |
| PostalTariff | 5 | 4 | — |
| Postage | 5 | 5 | DeliveryZone, MailCategory, Money, Weight |
| Stamp | 5 | 5 | — |
| Insurance | 5 | 5 | — |
| CustomsDeclaration | 5 | 5 | — |
| CashOnDelivery | 4 | 5 | Payment |
| Payment | 5 | 5 | — |
| MailItem | 13 | 9 | Address, DeliveryStatus, Money, Postage, Recipient, Sender, TrackingNumber, Weight |
| Letter | 4 | 5 | MailItem, Money |
| Postcard | 4 | 4 | MailItem, Money, Stamp |
| Parcel | 5 | 5 | MailItem, Money, StorageUnit |
| Package | 4 | 4 | MailItem, Money |
| RegisteredMail | 3 | 4 | MailItem, Money |
| InsuredMail | 4 | 5 | Insurance, MailItem, Money |
| InternationalMail | 4 | 5 | CustomsDeclaration, CustomsOfficer, MailItem, Money |
| FragileMail | 3 | 4 | MailItem, Money |
| PerishableMail | 4 | 5 | MailItem, Money |
| ExpressMail | 3 | 5 | MailItem, Money |
| CashOnDeliveryMail | 4 | 5 | CashOnDelivery, MailItem, Money |
| Person | 5 | 4 | Address |
| Sender | 4 | 5 | MailItem, Person, TrackingNumber |
| Recipient | 3 | 5 | MailItem, Person, Sender |
| Postman | 5 | 6 | MailItem, Mailbox, Person, PostOffice, Route |
| Sorter | 3 | 5 | MailItem, Person, SortingCenter |
| Postmaster | 4 | 6 | Complaint, Insurance, InsuredMail, MailItem, Person, PostOffice, Postman |
| CustomsOfficer | 4 | 5 | CustomsDeclaration, InternationalMail, Person |
| MailCarrier | 5 | 5 | DeliveryVehicle, MailItem, Person, Route |
| Mailbox | 5 | 4 | Address, MailItem |
| Route | 5 | 5 | Address, GPSPosition |
| StorageUnit | 4 | 3 | MailItem |
| StorageZone | 5 | 4 | MailItem, StorageUnit |
| PostOffice | 7 | 7 | Address, CashOnDeliveryMail, MailItem, Mailbox, Person, Postman, Sender, Stamp |
| SortingCenter | 5 | 5 | Address, MailItem, StorageZone |
| DeliveryVehicle | 6 | 5 | MailCarrier, MailItem, Route |
| PostalRegion | 4 | 5 | PostOffice |
| TrackingSystem | 4 | 6 | TrackingEvent |
| NotificationService | 4 | 5 | Address, Recipient, Sender |
| DeliveryRecord | 5 | 4 | MailItem, Recipient |
| ForwardingRecord | 5 | 4 | MailItem, PostOffice |
| ReturnRecord | 5 | 4 | Address, MailItem |
| PostalReceipt | 5 | 4 | MailItem, Sender |
| StampImpression | 5 | 4 | PostOffice, Stamp |
| Customer | 4 | 5 | Address, Sender |
| Complaint | 5 | 5 | MailItem, Postmaster, Sender |
| Invoice | 5 | 5 | Payment, Sender |
| PostalService | 6 | 8 | Address, Complaint, InsuredMail, MailItem, NotificationService, PostOffice, PostalRegion, Postman, Postmaster, Sender, TrackingNumber, TrackingSystem |

## Классы исключений (14)

- **PostalException** (наследует `std::runtime_error`) — Базовый класс всех почтовых исключений
- **InvalidAddressException** (наследует `PostalException`) — Некорректный или неполный адрес
- **InsufficientPostageException** (наследует `PostalException`) — Недостаточно марок/оплаченного тарифа
- **MailNotDeliveredException** (наследует `PostalException`) — Доставка не удалась
- **MailLostException** (наследует `PostalException`) — Отправление утеряно
- **CustomsHeldException** (наследует `PostalException`) — Таможня задержала отправление
- **OverweightParcelException** (наследует `PostalException`) — Превышен допустимый вес посылки
- **InvalidTrackingNumberException** (наследует `PostalException`) — Неверный формат трек-номера
- **RecipientNotFoundException** (наследует `PostalException`) — Получатель не найден / не проживает
- **ProhibitedItemException** (наследует `PostalException`) — Запрещённое к пересылке вложение
- **PostOfficeClosedException** (наследует `PostalException`) — Отделение закрыто в данный момент
- **InsuranceExceededException** (наследует `PostalException`) — Сумма страховки превышает лимит
- **InvalidMailDataException** (наследует `PostalException`) — Некорректные данные отправления
- **PostmanNotAvailableException** (наследует `PostalException`) — Нет свободного почтальона

## Итоговая статистика

| Показатель | Значение |
|---|---|
| Классы |  56 |
| Исключения |  14 |
| Поля |  258 |
| Поведения |  271 |
| Ассоциации |  129 |

