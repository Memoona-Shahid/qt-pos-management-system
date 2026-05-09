#pragma once
#include <QWidget>
class QLabel;

class DashboardWidget : public QWidget {
    Q_OBJECT
    QLabel *revLabel, *ordersLabel, *custLabel, *itemLabel;
    QWidget *recentTable;
public:
    explicit DashboardWidget(QWidget* parent = nullptr);
    void refresh();
private:
    QWidget* makeStatCard(const QString& icon, const QString& label, QLabel*& valLabel, const QString& accent);
    void buildRecentOrders(QWidget* container);
};
