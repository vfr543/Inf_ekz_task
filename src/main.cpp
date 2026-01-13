#include <iostream>
#include "C:/Users/po4ta/source/repos/online-store/online-store/include/StoreSystem.h"

int main() {
    setlocale(LC_ALL, "Russian");
    std::cout << "=== Система интернет-магазина ===\n";

    try {
        // Настройте строку подключения к вашей базе данных PostgreSQL
        std::string connection_string =
            "host=localhost "
            "port=5432 "
            "dbname=online_store "
            "user=postgres "
            "password=your_password";

        StoreSystem store(connection_string);
        store.run();

    }
    catch (const std::exception& e) {
        std::cerr << "\nКритическая ошибка: " << e.what() << std::endl;
        std::cerr << "Программа будет завершена.\n";
        return 1;
    }

    std::cout << "\nСпасибо за использование системы!\n";
    return 0;
}