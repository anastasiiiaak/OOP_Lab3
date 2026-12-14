//
//  Warehouse.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Product.h"

class WarehouseIterator {
    using InnerIt = std::vector<std::unique_ptr<Product>>::iterator;
    InnerIt current_;
public:
    explicit WarehouseIterator(InnerIt it) : current_(it) {}
    Product* operator*() const { return current_->get(); }
    Product* operator->() const { return current_->get(); }
    WarehouseIterator& operator++() { ++current_; return *this; }
    bool operator!=(const WarehouseIterator& other) const { return current_ != other.current_; }
};

class Warehouse {
    std::vector<std::unique_ptr<Product>> products_;
    size_t maxSize_;

public:
    explicit Warehouse(size_t maxSize);
    Warehouse(const Warehouse& other);
    Warehouse& operator=(const Warehouse& other);
    Warehouse(Warehouse&& other) noexcept;
    Warehouse& operator=(Warehouse&& other) noexcept;
    ~Warehouse() = default;

    void addProduct(std::unique_ptr<Product> product);
    bool removeById(int id);
    void removeByIndex(size_t index);
    void transferProduct(int id, Warehouse& dest);
    
    Product* findById(int id) const;
    std::vector<Product*> findByCategory(const std::string& category) const;

    WarehouseIterator begin() { return WarehouseIterator(products_.begin()); }
    WarehouseIterator end() { return WarehouseIterator(products_.end()); }
};
