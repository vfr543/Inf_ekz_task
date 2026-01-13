#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <stdexcept>
#include <functional>
#include <pqxx/pqxx>

template<typename T>
class DatabaseConnection {
private:
    std::unique_ptr<pqxx::connection> connection;
    std::unique_ptr<pqxx::work> transaction;

public:
    DatabaseConnection(const std::string& connection_string) {
        try {
            connection = std::make_unique<pqxx::connection>(connection_string);
            if (!connection->is_open()) {
                throw std::runtime_error("Не удалось подключиться к базе данных");
            }
            std::cout << "Подключение к базе данных установлено успешно\n";
        }
        catch (const std::exception& e) {
            throw std::runtime_error(std::string("Ошибка подключения: ") + e.what());
        }
    }

    ~DatabaseConnection() {
        if (transaction) {
            try {
                transaction->abort();
            }
            catch (...) {}
        }
        if (connection && connection->is_open()) {
            connection->close();
        }
    }

    std::vector<std::vector<std::string>> executeQuery(const std::string& query) {
        std::vector<std::vector<std::string>> results;

        try {
            pqxx::nontransaction ntxn(*connection);
            pqxx::result res = ntxn.exec(query);

            for (const auto& row : res) {
                std::vector<std::string> row_data;
                for (const auto& field : row) {
                    row_data.push_back(field.c_str());
                }
                results.push_back(row_data);
            }
        }
        catch (const std::exception& e) {
            throw std::runtime_error(std::string("Ошибка выполнения запроса: ") + e.what());
        }

        return results;
    }

    void executeNonQuery(const std::string& query) {
        try {
            pqxx::work wtxn(*connection);
            wtxn.exec(query);
            wtxn.commit();
        }
        catch (const std::exception& e) {
            throw std::runtime_error(std::string("Ошибка выполнения запроса: ") + e.what());
        }
    }

    void beginTransaction() {
        if (transaction) {
            throw std::runtime_error("Транзакция уже начата");
        }
        transaction = std::make_unique<pqxx::work>(*connection);
    }

    void commitTransaction() {
        if (!transaction) {
            throw std::runtime_error("Нет активной транзакции");
        }
        transaction->commit();
        transaction.reset();
    }

    void rollbackTransaction() {
        if (!transaction) {
            throw std::runtime_error("Нет активной транзакции");
        }
        transaction->abort();
        transaction.reset();
    }

    void createFunction(const std::string& function_sql) {
        executeNonQuery(function_sql);
    }

    void createTrigger(const std::string& trigger_sql) {
        executeNonQuery(trigger_sql);
    }

    std::string getTransactionStatus() {
        if (!transaction) {
            return "Нет активной транзакции";
        }
        return "Транзакция активна";
    }

    template<typename Func>
    T executeWithTransaction(Func func) {
        beginTransaction();
        try {
            T result = func();
            commitTransaction();
            return result;
        }
        catch (...) {
            rollbackTransaction();
            throw;
        }
    }

    pqxx::connection& getConnection() { return *connection; }
};