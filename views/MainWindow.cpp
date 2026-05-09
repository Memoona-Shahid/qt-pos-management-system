#include "MainWindow.h"
#include "DashboardWidget.h"
#include "MenuWidget.h"
#include "OrderWidget.h"
#include "BillingWidget.h"
#include "CustomerWidget.h"
#include "ReportsWidget.h"
#include "../models/DataStore.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include <QFrame>
#include <QApplication>
#include "LoginWindow.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Cafeteria Management System");
    setMinimumSize(1200, 720);
    resize(1280, 780);

    // ── Root ─────────────────────────────────────────────────────────────────
    auto* central = new QWidget;
    setCentralWidget(central);
    auto* rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(0,0,0,0);
    rootLayout->setSpacing(0);

    // ── Sidebar ───────────────────────────────────────────────────────────────
    auto* sidebar = new QFrame;
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(210);
    auto* sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(0,0,0,0);
    sideLayout->setSpacing(0);

    // Logo
    auto* logo = new QLabel("🍽  Cafeteria MS");
    logo->setObjectName("logoLabel");
    sideLayout->addWidget(logo);

    // Nav buttons
    struct NavItem { QString icon; QString label; };
    NavItem nav[] = {
        {"📊","Dashboard"},
        {"🍕","Menu"},
        {"🧾","Orders"},
        {"💰","Billing"},
        {"👥","Customers"},
        {"📈","Reports"},
    };

    auto* btnGroup = new QButtonGroup(this);
    btnGroup->setExclusive(true);

    for (int i=0; i<6; i++) {
        btns[i] = new QPushButton(nav[i].icon + "  " + nav[i].label);
        btns[i]->setObjectName("sidebarBtn");
        btns[i]->setCheckable(true);
        btns[i]->setCursor(Qt::PointingHandCursor);
        btns[i]->setFixedHeight(48);
        btnGroup->addButton(btns[i], i);
        sideLayout->addWidget(btns[i]);
    }
    btns[0]->setChecked(true);
    sideLayout->addStretch();

    // Logout button
    auto* logoutBtn = new QPushButton("⇠  Logout");
    logoutBtn->setObjectName("ghostBtn");
    logoutBtn->setCursor(Qt::PointingHandCursor);
    logoutBtn->setFixedHeight(40);
    sideLayout->addWidget(logoutBtn);

    // User label
    User* u = DataStore::get()->getCurrentUser();
    userLabel = new QLabel(u ? ("👤  " + u->getName() + "\n" + (u->isAdmin()?"Admin":"Staff")) : "");
    userLabel->setObjectName("userLabel");
    sideLayout->addWidget(userLabel);

    rootLayout->addWidget(sidebar);

    // ── Content stack ─────────────────────────────────────────────────────────
    stack = new QStackedWidget;
    dashW     = new DashboardWidget;
    menuW     = new MenuWidget;
    orderW    = new OrderWidget;
    billingW  = new BillingWidget;
    customerW = new CustomerWidget;
    reportsW  = new ReportsWidget;

    stack->addWidget(dashW);
    stack->addWidget(menuW);
    stack->addWidget(orderW);
    stack->addWidget(billingW);
    stack->addWidget(customerW);
    stack->addWidget(reportsW);

    rootLayout->addWidget(stack, 1);

    // If not admin, hide menu management
    if (u && !u->isAdmin()) {
        btns[1]->setVisible(false);
    }

    // Connections
    connect(btnGroup, QOverload<int>::of(&QButtonGroup::idClicked),
            this, &MainWindow::switchPage);
    connect(logoutBtn, &QPushButton::clicked, this, &MainWindow::onLogout);
}

void MainWindow::switchPage(int idx) {
    stack->setCurrentIndex(idx);
    // Refresh data on page switch
    switch(idx) {
        case 0: dashW->refresh();     break;
        case 1: menuW->refresh();     break;
        case 2: orderW->refresh();    break;
        case 3: billingW->refresh();  break;
        case 4: customerW->refresh(); break;
        case 5: reportsW->refresh();  break;
    }
}

void MainWindow::onLogout() {
    DataStore::get()->logout();
    hide();
    LoginWindow login;
    if (login.exec() == QDialog::Accepted) {
        User* u = DataStore::get()->getCurrentUser();
        userLabel->setText(u ? ("👤  " + u->getName() + "\n" + (u->isAdmin()?"Admin":"Staff")) : "");
        // Show/hide admin-only pages
        btns[1]->setVisible(u && u->isAdmin());
        dashW->refresh();
        stack->setCurrentIndex(0);
        btns[0]->setChecked(true);
        show();
    } else {
        QApplication::quit();
    }
}
