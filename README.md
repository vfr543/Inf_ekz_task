\# Отчет по реализации системы интернет-магазина

\## Описание задачи

\- Цель работы: Разработать систему интернет-магазина на C++ 20 с использованием принципов объектно-ориентированного программирования, умных указателей и интеграции с базой данных PostgreSQL.



\- Краткое описание: Реализована многофункциональная система интернет-магазина с поддержкой ролевой модели (администратор, менеджер, покупатель), полноценной работой с заказами, системой оплаты, аудитом действий и интеграцией с PostgreSQL.



\- Используемые технологии:



-- C++ 20 (компилятор с поддержкой стандарта C++ 20)



-- PostgreSQL 13+ (система управления базами данных)



-- libpqxx 7.7+ (C++ клиент для PostgreSQL)



-- CMake 3.10+ (система сборки)



-- STL (Standard Template Library)



\# Архитектура проекта

\## Классы и их взаимосвязи

1\. Шаблонный класс DatabaseConnection<T>

\- Назначение: Универсальное подключение к PostgreSQL



\- Принципы: Шаблонное программирование, RAII



\- Методы: executeQuery, executeNonQuery, beginTransaction, commitTransaction, rollbackTransaction



\- Особенности: Автоматическое управление соединением, поддержка транзакций



2\. Иерархия классов пользователей

text

User (абстрактный базовый класс)

\- ├── Admin (администратор)

\- ├── Manager (менеджер)

\- └── Customer (покупатель)



Принципы ООП:



\- Наследование: Все классы пользователей наследуются от базового класса User

\- Полиморфизм: Виртуальные методы displayMenu() и hasPermission()

\- Абстрактные классы: User содержит чисто виртуальные функции



3\. Классы бизнес-логики

\- Order: Управление заказами (композиция с OrderItem и Payment)

\- Product: Модель товара

\- OrderItem: Элемент заказа (не может существовать без Order)

\- Payment: Оплата заказа (композиция с Order)



4\. Стратегии оплаты



PaymentStrategy (абстрактный класс)

\- ├── CreditCardPayment

\- ├── EWalletPayment

\- └── SBPPayment

Принципы:



\- Strategy Pattern: Динамический выбор способа оплаты

\- Полиморфизм: Общий интерфейс pay()



\## Применение принципов ООП

1\. Наследование

```

class User {

&nbsp;   virtual void displayMenu() = 0; // Чисто виртуальная функция

};



class Admin : public User {

&nbsp;   void displayMenu() override; // Реализация для администратора

};

```

2\. Полиморфизм

```

std::vector<std::shared\_ptr<User>> users;

users.push\_back(std::make\_shared<Admin>(...));

users.push\_back(std::make\_shared<Customer>(...));



// Полиморфный вызов

for (auto\& user : users) {

&nbsp;   user->displayMenu(); // Вызовется соответствующая реализация

}

```

3\. Композиция

```

class Order {

private:

&nbsp;   std::vector<std::shared\_ptr<OrderItem>> items; // Композиция

&nbsp;   std::unique\_ptr<Payment> payment; // Композиция через unique\_ptr

&nbsp;   

public:

&nbsp;   ~Order() {

&nbsp;       // OrderItem уничтожаются вместе с Order

&nbsp;   }

};

```

4\. Агрегация

```

class User {

private:

&nbsp;   std::vector<std::shared\_ptr<Order>> orders; // Агрегация через shared\_ptr

&nbsp;   

public:

&nbsp;   // Заказы могут существовать независимо от пользователя

};

```

\# Работа с базой данных

\## Структура базы данных

Таблицы:

1\. users - информация о пользователях с ролями



2\. products - каталог товаров с проверкой цен



3\. orders - заказы с текущим статусом



4\. order\_items - элементы заказов



5\. order\_status\_history - история изменений статусов



6\. audit\_log - журнал аудита действий



Ограничения:

\- CHECK для цены продукта (price > 0)



\- CHECK для количества товара (stock\_quantity ≥ 0)



\- UNIQUE для email пользователя



\- Внешние ключи для обеспечения ссылочной целостности



Хранимые процедуры и функции

1\. Хранимая процедура createOrder

```

CREATE OR REPLACE PROCEDURE createOrder(...)

-- Создает заказ с элементами в транзакции

-- Проверяет наличие товара

-- Обновляет остатки на складе

-- Рассчитывает итоговую стоимость

```

2\. Функции:

\- getOrderStatus() - возвращает статус заказа



\- getUserOrderCount() - количество заказов пользователя



\- getTotalSpentByUser() - общая сумма покупок



\- canReturnOrder() - проверка возможности возврата



\- getOrderStatusHistory() - история статусов заказа



\- getAuditLogByUser() - журнал действий пользователя



\- generateAuditReport() - формирование CSV отчета



\## Триггеры

1\. Триггер обновления статуса заказа

```

CREATE TRIGGER trigger\_update\_order\_date

BEFORE UPDATE ON orders

-- Автоматически обновляет order\_date при изменении статуса

```

2\. Триггер обновления цен

```

CREATE TRIGGER trigger\_update\_order\_total

AFTER UPDATE OF price ON products

-- Обновляет total\_price заказов при изменении цены продукта

```

3\. Триггеры аудита



\- audit\_product\_changes() - логирование изменений продуктов



\- audit\_user\_changes() - логирование изменений пользователей



\- Автоматическая запись в audit\_log при операциях CRUD



\## Механизм транзакций

```

void beginTransaction();

void commitTransaction();

void rollbackTransaction();



// Пример использования

db->beginTransaction();

try {

&nbsp;   // Операции с базой данных

&nbsp;   db->executeNonQuery("UPDATE ...");

&nbsp;   db->commitTransaction();

} catch (...) {

&nbsp;   db->rollbackTransaction();

&nbsp;   throw;

}

```

\# Умные указатели и STL

\## Использование умных указателей

1\. std::unique\_ptr

```

// Композиция: Payment владеется Order

class Order {

&nbsp;   std::unique\_ptr<Payment> payment; // Уникальное владение

};



// DatabaseConnection управляет подключением

std::unique\_ptr<DatabaseConnection<std::string>> db;

```

2\. std::shared\_ptr

```

// Агрегация: User ссылается на Order

class User {

&nbsp;   std::vector<std::shared\_ptr<Order>> orders; // Разделяемое владение

};



// Продукты используются несколькими заказами

std::vector<std::shared\_ptr<Product>> products;

```

\## STL алгоритмы и лямбда-выражения

1\. Фильтрация заказов (std::copy\_if)

```

std::vector<std::shared\_ptr<Order>> filterOrdersByStatus(

&nbsp;   const std::string\& status) const {

&nbsp;   

&nbsp;   std::vector<std::shared\_ptr<Order>> filtered;

&nbsp;   std::copy\_if(orders.begin(), orders.end(),

&nbsp;                std::back\_inserter(filtered),

&nbsp;                \[status](const auto\& order) { // Лямбда-функция

&nbsp;                    return order->getStatus() == status;

&nbsp;                });

&nbsp;   return filtered;

}

```

2\. Агрегация данных (std::accumulate)

```

double getTotalSpent() const {

&nbsp;   return std::accumulate(orders.begin(), orders.end(), 0.0,

&nbsp;       \[](double total, const auto\& order) { // Лямбда-функция

&nbsp;           return total + order->getTotalPrice();

&nbsp;       });

}

```

3\. Поиск элементов (std::find\_if)

```

auto it = std::find\_if(products.begin(), products.end(),

&nbsp;   \[productId](const auto\& product) {

&nbsp;       return product->getProductId() == productId;

&nbsp;   });

```

\# Логика ролей и прав доступа

\## Возможности ролей

1\. Администратор

\- Полный доступ ко всем функциям системы



\- Управление товарами: добавление, обновление, удаление



\- Управление заказами: просмотр всех заказов, изменение статусов



\- Аналитика: просмотр истории, журнала аудита, формирование отчетов



\- Пример операции:



```

admin->addProduct(products, "Ноутбук", 75000.00, 10);

```

2\. Менеджер

\- Обработка заказов: утверждение, обновление статусов



\- Управление складом: обновление количества товаров



\- Просмотр заказов: только те, с которыми работал



\- Ограниченный аудит: только операции с заказами



\- Пример операции:



```

manager->approveOrder(order);

```

3\. Покупатель

\- Управление своими заказами: создание, просмотр, оплата



\- Оплата: выбор стратегии (карта, электронный кошелек, СБП)



\- Возвраты: в соответствии с бизнес-правилами



\- Доступ к данным: только свои заказы и их история



\- Пример операции:



```

customer->makePayment(std::make\_unique<CreditCardPayment>(...));

```

\## Проверка прав доступа

```

// Лямбда-функция проверки прав

auto checkPermission = \[](const User\& user, 

&nbsp;                        const std::string\& action) -> bool {

&nbsp;   return user.hasPermission(action);

};



// Использование в бизнес-логике

if (!currentUser->hasPermission("update\_product")) {

&nbsp;   throw std::runtime\_error("Доступ запрещен");

}

```

\# Аудит и история изменений

\## Система аудита

1\. Таблица audit\_log

```

CREATE TABLE audit\_log (

&nbsp;   entity\_type VARCHAR(20),  -- 'order', 'product', 'user'

&nbsp;   entity\_id INTEGER,        -- ID сущности

&nbsp;   operation VARCHAR(20),    -- 'insert', 'update', 'delete'

&nbsp;   performed\_by INTEGER,     -- Пользователь, выполнивший операцию

&nbsp;   performed\_at TIMESTAMP,   -- Дата и время операции

&nbsp;   details TEXT              -- Детали операции

);

```

2\. Автоматическое логирование

\- Триггеры PostgreSQL: автоматическая запись при изменениях



\- Бизнес-логика C++: ручное логирование сложных операций



\- Ошибки: фиксация всех исключений и ошибок транзакций



3\. Пример записи аудита

```

entity\_type: 'order'

entity\_id: 1001

operation: 'update'

performed\_by: 1

performed\_at: 2024-01-14 10:30:00

details: 'Изменение статуса с pending на completed'

```

\## История статусов заказов

1\. Таблица order\_status\_history

```

CREATE TABLE order\_status\_history (

&nbsp;   order\_id INTEGER,      -- Ссылка на заказ

&nbsp;   old\_status VARCHAR(20), -- Предыдущий статус

&nbsp;   new\_status VARCHAR(20), -- Новый статус

&nbsp;   changed\_at TIMESTAMP,  -- Время изменения

&nbsp;   changed\_by INTEGER     -- Кто изменил

);

```

2\. Механизм работы

\- Триггер: автоматическое сохранение при изменении статуса



\- Процедура updateOrderStatus: централизованное обновление



\- Доступ: в зависимости от роли пользователя



\# Отчет в формате CSV

\## Описание отчета

Отчет "История изменений заказов и действий пользователей" объединяет данные из:



\- Таблицы orders (информация о заказах)



\- Таблицы order\_status\_history (история статусов)



\- Таблицы audit\_log (журнал аудита)



SQL-запрос формирования отчета

```

CREATE OR REPLACE FUNCTION generateAuditReport()

RETURNS TABLE(...) AS $$

BEGIN

&nbsp;   RETURN QUERY

&nbsp;   SELECT o.order\_id, o.status, o.total\_price,

&nbsp;          o.order\_date, osh.changed\_at,

&nbsp;          osh.old\_status, osh.new\_status,

&nbsp;          u1.name as changed\_by,

&nbsp;          al.operation as audit\_operation,

&nbsp;          u2.name as audit\_performed\_by,

&nbsp;          al.performed\_at as audit\_time

&nbsp;   FROM orders o

&nbsp;   LEFT JOIN order\_status\_history osh ON o.order\_id = osh.order\_id

&nbsp;   LEFT JOIN users u1 ON osh.changed\_by = u1.user\_id

&nbsp;   LEFT JOIN audit\_log al ON o.order\_id = al.entity\_id 

&nbsp;        AND al.entity\_type = 'order'

&nbsp;   LEFT JOIN users u2 ON al.performed\_by = u2.user\_id;

END;

$$ LANGUAGE plpgsql;

```

\## Пример содержимого CSV-файла

```

order\_id,order\_status,order\_total,order\_date,status\_change\_time,old\_status,new\_status,changed\_by,audit\_operation,audit\_performed\_by,audit\_time

1001,completed,89999.00,2024-01-14 10:00:00,2024-01-14 10:30:00,pending,completed,Менеджер Иванов,update,Администратор,2024-01-14 10:30:00

1001,completed,89999.00,2024-01-14 10:00:00,2024-01-14 11:00:00,completed,shipped,Администратор,update,Администратор,2024-01-14 11:00:00

```

\# Сборка и запуск проекта

\## Требования к окружению

1\. Компилятор C++: g++ 10+ / MSVC 2019+ с поддержкой C++ 20



2\. PostgreSQL: версия 13 или выше



3\. libpqxx: версия 7.7 или выше



4\. CMake: версия 3.10 или выше



5\. Операционная система: Windows 10+, Linux, macOS



\## Инструкции по сборке

1\. Установка зависимостей

```

\# Ubuntu/Debian

sudo apt-get update

sudo apt-get install postgresql postgresql-contrib

sudo apt-get install libpqxx-dev cmake g++



\# Windows (vcpkg)

vcpkg install postgresql libpqxx

```

2\. Настройка базы данных

```

\# Создание базы данных

sudo -u postgres createdb online\_store



\# Выполнение SQL скриптов

sudo -u postgres psql -d online\_store -f sql/tables.sql

sudo -u postgres psql -d online\_store -f sql/functions.sql

sudo -u postgres psql -d online\_store -f sql/procedures.sql

sudo -u postgres psql -d online\_store -f sql/triggers.sql

sudo -u postgres psql -d online\_store -f sql/sample\_data.sql

```

3\. Сборка проекта

```

\# Создание директории сборки

mkdir build

cd build



\# Конфигурация CMake

cmake ..



\# Сборка

cmake --build . --config Release

```

4\. Настройка подключения к БД

Отредактируйте строку подключения в main.cpp:



```

std::string connection\_string = 

&nbsp;   "host=localhost "

&nbsp;   "port=5432 "

&nbsp;   "dbname=online\_store "

&nbsp;   "user=postgres "

&nbsp;   "password=ваш\_пароль";

```

\## Инструкция по запуску

```

\# Запуск программы

./online\_store



\# Или на Windows

online\_store.exe

```

\## Пример работы программы

1\. Запуск и выбор роли

```

=== Интернет-магазин ===

1\. Войти как Администратор

2\. Войти как Менеджер

3\. Войти как Покупатель

4\. Выход

Выберите роль: 1

Вы вошли как Администратор

```

2\. Меню администратора

```

=== Меню администратора ===

1\. Добавить новый продукт

2\. Обновить информацию о продукте

3\. Удалить продукт

4\. Просмотр всех заказов

5\. Просмотр деталей заказа

6\. Изменить статус заказа

7\. Просмотр истории статусов заказа

8\. Просмотр журнала аудита

9\. Сформировать отчет (CSV)

10\. Выход

Выберите действие: 1

```

3\. Пример работы с заказами

```

Введите ID заказа: 1001

Заказ ID: 1001

Пользователь ID: 3

Статус: completed

Общая стоимость: 89999.00 руб.

Дата заказа: Sun Jan 14 10:00:00 2024

Товары:

&nbsp; Товар: Смартфон iPhone 15, Количество: 1, Цена: 89999.00 руб.

Информация об оплате:

Оплата ID: PAY1001, Сумма: 89999.00 руб., Метод: Банковская карта, Статус: completed

```

4\. Пример журнала аудита

```

Журнал аудита (последние 20 записей):

1 | order | 1001 | update | 1 | 2024-01-14 10:30:00 | Изменение статуса с pending на completed

2 | product | 2 | update | 1 | 2024-01-14 09:00:00 | Изменение цены с 85000.00 на 89999.00

3 | order | 1001 | insert | 3 | 2024-01-14 10:00:00 | Создан новый заказ с 1 товарами

```

