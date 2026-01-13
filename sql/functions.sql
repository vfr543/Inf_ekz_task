-- Функция для получения статуса заказа
CREATE OR REPLACE FUNCTION getOrderStatus(order_id_param INTEGER)
RETURNS VARCHAR AS $$
DECLARE
    order_status VARCHAR;
BEGIN
    SELECT status INTO order_status
    FROM orders 
    WHERE order_id = order_id_param;
    
    RETURN order_status;
END;
$$ LANGUAGE plpgsql;

-- Функция для получения количества заказов пользователя
CREATE OR REPLACE FUNCTION getUserOrderCount(user_id_param INTEGER)
RETURNS INTEGER AS $$
DECLARE
    order_count INTEGER;
BEGIN
    SELECT COUNT(*) INTO order_count
    FROM orders 
    WHERE user_id = user_id_param;
    
    RETURN order_count;
END;
$$ LANGUAGE plpgsql;

-- Функция для получения общей суммы потраченной пользователем
CREATE OR REPLACE FUNCTION getTotalSpentByUser(user_id_param INTEGER)
RETURNS DECIMAL AS $$
DECLARE
    total_spent DECIMAL;
BEGIN
    SELECT COALESCE(SUM(total_price), 0) INTO total_spent
    FROM orders 
    WHERE user_id = user_id_param AND status = 'completed';
    
    RETURN total_spent;
END;
$$ LANGUAGE plpgsql;

-- Функция проверки возможности возврата заказа
CREATE OR REPLACE FUNCTION canReturnOrder(order_id_param INTEGER)
RETURNS BOOLEAN AS $$
DECLARE
    order_status VARCHAR;
    order_date TIMESTAMP;
    days_passed INTEGER;
BEGIN
    SELECT status, order_date INTO order_status, order_date
    FROM orders 
    WHERE order_id = order_id_param;
    
    IF order_status != 'completed' THEN
        RETURN FALSE;
    END IF;
    
    days_passed := EXTRACT(DAY FROM (CURRENT_TIMESTAMP - order_date));
    
    IF days_passed > 30 THEN
        RETURN FALSE;
    END IF;
    
    RETURN TRUE;
END;
$$ LANGUAGE plpgsql;

-- Функция получения истории статусов заказа
CREATE OR REPLACE FUNCTION getOrderStatusHistory(order_id_param INTEGER)
RETURNS TABLE(
    history_id INTEGER,
    old_status VARCHAR,
    new_status VARCHAR,
    changed_at TIMESTAMP,
    changed_by_name VARCHAR
) AS $$
BEGIN
    RETURN QUERY
    SELECT 
        osh.history_id,
        osh.old_status,
        osh.new_status,
        osh.changed_at,
        u.name as changed_by_name
    FROM order_status_history osh
    JOIN users u ON osh.changed_by = u.user_id
    WHERE osh.order_id = order_id_param
    ORDER BY osh.changed_at DESC;
END;
$$ LANGUAGE plpgsql;

-- Функция получения журнала аудита пользователя
CREATE OR REPLACE FUNCTION getAuditLogByUser(user_id_param INTEGER)
RETURNS TABLE(
    log_id INTEGER,
    entity_type VARCHAR,
    entity_id INTEGER,
    operation VARCHAR,
    performed_by_name VARCHAR,
    performed_at TIMESTAMP,
    details TEXT
) AS $$
BEGIN
    RETURN QUERY
    SELECT 
        al.log_id,
        al.entity_type,
        al.entity_id,
        al.operation,
        u.name as performed_by_name,
        al.performed_at,
        al.details
    FROM audit_log al
    JOIN users u ON al.performed_by = u.user_id
    WHERE al.performed_by = user_id_param
    ORDER BY al.performed_at DESC;
END;
$$ LANGUAGE plpgsql;

-- Функция для формирования отчета CSV
CREATE OR REPLACE FUNCTION generateAuditReport()
RETURNS TABLE(
    order_id INTEGER,
    order_status VARCHAR,
    order_total DECIMAL,
    order_date TIMESTAMP,
    status_change_time TIMESTAMP,
    old_status VARCHAR,
    new_status VARCHAR,
    changed_by VARCHAR,
    audit_operation VARCHAR,
    audit_performed_by VARCHAR,
    audit_time TIMESTAMP
) AS $$
BEGIN
    RETURN QUERY
    SELECT 
        o.order_id,
        o.status as order_status,
        o.total_price as order_total,
        o.order_date,
        osh.changed_at as status_change_time,
        osh.old_status,
        osh.new_status,
        u1.name as changed_by,
        al.operation as audit_operation,
        u2.name as audit_performed_by,
        al.performed_at as audit_time
    FROM orders o
    LEFT JOIN order_status_history osh ON o.order_id = osh.order_id
    LEFT JOIN users u1 ON osh.changed_by = u1.user_id
    LEFT JOIN audit_log al ON o.order_id = al.entity_id AND al.entity_type = 'order'
    LEFT JOIN users u2 ON al.performed_by = u2.user_id
    ORDER BY o.order_id, osh.changed_at DESC, al.performed_at DESC;
END;
$$ LANGUAGE plpgsql;