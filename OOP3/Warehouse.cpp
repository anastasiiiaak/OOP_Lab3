//
//  Warehouse.cpp
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#include "Warehouse.h"
#include <algorithm>
#include <stdexcept>

Warehouse::Warehouse(size_t maxSize) : maxSize_(maxSize) {
    if (maxSize == 0) throw std::invalid_argument("Размер склада должен быть больше 0");
}

Warehouse::Warehouse(const Warehouse& other) : maxSize_(other.maxSize_) {
    for (const auto& p : other.products_) {
        products_.push_back(p->clone());
    }
}

Warehouse& Warehouse::operator=(const Warehouse& other) {
    if (this != &other) {
        products_.clear();
        maxSize_ = other.maxSize_;
        for (const auto& p : other.products_) {
            products_.push_back(p->clone());
        }
    }
    return *this;
}

Warehouse::Warehouse(Warehouse&& other) noexcept
    : products_(std::move(other.products_)), maxSize_(other.maxSize_) {
    other.maxSize_ = 0;
}

Warehouse& Warehouse::operator=(Warehouse&& other) noexcept {
    if (this != &other) {
        products_ = std::move(other.products_);
        maxSize_ = other.maxSize_;
        other.maxSize_ = 0;
    }
    return *this;
}

void Warehouse::addProduct(std::unique_ptr<Product> product) {
    if (products_.size() >= maxSize_) throw std::runtime_error("Склад переполнен!");
    if (findById(product->getId()) != nullptr) {
        throw std::runtime_error("Товар с таким ID уже существует на складе!");
    }
    products_.push_back(std::move(product));
}

bool Warehouse::removeById(int id) {
    auto it = std::remove_if(products_.begin(), products_.end(),
        [id](const auto& p) { return p->getId() == id; });
    
    if (it != products_.end()) {
        products_.erase(it, products_.end());
        return true;
    }
    return false;
}

void Warehouse::removeByIndex(size_t index) {
    if (index >= products_.size()) throw std::out_of_range("Индекс вне диапазона");
    products_.erase(products_.begin() + index);
}

void Warehouse::transferProduct(int id, Warehouse& dest) {
    if (this == &dest) throw std::runtime_error("Нельзя переносить товар в тот же склад!");
    
    auto it = std::find_if(products_.begin(), products_.end(),
        [id](const auto& p) { return p->getId() == id; });
    
    if (it == products_.end()) throw std::runtime_error("Товар для переноса не найден!");
    if (dest.products_.size() >= dest.maxSize_) throw std::runtime_error("Склад назначения переполнен! Перенос отменен.");
    if (dest.findById(id) != nullptr) throw std::runtime_error("Дубликат ID в складе назначения!");

    dest.products_.push_back(std::move(*it));
    products_.erase(it);
}

Product* Warehouse::findById(int id) const {
    for (const auto& p : products_) {
        if (p->getId() == id) return p.get();
    }
    return nullptr;
}

std::vector<Product*> Warehouse::findByCategory(const std::string& category) const {
    std::vector<Product*> result;
    for (const auto& p : products_) {
        if (p->getCategory() == category) result.push_back(p.get());
    }
    return result;
}
