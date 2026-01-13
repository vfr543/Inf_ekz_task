#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <sstream>
#include "Product.h"
#include "PaymentStrategy.h"

class OrderItem {
private:
    int orderItemId;
    std::shared_ptr<Product> product;
    int quantity;
    double priceAtPurchase;

public:
    OrderItem(int id, std::shared_ptr<Product> product, int quantity)
        : orderItemId(id), product(product), quantity(quantity),
        priceAtPurchase(product->getPrice()) {
    }

    double getTotal() const { return priceAtPurchase * quantity; }

    void display() const {
        std::cout << "  Товар: " << product->getName()
            << ", Количество: " << quantity
            << ", Цена: " << priceAtPurchase
            << " руб., Итого: " << getTotal() << " руб.\n";
    }

    int getProductId() const { return product->getProductId(); }
    int getQuantity() const { return quantity; }
    std::shared_ptr<Product> getProduct() const { return product; }
};

inline std::string formatTime(const std::chrono::system_clock::time_point& tp) {
    auto time = std::chrono::system_clock::to_time_t(tp);

    std::tm tm_buf;

#ifdef _WIN32
    localtime_s(&tm_buf, &time);
#else
    localtime_r(&time, &tm_buf);
#endif

    std::stringstream ss;
    ss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

class Payment {
private:
    std::string paymentId;
    double amount;
    std::string method;
    std::string status;
    std::chrono::system_clock::time_point paymentDate;

public:
    Payment(const std::string& id, double amount, const std::string& method)
        : paymentId(id), amount(amount), method(method),
        status("pending"), paymentDate(std::chrono::system_clock::now()) {
    }

    void complete() { status = "completed"; }
    void fail() { status = "failed"; }

    std::string getStatus() const { return status; }
    double getAmount() const { return amount; }

    std::string getFormattedDate() const {
        return formatTime(paymentDate);
    }

    void display() const {
        std::cout << "Оплата ID: " << paymentId
            << ", Сумма: " << amount
            << " руб., Метод: " << method
            << ", Статус: " << status
            << ", Дата: " << getFormattedDate() << "\n";
    }
};

class Order {
private:
    int orderId;
    int userId;
    std::string status;
    double totalPrice;
    std::chrono::system_clock::time_point orderDate;
    std::vector<std::shared_ptr<OrderItem>> items;
    std::unique_ptr<Payment> payment;

public:
    Order(int id, int userId, const std::string& status = "pending")
        : orderId(id), userId(userId), status(status),
        totalPrice(0), orderDate(std::chrono::system_clock::now()) {
    }

    void addItem(std::shared_ptr<OrderItem> item) {
        items.push_back(item);
        totalPrice += item->getTotal();
    }

    void removeItem(int productId) {
        auto it = std::find_if(items.begin(), items.end(),
            [productId](const std::shared_ptr<OrderItem>& item) {
                return item->getProductId() == productId;
            });

        if (it != items.end()) {
            totalPrice -= (*it)->getTotal();
            items.erase(it);
        }
    }

    void setPayment(std::unique_ptr<Payment> payment) {
        this->payment = std::move(payment);
    }

    void updateStatus(const std::string& newStatus) {
        status = newStatus;
    }

    int getOrderId() const { return orderId; }
    int getUserId() const { return userId; }
    std::string getStatus() const { return status; }
    double getTotalPrice() const { return totalPrice; }
    const std::vector<std::shared_ptr<OrderItem>>& getItems() const { return items; }

    std::string getFormattedDate() const {
        return formatTime(orderDate);
    }

    void display() const {
        std::cout << "\nЗаказ ID: " << orderId
            << "\nПользователь ID: " << userId
            << "\nСтатус: " << status
            << "\nОбщая стоимость: " << totalPrice << " руб."
            << "\nДата заказа: " << getFormattedDate()
            << "Товары:\n";

        for (const auto& item : items) {
            item->display();
        }

        if (payment) {
            std::cout << "Информация об оплате:\n";
            payment->display();
        }
    }

    bool isEmpty() const { return items.empty(); }
};