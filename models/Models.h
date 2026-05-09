#pragma once
#include <QString>
#include <QDateTime>
#include <vector>

// ─── Base Entity ────────────────────────────────────────────────────────────
class Entity {
protected:
    int id;
public:
    Entity(int id = 0) : id(id) {}
    virtual ~Entity() = default;
    int getId() const { return id; }
    virtual QString toString() const = 0;
};

// ─── User ────────────────────────────────────────────────────────────────────
class User : public Entity {
public:
    enum Role { ADMIN, STAFF };
private:
    QString username, password, name;
    Role role;
public:
    User() : Entity(0), role(STAFF) {}
    User(int id, QString u, QString p, QString n, Role r)
        : Entity(id), username(u), password(p), name(n), role(r) {}
    QString getUsername() const { return username; }
    QString getPassword() const { return password; }
    QString getName()     const { return name; }
    Role    getRole()     const { return role; }
    bool    isAdmin()     const { return role == ADMIN; }
    QString toString()    const override { return name + " (" + username + ")"; }
};

// ─── MenuItem ────────────────────────────────────────────────────────────────
class MenuItem : public Entity {
public:
    enum Category { BREAKFAST, LUNCH, DINNER, SNACK, BEVERAGE };
private:
    QString name, description;
    double price;
    int stock;
    Category category;
    bool available;
public:
    MenuItem() : Entity(0), price(0), stock(0), category(SNACK), available(true) {}
    MenuItem(int id, QString n, QString desc, double p, int s, Category c)
        : Entity(id), name(n), description(desc), price(p), stock(s), category(c), available(true) {}

    QString  getName()        const { return name; }
    QString  getDescription() const { return description; }
    double   getPrice()       const { return price; }
    int      getStock()       const { return stock; }
    Category getCategory()    const { return category; }
    bool     isAvailable()    const { return available && stock > 0; }

    void setName(QString n)        { name = n; }
    void setDescription(QString d) { description = d; }
    void setPrice(double p)        { price = p; }
    void setStock(int s)           { stock = s; }
    void setCategory(Category c)   { category = c; }
    void setAvailable(bool a)      { available = a; }
    void decreaseStock(int qty)    { stock = qMax(0, stock - qty); }

    static QString categoryName(Category c) {
        switch(c) {
            case BREAKFAST: return "Breakfast";
            case LUNCH:     return "Lunch";
            case DINNER:    return "Dinner";
            case SNACK:     return "Snack";
            case BEVERAGE:  return "Beverage";
        }
        return "Unknown";
    }
    QString toString() const override {
        return name + " - Rs." + QString::number(price, 'f', 2);
    }
};

// ─── Customer ────────────────────────────────────────────────────────────────
class Customer : public Entity {
    QString name, phone, email;
    double totalSpent;
    int orderCount;
public:
    Customer() : Entity(0), totalSpent(0), orderCount(0) {}
    Customer(int id, QString n, QString ph, QString em)
        : Entity(id), name(n), phone(ph), email(em), totalSpent(0), orderCount(0) {}

    QString getName()       const { return name; }
    QString getPhone()      const { return phone; }
    QString getEmail()      const { return email; }
    double  getTotalSpent() const { return totalSpent; }
    int     getOrderCount() const { return orderCount; }

    void setName(QString n)  { name = n; }
    void setPhone(QString p) { phone = p; }
    void setEmail(QString e) { email = e; }
    void addOrder(double amt){ totalSpent += amt; orderCount++; }

    QString toString() const override { return name + " | " + phone; }
};

// ─── OrderItem ───────────────────────────────────────────────────────────────
struct OrderItem {
    int     menuItemId;
    QString itemName;
    int     quantity;
    double  unitPrice;
    double  subtotal() const { return quantity * unitPrice; }
};

// ─── Order ───────────────────────────────────────────────────────────────────
class Order : public Entity {
public:
    enum Status { PENDING, PREPARING, READY, DELIVERED, CANCELLED };
private:
    int customerId;
    QString customerName;
    std::vector<OrderItem> items;
    Status status;
    QDateTime createdAt;
    double discount;
    QString staffName;
public:
    Order() : Entity(0), customerId(0), status(PENDING), discount(0) {
        createdAt = QDateTime::currentDateTime();
    }
    Order(int id, int custId, QString custName, QString staff)
        : Entity(id), customerId(custId), customerName(custName),
          status(PENDING), discount(0), staffName(staff) {
        createdAt = QDateTime::currentDateTime();
    }

    int    getCustomerId()   const { return customerId; }
    QString getCustomerName()const { return customerName; }
    Status getStatus()       const { return status; }
    QDateTime getCreatedAt() const { return createdAt; }
    double getDiscount()     const { return discount; }
    QString getStaffName()   const { return staffName; }
    const std::vector<OrderItem>& getItems() const { return items; }

    void setStatus(Status s)   { status = s; }
    void setDiscount(double d) { discount = d; }
    void addItem(OrderItem oi) { items.push_back(oi); }

    double subtotal() const {
        double t = 0;
        for (auto& i : items) t += i.subtotal();
        return t;
    }
    double tax()   const { return subtotal() * 0.05; }
    double total() const { return subtotal() + tax() - discount; }

    static QString statusName(Status s) {
        switch(s) {
            case PENDING:   return "Pending";
            case PREPARING: return "Preparing";
            case READY:     return "Ready";
            case DELIVERED: return "Delivered";
            case CANCELLED: return "Cancelled";
        }
        return "Unknown";
    }
    QString toString() const override {
        return "Order #" + QString::number(id) + " - " + customerName;
    }
};
