#include "LoginWindow.h"
#include "../models/DataStore.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QFrame>
#include <QGraphicsDropShadowEffect>

LoginWindow::LoginWindow(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Cafeteria MS — Login");
    setFixedSize(460, 560);
    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    // Outer layout (centers card)
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(20,20,20,20);

    // Card
    auto* card = new QFrame(this);
    card->setObjectName("loginCard");
    auto* shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(40);
    shadow->setColor(QColor(0,0,0,180));
    shadow->setOffset(0,8);
    card->setGraphicsEffect(shadow);

    auto* vl = new QVBoxLayout(card);
    vl->setSpacing(14);
    vl->setContentsMargins(40,40,40,40);

    // Logo
    auto* logoRow = new QHBoxLayout;
    auto* icon = new QLabel("🍽");
    icon->setStyleSheet("font-size:36px; background:transparent;");
    logoRow->addStretch();
    logoRow->addWidget(icon);
    logoRow->addStretch();
    vl->addLayout(logoRow);

    auto* title = new QLabel("Cafeteria MS");
    title->setObjectName("loginTitle");
    title->setAlignment(Qt::AlignCenter);
    vl->addWidget(title);

    auto* sub = new QLabel("University Cafeteria Management System");
    sub->setObjectName("loginSubtitle");
    sub->setAlignment(Qt::AlignCenter);
    vl->addWidget(sub);

    vl->addSpacing(16);

    // Username
    auto* uLbl = new QLabel("Username");
    uLbl->setStyleSheet("color:#94a3b8; font-size:12px; background:transparent;");
    vl->addWidget(uLbl);

    usernameEdit = new QLineEdit;
    usernameEdit->setObjectName("loginInput");
    usernameEdit->setPlaceholderText("Enter your username");
    vl->addWidget(usernameEdit);

    vl->addSpacing(4);

    // Password
    auto* pLbl = new QLabel("Password");
    pLbl->setStyleSheet("color:#94a3b8; font-size:12px; background:transparent;");
    vl->addWidget(pLbl);

    passwordEdit = new QLineEdit;
    passwordEdit->setObjectName("loginInput");
    passwordEdit->setPlaceholderText("Enter your password");
    passwordEdit->setEchoMode(QLineEdit::Password);
    vl->addWidget(passwordEdit);

    // Error
    errorLabel = new QLabel("");
    errorLabel->setObjectName("errorLabel");
    errorLabel->setAlignment(Qt::AlignCenter);
    errorLabel->setWordWrap(true);
    vl->addWidget(errorLabel);

    vl->addSpacing(8);

    // Login button
    auto* loginBtn = new QPushButton("Sign In");
    loginBtn->setObjectName("loginBtn");
    loginBtn->setCursor(Qt::PointingHandCursor);
    vl->addWidget(loginBtn);

    // Hint
    auto* hint = new QLabel("Hint: admin/admin123  |  ali/ali123");
    hint->setStyleSheet("color:#475569; font-size:11px; background:transparent;");
    hint->setAlignment(Qt::AlignCenter);
    vl->addWidget(hint);

    root->addWidget(card);

    connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::attemptLogin);
    connect(usernameEdit, &QLineEdit::returnPressed, this, &LoginWindow::attemptLogin);
    connect(passwordEdit, &QLineEdit::returnPressed, this, &LoginWindow::attemptLogin);

    usernameEdit->setFocus();
}

void LoginWindow::attemptLogin() {
    auto u = usernameEdit->text().trimmed();
    auto p = passwordEdit->text().trimmed();
    if (u.isEmpty() || p.isEmpty()) {
        errorLabel->setText("Please enter both username and password.");
        return;
    }
    if (DataStore::get()->login(u, p)) {
        accept();
    } else {
        errorLabel->setText("❌  Invalid credentials. Please try again.");
        passwordEdit->clear();
        passwordEdit->setFocus();
    }
}
