#pragma once
#include <iostream>
#include <string>
#include <memory>

class Product {
private:
    int productId;
    std::string name;
    double price;
    int stockQuantity;

public:
    Product(int id, const std::string& name, double price, int stock)
        : productId(id), name(name), price(price), stockQuantity(stock) {
    }

    int getProductId() const { return productId; }
    std::string getName() const { return name; }
    double getPrice() const { return price; }
    int getStockQuantity() const { return stockQuantity; }

    void setName(const std::string& newName) { name = newName; }
    void setPrice(double newPrice) { price = newPrice; }
    void setStockQuantity(int quantity) { stockQuantity = quantity; }

    void display() const {
        std::cout << "ID: " << productId
            << ", Название: " << name
            << ", Цена: " << price
            << " руб., В наличии: " << stockQuantity << "\n";
    }
};