#pragma once
#include "Models.h"
#include <vector>
#include <algorithm>

class DataStore {
    static DataStore* instance;
    DataStore();

    std::vector<User>     users;
    std::vector<MenuItem> menuItems;
    std::vector<Customer> customers;
    std::vector<Order>    orders;

    int nextMenuId    = 10;
    int nextCustomerId= 10;
    int nextOrderId   = 100;

    User* currentUser = nullptr;

public:
    static DataStore* get();

    // Auth
    User* login(const QString& u, const QString& p);
    void  logout() { currentUser = nullptr; }
    User* getCurrentUser() { return currentUser; }

    // Menu
    std::vector<MenuItem>& getMenuItems() { return menuItems; }
    MenuItem* findMenuItem(int id);
    void addMenuItem(MenuItem m)    { m = MenuItem(nextMenuId++, m.getName(), m.getDescription(), m.getPrice(), m.getStock(), m.getCategory()); menuItems.push_back(m); }
    void updateMenuItem(MenuItem m) { for(auto& x:menuItems) if(x.getId()==m.getId()){x=m;return;} }
    void deleteMenuItem(int id)     { menuItems.erase(std::remove_if(menuItems.begin(),menuItems.end(),[id](auto& x){return x.getId()==id;}),menuItems.end()); }

    // Customer
    std::vector<Customer>& getCustomers() { return customers; }
    Customer* findCustomer(int id);
    Customer* findCustomerByPhone(const QString& ph);
    void addCustomer(Customer c)    { c = Customer(nextCustomerId++, c.getName(), c.getPhone(), c.getEmail()); customers.push_back(c); }
    void updateCustomer(Customer c) { for(auto& x:customers) if(x.getId()==c.getId()){x=c;return;} }

    // Orders
    std::vector<Order>& getOrders() { return orders; }
    Order* findOrder(int id);
    int  addOrder(Order o);
    void updateOrderStatus(int id, Order::Status s);

    // Stats
    double getTodayRevenue();
    int    getTodayOrderCount();
    int    getTotalCustomers() { return (int)customers.size(); }
    MenuItem* getMostSoldItem();
};
