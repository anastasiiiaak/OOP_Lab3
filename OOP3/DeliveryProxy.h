//
//  DeliveryProxy.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <memory>
#include <map>
#include <string>
#include "Delivery.h"

class DeliveryProxy : public Delivery {
    std::unique_ptr<Delivery> realDelivery_;
    mutable std::map<std::string, Price> cache_;
    mutable int cacheHits_ = 0;
    bool forceUnavailable_ = false;

    std::string buildCacheKey(const Order& order) const;
public:
    explicit DeliveryProxy(std::unique_ptr<Delivery> delivery) : realDelivery_(std::move(delivery)) {}
    Price getCost(const Order& order) const override;
    bool isAvailable(const Order& order) const override;
    std::string getName() const override { return realDelivery_->getName() + " (Proxy)"; }
    std::string getEstimatedTime() const override { return realDelivery_->getEstimatedTime(); }
    int getCacheHits() const { return cacheHits_; }
    void setForceUnavailable(bool flag) { forceUnavailable_ = flag; }
};
