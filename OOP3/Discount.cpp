//
//  Discount.cpp
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#include "Discount.h"
#include "Order.h"

std::string PercentageDiscount::getName() const { return "Скидка " + std::to_string(percent_) + "%"; }
void PercentageDiscount::apply(Order& order) const {
    std::int64_t goodsPrice = order.getGoodsPrice().getValue();
    std::int64_t newPrice = goodsPrice - (goodsPrice * percent_ / 100);
    order.setGoodsPrice(Price(newPrice));
}

std::string CashbackDiscount::getName() const { return "Кэшбэк " + std::to_string(percent_) + "%"; }
void CashbackDiscount::apply(Order& order) const {
    std::int64_t goodsPrice = order.getGoodsPrice().getValue();
    order.setCashback(Price(goodsPrice * percent_ / 100));
}

std::string FreeDeliveryDiscount::getName() const { return "Бесплатная доставка"; }
void FreeDeliveryDiscount::apply(Order& order) const {
    order.setDeliveryCost(Price(0));
}

std::string GiftDiscount::getName() const { return "Подарок (Молоко)"; }
void GiftDiscount::apply(Order& order) const {
    order.addGift(std::make_unique<Milk>(0, 1, 0.1));
}
