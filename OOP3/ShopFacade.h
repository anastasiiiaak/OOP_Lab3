//
//  ShopFacade.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <string>
#include <vector>
#include <utility>
#include "OrderMediator.h"

class ShopFacade {
    OrderMediator& mediator_;
public:
    explicit ShopFacade(OrderMediator& mediator) : mediator_(mediator) {}

    std::string addProduct(const std::string& type, Price price, int qty, double weight);
    std::string setProductPrice(int productId, Price newPrice);
    std::string changeProductQuantity(int productId, int delta);
    std::string transferProduct(int productId, const std::string& fromWh, const std::string& toWh);
    std::string removeProduct(int productId);

    std::string createOrder(const std::string& client,
                            const std::vector<std::pair<int, int>>& itemsSpec,
                            const std::string& deliveryType,
                            const std::vector<std::string>& discountCodes);
    std::string confirmPayment(int orderId);
    std::string shipOrder(int orderId);
    std::string confirmDelivery(int orderId);
    std::string cancelOrder(int orderId);

    std::string showProducts();
    std::string showOrders() const;
    std::string showStatistics() const;
    std::string showSettings() const;
    std::string getHelp() const;
};
