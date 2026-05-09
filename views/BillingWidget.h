#pragma once
#include <QWidget>
class QComboBox;
class QLabel;
class QTableWidget;
class QTextEdit;

class BillingWidget : public QWidget {
    Q_OBJECT
    QComboBox    *orderCombo;
    QLabel       *custLbl, *staffLbl, *dateLbl, *subLbl, *taxLbl, *discLbl, *totalLbl;
    QTableWidget *itemsTable;
    QTextEdit    *receiptView;
public:
    explicit BillingWidget(QWidget* parent = nullptr);
    void refresh();
private slots:
    void onOrderSelected(int);
    void onPrintReceipt();
};
