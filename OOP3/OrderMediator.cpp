//
//  OrderMediator.cpp
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#include "OrderMediator.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
void OrderMediator::onStatusChanged(int orderId, OrderStatus oldStatus, OrderStatus newStatus) {
    std::string msg = "[MEDIATOR-OBSERVER] Заказ #" + std::to_string(orderId) +
                      ": " + statusToString(oldStatus) + " -> " + statusToString(newStatus);
    eventLog_.push_back(msg);
    std::cout << msg << std::endl;
}
OrderMediator::OrderMediator(size_t mainCapacity, size_t backupCapacity)
    : mainWarehouse_(mainCapacity), backupWarehouse_(backupCapacity) {
    factories_["smartphone"] = std::make_unique<SmartphoneFactory>();
    factories_["laptop"]     = std::make_unique<LaptopFactory>();
    factories_["tshirt"]     = std::make_unique<TShirtFactory>();
    factories_["jacket"]     = std::make_unique<JacketFactory>();
    factories_["milk"]       = std::make_unique<MilkFactory>();
    factories_["bread"]      = std::make_unique<BreadFactory>();
}
int OrderMediator::getReservedQty(int productId) const {
    auto it = reservedQuantities_.find(productId);
    return (it != reservedQuantities_.end()) ? it->second : 0;
}
int OrderMediator::getAvailableQty(const Product* product) const {
    if (!product) return 0;
    return product->getQuantity().getValue() - getReservedQty(product->getId());
}
std::unique_ptr<Delivery> OrderMediator::createDeliveryWithProxy(const std::string& type) const {
    if (type == "courier") return std::make_unique<DeliveryProxy>(std::make_unique<CourierDelivery>());
    if (type == "post")    return std::make_unique<DeliveryProxy>(std::make_unique<PostDelivery>());
    if (type == "pickup")  return std::make_unique<DeliveryProxy>(std::make_unique<PickupDelivery>());
    throw std::invalid_argument("Неизвестный тип доставки '" + type + "'. Доступны: courier, post, pickup");
}
std::unique_ptr<DiscountStrategy> OrderMediator::createDiscount(const std::string& code) const {
    if (code == "discount10")   return std::make_unique<PercentageDiscount>(10);
    if (code == "cashback5")    return std::make_unique<CashbackDiscount>(5);
    if (code == "freedelivery") return std::make_unique<FreeDeliveryDiscount>();
    if (code == "gift")         return std::make_unique<GiftDiscount>();
    throw std::invalid_argument("Неизвестная акция '" + code + "'. Доступны: discount10, cashback5, freedelivery, gift");
}
void OrderMediator::releaseOrderReservation(const Order& order) {
    for (const auto& item : order.getItems()) {
        if (item->sourceProductId <= 0) continue;
        auto it = reservedQuantities_.find(item->sourceProductId);
        if (it != reservedQuantities_.end()) {
            it->second = std::max(0, it->second - item->quantity);
            if (it->second == 0) reservedQuantities_.erase(it);
        }
    }
}
int OrderMediator::createAndAddProduct(const std::string& type, Price price, int qty, double weight) {
    if (qty <= 0) throw std::invalid_argument("Начальное количество товара должно быть > 0");
    if (weight <= 0.0) throw std::invalid_argument("Масса единицы товара должна быть > 0");
    auto it = factories_.find(type);
    if (it == factories_.end()) {
        throw std::invalid_argument("Неизвестный тип товара '" + type + "'. Доступны: smartphone, laptop, tshirt, jacket, milk, bread");
    }
    auto prod = it->second->createProduct(price.getValue(), qty, weight);
    int id = prod->getId();
    mainWarehouse_.addProduct(std::move(prod));
    return id;
}
void OrderMediator::updateProductPrice(int productId, Price newPrice) {
    Product* prod = mainWarehouse_.findById(productId);
    if (!prod) prod = backupWarehouse_.findById(productId);
    if (!prod) throw std::runtime_error("Товар с ID " + std::to_string(productId) + " не найден");
    prod->setPrice(newPrice);
}
void OrderMediator::changeProductQuantity(int productId, int delta) {
    Product* prod = mainWarehouse_.findById(productId);
    if (!prod) prod = backupWarehouse_.findById(productId);
    if (!prod) throw std::runtime_error("Товар с ID " + std::to_string(productId) + " не найден");
    int currentPhysical = prod->getQuantity().getValue();
    int reserved = getReservedQty(productId);
    if (currentPhysical + delta < reserved) {
        throw std::runtime_error("Нельзя уменьшить остаток ниже активного резерва (" +
                                 std::to_string(reserved) + " шт.) для товара ID " + std::to_string(productId));
    }
    prod->changeQuantity(delta);
}
void OrderMediator::transferProductBetweenWarehouses(int productId, const std::string& fromWh, const std::string& toWh) {
    if (getReservedQty(productId) > 0) {
        throw std::runtime_error("Нельзя переместить товар ID " + std::to_string(productId) +
                                 ": есть активный резерв по заказам (" + std::to_string(getReservedQty(productId)) + " шт.)");
    }
    Warehouse* src = nullptr;
    Warehouse* dst = nullptr;
    if (fromWh == "main") src = &mainWarehouse_;
    else if (fromWh == "backup") src = &backupWarehouse_;
    else throw std::invalid_argument("Неизвестный склад-источник '" + fromWh + "' (допустимы: main, backup)");
    if (toWh == "main") dst = &mainWarehouse_;
    else if (toWh == "backup") dst = &backupWarehouse_;
    else throw std::invalid_argument("Неизвестный склад-назначение '" + toWh + "' (допустимы: main, backup)");
    src->transferProduct(productId, *dst);
}
void OrderMediator::removeProduct(int productId) {
    if (getReservedQty(productId) > 0) {
        throw std::runtime_error("Нельзя удалить товар ID " + std::to_string(productId) +
                                 ": он зарезервирован в активных заказах!");
    }
    if (mainWarehouse_.removeById(productId)) return;
    if (backupWarehouse_.removeById(productId)) return;
    throw std::runtime_error("Товар с ID " + std::to_string(productId) + " не найден для удаления");
}
int OrderMediator::createOrder(const std::string& client,
                               const std::vector<std::pair<int, int>>& itemsSpec,
                               const std::string& deliveryType,
                               const std::vector<std::string>& discountCodes) {
    if (itemsSpec.empty()) throw std::invalid_argument("Заказ должен содержать хотя бы одну позицию");
    std::unordered_map<int, int> requestedTotals;
    double totalOrderWeight = 0.0;
    for (const auto& [prodId, qty] : itemsSpec) {
        if (qty <= 0) throw std::invalid_argument("Количество в строке заказа должно быть > 0");
        Product* prod = mainWarehouse_.findById(prodId);
        if (!prod) {
            throw std::runtime_error("Товар ID " + std::to_string(prodId) + " не найден на основном складе");
        }
        requestedTotals[prodId] += qty;
        if (getAvailableQty(prod) < requestedTotals[prodId]) {
            throw std::runtime_error("Недостаточно доступного остатка для товара ID " + std::to_string(prodId) +
                                     " («" + prod->getName() + "»): доступно " +
                                     std::to_string(getAvailableQty(prod)) + " шт., запрошено " +
                                     std::to_string(requestedTotals[prodId]) + " шт.");
        }
        totalOrderWeight += prod->getWeight().getValue() * qty;
    }
    auto delivery = createDeliveryWithProxy(deliveryType);
    // Проверяем доступность выбранной доставки по весу ДО создания заказа
    Order probeOrder(0, client);
    for (const auto& [prodId, qty] : itemsSpec) {
        probeOrder.addItem(prodId, mainWarehouse_.findById(prodId)->clone(), qty);
    }
    if (!delivery->isAvailable(probeOrder)) {
        throw std::runtime_error("Выбранная доставка «" + delivery->getName() +
                                 "» недоступна для заказа весом " + std::to_string(totalOrderWeight) + " кг!");
    }
    std::vector<std::unique_ptr<DiscountStrategy>> discounts;
    for (const auto& code : discountCodes) {
        discounts.push_back(createDiscount(code));
    }
    Order* order = orderManager_.createOrder(client);
    order->addObserver(this);
    for (const auto& [prodId, qty] : itemsSpec) {
        Product* prod = mainWarehouse_.findById(prodId);
        order->addItem(prodId, prod->clone(), qty);
        reservedQuantities_[prodId] += qty;
    }
    order->setDelivery(std::move(delivery));
    for (auto& disc : discounts) {
        order->applyDiscount(std::move(disc));
    }
    return order->getId();
}
void OrderMediator::confirmPayment(int orderId) {
    Order* order = orderManager_.findById(orderId);
    if (!order) throw std::runtime_error("Заказ #" + std::to_string(orderId) + " не найден");
    order->setStatus(OrderStatus::PAID);
}
void OrderMediator::shipOrder(int orderId) {
    Order* order = orderManager_.findById(orderId);
    if (!order) throw std::runtime_error("Заказ #" + std::to_string(orderId) + " не найден");
    if (order->getStatus() != OrderStatus::PAID) {
        throw std::runtime_error("Отправить можно только оплаченный заказ (текущий статус: " +
                                 statusToString(order->getStatus()) + ")");
    }
    const Delivery* delivery = order->getDelivery();
    if (!delivery) throw std::runtime_error("Для заказа #" + std::to_string(orderId) + " не назначена доставка");
    Price checkedCost = delivery->getCost(*order);
    (void)checkedCost;
    for (const auto& item : order->getItems()) {
        if (item->sourceProductId <= 0) continue;
        Product* prod = mainWarehouse_.findById(item->sourceProductId);
        if (!prod) {
            throw std::runtime_error("Критическая ошибка: зарезервированный товар ID " +
                                     std::to_string(item->sourceProductId) + " отсутствует на складе");
        }
        prod->changeQuantity(-item->quantity);
    }
    releaseOrderReservation(*order);
    order->setStatus(OrderStatus::SHIPPED);
}
void OrderMediator::confirmDelivery(int orderId) {
    Order* order = orderManager_.findById(orderId);
    if (!order) throw std::runtime_error("Заказ #" + std::to_string(orderId) + " не найден");
    order->setStatus(OrderStatus::DELIVERED);
}

void OrderMediator::cancelOrder(int orderId) {
    Order* order = orderManager_.findById(orderId);
    if (!order) throw std::runtime_error("Заказ #" + std::to_string(orderId) + " не найден");
    if (order->getStatus() == OrderStatus::CANCELLED) {
        throw std::runtime_error("Заказ #" + std::to_string(orderId) + " уже отменён");
    }
    if (order->getStatus() == OrderStatus::SHIPPED || order->getStatus() == OrderStatus::DELIVERED) {
        throw std::runtime_error("Нельзя отменить уже отправленный или доставленный заказ #" + std::to_string(orderId));
    }
    releaseOrderReservation(*order);
    order->setStatus(OrderStatus::CANCELLED);
}

std::string OrderMediator::formatProductsReport() {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "=== ОСНОВНОЙ СКЛАД (main) ===\n";
    bool hasMain = false;
    for (auto it = mainWarehouse_.begin(); it != mainWarehouse_.end(); ++it) {
        hasMain = true;
        int id = it->getId();
        int phys = it->getQuantity().getValue();
        int res = getReservedQty(id);
        int avail = phys - res;
        oss << "  ID " << id << " | " << it->getName() << " [" << it->getCategory() << "]"
            << " | Цена: " << (it->getPrice().getValue() / 100.0) << " руб."
            << " | Физ. остаток: " << phys << ", Резерв: " << res << ", Доступно: " << avail
            << " | Масса: " << it->getWeight().getValue() << " кг\n";
    }
    if (!hasMain) oss << "  (пусто)\n";

    oss << "=== РЕЗЕРВНЫЙ СКЛАД (backup) ===\n";
    bool hasBackup = false;
    for (auto it = backupWarehouse_.begin(); it != backupWarehouse_.end(); ++it) {
        hasBackup = true;
        oss << "  ID " << it->getId() << " | " << it->getName() << " [" << it->getCategory() << "]"
            << " | Цена: " << (it->getPrice().getValue() / 100.0) << " руб."
            << " | Остаток: " << it->getQuantity().getValue()
            << " | Масса: " << it->getWeight().getValue() << " кг\n";
    }
    if (!hasBackup) oss << "  (пусто)\n";
    return oss.str();
}

std::string OrderMediator::formatOrdersReport() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "=== СПИСОК ЗАКАЗОВ ===\n";
    const auto& orders = orderManager_.getAllOrders();
    if (orders.empty()) {
        oss << "  (заказов пока нет)\n";
        return oss.str();
    }
    for (const auto& o : orders) {
        oss << "  Заказ #" << o->getId() << " | Клиент: " << o->getClient()
            << " | Статус: " << statusToString(o->getStatus())
            << " | Вес: " << o->getTotalWeight() << " кг"
            << " | Доставка: " << (o->getDelivery() ? o->getDelivery()->getName() : "нет");
        if (o->getDelivery()) {
            oss << " (" << (o->getDeliveryCost().getValue() / 100.0) << " руб.";
            if (!o->getDelivery()->isAvailable(*o)) {
                oss << " — НЕДОСТУПНА!";
            }
            oss << ")";
        }
        oss << " | Итого: " << (o->getTotalPrice().getValue() / 100.0) << " руб.";
        if (o->isPaid()) {
            oss << " [Оплачено: " << (o->getPaidAmount().getValue() / 100.0) << " руб.]";
        }
        if (o->getCashback().getValue() > 0) {
            oss << " | Кэшбэк: " << (o->getCashback().getValue() / 100.0) << " руб.";
        }
        oss << "\n    Состав: ";
        for (size_t i = 0; i < o->getItems().size(); ++i) {
            const auto& item = o->getItems()[i];
            oss << item->productSnapshot->getName() << " (ID " << item->sourceProductId << ") x"
                << item->quantity << " по " << (item->productSnapshot->getPrice().getValue() / 100.0) << " руб.";
            if (i + 1 < o->getItems().size()) oss << "; ";
        }
        oss << "\n";
    }
    return oss.str();
}

std::string OrderMediator::formatStatisticsReport() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    int total = (int)orderManager_.getAllOrders().size();
    int paidOrActive = 0, shipped = 0, cancelled = 0;
    for (const auto& o : orderManager_.getAllOrders()) {
        if (o->getStatus() == OrderStatus::PAID) paidOrActive++;
        else if (o->getStatus() == OrderStatus::SHIPPED || o->getStatus() == OrderStatus::DELIVERED) shipped++;
        else if (o->getStatus() == OrderStatus::CANCELLED) cancelled++;
    }
    oss << "=== СТАТИСТИКА МАГАЗИНА ===\n"
        << "  Всего заказов: " << total
        << " (оплачено/ждёт отправки: " << paidOrActive
        << ", отправлено/доставлено: " << shipped
        << ", отменено: " << cancelled << ")\n"
        << "  Уникальных клиентов: " << orderManager_.getUniqueClientsCount() << "\n"
        << "  Подтверждённый оборот (оплаченные, неотменённые заказы): "
        << (orderManager_.getTurnover().getValue() / 100.0) << " руб.\n";
    return oss.str();
}

std::string OrderMediator::formatSettingsReport() const {
    std::ostringstream oss;
    oss << "=== НАСТРОЙКИ МАГАЗИНА И СКЛАДА ===\n"
        << "  Валюта и точность: RUB, внутреннее хранение в целых копейках (int64_t), округление std::llround\n"
        << "  Вместимость складов: main = 50 поз., backup = 20 поз.\n"
        << "  Лимит активных заказов на одного клиента: 5\n"
        << "  Доставка и лимиты веса: courier (до 20.0 кг, 500.00 руб.), post (до 10.0 кг, 200.00 руб.), pickup (без лимита, 0.00 руб.)\n"
        << "  Доступные акции: discount10 (-10% на товары), cashback5 (5% кэшбэк), freedelivery (0 руб. доставка), gift (подарок)\n"
        << "  Модель резерва и возврата: резерв при создании, списание при отправке (SHIPPED), возврат средств и резерва при отмене до отправки\n";
    return oss.str();
}
