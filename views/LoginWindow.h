#pragma once
#include <QDialog>
class QLineEdit;
class QLabel;

class LoginWindow : public QDialog {
    Q_OBJECT
    QLineEdit *usernameEdit, *passwordEdit;
    QLabel    *errorLabel;
public:
    explicit LoginWindow(QWidget* parent = nullptr);
private slots:
    void attemptLogin();
};
