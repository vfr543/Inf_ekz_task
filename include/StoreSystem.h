#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <fstream>
#include <functional>
#include "DatabaseConnection.h"
#include "User.h"
#include "Product.h"
#include "Order.h"
#include "PaymentStrategy.h"

class StoreSystem {
private:
    std::unique_ptr<DatabaseConnection<std::string>> db;
    std::vector<std::shared_ptr<User>> users;
    std::vector<std::shared_ptr<Product>> products;
    std::shared_ptr<User> currentUser;

public:
    StoreSystem(const std::string& connection_string) {
        db = std::make_unique<DatabaseConnection<std::string>>(connection_string);
        initializeData();
    }

    void initializeData() {
        users.push_back(std::make_shared<Admin>(1, "Администратор", "admin@store.com"));
        users.push_back(std::make_shared<Manager>(2, "Менеджер Иванов", "manager@store.com"));
        users.push_back(std::make_shared<Customer>(3, "Покупатель Петров", "customer1@store.com"));
        users.push_back(std::make_shared<Customer>(4, "Покупатель Сидорова", "customer2@store.com", 1));

        products.push_back(std::make_shared<Product>(1, "Ноутбук Dell", 75000.00, 10));
        products.push_back(std::make_shared<Product>(2, "Смартфон iPhone 15", 89999.00, 20));
        products.push_back(std::make_shared<Product>(3, "Наушники Sony", 12999.00, 50));
        products.push_back(std::make_shared<Product>(4, "Клавиатура Logitech", 3499.00, 100));
        products.push_back(std::make_shared<Product>(5, "Мышь беспроводная", 1999.00, 150));
    }

    void run() {
        while (true) {
            showMainMenu();
            int choice;
            std::cin >> choice;

            switch (choice) {
            case 1: loginAsAdmin(); break;
            case 2: loginAsManager(); break;
            case 3: loginAsCustomer(); break;
            case 4: return;
            default: std::cout << "Неверный выбор\n";
            }

            if (currentUser) {
                userMenuLoop();
                currentUser.reset();
            }
        }
    }

private:
    void showMainMenu() {
        std::cout << "\n=== Интернет-магазин ===\n"
            << "1. Войти как Администратор\n"
            << "2. Войти как Менеджер\n"
            << "3. Войти как Покупатель\n"
            << "4. Выход\n"
            << "Выберите роль: ";
    }

    void loginAsAdmin() {
        currentUser = users[0];
        std::cout << "Вы вошли как Администратор\n";
    }

    void loginAsManager() {
        currentUser = users[1];
        std::cout << "Вы вошли как Менеджер\n";
    }

    void loginAsCustomer() {
        std::cout << "\nВыберите покупателя:\n";
        for (size_t i = 2; i < users.size(); i++) {
            std::cout << i - 1 << ". " << users[i]->getName() << "\n";
        }

        int choice;
        std::cin >> choice;

        if (choice > 0 && choice <= users.size() - 2) {
            currentUser = users[choice + 1];
            std::cout << "Вы вошли как " << currentUser->getName() << "\n";
        }
        else {
            std::cout << "Неверный выбор\n";
        }
    }

    void userMenuLoop() {
        while (true) {
            currentUser->displayMenu();

            int choice;
            std::cin >> choice;

            if (!handleUserChoice(choice)) {
                break;
            }
        }
    }

    bool handleUserChoice(int choice) {
        if (auto admin = std::dynamic_pointer_cast<Admin>(currentUser)) {
            return handleAdminChoice(admin, choice);
        }
        else if (auto manager = std::dynamic_pointer_cast<Manager>(currentUser)) {
            return handleManagerChoice(manager, choice);
        }
        else if (auto customer = std::dynamic_pointer_cast<Customer>(currentUser)) {
            return handleCustomerChoice(customer, choice);
        }
        return true;
    }

    bool handleAdminChoice(std::shared_ptr<Admin> admin, int choice) {
        switch (choice) {
        case 1: addProduct(admin); break;
        case 2: updateProduct(admin); break;
        case 3: deleteProduct(admin); break;
        case 4: admin->viewAllOrders(users); break;
        case 5: viewOrderDetails(); break;
        case 6: updateOrderStatusForAdmin(admin); break;
        case 7: viewOrderHistory(); break;
        case 8: viewAuditLog(); break;
        case 9: generateReport(); break;
        case 10: return false;
        default: std::cout << "Неверный выбор\n";
        }
        return true;
    }

    bool handleManagerChoice(std::shared_ptr<Manager> manager, int choice) {
        switch (choice) {
        case 1: viewPendingOrders(); break;
        case 2: approveOrder(manager); break;
        case 3: updateStock(manager); break;
        case 4: viewOrderDetails(); break;
        case 5: updateOrderStatusForManager(manager); break;
        case 6: viewApprovedOrders(manager); break;
        case 7: viewOrderHistory(); break;
        case 8: return false;
        default: std::cout << "Неверный выбор\n";
        }
        return true;
    }

    bool handleCustomerChoice(std::shared_ptr<Customer> customer, int choice) {
        switch (choice) {
        case 1: createOrder(customer); break;
        case 2: addToOrder(customer); break;
        case 3: removeFromOrder(customer); break;
        case 4: customer->displayOrders(); break;
        case 5: viewOrderStatus(customer); break;
        case 6: makePayment(customer); break;
        case 7: returnOrder(customer); break;
        case 8: viewOrderHistory(); break;
        case 9: return false;
        default: std::cout << "Неверный выбор\n";
        }
        return true;
    }

    void addProduct(std::shared_ptr<Admin> admin) {
        std::string name;
        double price;
        int stock;

        std::cout << "Введите название продукта: ";
        std::cin.ignore();
        std::getline(std::cin, name);

        std::cout << "Введите цену: ";
        std::cin >> price;

        std::cout << "Введите количество на складе: ";
        std::cin >> stock;

        admin->addProduct(products, name, price, stock);
    }

    void updateProduct(std::shared_ptr<Admin> admin) {
        int productId;
        double newPrice;
        int newStock;

        displayProducts();
        std::cout << "Введите ID продукта: ";
        std::cin >> productId;

        std::cout << "Введите новую цену: ";
        std::cin >> newPrice;

        std::cout << "Введите новое количество: ";
        std::cin >> newStock;

        admin->updateProduct(products, productId, newPrice, newStock);
    }

    void deleteProduct(std::shared_ptr<Admin> admin) {
        int productId;

        displayProducts();
        std::cout << "Введите ID продукта для удаления: ";
        std::cin >> productId;

        admin->deleteProduct(products, productId);
    }

    void viewOrderDetails() {
        int orderId;
        std::cout << "Введите ID заказа: ";
        std::cin >> orderId;

        for (const auto& user : users) {
            for (const auto& order : user->getOrders()) {
                if (order->getOrderId() == orderId) {
                    order->display();
                    return;
                }
            }
        }
        std::cout << "Заказ не найден\n";
    }

    void updateOrderStatusForAdmin(std::shared_ptr<Admin> admin) {
        int orderId;
        std::string newStatus;

        std::cout << "Введите ID заказа: ";
        std::cin >> orderId;

        std::cout << "Введите новый статус: ";
        std::cin >> newStatus;

        for (const auto& user : users) {
            for (const auto& order : user->getOrders()) {
                if (order->getOrderId() == orderId) {
                    admin->updateOrderStatus(order, newStatus);
                    return;
                }
            }
        }
        std::cout << "Заказ не найден\n";
    }

    void updateOrderStatusForManager(std::shared_ptr<Manager> manager) {
        int orderId;
        std::string newStatus;

        std::cout << "Введите ID заказа: ";
        std::cin >> orderId;

        std::cout << "Введите новый статус: ";
        std::cin >> newStatus;

        for (const auto& user : users) {
            for (const auto& order : user->getOrders()) {
                if (order->getOrderId() == orderId) {
                    if (newStatus == "processing" || newStatus == "completed") {
                        order->updateStatus(newStatus);
                        std::cout << "Статус заказа обновлен\n";
                    }
                    else {
                        std::cout << "Менеджер не может установить этот статус\n";
                    }
                    return;
                }
            }
        }
        std::cout << "Заказ не найден\n";
    }

    void viewOrderHistory() {
        int orderId;
        std::cout << "Введите ID заказа: ";
        std::cin >> orderId;

        try {
            auto result = db->executeQuery(
                "SELECT * FROM getOrderStatusHistory(" + std::to_string(orderId) + ")");

            if (result.empty()) {
                std::cout << "История изменений для заказа " << orderId << " не найдена\n";
                return;
            }

            std::cout << "\nИстория статусов заказа " << orderId << ":\n";
            std::cout << "ID | Старый статус | Новый статус | Дата изменения | Изменил\n";
            std::cout << "----------------------------------------------------------------\n";

            for (const auto& row : result) {
                for (size_t i = 0; i < row.size(); i++) {
                    std::cout << row[i];
                    if (i < row.size() - 1) std::cout << " | ";
                }
                std::cout << "\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }

    void viewAuditLog() {
        try {
            auto result = db->executeQuery(
                "SELECT al.log_id, al.entity_type, al.entity_id, al.operation, "
                "u.name as performed_by, al.performed_at, al.details "
                "FROM audit_log al "
                "LEFT JOIN users u ON al.performed_by = u.user_id "
                "ORDER BY al.performed_at DESC LIMIT 20");

            if (result.empty()) {
                std::cout << "Журнал аудита пуст\n";
                return;
            }

            std::cout << "\nЖурнал аудита (последние 20 записей):\n";
            std::cout << "ID | Тип | ID сущности | Операция | Кто выполнил | Когда | Детали\n";
            std::cout << "----------------------------------------------------------------\n";

            for (const auto& row : result) {
                for (size_t i = 0; i < row.size(); i++) {
                    std::cout << row[i];
                    if (i < row.size() - 1) std::cout << " | ";
                }
                std::cout << "\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }

    void generateReport() {
        try {
            auto result = db->executeQuery("SELECT * FROM generateAuditReport()");

            if (result.empty()) {
                std::cout << "Нет данных для отчета\n";
                return;
            }

            std::ofstream file("audit_report.csv");
            if (file.is_open()) {
                file << "order_id,order_status,order_total,order_date,status_change_time,"
                    << "old_status,new_status,changed_by,audit_operation,audit_performed_by,audit_time\n";

                for (const auto& row : result) {
                    for (size_t i = 0; i < row.size(); i++) {
                        std::string cell = row[i];
                        if (cell.find(',') != std::string::npos ||
                            cell.find('\"') != std::string::npos) {
                            std::replace(cell.begin(), cell.end(), '\"', '\'');
                            file << "\"" << cell << "\"";
                        }
                        else {
                            file << cell;
                        }
                        if (i < row.size() - 1) file << ",";
                    }
                    file << "\n";
                }

                file.close();
                std::cout << "Отчет сохранен в audit_report.csv ("
                    << result.size() << " записей)\n";
            }
            else {
                std::cout << "Ошибка создания файла\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }

    void viewPendingOrders() {
        std::cout << "\nЗаказы в ожидании утверждения:\n";
        bool found = false;

        for (const auto& user : users) {
            auto pendingOrders = user->filterOrdersByStatus("pending");
            for (const auto& order : pendingOrders) {
                order->display();
                found = true;
            }
        }

        if (!found) {
            std::cout << "Нет заказов в ожидании утверждения\n";
        }
    }

    void approveOrder(std::shared_ptr<Manager> manager) {
        int orderId;
        std::cout << "Введите ID заказа для утверждения: ";
        std::cin >> orderId;

        for (const auto& user : users) {
            for (const auto& order : user->getOrders()) {
                if (order->getOrderId() == orderId) {
                    manager->approveOrder(order);
                    return;
                }
            }
        }
        std::cout << "Заказ не найден\n";
    }

    void updateStock(std::shared_ptr<Manager> manager) {
        int productId, newQuantity;

        displayProducts();
        std::cout << "Введите ID продукта: ";
        std::cin >> productId;

        std::cout << "Введите новое количество: ";
        std::cin >> newQuantity;

        manager->updateStock(products, productId, newQuantity);
    }

    void viewApprovedOrders(std::shared_ptr<Manager> manager) {
        std::cout << "\nИстория утвержденных заказов:\n";
        bool found = false;

        for (const auto& user : users) {
            auto processingOrders = user->filterOrdersByStatus("processing");
            for (const auto& order : processingOrders) {
                order->display();
                found = true;
            }
        }

        if (!found) {
            std::cout << "Нет утвержденных заказов\n";
        }
    }

    void createOrder(std::shared_ptr<Customer> customer) {
        static int orderCounter = 1000;
        orderCounter++;

        customer->createOrder(orderCounter);
        std::cout << "Создан заказ ID: " << orderCounter << "\n";
    }

    void addToOrder(std::shared_ptr<Customer> customer) {
        if (!customer->getCurrentOrder()) {
            std::cout << "Сначала создайте заказ\n";
            return;
        }

        int productId, quantity;

        displayProducts();
        std::cout << "Введите ID продукта: ";
        std::cin >> productId;

        std::cout << "Введите количество: ";
        std::cin >> quantity;

        auto it = std::find_if(products.begin(), products.end(),
            [productId](const std::shared_ptr<Product>& product) {
                return product->getProductId() == productId;
            });

        if (it != products.end()) {
            customer->addToOrder(*it, quantity);
        }
        else {
            std::cout << "Продукт не найден\n";
        }
    }

    void removeFromOrder(std::shared_ptr<Customer> customer) {
        if (!customer->getCurrentOrder()) {
            std::cout << "Нет активного заказа\n";
            return;
        }

        int productId;
        std::cout << "Введите ID продукта для удаления: ";
        std::cin >> productId;

        customer->removeFromOrder(productId);
    }

    void viewOrderStatus(std::shared_ptr<Customer> customer) {
        int orderId;
        std::cout << "Введите ID заказа: ";
        std::cin >> orderId;

        std::string status = customer->viewOrderStatus(orderId);
        std::cout << "Статус заказа: " << status << "\n";
    }

    void makePayment(std::shared_ptr<Customer> customer) {
        if (!customer->getCurrentOrder()) {
            std::cout << "Нет активного заказа для оплаты\n";
            return;
        }

        std::cout << "\nВыберите способ оплаты:\n"
            << "1. Банковская карта\n"
            << "2. Электронный кошелек\n"
            << "3. СБП\n";

        int choice;
        std::cin >> choice;

        std::unique_ptr<PaymentStrategy> strategy;

        switch (choice) {
        case 1: {
            std::string card, expiry, cvv;
            std::cout << "Введите номер карты: ";
            std::cin >> card;
            std::cout << "Введите срок действия (MM/YY): ";
            std::cin >> expiry;
            std::cout << "Введите CVV: ";
            std::cin >> cvv;
            strategy = std::make_unique<CreditCardPayment>(card, expiry, cvv);
            break;
        }
        case 2: {
            std::string walletId;
            std::cout << "Введите ID кошелька: ";
            std::cin >> walletId;
            strategy = std::make_unique<EWalletPayment>(walletId);
            break;
        }
        case 3: {
            std::string phone;
            std::cout << "Введите номер телефона: ";
            std::cin >> phone;
            strategy = std::make_unique<SBPPayment>(phone);
            break;
        }
        default:
            std::cout << "Неверный выбор\n";
            return;
        }

        customer->makePayment(std::move(strategy));
    }

    void returnOrder(std::shared_ptr<Customer> customer) {
        int orderId;
        std::cout << "Введите ID заказа для возврата: ";
        std::cin >> orderId;

        customer->returnOrder(orderId);
    }

    void displayProducts() const {
        std::cout << "\nДоступные продукты:\n";
        std::cout << "ID | Название | Цена | В наличии\n";
        std::cout << "---------------------------------\n";
        for (const auto& product : products) {
            std::cout << product->getProductId() << " | "
                << product->getName() << " | "
                << product->getPrice() << " руб. | "
                << product->getStockQuantity() << "\n";
        }
    }
};