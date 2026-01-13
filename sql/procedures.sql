-- Хранимая процедура создания заказа
CREATE OR REPLACE PROCEDURE createOrder(
    user_id_param INTEGER,
    product_ids INTEGER[],
    quantities INTEGER[],
    OUT order_id_result INTEGER
)
LANGUAGE plpgsql
AS $$
DECLARE
    i INTEGER;
    product_price DECIMAL;
    product_stock INTEGER;
    total DECIMAL := 0;
BEGIN
    -- Начало транзакции
    BEGIN
        -- Создание заказа
        INSERT INTO orders (user_id, status, total_price)
        VALUES (user_id_param, 'pending', 0)
        RETURNING order_id INTO order_id_result;
        
        -- Добавление элементов заказа
        FOR i IN 1..array_length(product_ids, 1) LOOP
            -- Проверка наличия товара
            SELECT price, stock_quantity INTO product_price, product_stock
            FROM products 
            WHERE product_id = product_ids[i];
            
            IF product_stock < quantities[i] THEN
                RAISE EXCEPTION 'Недостаточно товара на складе для продукта ID: %', product_ids[i];
            END IF;
            
            -- Добавление элемента заказа
            INSERT INTO order_items (order_id, product_id, quantity, price)
            VALUES (order_id_result, product_ids[i], quantities[i], product_price);
            
            -- Обновление количества на складе
            UPDATE products 
            SET stock_quantity = stock_quantity - quantities[i]
            WHERE product_id = product_ids[i];
            
            -- Расчет общей стоимости
            total := total + (product_price * quantities[i]);
        END LOOP;
        
        -- Обновление общей стоимости заказа
        UPDATE orders 
        SET total_price = total 
        WHERE order_id = order_id_result;
        
        -- Логирование
        INSERT INTO audit_log (entity_type, entity_id, operation, performed_by, details)
        VALUES ('order', order_id_result, 'insert', user_id_param, 
                'Создан новый заказ с ' || array_length(product_ids, 1) || ' товарами');
        
        COMMIT;
        
    EXCEPTION WHEN OTHERS THEN
        ROLLBACK;
        RAISE;
    END;
END;
$$;

-- Хранимая процедура обновления статуса заказа
CREATE OR REPLACE PROCEDURE updateOrderStatus(
    order_id_param INTEGER,
    new_status_param VARCHAR,
    changed_by_param INTEGER
)
LANGUAGE plpgsql
AS $$
DECLARE
    old_status_var VARCHAR;
BEGIN
    -- Получение старого статуса
    SELECT status INTO old_status_var
    FROM orders 
    WHERE order_id = order_id_param;
    
    -- Обновление статуса
    UPDATE orders 
    SET status = new_status_param
    WHERE order_id = order_id_param;
    
    -- Запись в историю
    INSERT INTO order_status_history (order_id, old_status, new_status, changed_by)
    VALUES (order_id_param, old_status_var, new_status_param, changed_by_param);
    
    -- Логирование
    INSERT INTO audit_log (entity_type, entity_id, operation, performed_by, details)
    VALUES ('order', order_id_param, 'update', changed_by_param, 
            'Изменение статуса с ' || old_status_var || ' на ' || new_status_param);
END;
$$;

-- Хранимая процедура возврата заказа
CREATE OR REPLACE PROCEDURE returnOrder(
    order_id_param INTEGER,
    user_id_param INTEGER
)
LANGUAGE plpgsql
AS $$
DECLARE
    can_return BOOLEAN;
BEGIN
    -- Проверка возможности возврата
    SELECT canReturnOrder(order_id_param) INTO can_return;
    
    IF NOT can_return THEN
        RAISE EXCEPTION 'Возврат заказа невозможен';
    END IF;
    
    -- Обновление статуса
    CALL updateOrderStatus(order_id_param, 'returned', user_id_param);
    
    -- Возврат товаров на склад
    UPDATE products p
    SET stock_quantity = p.stock_quantity + oi.quantity
    FROM order_items oi
    WHERE p.product_id = oi.product_id
    AND oi.order_id = order_id_param;
    
    -- Логирование
    INSERT INTO audit_log (entity_type, entity_id, operation, performed_by, details)
    VALUES ('order', order_id_param, 'update', user_id_param, 'Оформлен возврат заказа');
END;
$$;