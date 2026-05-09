#pragma once
#include <QMainWindow>
#include <QStackedWidget>
class QPushButton;
class QLabel;
class DashboardWidget;
class MenuWidget;
class OrderWidget;
class BillingWidget;
class CustomerWidget;
class ReportsWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

    QStackedWidget  *stack;
    DashboardWidget *dashW;
    MenuWidget      *menuW;
    OrderWidget     *orderW;
    BillingWidget   *billingW;
    CustomerWidget  *customerW;
    ReportsWidget   *reportsW;

    QLabel     *userLabel;
    QPushButton *btns[6];

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void switchPage(int idx);
    void onLogout();
};
