//
//  Order.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include "Product.h"
#include "Delivery.h"
#include "Discount.h"

enum class OrderStatus { PENDING, PAID, SHIPPED, DELIVERED, CANCELLED };

inline std::string statusToString(OrderStatus s) {
    switch (s) {
        case OrderStatus::PENDING:   return "PENDING (Ожидает оплаты)";
        case OrderStatus::PAID:      return "PAID (Оплачен)";
        case OrderStatus::SHIPPED:   return "SHIPPED (Отправлен)";
        case OrderStatus::DELIVERED: return "DELIVERED (Доставлен)";
        case OrderStatus::CANCELLED: return "CANCELLED (Отменён)";
    }
    return "UNKNOWN";
}

class OrderObserver {
public:
    virtual ~OrderObserver() = default;
    virtual void onStatusChanged(int orderId, OrderStatus oldStatus, OrderStatus newStatus) = 0;
};

class OrderItem {
public:
    int sourceProductId;
    std::unique_ptr<Product> productSnapshot;
    int quantity;

    OrderItem(int prodId, std::unique_ptr<Product> prod, int qty)
        : sourceProductId(prodId), productSnapshot(std::move(prod)), quantity(qty) {}

    std::int64_t getTotalPrice() const { return productSnapshot->getPrice().getValue() * quantity; }
    double getTotalWeight() const { return productSnapshot->getWeight().getValue() * quantity; }
};

class Order {
    int id_;
    std::string client_;
    OrderStatus status_;
    std::vector<std::unique_ptr<OrderItem>> items_;
    std::unique_ptr<Delivery> delivery_;
    std::vector<std::unique_ptr<DiscountStrategy>> discounts_;
    Price totalGoodsPrice_{0}, deliveryCost_{0}, cashback_{0}, paidAmount_{0};
    bool isPaid_ = false, hasGift_ = false;
    std::vector<OrderObserver*> observers_;

public:
    Order(int id, std::string client) : id_(id), client_(std::move(client)), status_(OrderStatus::PENDING) {}

    int getId() const { return id_; }
    std::string getClient() const { return client_; }
    OrderStatus getStatus() const { return status_; }
    bool isPaid() const { return isPaid_; }
    Price getPaidAmount() const { return paidAmount_; }
    Price getCashback() const { return cashback_; }
    Price getGoodsPrice() const { return totalGoodsPrice_; }
    Price getDeliveryCost() const { return deliveryCost_; }
    const std::vector<std::unique_ptr<OrderItem>>& getItems() const { return items_; }
    const Delivery* getDelivery() const { return delivery_.get(); }
    Delivery* getDeliveryMutable() { return delivery_.get(); }

    void addItem(int sourceProductId, std::unique_ptr<Product> prodSnapshot, int qty);
    void addGift(std::unique_ptr<Product> gift);
    void applyDiscount(std::unique_ptr<DiscountStrategy> discount);
    void setDelivery(std::unique_ptr<Delivery> delivery);
    void addObserver(OrderObserver* obs) { observers_.push_back(obs); }
    void removeObserver(OrderObserver* obs);
    void setStatus(OrderStatus newStatus);
    void recalculate();

    void setGoodsPrice(Price p) { totalGoodsPrice_ = p; }
    void setDeliveryCost(Price p) { deliveryCost_ = p; }
    void setCashback(Price p) { cashback_ = p; }
    Price getTotalPrice() const {
        if (isPaid_) return paidAmount_;
        return Price(totalGoodsPrice_.getValue() + deliveryCost_.getValue());
    }
    double getTotalWeight() const;

    friend std::ostream& operator<<(std::ostream& os, const Order& order);
};
