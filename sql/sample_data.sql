-- Пользователи
INSERT INTO users (name, email, role, password_hash, loyalty_level) VALUES
('Администратор', 'admin@store.com', 'admin', 'hashed_password1', 1),
('Менеджер Иванов', 'manager@store.com', 'manager', 'hashed_password2', 1),
('Покупатель Петров', 'customer1@store.com', 'customer', 'hashed_password3', 0),
('Покупатель Сидорова', 'customer2@store.com', 'customer', 'hashed_password4', 1);

-- Продукты
INSERT INTO products (name, price, stock_quantity) VALUES
('Ноутбук Dell', 75000.00, 10),
('Смартфон iPhone 15', 89999.00, 20),
('Наушники Sony', 12999.00, 50),
('Клавиатура Logitech', 3499.00, 100),
('Мышь беспроводная', 1999.00, 150),
('Монитор 27"', 32999.00, 15);

-- Заказы (будут создаваться через процедуру)