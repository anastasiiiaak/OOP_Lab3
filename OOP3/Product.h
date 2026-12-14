//
//  Product.h
//  OOP3
//
//  Created by Анастасия Калегина on 14.12.2026.
#pragma once
#include <string>
#include <memory>
#include "Attributes.h"

class Product {
protected:
    int id_;
    std::string name_;
    Price price_;
    Quantity quantity_;
    Weight weight_;
    std::string category_;
    static int nextId_;

public:
    Product(std::string name, std::int64_t price, int quantity, double weight, std::string category)
        : name_(std::move(name)), price_(price), quantity_(quantity), weight_(weight), category_(std::move(category)) {
        id_ = nextId_++;
    }

    virtual ~Product() = default;

    int getId() const { return id_; }
    std::string getName() const { return name_; }
    Price getPrice() const { return price_; }
    Quantity getQuantity() const { return quantity_; }
    Weight getWeight() const { return weight_; }
    std::string getCategory() const { return category_; }

    void setPrice(const Price& newPrice) { price_ = newPrice; }
    void changeQuantity(int delta) { quantity_.change(delta); }

    virtual std::unique_ptr<Product> clone() const = 0;
};

class Electronics : public Product {
public:
    Electronics(std::string name, std::int64_t price, int quantity, double weight)
        : Product(std::move(name), price, quantity, weight, "electronics") {}
};

class Clothing : public Product {
public:
    Clothing(std::string name, std::int64_t price, int quantity, double weight)
        : Product(std::move(name), price, quantity, weight, "clothing") {}
};

class Food : public Product {
public:
    Food(std::string name, std::int64_t price, int quantity, double weight)
        : Product(std::move(name), price, quantity, weight, "food") {}
};

class Smartphone : public Electronics {
public:
    Smartphone(std::int64_t price, int quantity, double weight) : Electronics("Смартфон", price, quantity, weight) {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Smartphone>(*this); }
};

class Laptop : public Electronics {
public:
    Laptop(std::int64_t price, int quantity, double weight) : Electronics("Ноутбук", price, quantity, weight) {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Laptop>(*this); }
};

class TShirt : public Clothing {
public:
    TShirt(std::int64_t price, int quantity, double weight) : Clothing("Футболка", price, quantity, weight) {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<TShirt>(*this); }
};

class Jacket : public Clothing {
public:
    Jacket(std::int64_t price, int quantity, double weight) : Clothing("Куртка", price, quantity, weight) {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Jacket>(*this); }
};

class Milk : public Food {
public:
    Milk(std::int64_t price, int quantity, double weight) : Food("Молоко", price, quantity, weight) {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Milk>(*this); }
};

class Bread : public Food {
public:
    Bread(std::int64_t price, int quantity, double weight) : Food("Хлеб", price, quantity, weight) {}
    std::unique_ptr<Product> clone() const override { return std::make_unique<Bread>(*this); }
};
