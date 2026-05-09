# 🍽 Cafeteria Management System
**University-Level OOP Project | C++ + Qt Widgets | No Database**

---

## 📁 Project Structure

```
CafeteriaMS/
├── CafeteriaMS.pro          # Qt project file
├── main.cpp                 # Entry point
├── models/
│   ├── Models.h             # Entity, User, MenuItem, Customer, Order (OOP hierarchy)
│   ├── DataStore.h/.cpp     # Singleton data store with hardcoded seed data
├── views/
│   ├── LoginWindow.h/.cpp   # Login dialog
│   ├── MainWindow.h/.cpp    # Sidebar + stacked page shell
│   ├── DashboardWidget      # Stats + recent orders
│   ├── MenuWidget           # CRUD for menu items
│   ├── OrderWidget          # Create orders + update status
│   ├── BillingWidget        # Bill view + receipt preview
│   ├── CustomerWidget       # Customer records + search
│   └── ReportsWidget        # Revenue analytics
└── styles/
    └── Styles.h             # All QSS styling (dark theme)
```

---

## 🔐 Login Credentials

| Role  | Username | Password  |
|-------|----------|-----------|
| Admin | `admin`  | `admin123`|
| Staff | `ali`    | `ali123`  |
| Staff | `sara`   | `sara123` |

> Admin sees Menu Management. Staff sees all other pages.

---

## ✨ Features

| Module          | Features |
|----------------|----------|
| **Login**       | Role-based auth, error messages, keyboard support |
| **Dashboard**   | Live stats cards, recent orders table |
| **Menu**        | Add/Edit/Delete items, category filter, search, stock tracking |
| **Orders**      | Build cart, choose customer, discount, place order, update status |
| **Billing**     | Full receipt view with monospace terminal-style preview |
| **Customers**   | Add/Edit records, order count, total spent, live search |
| **Reports**     | Revenue totals, avg order, top item, category breakdown, top customers |

---

## 🏗 OOP Concepts Used

- **Inheritance**: `Entity` → `User`, `MenuItem`, `Customer`, `Order`
- **Polymorphism**: `toString()` virtual method overridden in each model
- **Encapsulation**: Private members, public getters/setters in all classes
- **Singleton**: `DataStore::get()` — single source of truth for all data
- **Vectors**: All data stored in `std::vector<T>` inside DataStore
- **Lambdas**: Used throughout UI builders for compact code

---

## 🖥 Build Instructions

### Prerequisites
- Qt 5.x (qtbase5-dev)
- g++ with C++17
- qmake

### Steps
```bash
git clone <repo>
cd CafeteriaMS
qmake CafeteriaMS.pro
make -j$(nproc)
./CafeteriaMS
```

### On Ubuntu/Debian
```bash
sudo apt install qtbase5-dev qt5-qmake
qmake && make
./CafeteriaMS
```

---

## 🎨 UI Design

- **Theme**: Dark navy (`#0f1117`) with blue accents (`#60a5fa`)
- **Sidebar**: Fixed 210px with checkable nav buttons
- **Cards**: Rounded stat cards with gradient backgrounds
- **Tables**: Alternating rows, color-coded status cells
- **Forms**: Clean grouped inputs with validation

---

## 📦 Hardcoded Sample Data

**Users**: 3 (1 admin, 2 staff)
**Menu Items**: 12 (Breakfast, Lunch, Dinner, Snack, Beverage)
**Customers**: 5 university students
**Orders**: 3 pre-seeded orders with items

---

## 📌 Notes

- All data is **in-memory only** — resets on app restart (by design)
- Receipt preview uses monospace text (production: connect `QPrinter`)
- Tax is fixed at 5% on subtotal
- Admin can manage menu; staff can create orders and view billing
