#include "CustomerWidget.h"
#include "../models/DataStore.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QGroupBox>
#include <QMessageBox>
#include <QSplitter>

CustomerWidget::CustomerWidget(QWidget* parent) : QWidget(parent) {
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24,24,24,24);
    vl->setSpacing(16);

    auto* hdr = new QHBoxLayout;
    auto* title = new QLabel("Customer Records");
    title->setObjectName("pageTitle");
    hdr->addWidget(title);
    hdr->addStretch();
    countLbl = new QLabel;
    countLbl->setStyleSheet("color:#64748b; font-size:12px;");
    hdr->addWidget(countLbl);
    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("🔍  Search customers...");
    searchEdit->setFixedWidth(200);
    hdr->addWidget(searchEdit);
    vl->addLayout(hdr);

    auto* splitter = new QSplitter(Qt::Horizontal);

    // Table
    auto* left = new QWidget;
    auto* ll = new QVBoxLayout(left);
    ll->setContentsMargins(0,0,0,0);
    table = new QTableWidget(0,6);
    table->setHorizontalHeaderLabels({"ID","Name","Phone","Email","Orders","Total Spent"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setAlternatingRowColors(true);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    ll->addWidget(table);
    splitter->addWidget(left);

    // Form
    auto* right = new QWidget;
    right->setFixedWidth(260);
    auto* rl = new QVBoxLayout(right);
    rl->setContentsMargins(12,0,0,0);

    auto* gb = new QGroupBox("Customer Details");
    auto* gl = new QVBoxLayout(gb);
    auto mkLbl = [](const QString& t){
        auto* l = new QLabel(t);
        l->setStyleSheet("color:#94a3b8; font-size:11px;");
        return l;
    };
    gl->addWidget(mkLbl("Full Name"));
    nameEdit = new QLineEdit; nameEdit->setPlaceholderText("Customer name");
    gl->addWidget(nameEdit);
    gl->addWidget(mkLbl("Phone"));
    phoneEdit = new QLineEdit; phoneEdit->setPlaceholderText("03XX-XXXXXXX");
    gl->addWidget(phoneEdit);
    gl->addWidget(mkLbl("Email"));
    emailEdit = new QLineEdit; emailEdit->setPlaceholderText("email@example.com");
    gl->addWidget(emailEdit);
    rl->addWidget(gb);

    addBtn    = new QPushButton("➕  Add Customer");
    updateBtn = new QPushButton("✏️  Update");
    updateBtn->setObjectName("warningBtn");
    clearBtn  = new QPushButton("Clear");
    clearBtn->setObjectName("ghostBtn");
    updateBtn->setEnabled(false);
    rl->addWidget(addBtn);
    rl->addWidget(updateBtn);
    rl->addWidget(clearBtn);
    rl->addStretch();
    splitter->addWidget(right);
    splitter->setStretchFactor(0,1);

    vl->addWidget(splitter,1);

    connect(table,     &QTableWidget::itemSelectionChanged, this, &CustomerWidget::onRowSelected);
    connect(addBtn,    &QPushButton::clicked, this, &CustomerWidget::onAdd);
    connect(updateBtn, &QPushButton::clicked, this, &CustomerWidget::onUpdate);
    connect(clearBtn,  &QPushButton::clicked, this, &CustomerWidget::onClear);
    connect(searchEdit,&QLineEdit::textChanged, this, &CustomerWidget::onSearch);

    refresh();
}

void CustomerWidget::refresh() {
    table->setRowCount(0);
    auto& custs = DataStore::get()->getCustomers();
    countLbl->setText(QString("%1 customers").arg(custs.size()));
    for (auto& c : custs) {
        int r = table->rowCount(); table->insertRow(r);
        table->setItem(r,0,new QTableWidgetItem(QString::number(c.getId())));
        table->setItem(r,1,new QTableWidgetItem(c.getName()));
        table->setItem(r,2,new QTableWidgetItem(c.getPhone()));
        table->setItem(r,3,new QTableWidgetItem(c.getEmail()));
        table->setItem(r,4,new QTableWidgetItem(QString::number(c.getOrderCount())));
        table->setItem(r,5,new QTableWidgetItem("Rs."+QString::number(c.getTotalSpent(),'f',0)));
        table->item(r,0)->setData(Qt::UserRole, c.getId());
    }
}

void CustomerWidget::onRowSelected() {
    auto sel = table->selectedItems();
    if (sel.isEmpty()) { selectedId=-1; updateBtn->setEnabled(false); return; }
    int id = table->item(table->currentRow(),0)->data(Qt::UserRole).toInt();
    Customer* c = DataStore::get()->findCustomer(id);
    if (!c) return;
    selectedId = id;
    nameEdit->setText(c->getName());
    phoneEdit->setText(c->getPhone());
    emailEdit->setText(c->getEmail());
    updateBtn->setEnabled(true);
}

void CustomerWidget::onAdd() {
    if (nameEdit->text().trimmed().isEmpty() || phoneEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this,"Validation","Name and Phone are required."); return;
    }
    Customer c(0, nameEdit->text().trimmed(), phoneEdit->text().trimmed(), emailEdit->text().trimmed());
    DataStore::get()->addCustomer(c);
    onClear(); refresh();
}

void CustomerWidget::onUpdate() {
    if (selectedId<0) return;
    Customer* c = DataStore::get()->findCustomer(selectedId);
    if (!c) return;
    c->setName(nameEdit->text().trimmed());
    c->setPhone(phoneEdit->text().trimmed());
    c->setEmail(emailEdit->text().trimmed());
    DataStore::get()->updateCustomer(*c);
    onClear(); refresh();
}

void CustomerWidget::onClear() {
    nameEdit->clear(); phoneEdit->clear(); emailEdit->clear();
    selectedId=-1; updateBtn->setEnabled(false); table->clearSelection();
}

void CustomerWidget::onSearch(const QString& text) {
    for (int r=0; r<table->rowCount(); r++) {
        bool match = text.isEmpty() ||
            table->item(r,1)->text().contains(text,Qt::CaseInsensitive) ||
            table->item(r,2)->text().contains(text,Qt::CaseInsensitive) ||
            table->item(r,3)->text().contains(text,Qt::CaseInsensitive);
        table->setRowHidden(r,!match);
    }
}
