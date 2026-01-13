CREATE OR REPLACE FUNCTION update_order_date_on_status_change()
RETURNS TRIGGER AS $$
BEGIN
    IF OLD.status != NEW.status THEN
        NEW.order_date = CURRENT_TIMESTAMP;
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trigger_update_order_date
BEFORE UPDATE ON orders
FOR EACH ROW
EXECUTE FUNCTION update_order_date_on_status_change();

CREATE OR REPLACE FUNCTION update_order_total_on_price_change()
RETURNS TRIGGER AS $$
BEGIN
    IF OLD.price != NEW.price THEN
        UPDATE orders o
        SET total_price = (
            SELECT SUM(oi.quantity * NEW.price)
            FROM order_items oi
            WHERE oi.order_id = o.order_id
            AND oi.product_id = NEW.product_id
        )
        WHERE o.order_id IN (
            SELECT order_id 
            FROM order_items 
            WHERE product_id = NEW.product_id
        );
        
        INSERT INTO audit_log (entity_type, entity_id, operation, performed_by, details)
        VALUES ('product', NEW.product_id, 'update', 1, 
                'Изменение цены с ' || OLD.price || ' на ' || NEW.price);
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trigger_update_order_total
AFTER UPDATE OF price ON products
FOR EACH ROW
EXECUTE FUNCTION update_order_total_on_price_change();

CREATE OR REPLACE FUNCTION audit_product_changes()
RETURNS TRIGGER AS $$
DECLARE
    operation_type VARCHAR;
    user_id_var INTEGER := 1;
BEGIN
    IF TG_OP = 'INSERT' THEN
        operation_type := 'insert';
    ELSIF TG_OP = 'UPDATE' THEN
        operation_type := 'update';
    ELSIF TG_OP = 'DELETE' THEN
        operation_type := 'delete';
    END IF;
    
    INSERT INTO audit_log (entity_type, entity_id, operation, performed_by, details)
    VALUES ('product', 
            COALESCE(NEW.product_id, OLD.product_id), 
            operation_type, 
            user_id_var,
            'Изменение продукта: ' || COALESCE(NEW.name, OLD.name));
    
    RETURN COALESCE(NEW, OLD);
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trigger_audit_products
AFTER INSERT OR UPDATE OR DELETE ON products
FOR EACH ROW
EXECUTE FUNCTION audit_product_changes();

CREATE OR REPLACE FUNCTION audit_user_changes()
RETURNS TRIGGER AS $$
DECLARE
    operation_type VARCHAR;
    user_id_var INTEGER := 1;
BEGIN
    IF TG_OP = 'INSERT' THEN
        operation_type := 'insert';
    ELSIF TG_OP = 'UPDATE' THEN
        operation_type := 'update';
    ELSIF TG_OP = 'DELETE' THEN
        operation_type := 'delete';
    END IF;
    
    INSERT INTO audit_log (entity_type, entity_id, operation, performed_by, details)
    VALUES ('user', 
            COALESCE(NEW.user_id, OLD.user_id), 
            operation_type, 
            user_id_var,
            'Изменение пользователя: ' || COALESCE(NEW.name, OLD.name));
    
    RETURN COALESCE(NEW, OLD);
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trigger_audit_users
AFTER INSERT OR UPDATE OR DELETE ON users
FOR EACH ROW
EXECUTE FUNCTION audit_user_changes();