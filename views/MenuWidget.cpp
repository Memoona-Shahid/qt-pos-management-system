#include "MenuWidget.h"
#include "../models/DataStore.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QGroupBox>
#include <QMessageBox>
#include <QSplitter>
#include <QFrame>

MenuWidget::MenuWidget(QWidget* parent) : QWidget(parent) {
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24,24,24,24);
    vl->setSpacing(16);

    // Header row
    auto* hdr = new QHBoxLayout;
    auto* title = new QLabel("Menu Management");
    title->setObjectName("pageTitle");
    hdr->addWidget(title);
    hdr->addStretch();
    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("🔍  Search items...");
    searchEdit->setFixedWidth(220);
    hdr->addWidget(searchEdit);
    vl->addLayout(hdr);

    // Splitter
    auto* splitter = new QSplitter(Qt::Horizontal);
    splitter->setChildrenCollapsible(false);

    // Left: table
    auto* leftW = new QWidget;
    auto* lvl = new QVBoxLayout(leftW);
    lvl->setContentsMargins(0,0,0,0);
    buildTable();
    lvl->addWidget(table);
    splitter->addWidget(leftW);

    // Right: form
    auto* rightW = new QWidget;
    rightW->setFixedWidth(280);
    buildForm(rightW);
    splitter->addWidget(rightW);
    splitter->setStretchFactor(0,1);

    vl->addWidget(splitter,1);

    connect(searchEdit, &QLineEdit::textChanged, this, &MenuWidget::onSearch);

    refresh();
}

void MenuWidget::buildTable() {
    table = new QTableWidget(0,6);
    table->setHorizontalHeaderLabels({"ID","Name","Category","Price","Stock","Status"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->verticalHeader()->setVisible(false);
    table->setAlternatingRowColors(true);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    connect(table, &QTableWidget::itemSelectionChanged, this, &MenuWidget::onRowSelected);
}

void MenuWidget::buildForm(QWidget* parent) {
    auto* vl = new QVBoxLayout(parent);
    vl->setContentsMargins(12,0,0,0);
    vl->setSpacing(12);

    auto* gb = new QGroupBox("Item Details");
    auto* fl = new QVBoxLayout(gb);
    fl->setSpacing(8);

    auto mkLabel = [](const QString& t){
        auto* l = new QLabel(t);
        l->setStyleSheet("color:#94a3b8; font-size:11px;");
        return l;
    };

    fl->addWidget(mkLabel("Item Name"));
    nameEdit = new QLineEdit; nameEdit->setPlaceholderText("e.g. Chicken Biryani");
    fl->addWidget(nameEdit);

    fl->addWidget(mkLabel("Description"));
    descEdit = new QLineEdit; descEdit->setPlaceholderText("Short description");
    fl->addWidget(descEdit);

    fl->addWidget(mkLabel("Category"));
    catCombo = new QComboBox;
    catCombo->addItems({"Breakfast","Lunch","Dinner","Snack","Beverage"});
    fl->addWidget(catCombo);

    fl->addWidget(mkLabel("Price (Rs.)"));
    priceEdit = new QDoubleSpinBox;
    priceEdit->setRange(1,9999); priceEdit->setDecimals(2);
    fl->addWidget(priceEdit);

    fl->addWidget(mkLabel("Stock Quantity"));
    stockEdit = new QSpinBox;
    stockEdit->setRange(0,9999);
    fl->addWidget(stockEdit);

    vl->addWidget(gb);

    // Buttons
    addBtn    = new QPushButton("➕  Add Item");
    updateBtn = new QPushButton("✏️  Update");
    updateBtn->setObjectName("warningBtn");
    deleteBtn = new QPushButton("🗑  Delete");
    deleteBtn->setObjectName("dangerBtn");
    clearBtn  = new QPushButton("Clear");
    clearBtn->setObjectName("ghostBtn");

    updateBtn->setEnabled(false);
    deleteBtn->setEnabled(false);

    vl->addWidget(addBtn);
    vl->addWidget(updateBtn);
    vl->addWidget(deleteBtn);
    vl->addWidget(clearBtn);
    vl->addStretch();

    connect(addBtn,    &QPushButton::clicked, this, &MenuWidget::onAdd);
    connect(updateBtn, &QPushButton::clicked, this, &MenuWidget::onUpdate);
    connect(deleteBtn, &QPushButton::clicked, this, &MenuWidget::onDelete);
    connect(clearBtn,  &QPushButton::clicked, this, &MenuWidget::onClear);
}

void MenuWidget::refresh() {
    table->setRowCount(0);
    for (auto& m : DataStore::get()->getMenuItems()) {
        int r = table->rowCount();
        table->insertRow(r);
        table->setItem(r,0,new QTableWidgetItem(QString::number(m.getId())));
        table->setItem(r,1,new QTableWidgetItem(m.getName()));
        table->setItem(r,2,new QTableWidgetItem(MenuItem::categoryName(m.getCategory())));
        table->setItem(r,3,new QTableWidgetItem("Rs."+QString::number(m.getPrice(),'f',2)));
        table->setItem(r,4,new QTableWidgetItem(QString::number(m.getStock())));
        auto* av = new QTableWidgetItem(m.isAvailable() ? "✅ Available" : "❌ Out of Stock");
        av->setForeground(m.isAvailable() ? QColor("#34d399") : QColor("#f87171"));
        table->setItem(r,5,av);
        table->item(r,0)->setData(Qt::UserRole, m.getId());
    }
}

void MenuWidget::onRowSelected() {
    auto sel = table->selectedItems();
    if (sel.isEmpty()) { selectedId=-1; updateBtn->setEnabled(false); deleteBtn->setEnabled(false); return; }
    int id = table->item(table->currentRow(),0)->data(Qt::UserRole).toInt();
    MenuItem* m = DataStore::get()->findMenuItem(id);
    if (!m) return;
    selectedId = id;
    loadForm(*m);
    updateBtn->setEnabled(true);
    deleteBtn->setEnabled(true);
}

void MenuWidget::loadForm(const MenuItem& m) {
    nameEdit->setText(m.getName());
    descEdit->setText(m.getDescription());
    catCombo->setCurrentIndex((int)m.getCategory());
    priceEdit->setValue(m.getPrice());
    stockEdit->setValue(m.getStock());
}

void MenuWidget::clearForm() {
    nameEdit->clear(); descEdit->clear();
    catCombo->setCurrentIndex(0);
    priceEdit->setValue(1); stockEdit->setValue(0);
    selectedId=-1;
    updateBtn->setEnabled(false); deleteBtn->setEnabled(false);
    table->clearSelection();
}

MenuItem MenuWidget::formToItem(int id) {
    return MenuItem(id, nameEdit->text().trimmed(), descEdit->text().trimmed(),
        priceEdit->value(), stockEdit->value(),
        (MenuItem::Category)catCombo->currentIndex());
}

void MenuWidget::onAdd() {
    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this,"Validation","Item name is required."); return;
    }
    DataStore::get()->addMenuItem(formToItem(0));
    clearForm(); refresh();
}

void MenuWidget::onUpdate() {
    if (selectedId<0) return;
    DataStore::get()->updateMenuItem(formToItem(selectedId));
    clearForm(); refresh();
}

void MenuWidget::onDelete() {
    if (selectedId<0) return;
    if (QMessageBox::question(this,"Confirm","Delete this item?")==QMessageBox::Yes) {
        DataStore::get()->deleteMenuItem(selectedId);
        clearForm(); refresh();
    }
}

void MenuWidget::onClear() { clearForm(); }

void MenuWidget::onSearch(const QString& text) {
    for (int r=0; r<table->rowCount(); r++) {
        bool match = text.isEmpty() ||
            table->item(r,1)->text().contains(text,Qt::CaseInsensitive) ||
            table->item(r,2)->text().contains(text,Qt::CaseInsensitive);
        table->setRowHidden(r, !match);
    }
}
