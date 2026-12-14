//
//  Delivery.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <string>
#include "Attributes.h"

class Order;

class Delivery {
public:
    virtual ~Delivery() = default;
    virtual Price getCost(const Order& order) const = 0;
    virtual bool isAvailable(const Order& order) const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getEstimatedTime() const = 0;
};

class CourierDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override;
    bool isAvailable(const Order& order) const override;
    std::string getName() const override;
    std::string getEstimatedTime() const override { return "1-2 дня"; }
};

class PostDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override;
    bool isAvailable(const Order& order) const override;
    std::string getName() const override;
    std::string getEstimatedTime() const override { return "5-10 дней"; }
};

class PickupDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override;
    bool isAvailable(const Order& order) const override;
    std::string getName() const override;
    std::string getEstimatedTime() const override { return "1-3 дня"; }
};
