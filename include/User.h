#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <algorithm>
#include <numeric>
#include "Order.h"
#include "Product.h"


class User {
protected:
    int userId;
    std::string name;
    std::string email;
    std::string role;
    int loyaltyLevel;
    std::vector<std::shared_ptr<Order>> orders;

public:
    User(int id, const std::string& name, const std::string& email,
        const std::string& role, int loyaltyLevel = 0)
        : userId(id), name(name), email(email), role(role), loyaltyLevel(loyaltyLevel) {
    }

    virtual ~User() = default;

    virtual void displayMenu() = 0;
    virtual bool hasPermission(const std::string& action) const = 0;

    virtual std::shared_ptr<Order> createOrder(int orderId) {
        auto order = std::make_shared<Order>(orderId, userId);
        orders.push_back(order);
        return order;
    }

    virtual std::string viewOrderStatus(int orderId) const {
        auto it = std::find_if(orders.begin(), orders.end(),
            [orderId](const std::shared_ptr<Order>& order) {
                return order->getOrderId() == orderId;
            });

        if (it != orders.end()) {
            return (*it)->getStatus();
        }
        return "Заказ не найден";
    }

    virtual bool cancelOrder(int orderId) {
        auto it = std::find_if(orders.begin(), orders.end(),
            [orderId](const std::shared_ptr<Order>& order) {
                return order->getOrderId() == orderId;
            });

        if (it != orders.end() && (*it)->getStatus() == "pending") {
            (*it)->updateStatus("canceled");
            return true;
        }
        return false;
    }

    int getUserId() const { return userId; }
    std::string getName() const { return name; }
    std::string getEmail() const { return email; }
    std::string getRole() const { return role; }
    int getLoyaltyLevel() const { return loyaltyLevel; }
    const std::vector<std::shared_ptr<Order>>& getOrders() const { return orders; }

    std::vector<std::shared_ptr<Order>> filterOrdersByStatus(const std::string& status) const {
        std::vector<std::shared_ptr<Order>> filtered;

        std::copy_if(orders.begin(), orders.end(), std::back_inserter(filtered),
            [status](const std::shared_ptr<Order>& order) {
                return order->getStatus() == status;
            });

        return filtered;
    }

    double getTotalSpent() const {
        return std::accumulate(orders.begin(), orders.end(), 0.0,
            [](double total, const std::shared_ptr<Order>& order) {
                return total + order->getTotalPrice();
            });
    }

    void displayOrders() const {
        std::cout << "\nЗаказы пользователя " << name << ":\n";
        for (const auto& order : orders) {
            order->display();
        }
    }
};

class Admin : public User {
public:
    Admin(int id, const std::string& name, const std::string& email)
        : User(id, name, email, "admin", 1) {
    }

    void displayMenu() override {
        std::cout << "\n=== Меню администратора ===\n"
            << "1. Добавить новый продукт\n"
            << "2. Обновить информацию о продукте\n"
            << "3. Удалить продукт\n"
            << "4. Просмотр всех заказов\n"
            << "5. Просмотр деталей заказа\n"
            << "6. Изменить статус заказа\n"
            << "7. Просмотр истории статусов заказа\n"
            << "8. Просмотр журнала аудита\n"
            << "9. Сформировать отчет (CSV)\n"
            << "10. Выход\n";
    }

    bool hasPermission(const std::string& action) const override {
        return true;
    }

    void addProduct(std::vector<std::shared_ptr<Product>>& products,
        const std::string& name, double price, int stock) {
        int newId = products.empty() ? 1 : products.back()->getProductId() + 1;
        auto product = std::make_shared<Product>(newId, name, price, stock);
        products.push_back(product);
        std::cout << "Продукт добавлен: ";
        product->display();
    }

    void updateProduct(std::vector<std::shared_ptr<Product>>& products,
        int productId, double newPrice, int newStock) {
        auto it = std::find_if(products.begin(), products.end(),
            [productId](const std::shared_ptr<Product>& product) {
                return product->getProductId() == productId;
            });

        if (it != products.end()) {
            (*it)->setPrice(newPrice);
            (*it)->setStockQuantity(newStock);
            std::cout << "Продукт обновлен: ";
            (*it)->display();
        }
        else {
            std::cout << "Продукт не найден\n";
        }
    }

    void deleteProduct(std::vector<std::shared_ptr<Product>>& products, int productId) {
        auto it = std::find_if(products.begin(), products.end(),
            [productId](const std::shared_ptr<Product>& product) {
                return product->getProductId() == productId;
            });

        if (it != products.end()) {
            std::cout << "Удаление продукта: ";
            (*it)->display();
            products.erase(it);
        }
        else {
            std::cout << "Продукт не найден\n";
        }
    }

    void viewAllOrders(const std::vector<std::shared_ptr<User>>& users) const {
        std::cout << "\n=== Все заказы ===\n";
        for (const auto& user : users) {
            for (const auto& order : user->getOrders()) {
                order->display();
            }
        }
    }

    void updateOrderStatus(std::shared_ptr<Order> order, const std::string& newStatus) {
        if (order) {
            order->updateStatus(newStatus);
            std::cout << "Статус заказа " << order->getOrderId()
                << " изменен на: " << newStatus << "\n";
        }
    }
};

class Manager : public User {
public:
    Manager(int id, const std::string& name, const std::string& email)
        : User(id, name, email, "manager", 1) {
    }

    void displayMenu() override {
        std::cout << "\n=== Меню менеджера ===\n"
            << "1. Просмотр заказов в ожидании утверждения\n"
            << "2. Утвердить заказ\n"
            << "3. Обновить количество товара на складе\n"
            << "4. Просмотр деталей заказа\n"
            << "5. Изменить статус заказа\n"
            << "6. Просмотр истории утвержденных заказов\n"
            << "7. Просмотр истории статусов заказов\n"
            << "8. Выход\n";
    }

    bool hasPermission(const std::string& action) const override {
        return action == "approve_order" || action == "update_order" ||
            action == "view_orders" || action == "update_stock";
    }

    bool approveOrder(std::shared_ptr<Order> order) {
        if (order && order->getStatus() == "pending") {
            order->updateStatus("processing");
            std::cout << "Заказ " << order->getOrderId() << " утвержден\n";
            return true;
        }
        return false;
    }

    void updateStock(std::vector<std::shared_ptr<Product>>& products,
        int productId, int newQuantity) {
        auto it = std::find_if(products.begin(), products.end(),
            [productId](const std::shared_ptr<Product>& product) {
                return product->getProductId() == productId;
            });

        if (it != products.end()) {
            (*it)->setStockQuantity(newQuantity);
            std::cout << "Количество товара обновлено: ";
            (*it)->display();
        }
        else {
            std::cout << "Продукт не найден\n";
        }
    }
};

class Customer : public User {
private:
    std::shared_ptr<Order> currentOrder;

public:
    Customer(int id, const std::string& name, const std::string& email, int loyaltyLevel = 0)
        : User(id, name, email, "customer", loyaltyLevel) {
    }

    void displayMenu() override {
        std::cout << "\n=== Меню покупателя ===\n"
            << "1. Создать новый заказ\n"
            << "2. Добавить товар в заказ\n"
            << "3. Удалить товар из заказа\n"
            << "4. Просмотр моих заказов\n"
            << "5. Просмотр статуса заказа\n"
            << "6. Оплатить заказ\n"
            << "7. Оформить возврат заказа\n"
            << "8. Просмотр истории статусов заказа\n"
            << "9. Выход\n";
    }

    bool hasPermission(const std::string& action) const override {
        return action == "create_order" || action == "view_own_orders" ||
            action == "pay_order" || action == "return_order";
    }

    std::shared_ptr<Order> createOrder(int orderId) override {
        currentOrder = User::createOrder(orderId);
        std::cout << "Создан новый заказ ID: " << orderId << "\n";
        return currentOrder;
    }

    void addToOrder(std::shared_ptr<Product> product, int quantity) {
        if (!currentOrder) {
            std::cout << "Сначала создайте заказ\n";
            return;
        }

        if (product->getStockQuantity() >= quantity) {
            auto orderItem = std::make_shared<OrderItem>(
                currentOrder->getItems().size() + 1, product, quantity);
            currentOrder->addItem(orderItem);
            std::cout << "Товар добавлен в заказ\n";
        }
        else {
            std::cout << "Недостаточно товара на складе\n";
        }
    }

    void removeFromOrder(int productId) {
        if (currentOrder) {
            currentOrder->removeItem(productId);
            std::cout << "Товар удален из заказа\n";
        }
    }

    bool makePayment(std::unique_ptr<PaymentStrategy> strategy) {
        if (!currentOrder || currentOrder->isEmpty()) {
            std::cout << "Нет активного заказа для оплаты\n";
            return false;
        }

        double amount = currentOrder->getTotalPrice();
        std::string orderId = std::to_string(currentOrder->getOrderId());

        if (strategy->pay(amount, orderId)) {
            auto payment = std::make_unique<Payment>(
                "PAY" + orderId, amount, strategy->getType());
            payment->complete();
            currentOrder->setPayment(std::move(payment));
            currentOrder->updateStatus("completed");
            std::cout << "Оплата успешно завершена\n";
            return true;
        }

        std::cout << "Ошибка оплаты\n";
        return false;
    }

    bool returnOrder(int orderId) {
        auto it = std::find_if(orders.begin(), orders.end(),
            [orderId](const std::shared_ptr<Order>& order) {
                return order->getOrderId() == orderId &&
                    order->getStatus() == "completed";
            });

        if (it != orders.end()) {
            (*it)->updateStatus("returned");
            std::cout << "Заказ " << orderId << " возвращен\n";
            return true;
        }

        std::cout << "Невозможно вернуть заказ\n";
        return false;
    }

    std::shared_ptr<Order> getCurrentOrder() const { return currentOrder; }
};