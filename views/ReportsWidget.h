#pragma once
#include <QWidget>
class QLabel;
class QTableWidget;

class ReportsWidget : public QWidget {
    Q_OBJECT
    QLabel       *totalRevLbl, *avgOrderLbl, *topItemLbl, *totalOrdersLbl;
    QTableWidget *categoryTable, *topCustTable;
public:
    explicit ReportsWidget(QWidget* parent = nullptr);
    void refresh();
private:
    void buildSummary(QWidget*);
    void buildTables(QWidget*);
};
