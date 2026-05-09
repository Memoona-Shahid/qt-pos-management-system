#include "DashboardWidget.h"
#include "../models/DataStore.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QTableWidget>
#include <QHeaderView>
#include <QScrollArea>

DashboardWidget::DashboardWidget(QWidget* parent) : QWidget(parent) {
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24,24,24,24);
    vl->setSpacing(20);

    // Header
    auto* hdr = new QLabel("Dashboard");
    hdr->setObjectName("pageTitle");
    vl->addWidget(hdr);

    // Stat cards row
    auto* cardsRow = new QHBoxLayout;
    cardsRow->setSpacing(16);
    cardsRow->addWidget(makeStatCard("💰","Today's Revenue",  revLabel,   "#60a5fa"));
    cardsRow->addWidget(makeStatCard("🧾","Today's Orders",   ordersLabel,"#34d399"));
    cardsRow->addWidget(makeStatCard("👥","Total Customers",  custLabel,  "#a78bfa"));
    cardsRow->addWidget(makeStatCard("🍕","Menu Items",       itemLabel,  "#f59e0b"));
    vl->addLayout(cardsRow);

    // Recent orders section
    auto* secLabel = new QLabel("Recent Orders");
    secLabel->setStyleSheet("font-size:16px; font-weight:600; color:#94a3b8;");
    vl->addWidget(secLabel);

    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    recentTable = new QWidget;
    buildRecentOrders(recentTable);
    scroll->setWidget(recentTable);
    vl->addWidget(scroll, 1);

    refresh();
}

QWidget* DashboardWidget::makeStatCard(const QString& icon, const QString& label, QLabel*& valLabel, const QString& accent) {
    auto* card = new QFrame;
    card->setObjectName("statCard");
    auto* vl = new QVBoxLayout(card);
    vl->setSpacing(6);

    auto* ico = new QLabel(icon);
    ico->setStyleSheet(QString("font-size:28px; background:transparent; color:%1;").arg(accent));
    vl->addWidget(ico);

    valLabel = new QLabel("—");
    valLabel->setObjectName("statValue");
    valLabel->setStyleSheet(QString("font-size:26px; font-weight:bold; color:%1;").arg(accent));
    vl->addWidget(valLabel);

    auto* lbl = new QLabel(label);
    lbl->setObjectName("statLabel");
    vl->addWidget(lbl);

    return card;
}

void DashboardWidget::buildRecentOrders(QWidget* container) {
    auto* vl = new QVBoxLayout(container);
    vl->setContentsMargins(0,0,0,0);

    auto& orders = DataStore::get()->getOrders();

    auto* tbl = new QTableWidget(0, 6);
    tbl->setHorizontalHeaderLabels({"#","Customer","Staff","Items","Total","Status"});
    tbl->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tbl->verticalHeader()->setVisible(false);
    tbl->setAlternatingRowColors(true);
    tbl->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tbl->setSelectionBehavior(QAbstractItemView::SelectRows);

    int showCount = qMin((int)orders.size(), 10);
    int start     = (int)orders.size() - showCount;
    for (int i = start; i < (int)orders.size(); i++) {
        const Order& o = orders[orders.size()-1-(i-start)]; // newest first
        int row = tbl->rowCount();
        tbl->insertRow(row);
        tbl->setItem(row,0,new QTableWidgetItem(QString::number(o.getId())));
        tbl->setItem(row,1,new QTableWidgetItem(o.getCustomerName()));
        tbl->setItem(row,2,new QTableWidgetItem(o.getStaffName()));
        tbl->setItem(row,3,new QTableWidgetItem(QString::number(o.getItems().size()) + " items"));
        tbl->setItem(row,4,new QTableWidgetItem("Rs." + QString::number(o.total(),'f',0)));
        auto* s = new QTableWidgetItem(Order::statusName(o.getStatus()));
        if      (o.getStatus()==Order::PENDING)   s->setForeground(QColor("#fbbf24"));
        else if (o.getStatus()==Order::PREPARING) s->setForeground(QColor("#60a5fa"));
        else if (o.getStatus()==Order::READY)     s->setForeground(QColor("#34d399"));
        else if (o.getStatus()==Order::DELIVERED) s->setForeground(QColor("#9ca3af"));
        else                                       s->setForeground(QColor("#f87171"));
        tbl->setItem(row,5,s);
    }
    vl->addWidget(tbl);
}

void DashboardWidget::refresh() {
    auto* ds = DataStore::get();
    revLabel->setText("Rs." + QString::number(ds->getTodayRevenue(),'f',0));
    ordersLabel->setText(QString::number(ds->getTodayOrderCount()));
    custLabel->setText(QString::number(ds->getTotalCustomers()));
    itemLabel->setText(QString::number(ds->getMenuItems().size()));

    // Rebuild table
    if (recentTable->layout()) {
        qDeleteAll(recentTable->findChildren<QWidget*>("",Qt::FindDirectChildrenOnly));
        delete recentTable->layout();
    }
    buildRecentOrders(recentTable);
}
