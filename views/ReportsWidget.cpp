#include "ReportsWidget.h"
#include "../models/DataStore.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QGroupBox>
#include <QFrame>
#include <QMap>

ReportsWidget::ReportsWidget(QWidget* parent) : QWidget(parent) {
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24,24,24,24);
    vl->setSpacing(16);

    auto* title = new QLabel("Reports & Analytics");
    title->setObjectName("pageTitle");
    vl->addWidget(title);

    // Summary cards
    auto* summaryRow = new QHBoxLayout;
    summaryRow->setSpacing(16);

    auto mkCard = [](const QString& icon, const QString& label, QLabel*& valLbl, const QString& color) -> QWidget* {
        auto* f = new QFrame;
        f->setObjectName("statCard");
        auto* l = new QVBoxLayout(f);
        auto* ico = new QLabel(icon);
        ico->setStyleSheet("font-size:24px; background:transparent;");
        l->addWidget(ico);
        valLbl = new QLabel("—");
        valLbl->setStyleSheet(QString("font-size:22px; font-weight:bold; color:%1;").arg(color));
        l->addWidget(valLbl);
        auto* lbl = new QLabel(label);
        lbl->setStyleSheet("font-size:11px; color:#64748b;");
        l->addWidget(lbl);
        return f;
    };

    summaryRow->addWidget(mkCard("💰","Total Revenue",  totalRevLbl,   "#60a5fa"));
    summaryRow->addWidget(mkCard("🧾","Total Orders",   totalOrdersLbl,"#34d399"));
    summaryRow->addWidget(mkCard("📊","Avg Order Value",avgOrderLbl,   "#a78bfa"));
    summaryRow->addWidget(mkCard("⭐","Top Menu Item",  topItemLbl,    "#f59e0b"));
    vl->addLayout(summaryRow);

    // Tables row
    auto* tablesRow = new QHBoxLayout;
    tablesRow->setSpacing(16);

    // Category Revenue
    auto* catGb = new QGroupBox("Revenue by Category");
    auto* cgl = new QVBoxLayout(catGb);
    categoryTable = new QTableWidget(0,3);
    categoryTable->setHorizontalHeaderLabels({"Category","Orders","Revenue"});
    categoryTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    categoryTable->verticalHeader()->setVisible(false);
    categoryTable->setAlternatingRowColors(true);
    categoryTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    cgl->addWidget(categoryTable);
    tablesRow->addWidget(catGb);

    // Top Customers
    auto* custGb = new QGroupBox("Top Customers");
    auto* cugl = new QVBoxLayout(custGb);
    topCustTable = new QTableWidget(0,3);
    topCustTable->setHorizontalHeaderLabels({"Customer","Orders","Total Spent"});
    topCustTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    topCustTable->verticalHeader()->setVisible(false);
    topCustTable->setAlternatingRowColors(true);
    topCustTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    cugl->addWidget(topCustTable);
    tablesRow->addWidget(custGb);

    vl->addLayout(tablesRow, 1);

    refresh();
}

void ReportsWidget::refresh() {
    auto* ds = DataStore::get();
    auto& orders = ds->getOrders();

    // Compute totals
    double totalRev = 0;
    int    totalOrd = (int)orders.size();
    QMap<QString, QPair<int,double>> catMap; // category -> (count, rev)

    for (auto& o : orders) {
        if (o.getStatus()==Order::CANCELLED) continue;
        totalRev += o.total();
        for (auto& oi : o.getItems()) {
            MenuItem* m = ds->findMenuItem(oi.menuItemId);
            QString cat = m ? MenuItem::categoryName(m->getCategory()) : "Other";
            catMap[cat].first  += oi.quantity;
            catMap[cat].second += oi.subtotal();
        }
    }

    double avgOrd = totalOrd>0 ? totalRev/totalOrd : 0;
    MenuItem* top = ds->getMostSoldItem();

    totalRevLbl->setText("Rs."+QString::number(totalRev,'f',0));
    totalOrdersLbl->setText(QString::number(totalOrd));
    avgOrderLbl->setText("Rs."+QString::number(avgOrd,'f',0));
    topItemLbl->setText(top ? top->getName() : "—");

    // Category table
    categoryTable->setRowCount(0);
    for (auto it=catMap.begin(); it!=catMap.end(); ++it) {
        int r = categoryTable->rowCount(); categoryTable->insertRow(r);
        categoryTable->setItem(r,0,new QTableWidgetItem(it.key()));
        categoryTable->setItem(r,1,new QTableWidgetItem(QString::number(it.value().first)));
        categoryTable->setItem(r,2,new QTableWidgetItem("Rs."+QString::number(it.value().second,'f',0)));
    }

    // Top customers
    auto custs = ds->getCustomers();
    std::sort(custs.begin(), custs.end(),
        [](const Customer& a, const Customer& b){ return a.getTotalSpent()>b.getTotalSpent(); });
    topCustTable->setRowCount(0);
    for (int i=0; i<(int)custs.size() && i<10; i++) {
        int r = topCustTable->rowCount(); topCustTable->insertRow(r);
        topCustTable->setItem(r,0,new QTableWidgetItem(custs[i].getName()));
        topCustTable->setItem(r,1,new QTableWidgetItem(QString::number(custs[i].getOrderCount())));
        topCustTable->setItem(r,2,new QTableWidgetItem("Rs."+QString::number(custs[i].getTotalSpent(),'f',0)));
    }
}
