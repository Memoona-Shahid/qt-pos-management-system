#include "BillingWidget.h"
#include "../models/DataStore.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QTextEdit>
#include <QGroupBox>
#include <QSplitter>
#include <QFrame>
#include <QMessageBox>

BillingWidget::BillingWidget(QWidget* parent) : QWidget(parent) {
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24,24,24,24);
    vl->setSpacing(16);

    // Header
    auto* hdr = new QHBoxLayout;
    auto* title = new QLabel("Billing & Receipts");
    title->setObjectName("pageTitle");
    hdr->addWidget(title);
    hdr->addStretch();
    auto* printBtn = new QPushButton("🖨  Export Receipt");
    hdr->addWidget(printBtn);
    vl->addLayout(hdr);

    // Order picker
    auto* pickRow = new QHBoxLayout;
    pickRow->addWidget(new QLabel("Select Order:"));
    orderCombo = new QComboBox;
    orderCombo->setMinimumWidth(260);
    pickRow->addWidget(orderCombo);
    pickRow->addStretch();
    vl->addLayout(pickRow);

    // Splitter
    auto* splitter = new QSplitter(Qt::Horizontal);

    // Left: order details
    auto* left = new QWidget;
    auto* ll = new QVBoxLayout(left);
    ll->setContentsMargins(0,0,8,0);

    auto* infoGb = new QGroupBox("Order Info");
    auto* igl = new QVBoxLayout(infoGb);
    auto mkInfoRow = [&](const QString& lbl, QLabel*& val){
        auto* r = new QHBoxLayout;
        r->addWidget(new QLabel(lbl));
        r->addStretch();
        val = new QLabel("—");
        val->setStyleSheet("color:#94a3b8;");
        r->addWidget(val);
        igl->addLayout(r);
    };
    mkInfoRow("Customer:", custLbl);
    mkInfoRow("Staff:",    staffLbl);
    mkInfoRow("Date:",     dateLbl);
    ll->addWidget(infoGb);

    auto* itemsGb = new QGroupBox("Items Ordered");
    auto* itl = new QVBoxLayout(itemsGb);
    itemsTable = new QTableWidget(0,4);
    itemsTable->setHorizontalHeaderLabels({"Item","Qty","Unit","Subtotal"});
    itemsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    itemsTable->verticalHeader()->setVisible(false);
    itemsTable->setAlternatingRowColors(true);
    itemsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    itl->addWidget(itemsTable);
    ll->addWidget(itemsGb,1);

    auto* totGb = new QGroupBox("Payment Summary");
    auto* tgl = new QVBoxLayout(totGb);
    auto mkTot = [&](const QString& l, QLabel*& v, bool big=false){
        auto* r = new QHBoxLayout;
        r->addWidget(new QLabel(l));
        r->addStretch();
        v = new QLabel("Rs.0.00");
        if (big) v->setStyleSheet("font-size:20px; font-weight:bold; color:#60a5fa;");
        r->addWidget(v);
        tgl->addLayout(r);
    };
    mkTot("Subtotal:", subLbl);
    mkTot("Tax (5%):", taxLbl);
    mkTot("Discount:", discLbl);
    auto* sep = new QFrame; sep->setFrameShape(QFrame::HLine); sep->setObjectName("hLine");
    tgl->addWidget(sep);
    mkTot("TOTAL:", totalLbl, true);
    ll->addWidget(totGb);
    splitter->addWidget(left);

    // Right: receipt preview
    auto* right = new QWidget;
    auto* rl = new QVBoxLayout(right);
    rl->setContentsMargins(8,0,0,0);
    auto* recLabel = new QLabel("Receipt Preview");
    recLabel->setStyleSheet("font-size:15px; font-weight:600; color:#94a3b8;");
    rl->addWidget(recLabel);
    receiptView = new QTextEdit;
    receiptView->setReadOnly(true);
    receiptView->setFontFamily("Courier New");
    receiptView->setStyleSheet("background:#0a0e17; color:#34d399; border:1px solid #1a2a1a; border-radius:8px;");
    rl->addWidget(receiptView,1);
    splitter->addWidget(right);
    splitter->setStretchFactor(0,1);
    splitter->setStretchFactor(1,1);

    vl->addWidget(splitter,1);

    connect(orderCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &BillingWidget::onOrderSelected);
    connect(printBtn, &QPushButton::clicked, this, &BillingWidget::onPrintReceipt);

    refresh();
}

void BillingWidget::refresh() {
    orderCombo->clear();
    for (auto& o : DataStore::get()->getOrders())
        orderCombo->addItem("Order #"+QString::number(o.getId())+" — "+o.getCustomerName(), o.getId());
    if (orderCombo->count()>0) onOrderSelected(0);
}

void BillingWidget::onOrderSelected(int idx) {
    if (idx<0) return;
    int id = orderCombo->itemData(idx).toInt();
    Order* o = DataStore::get()->findOrder(id);
    if (!o) return;

    custLbl->setText(o->getCustomerName());
    staffLbl->setText(o->getStaffName());
    dateLbl->setText(o->getCreatedAt().toString("dd MMM yyyy hh:mm"));
    subLbl->setText("Rs."+QString::number(o->subtotal(),'f',2));
    taxLbl->setText("Rs."+QString::number(o->tax(),'f',2));
    discLbl->setText("Rs."+QString::number(o->getDiscount(),'f',2));
    totalLbl->setText("Rs."+QString::number(o->total(),'f',2));

    itemsTable->setRowCount(0);
    for (auto& oi : o->getItems()) {
        int r = itemsTable->rowCount(); itemsTable->insertRow(r);
        itemsTable->setItem(r,0,new QTableWidgetItem(oi.itemName));
        itemsTable->setItem(r,1,new QTableWidgetItem(QString::number(oi.quantity)));
        itemsTable->setItem(r,2,new QTableWidgetItem("Rs."+QString::number(oi.unitPrice,'f',2)));
        itemsTable->setItem(r,3,new QTableWidgetItem("Rs."+QString::number(oi.subtotal(),'f',2)));
    }

    // Generate text receipt
    QString r;
    r += "╔══════════════════════════════════╗\n";
    r += "║     UNIVERSITY CAFETERIA MS      ║\n";
    r += "║       Official Receipt           ║\n";
    r += "╚══════════════════════════════════╝\n\n";
    r += QString("Order   : #%1\n").arg(o->getId());
    r += QString("Customer: %1\n").arg(o->getCustomerName());
    r += QString("Staff   : %1\n").arg(o->getStaffName());
    r += QString("Date    : %1\n").arg(o->getCreatedAt().toString("dd-MM-yyyy hh:mm"));
    r += QString("Status  : %1\n").arg(Order::statusName(o->getStatus()));
    r += "\n──────────────────────────────────\n";
    r += QString("%-20s %4s %8s\n").arg("Item").arg("Qty").arg("Total");
    r += "──────────────────────────────────\n";
    for (auto& oi : o->getItems())
        r += QString("%-20s %4d %8s\n")
            .arg(oi.itemName.left(20)).arg(oi.quantity)
            .arg("Rs."+QString::number(oi.subtotal(),'f',0));
    r += "──────────────────────────────────\n";
    r += QString("Subtotal        : Rs.%1\n").arg(QString::number(o->subtotal(),'f',0));
    r += QString("Tax (5%)        : Rs.%1\n").arg(QString::number(o->tax(),'f',0));
    if (o->getDiscount()>0)
        r += QString("Discount        : Rs.%1\n").arg(QString::number(o->getDiscount(),'f',0));
    r += "══════════════════════════════════\n";
    r += QString("TOTAL           : Rs.%1\n").arg(QString::number(o->total(),'f',0));
    r += "══════════════════════════════════\n";
    r += "\n   Thank you! Visit again!  ☕\n";
    receiptView->setPlainText(r);
}

void BillingWidget::onPrintReceipt() {
    QMessageBox::information(this,"Receipt","Receipt copied to preview area.\nIn production, connect to QPrinter for printing.");
}
