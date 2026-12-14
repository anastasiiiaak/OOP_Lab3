//
//  ShopFacade.cpp
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#include "ShopFacade.h"
#include <sstream>
#include <iomanip>

std::string ShopFacade::addProduct(const std::string& type, Price price, int qty, double weight) {
    int id = mediator_.createAndAddProduct(type, price, qty, weight);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Товар создан и добавлен на склад main: ID=" << id
        << ", тип=" << type << ", цена=" << (price.getValue() / 100.0) << " руб."
        << ", кол-во=" << qty << ", масса=" << weight << " кг.";
    return oss.str();
}

std::string ShopFacade::setProductPrice(int productId, Price newPrice) {
    mediator_.updateProductPrice(productId, newPrice);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Цена товара ID=" << productId << " обновлена до " << (newPrice.getValue() / 100.0) << " руб.";
    return oss.str();
}

std::string ShopFacade::changeProductQuantity(int productId, int delta) {
    mediator_.changeProductQuantity(productId, delta);
    return "Остаток товара ID=" + std::to_string(productId) + " изменён на " + std::to_string(delta) + " шт.";
}

std::string ShopFacade::transferProduct(int productId, const std::string& fromWh, const std::string& toWh) {
    mediator_.transferProductBetweenWarehouses(productId, fromWh, toWh);
    return "Товар ID=" + std::to_string(productId) + " успешно перенесён со склада '" + fromWh + "' на '" + toWh + "'.";
}

std::string ShopFacade::removeProduct(int productId) {
    mediator_.removeProduct(productId);
    return "Товар ID=" + std::to_string(productId) + " удалён со склада.";
}

std::string ShopFacade::createOrder(const std::string& client,
                                    const std::vector<std::pair<int, int>>& itemsSpec,
                                    const std::string& deliveryType,
                                    const std::vector<std::string>& discountCodes) {
    int orderId = mediator_.createOrder(client, itemsSpec, deliveryType, discountCodes);
    Order* o = mediator_.getOrderManager().findById(orderId);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Создан заказ #" << orderId << " для клиента '" << client << "'"
        << " | Статус: " << statusToString(o->getStatus())
        << " | Доставка: " << o->getDelivery()->getName()
        << " (" << (o->getDeliveryCost().getValue() / 100.0) << " руб.)"
        << " | Итого к оплате: " << (o->getTotalPrice().getValue() / 100.0) << " руб.";
    return oss.str();
}

std::string ShopFacade::confirmPayment(int orderId) {
    mediator_.confirmPayment(orderId);
    Order* o = mediator_.getOrderManager().findById(orderId);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Оплата заказа #" << orderId << " подтверждена. Зафиксированная сумма: "
        << (o->getPaidAmount().getValue() / 100.0) << " руб.";
    return oss.str();
}

std::string ShopFacade::shipOrder(int orderId) {
    mediator_.shipOrder(orderId);
    return "Заказ #" + std::to_string(orderId) + " проверен через DeliveryProxy, списан со склада и отправлен (SHIPPED).";
}

std::string ShopFacade::confirmDelivery(int orderId) {
    mediator_.confirmDelivery(orderId);
    return "Доставка заказа #" + std::to_string(orderId) + " подтверждена (DELIVERED).";
}

std::string ShopFacade::cancelOrder(int orderId) {
    mediator_.cancelOrder(orderId);
    return "Заказ #" + std::to_string(orderId) + " отменён (CANCELLED), резерв возвращён в доступный остаток.";
}

std::string ShopFacade::showProducts() { return mediator_.formatProductsReport(); }
std::string ShopFacade::showOrders() const { return mediator_.formatOrdersReport(); }
std::string ShopFacade::showStatistics() const { return mediator_.formatStatisticsReport(); }
std::string ShopFacade::showSettings() const { return mediator_.formatSettingsReport(); }

std::string ShopFacade::getHelp() const {
    return
        "=== ДОСТУПНЫЕ КОМАНДЫ (денежные суммы вводятся в рублях, например 1000.50; масса в кг) ===\n"
        "  add product <type> <price_rub> <qty> <weight>   — создать товар (types: smartphone, laptop, tshirt, jacket, milk, bread)\n"
        "  set price <id> <price_rub>                      — изменить каталожную цену товара\n"
        "  change qty <id> <delta>                         — изменить физический остаток (например +5 или -2)\n"
        "  transfer product <id> <from_wh> <to_wh>         — перенос между складами (main <-> backup)\n"
        "  remove product <id>                             — удалить товар со склада\n"
        "  create order <client> <id:qty,...> <delivery> [discounts...]\n"
        "                                                  — создать заказ (delivery: courier, post, pickup;\n"
        "                                                    discounts: discount10, cashback5, freedelivery, gift)\n"
        "  confirm payment <orderId>                       — подтвердить оплату заказа\n"
        "  ship order <orderId>                            — отправить оплаченный заказ (проверка через DeliveryProxy)\n"
        "  confirm delivery <orderId>                      — подтвердить получение/доставку отправленного заказа\n"
        "  cancel order <orderId>                          — отменить заказ до отправки и вернуть резерв\n"
        "  show products                                   — показать товары на складах\n"
        "  show orders                                     — показать все заказы и их состав\n"
        "  show statistics                                 — показать статистику и оборот магазина\n"
        "  show settings                                   — показать настройки магазина, лимиты и тарифы\n"
        "  help                                            — показать эту справку\n"
        "  exit                                            — выход из программы\n";
}
