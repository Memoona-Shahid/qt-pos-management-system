#include "OrderWidget.h"
#include "../models/DataStore.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QGroupBox>
#include <QMessageBox>
#include <QSplitter>
#include <QFrame>

OrderWidget::OrderWidget(QWidget* parent) : QWidget(parent) {
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24,24,24,24);
    vl->setSpacing(16);

    auto* title = new QLabel("Create Order");
    title->setObjectName("pageTitle");
    vl->addWidget(title);

    auto* splitter = new QSplitter(Qt::Horizontal);
    splitter->setChildrenCollapsible(false);

    auto* left = new QWidget;
    buildLeftPanel(left);
    splitter->addWidget(left);

    auto* right = new QWidget;
    buildRightPanel(right);
    splitter->addWidget(right);
    splitter->setStretchFactor(0,1);
    splitter->setStretchFactor(1,1);

    vl->addWidget(splitter,1);
    refresh();
}

void OrderWidget::buildLeftPanel(QWidget* p) {
    auto* vl = new QVBoxLayout(p);
    vl->setContentsMargins(0,0,8,0);
    vl->setSpacing(12);

    // Customer
    auto* custGb = new QGroupBox("Customer");
    auto* cgl = new QVBoxLayout(custGb);
    customerCombo = new QComboBox;
    cgl->addWidget(customerCombo);
    vl->addWidget(custGb);

    // Add item
    auto* itemGb = new QGroupBox("Add Menu Item");
    auto* igl = new QVBoxLayout(itemGb);
    menuCombo = new QComboBox;
    igl->addWidget(menuCombo);
    auto* qrow = new QHBoxLayout;
    qrow->addWidget(new QLabel("Qty:"));
    qtySpinner = new QSpinBox;
    qtySpinner->setRange(1,99); qtySpinner->setValue(1);
    qrow->addWidget(qtySpinner);
    addItemBtn = new QPushButton("➕  Add to Cart");
    addItemBtn->setObjectName("successBtn");
    qrow->addWidget(addItemBtn);
    igl->addLayout(qrow);
    vl->addWidget(itemGb);

    // Cart
    auto* cartGb = new QGroupBox("Cart");
    auto* crl = new QVBoxLayout(cartGb);
    cartTable = new QTableWidget(0,4);
    cartTable->setHorizontalHeaderLabels({"Item","Qty","Unit Price","Subtotal"});
    cartTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    cartTable->verticalHeader()->setVisible(false);
    cartTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    cartTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    cartTable->setAlternatingRowColors(true);
    cartTable->setMinimumHeight(180);
    crl->addWidget(cartTable);
    removeItemBtn = new QPushButton("Remove Selected");
    removeItemBtn->setObjectName("dangerBtn");
    crl->addWidget(removeItemBtn);
    vl->addWidget(cartGb,1);

    // Totals
    auto* totGb = new QGroupBox("Bill Summary");
    auto* tgl = new QVBoxLayout(totGb);
    auto mkRow = [&](const QString& lbl, QLabel*& val){
        auto* r = new QHBoxLayout;
        r->addWidget(new QLabel(lbl));
        r->addStretch();
        val = new QLabel("Rs.0.00");
        val->setStyleSheet("font-weight:600; color:#e2e8f0;");
        r->addWidget(val);
        tgl->addLayout(r);
    };
    mkRow("Subtotal:", subtotalLbl);
    mkRow("Tax (5%):", taxLbl);

    auto* discRow = new QHBoxLayout;
    discRow->addWidget(new QLabel("Discount (Rs.):"));
    discRow->addStretch();
    discountSpin = new QDoubleSpinBox;
    discountSpin->setRange(0,9999); discountSpin->setDecimals(2);
    discountSpin->setFixedWidth(100);
    discRow->addWidget(discountSpin);
    tgl->addLayout(discRow);

    auto* sep = new QFrame; sep->setFrameShape(QFrame::HLine);
    sep->setObjectName("hLine"); tgl->addWidget(sep);

    auto* totalRow = new QHBoxLayout;
    totalRow->addWidget(new QLabel("TOTAL:"));
    totalRow->addStretch();
    totalLbl = new QLabel("Rs.0.00");
    totalLbl->setStyleSheet("font-size:18px; font-weight:bold; color:#60a5fa;");
    totalRow->addWidget(totalLbl);
    tgl->addLayout(totalRow);
    vl->addWidget(totGb);

    // Actions
    auto* btnRow = new QHBoxLayout;
    clearOrderBtn = new QPushButton("Clear");
    clearOrderBtn->setObjectName("ghostBtn");
    placeOrderBtn = new QPushButton("✅  Place Order");
    placeOrderBtn->setObjectName("successBtn");
    btnRow->addWidget(clearOrderBtn);
    btnRow->addWidget(placeOrderBtn,1);
    vl->addLayout(btnRow);

    connect(addItemBtn,    &QPushButton::clicked, this, &OrderWidget::onAddToCart);
    connect(removeItemBtn, &QPushButton::clicked, this, &OrderWidget::onRemoveFromCart);
    connect(placeOrderBtn, &QPushButton::clicked, this, &OrderWidget::onPlaceOrder);
    connect(clearOrderBtn, &QPushButton::clicked, this, &OrderWidget::onClearOrder);
    connect(discountSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &OrderWidget::updateTotals);
}

void OrderWidget::buildRightPanel(QWidget* p) {
    auto* vl = new QVBoxLayout(p);
    vl->setContentsMargins(8,0,0,0);
    vl->setSpacing(12);

    auto* lbl = new QLabel("Existing Orders");
    lbl->setStyleSheet("font-size:15px; font-weight:600; color:#94a3b8;");
    vl->addWidget(lbl);

    ordersTable = new QTableWidget(0,5);
    ordersTable->setHorizontalHeaderLabels({"#","Customer","Items","Total","Status"});
    ordersTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ordersTable->verticalHeader()->setVisible(false);
    ordersTable->setAlternatingRowColors(true);
    ordersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ordersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    vl->addWidget(ordersTable,1);

    auto* row = new QHBoxLayout;
    row->addWidget(new QLabel("Update Status:"));
    statusCombo = new QComboBox;
    statusCombo->addItems({"Pending","Preparing","Ready","Delivered","Cancelled"});
    row->addWidget(statusCombo,1);
    updateStatusBtn = new QPushButton("Update");
    updateStatusBtn->setEnabled(false);
    row->addWidget(updateStatusBtn);
    vl->addLayout(row);

    connect(ordersTable, &QTableWidget::itemSelectionChanged, this, &OrderWidget::onOrderSelected);
    connect(updateStatusBtn, &QPushButton::clicked, this, &OrderWidget::onUpdateStatus);
}

void OrderWidget::refresh() {
    auto* ds = DataStore::get();
    customerCombo->clear();
    for (auto& c : ds->getCustomers())
        customerCombo->addItem(c.getName(), c.getId());

    menuCombo->clear();
    for (auto& m : ds->getMenuItems())
        if (m.isAvailable())
            menuCombo->addItem(m.getName() + " (Rs."+QString::number(m.getPrice(),'f',0)+")", m.getId());

    cart.clear();
    refreshCart();
    refreshOrders();
    updateTotals();
}

void OrderWidget::refreshCart() {
    cartTable->setRowCount(0);
    for (auto& oi : cart) {
        int r = cartTable->rowCount();
        cartTable->insertRow(r);
        cartTable->setItem(r,0,new QTableWidgetItem(oi.itemName));
        cartTable->setItem(r,1,new QTableWidgetItem(QString::number(oi.quantity)));
        cartTable->setItem(r,2,new QTableWidgetItem("Rs."+QString::number(oi.unitPrice,'f',2)));
        cartTable->setItem(r,3,new QTableWidgetItem("Rs."+QString::number(oi.subtotal(),'f',2)));
    }
    updateTotals();
}

void OrderWidget::refreshOrders() {
    ordersTable->setRowCount(0);
    for (auto& o : DataStore::get()->getOrders()) {
        int r = ordersTable->rowCount();
        ordersTable->insertRow(r);
        ordersTable->setItem(r,0,new QTableWidgetItem(QString::number(o.getId())));
        ordersTable->setItem(r,1,new QTableWidgetItem(o.getCustomerName()));
        ordersTable->setItem(r,2,new QTableWidgetItem(QString::number(o.getItems().size())));
        ordersTable->setItem(r,3,new QTableWidgetItem("Rs."+QString::number(o.total(),'f',0)));
        auto* s = new QTableWidgetItem(Order::statusName(o.getStatus()));
        if      (o.getStatus()==Order::PENDING)   s->setForeground(QColor("#fbbf24"));
        else if (o.getStatus()==Order::PREPARING) s->setForeground(QColor("#60a5fa"));
        else if (o.getStatus()==Order::READY)     s->setForeground(QColor("#34d399"));
        else if (o.getStatus()==Order::DELIVERED) s->setForeground(QColor("#9ca3af"));
        else                                       s->setForeground(QColor("#f87171"));
        ordersTable->setItem(r,4,s);
        ordersTable->item(r,0)->setData(Qt::UserRole, o.getId());
    }
}

void OrderWidget::updateTotals() {
    double sub = 0;
    for (auto& oi : cart) sub += oi.subtotal();
    double tax  = sub * 0.05;
    double disc = discountSpin->value();
    double tot  = sub + tax - disc;
    subtotalLbl->setText("Rs."+QString::number(sub,'f',2));
    taxLbl->setText("Rs."+QString::number(tax,'f',2));
    totalLbl->setText("Rs."+QString::number(qMax(0.0,tot),'f',2));
}

void OrderWidget::onAddToCart() {
    int id = menuCombo->currentData().toInt();
    MenuItem* m = DataStore::get()->findMenuItem(id);
    if (!m) return;
    // merge if already in cart
    for (auto& oi : cart) {
        if (oi.menuItemId == id) { oi.quantity += qtySpinner->value(); refreshCart(); return; }
    }
    cart.push_back({id, m->getName(), qtySpinner->value(), m->getPrice()});
    refreshCart();
}

void OrderWidget::onRemoveFromCart() {
    int row = cartTable->currentRow();
    if (row<0 || row>=(int)cart.size()) return;
    cart.erase(cart.begin()+row);
    refreshCart();
}

void OrderWidget::onPlaceOrder() {
    if (cart.empty()) { QMessageBox::warning(this,"Empty Cart","Add items first."); return; }
    int custId   = customerCombo->currentData().toInt();
    QString name = customerCombo->currentText();
    User* u = DataStore::get()->getCurrentUser();
    Order o(0, custId, name, u ? u->getName() : "Staff");
    o.setDiscount(discountSpin->value());
    for (auto& oi : cart) o.addItem(oi);
    int newId = DataStore::get()->addOrder(o);
    QMessageBox::information(this,"Success",
        QString("Order #%1 placed!\nTotal: Rs.%2").arg(newId).arg(QString::number(o.total(),'f',0)));
    cart.clear();
    discountSpin->setValue(0);
    refreshCart();
    refreshOrders();
}

void OrderWidget::onClearOrder() {
    cart.clear();
    discountSpin->setValue(0);
    refreshCart();
}

void OrderWidget::onOrderSelected() {
    auto sel = ordersTable->selectedItems();
    if (sel.isEmpty()) { selectedOrderId=-1; updateStatusBtn->setEnabled(false); return; }
    selectedOrderId = ordersTable->item(ordersTable->currentRow(),0)->data(Qt::UserRole).toInt();
    Order* o = DataStore::get()->findOrder(selectedOrderId);
    if (o) statusCombo->setCurrentIndex((int)o->getStatus());
    updateStatusBtn->setEnabled(true);
}

void OrderWidget::onUpdateStatus() {
    if (selectedOrderId<0) return;
    DataStore::get()->updateOrderStatus(selectedOrderId,(Order::Status)statusCombo->currentIndex());
    refreshOrders();
}
