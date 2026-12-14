//
//  DeliveryProxy.cpp
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#include "DeliveryProxy.h"
#include "Order.h"
#include <stdexcept>
#include <cmath>

std::string DeliveryProxy::buildCacheKey(const Order& order) const {
    // Округляем вес до граммов в ключе, чтобы изменение состава/веса сбрасывало старый кеш
    long long weightGrams = std::llround(order.getTotalWeight() * 1000.0);
    return realDelivery_->getName() + "_w" + std::to_string(weightGrams);
}

bool DeliveryProxy::isAvailable(const Order& order) const {
    return realDelivery_->isAvailable(order);
}

Price DeliveryProxy::getCost(const Order& order) const {
    if (!isAvailable(order)) {
        throw std::runtime_error("Доставка «" + realDelivery_->getName() + "» недоступна для заказа #" + std::to_string(order.getId()));
    }
    std::string key = buildCacheKey(order);
    auto it = cache_.find(key);
    if (it != cache_.end()) {
        ++cacheHits_;
        return it->second;
    }
    Price calculated = realDelivery_->getCost(order);
    cache_[key] = calculated;
    return calculated;
}
