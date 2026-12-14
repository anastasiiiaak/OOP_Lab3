//
//  OrderManager.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <vector>
#include <memory>
#include <set>
#include <stdexcept>
#include "Order.h"

class OrderManager {
    std::vector<std::unique_ptr<Order>> orders_;
    int nextId_ = 1;
    const int MAX_ACTIVE = 5;
public:
    Order* createOrder(const std::string& client) {
        int activeCount = 0;
        for (const auto& o : orders_) {
            if (o->getClient() == client &&
                o->getStatus() != OrderStatus::DELIVERED &&
                o->getStatus() != OrderStatus::CANCELLED) {
                activeCount++;
            }
        }
        if (activeCount >= MAX_ACTIVE) {
            throw std::runtime_error("Превышен лимит активных заказов для клиента (макс. 5)!");
        }
        auto order = std::make_unique<Order>(nextId_++, client);
        Order* ptr = order.get();
        orders_.push_back(std::move(order));
        return ptr;
    }

    Order* findById(int id) {
        for (const auto& o : orders_) {
            if (o->getId() == id) return o.get();
        }
        return nullptr;
    }

    const std::vector<std::unique_ptr<Order>>& getAllOrders() const { return orders_; }

    int getUniqueClientsCount() const {
        std::set<std::string> clients;
        for (const auto& o : orders_) clients.insert(o->getClient());
        return static_cast<int>(clients.size());
    }

    Price getTurnover() const {
        std::int64_t sum = 0;
        for (const auto& o : orders_) {
            if (o->getStatus() == OrderStatus::PAID ||
                o->getStatus() == OrderStatus::SHIPPED ||
                o->getStatus() == OrderStatus::DELIVERED) {
                sum += o->getPaidAmount().getValue();
            }
        }
        return Price(sum);
    }
};
