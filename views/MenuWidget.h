#pragma once
#include <QWidget>
#include "../models/Models.h"
class QTableWidget;
class QLineEdit;
class QComboBox;
class QDoubleSpinBox;
class QSpinBox;
class QPushButton;

class MenuWidget : public QWidget {
    Q_OBJECT
    QTableWidget   *table;
    QLineEdit      *nameEdit, *descEdit, *searchEdit;
    QDoubleSpinBox *priceEdit;
    QSpinBox       *stockEdit;
    QComboBox      *catCombo;
    QPushButton    *addBtn, *updateBtn, *deleteBtn, *clearBtn;
    int             selectedId = -1;

public:
    explicit MenuWidget(QWidget* parent = nullptr);
    void refresh();

private slots:
    void onRowSelected();
    void onAdd();
    void onUpdate();
    void onDelete();
    void onClear();
    void onSearch(const QString&);

private:
    void buildTable();
    void buildForm(QWidget*);
    void loadForm(const MenuItem&);
    void clearForm();
    MenuItem formToItem(int id=0);
};
