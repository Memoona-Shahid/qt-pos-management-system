#pragma once
#include <QWidget>
#include "../models/Models.h"
#include <vector>
class QTableWidget;
class QComboBox;
class QSpinBox;
class QLabel;
class QPushButton;
class QDoubleSpinBox;

class OrderWidget : public QWidget {
    Q_OBJECT

    // Left panel
    QComboBox  *customerCombo, *menuCombo;
    QSpinBox   *qtySpinner;
    QPushButton *addItemBtn, *removeItemBtn, *placeOrderBtn, *clearOrderBtn;
    QLabel     *subtotalLbl, *taxLbl, *discountLbl, *totalLbl;
    QDoubleSpinBox *discountSpin;
    QTableWidget   *cartTable;

    // Right panel - existing orders
    QTableWidget   *ordersTable;
    QComboBox      *statusCombo;
    QPushButton    *updateStatusBtn;
    int selectedOrderId = -1;

    std::vector<OrderItem> cart;

public:
    explicit OrderWidget(QWidget* parent = nullptr);
    void refresh();

private slots:
    void onAddToCart();
    void onRemoveFromCart();
    void onPlaceOrder();
    void onClearOrder();
    void onOrderSelected();
    void onUpdateStatus();
    void updateTotals();

private:
    void buildLeftPanel(QWidget*);
    void buildRightPanel(QWidget*);
    void refreshCart();
    void refreshOrders();
};
