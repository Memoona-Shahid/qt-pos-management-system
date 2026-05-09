#include "DataStore.h"
#include <QDate>

DataStore* DataStore::instance = nullptr;

DataStore::DataStore() {
    // ── Seed Users ──────────────────────────────────────────────────────────
    users = {
        {1, "admin",  "admin123",  "Admin User",    User::ADMIN},
        {2, "ali",    "ali123",    "Ali Hassan",     User::STAFF},
        {3, "sara",   "sara123",   "Sara Ahmed",     User::STAFF},
    };

    // ── Seed Menu ────────────────────────────────────────────────────────────
    menuItems = {
        {1,  "Chicken Biryani",  "Aromatic basmati rice with spiced chicken",    250.0, 50, MenuItem::LUNCH},
        {2,  "Beef Burger",      "Juicy beef patty with fresh veggies",           180.0, 40, MenuItem::SNACK},
        {3,  "Vegetable Soup",   "Seasonal veggies in light broth",               80.0,  60, MenuItem::LUNCH},
        {4,  "Paratha",          "Whole wheat flatbread, freshly made",           30.0, 100, MenuItem::BREAKFAST},
        {5,  "Omelette",         "Three-egg omelette with herbs",                 60.0,  80, MenuItem::BREAKFAST},
        {6,  "Daal Chawal",      "Lentil curry with steamed rice",               120.0,  70, MenuItem::LUNCH},
        {7,  "Grilled Chicken",  "Herb-marinated grilled chicken breast",        280.0,  30, MenuItem::DINNER},
        {8,  "Pasta Alfredo",    "Creamy white sauce pasta",                     200.0,  25, MenuItem::DINNER},
        {9,  "Samosa",           "Crispy pastry with spiced potato filling",      25.0, 200, MenuItem::SNACK},
        {10, "Tea",              "Doodh Pati chai",                               30.0, 999, MenuItem::BEVERAGE},
        {11, "Cold Coffee",      "Blended iced coffee with milk",                 80.0, 100, MenuItem::BEVERAGE},
        {12, "Mango Juice",      "Fresh mango juice",                             60.0,  80, MenuItem::BEVERAGE},
    };

    // ── Seed Customers ────────────────────────────────────────────────────────
    customers = {
        {1, "Usman Tariq",    "0300-1234567", "usman@uni.edu"},
        {2, "Fatima Malik",   "0321-9876543", "fatima@uni.edu"},
        {3, "Bilal Raza",     "0333-5556666", "bilal@uni.edu"},
        {4, "Ayesha Khan",    "0345-1112233", "ayesha@uni.edu"},
        {5, "Hassan Javed",   "0311-4445555", "hassan@uni.edu"},
    };
    // fix totals
    customers[0].addOrder(430.0);
    customers[1].addOrder(260.0); customers[1].addOrder(80.0);
    customers[2].addOrder(310.0);

    // ── Seed Orders ───────────────────────────────────────────────────────────
    {
        Order o1(1, 1, "Usman Tariq", "Ali Hassan");
        o1.addItem({1, "Chicken Biryani", 2, 250.0});
        o1.addItem({10,"Tea",            1,  30.0});
        o1.setStatus(Order::DELIVERED);
        orders.push_back(o1);

        Order o2(2, 2, "Fatima Malik", "Sara Ahmed");
        o2.addItem({4, "Paratha",   3,  30.0});
        o2.addItem({5, "Omelette",  1,  60.0});
        o2.addItem({10,"Tea",       2,  30.0});
        o2.setStatus(Order::DELIVERED);
        orders.push_back(o2);

        Order o3(3, 3, "Bilal Raza", "Ali Hassan");
        o3.addItem({7, "Grilled Chicken", 1, 280.0});
        o3.addItem({11,"Cold Coffee",     1,  80.0});
        o3.setStatus(Order::PREPARING);
        orders.push_back(o3);
    }
    nextOrderId   = 4;
    nextMenuId    = 13;
    nextCustomerId= 6;
}

DataStore* DataStore::get() {
    if (!instance) instance = new DataStore();
    return instance;
}

User* DataStore::login(const QString& u, const QString& p) {
    for (auto& usr : users)
        if (usr.getUsername() == u && usr.getPassword() == p) {
            currentUser = &usr;
            return &usr;
        }
    return nullptr;
}

MenuItem* DataStore::findMenuItem(int id) {
    for (auto& m : menuItems) if (m.getId()==id) return &m;
    return nullptr;
}

Customer* DataStore::findCustomer(int id) {
    for (auto& c : customers) if (c.getId()==id) return &c;
    return nullptr;
}

Customer* DataStore::findCustomerByPhone(const QString& ph) {
    for (auto& c : customers) if (c.getPhone()==ph) return &c;
    return nullptr;
}

Order* DataStore::findOrder(int id) {
    for (auto& o : orders) if (o.getId()==id) return &o;
    return nullptr;
}

int DataStore::addOrder(Order o) {
    int id = nextOrderId++;
    // rebuild with correct id
    Order fresh(id, o.getCustomerId(), o.getCustomerName(), o.getStaffName());
    fresh.setDiscount(o.getDiscount());
    for (auto& i : o.getItems()) fresh.addItem(i);
    orders.push_back(fresh);
    // update customer
    Customer* c = findCustomer(o.getCustomerId());
    if (c) c->addOrder(fresh.total());
    // decrease stock
    for (auto& oi : fresh.getItems()) {
        MenuItem* m = findMenuItem(oi.menuItemId);
        if (m) m->decreaseStock(oi.quantity);
    }
    return id;
}

void DataStore::updateOrderStatus(int id, Order::Status s) {
    Order* o = findOrder(id);
    if (o) o->setStatus(s);
}

double DataStore::getTodayRevenue() {
    double t = 0;
    QDate today = QDate::currentDate();
    for (auto& o : orders)
        if (o.getCreatedAt().date()==today && o.getStatus()!=Order::CANCELLED)
            t += o.total();
    return t;
}

int DataStore::getTodayOrderCount() {
    int cnt = 0;
    QDate today = QDate::currentDate();
    for (auto& o : orders)
        if (o.getCreatedAt().date()==today) cnt++;
    return cnt;
}

MenuItem* DataStore::getMostSoldItem() {
    if (menuItems.empty()) return nullptr;
    // simple heuristic: least stock = most sold
    auto it = std::min_element(menuItems.begin(), menuItems.end(),
        [](const MenuItem& a, const MenuItem& b){ return a.getStock()<b.getStock(); });
    return &(*it);
}
