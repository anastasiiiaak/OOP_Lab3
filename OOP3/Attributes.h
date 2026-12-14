//
//  Attributes.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <stdexcept>
#include <cstdint>

class Price {
    std::int64_t value_; // Храним в копейках
public:
    Price() : value_(0) {}
    explicit Price(std::int64_t val) : value_(val) {
        if (val < 0) throw std::invalid_argument("Цена не может быть отрицательной");
    }
    std::int64_t getValue() const { return value_; }
    void setValue(std::int64_t newVal) {
        if (newVal < 0) throw std::invalid_argument("Цена не может быть отрицательной");
        value_ = newVal;
    }
    bool operator==(const Price& other) const { return value_ == other.value_; }
    bool operator!=(const Price& other) const { return value_ != other.value_; }
};

class Quantity {
    int value_;
public:
    explicit Quantity(int val) : value_(val) {
        if (val < 0) throw std::invalid_argument("Количество не может быть отрицательным");
    }
    int getValue() const { return value_; }
    void setValue(int newVal) {
        if (newVal < 0) throw std::invalid_argument("Количество не может быть отрицательным");
        value_ = newVal;
    }
    void change(int delta) {
        if (value_ + delta < 0) throw std::invalid_argument("Количество не может стать отрицательным");
        value_ += delta;
    }
};

class Weight {
    double value_; // В килограммах
public:
    explicit Weight(double val) : value_(val) {
        if (val < 0.0) throw std::invalid_argument("Вес не может быть отрицательным");
    }
    double getValue() const { return value_; }
    void setValue(double newVal) {
        if (newVal < 0.0) throw std::invalid_argument("Вес не может быть отрицательным");
        value_ = newVal;
    }
};
