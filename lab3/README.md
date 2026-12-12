# Лабораторная работа №3. 

## Предметная область

**Интернет-магазин (e-commerce)** — каталог товаров (физические, цифровые, подписки, наборы, подарочные карты, скоропортящиеся, хрупкие, крупногабаритные, на заказ, восстановленные), пользователи (клиенты, продавцы, администраторы, менеджеры, кладовщики, курьеры, операторы поддержки), корзина и заказы, платежи (карта, PayPal, крипта, кошелёк), доставка, скидки и купоны, склад и инвентарь, маркетинг и лояльность, финансы, поддержка, категории и отзывы.

## Сборка и запуск

```bash
cd ecommerce-cpp
cmake -S . -B build
cmake --build build
./build/ecommerce_demo
```
## Классы — сводная таблица

Формат: `Класс | число полей | число методов | ассоциации`.

| Класс | Поля | Методы | Ассоциации |
|---|---|---|---|
| Money | 3 | 5 | — |
| ZipCode | 3 | 4 | — |
| GPSPosition | 4 | 4 | — |
| Address | 8 | 5 | GPSPosition, ZipCode |
| Quantity | 3 | 5 | — |
| Product | 9 | 5 | Category, Money, Seller |
| PhysicalProduct | 5 | 5 | Money, Product |
| DigitalProduct | 4 | 5 | Money, Product |
| SubscriptionProduct | 4 | 5 | Money, Product |
| BundledProduct | 3 | 5 | Money, Product |
| GiftCard | 5 | 4 | Money, Product |
| PerishableProduct | 4 | 5 | Money, Product |
| FragileProduct | 4 | 4 | Money, Product |
| LargeItem | 4 | 4 | Money, Product |
| CustomMadeProduct | 5 | 5 | Money, Product |
| RefurbishedProduct | 4 | 3 | Money, Product |
| Catalog | 5 | 4 | Category, Product |
| User | 9 | 5 | Address |
| Customer | 5 | 5 | Address, Cart, Order, Product, User |
| Seller | 5 | 5 | Product, User |
| Admin | 3 | 5 | Product, Ticket, User |
| Manager | 3 | 4 | ReturnRequest, User |
| WarehouseStaff | 3 | 4 | Order, User |
| DeliveryAgent | 4 | 4 | GPSPosition, Shipment, User |
| CustomerServiceAgent | 3 | 4 | Customer, Ticket, User |
| CartItem | 5 | 4 | Product |
| Cart | 6 | 6 | CartItem, Coupon, Customer, Order, Product |
| OrderItem | 5 | 2 | Product |
| Order | 11 | 7 | Address, Customer, Money, OrderItem, Payment, ReturnRequest, Shipment |
| Invoice | 7 | 5 | Customer, OrderItem |
| Receipt | 5 | 3 | Money, Order |
| ReturnRequest | 7 | 5 | Manager, Money, Order, OrderItem |
| Payment | 6 | 5 | Money |
| PaymentMethod | 4 | 2 | Customer |
| CreditCard | 5 | 4 | Address, PaymentMethod |
| PayPal | 3 | 4 | PaymentMethod |
| CryptoPayment | 4 | 4 | PaymentMethod |
| Wallet | 3 | 5 | PaymentMethod |
| Shipment | 8 | 5 | Order |
| ShippingMethod | 3 | 1 | — |
| StandardShipping | 2 | 2 | ShippingMethod |
| ExpressShipping | 2 | 3 | ShippingMethod |
| Pickup | 2 | 3 | Address, ShippingMethod |
| TrackingInfo | 5 | 4 | GPSPosition |
| Discount | 3 | 2 | — |
| PercentageDiscount | 2 | 2 | Discount |
| FixedDiscount | 2 | 2 | Discount |
| Coupon | 6 | 3 | Discount |
| PromoCode | 5 | 3 | Customer, Discount, Order |
| StorageLocation | 5 | 3 | Product |
| StockItem | 5 | 4 | Product, StorageLocation |
| Inventory | 4 | 5 | StockItem |
| Warehouse | 5 | 4 | Address, Inventory, WarehouseStaff |
| Supplier | 6 | 3 | — |
| Wishlist | 4 | 5 | Cart, Customer, Product |
| LoyaltyProgram | 5 | 4 | Customer |
| RewardPoint | 5 | 3 | — |
| NotificationService | 4 | 4 | — |
| EmailCampaign | 6 | 4 | — |
| Transaction | 6 | 4 | Money |
| Tax | 4 | 2 | — |
| Currency | 4 | 3 | Money |
| Ticket | 8 | 5 | Customer, CustomerServiceAgent |
| Feedback | 6 | 4 | Customer |
| FAQ | 6 | 3 | — |
| Category | 5 | 4 | Product |
| ProductReview | 8 | 3 | Customer, Product |
| Rating | 5 | 3 | — |
| ECommerceStore | 7 | 7 | Cart, Customer, Manager, Order, Payment, PaymentMethod, Product, ReturnRequest, Seller |

## Классы исключений (14)

- **ECommerceException** (наследует `std::runtime_error`) — Базовый класс всех исключений магазина
- **InvalidCredentialsException** (наследует `ECommerceException`) — Неверный логин/пароль
- **UserNotFoundException** (наследует `ECommerceException`) — Пользователь не найден
- **ProductNotFoundException** (наследует `ECommerceException`) — Товар не найден
- **OutOfStockException** (наследует `ECommerceException`) — Товара нет в наличии
- **InvalidPaymentException** (наследует `ECommerceException`) — Неверные платёжные данные
- **PaymentDeclinedException** (наследует `ECommerceException`) — Платёж отклонён банком
- **InvalidCouponException** (наследует `ECommerceException`) — Купон недействителен
- **CartEmptyException** (наследует `ECommerceException`) — Корзина пуста
- **OrderNotFoundException** (наследует `ECommerceException`) — Заказ не найден
- **InsufficientFundsException** (наследует `ECommerceException`) — Недостаточно средств
- **InvalidAddressException** (наследует `ECommerceException`) — Некорректный адрес доставки
- **InvalidReviewException** (наследует `ECommerceException`) — Некорректная рецензия
- **ShippingUnavailableException** (наследует `ECommerceException`) — Доставка недоступна для региона

## Итоговая статистика

| Показатель |  Значение |
|---|---|
| Классы | 69 |
| Исключения | 14 |
| Поля | 331 |
| Уникальные поведения| 276 |
| Ассоциации | 117 |