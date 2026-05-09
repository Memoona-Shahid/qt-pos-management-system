#pragma once
#include <QWidget>
class QTableWidget;
class QLineEdit;
class QPushButton;
class QLabel;

class CustomerWidget : public QWidget {
    Q_OBJECT
    QTableWidget *table;
    QLineEdit    *nameEdit, *phoneEdit, *emailEdit, *searchEdit;
    QPushButton  *addBtn, *updateBtn, *clearBtn;
    QLabel       *countLbl;
    int           selectedId = -1;
public:
    explicit CustomerWidget(QWidget* parent = nullptr);
    void refresh();
private slots:
    void onRowSelected();
    void onAdd();
    void onUpdate();
    void onClear();
    void onSearch(const QString&);
};
