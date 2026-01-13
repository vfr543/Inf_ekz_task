#pragma once
#include <iostream>
#include <string>
#include <memory>

class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;
    virtual bool pay(double amount, const std::string& orderId) = 0;
    virtual std::string getType() const = 0;
};

class CreditCardPayment : public PaymentStrategy {
private:
    std::string cardNumber;
    std::string expiryDate;
    std::string cvv;

public:
    CreditCardPayment(const std::string& card, const std::string& expiry, const std::string& cvv)
        : cardNumber(card), expiryDate(expiry), cvv(cvv) {
    }

    bool pay(double amount, const std::string& orderId) override {
        std::cout << "Оплата банковской картой: " << amount << " руб. для заказа " << orderId << "\n";
        return true;
    }

    std::string getType() const override { return "Банковская карта"; }
};

class EWalletPayment : public PaymentStrategy {
private:
    std::string walletId;

public:
    explicit EWalletPayment(const std::string& walletId) : walletId(walletId) {}

    bool pay(double amount, const std::string& orderId) override {
        std::cout << "Оплата электронным кошельком: " << amount << " руб. для заказа " << orderId << "\n";
        return true;
    }

    std::string getType() const override { return "Электронный кошелек"; }
};

class SBPPayment : public PaymentStrategy {
private:
    std::string phoneNumber;

public:
    explicit SBPPayment(const std::string& phone) : phoneNumber(phone) {}

    bool pay(double amount, const std::string& orderId) override {
        std::cout << "Оплата через СБП: " << amount << " руб. для заказа " << orderId << "\n";
        std::cout << "Ссылка для оплаты отправлена на номер: " << phoneNumber << "\n";
        return true;
    }

    std::string getType() const override { return "Система быстрых платежей (СБП)"; }
};
};