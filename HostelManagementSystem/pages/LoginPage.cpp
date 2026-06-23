#include "LoginPage.h"
#include "../models/DataStore.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QFrame>
#include <QTabWidget>
#include <QMessageBox>

LoginPage::LoginPage(QWidget* parent) : QWidget(parent) {
    setStyleSheet("background: #F0F4FF;");

    auto* outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setContentsMargins(0, 0, 0, 0);

    // Card container
    auto* card = new QFrame(this);
    card->setFixedWidth(420);
    card->setObjectName("card");
    card->setStyleSheet(R"(
        QFrame#card {
            background: #FFFFFF;
            border: 1.5px solid #E2E8F0;
            border-radius: 16px;
        }
    )");

    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(36, 32, 36, 32);
    cardLayout->setSpacing(20);

    // Logo + title
    auto* logoLabel = new QLabel("H", card);
    logoLabel->setFixedSize(48, 48);
    logoLabel->setAlignment(Qt::AlignCenter);
    logoLabel->setStyleSheet("background:#7C8CF8;color:white;font-size:22px;font-weight:700;border-radius:14px;");

    auto* titleLabel = new QLabel("Welcome Back", card);
    titleLabel->setStyleSheet("font-size:22px;font-weight:700;color:#1E293B;");

    auto* subtitleLabel = new QLabel("Sign in to your account", card);
    subtitleLabel->setStyleSheet("font-size:13px;color:#64748B;");

    auto* logoRow = new QHBoxLayout;
    logoRow->addWidget(logoLabel);
    logoRow->addSpacing(12);
    auto* titleCol = new QVBoxLayout;
    titleCol->setSpacing(2);
    titleCol->addWidget(titleLabel);
    titleCol->addWidget(subtitleLabel);
    logoRow->addLayout(titleCol);
    logoRow->addStretch();

    cardLayout->addLayout(logoRow);

    // Tab: Student / Admin
    auto* tabs = new QTabWidget(card);
    tabs->setStyleSheet(R"(
        QTabWidget::pane {
            border: none;
            background: transparent;
        }
        QTabBar::tab {
            background: #F1F5F9;
            color: #64748B;
            border: none;
            border-radius: 8px;
            padding: 8px 24px;
            font-size: 13px;
            font-weight: 500;
            margin-right: 4px;
        }
        QTabBar::tab:selected {
            background: #7C8CF8;
            color: #FFFFFF;
            font-weight: 600;
        }
    )");

    // ----- Student tab -----
    auto* studentTab = new QWidget;
    auto* sLayout = new QVBoxLayout(studentTab);
    sLayout->setSpacing(12);
    sLayout->setContentsMargins(0, 16, 0, 0);

    auto* sEmailEdit = new QLineEdit(studentTab);
    sEmailEdit->setPlaceholderText("Email address");
    sEmailEdit->setFixedHeight(42);

    auto* sPassEdit = new QLineEdit(studentTab);
    sPassEdit->setPlaceholderText("Password");
    sPassEdit->setEchoMode(QLineEdit::Password);
    sPassEdit->setFixedHeight(42);

    auto* sLoginBtn = new QPushButton("Sign In as Student", studentTab);
    sLoginBtn->setFixedHeight(44);
    sLoginBtn->setCursor(Qt::PointingHandCursor);

    auto* sError = new QLabel("", studentTab);
    sError->setStyleSheet("color: #EF4444; font-size: 12px;");
    sError->setAlignment(Qt::AlignCenter);
    sError->hide();

    sLayout->addWidget(sEmailEdit);
    sLayout->addWidget(sPassEdit);
    sLayout->addWidget(sError);
    sLayout->addWidget(sLoginBtn);

    // ----- Admin tab -----
    auto* adminTab = new QWidget;
    auto* aLayout = new QVBoxLayout(adminTab);
    aLayout->setSpacing(12);
    aLayout->setContentsMargins(0, 16, 0, 0);

    auto* aEmailEdit = new QLineEdit(adminTab);
    aEmailEdit->setPlaceholderText("Admin email");
    aEmailEdit->setFixedHeight(42);

    auto* aPassEdit = new QLineEdit(adminTab);
    aPassEdit->setPlaceholderText("Password");
    aPassEdit->setEchoMode(QLineEdit::Password);
    aPassEdit->setFixedHeight(42);

    auto* aLoginBtn = new QPushButton("Sign In as Admin", adminTab);
    aLoginBtn->setFixedHeight(44);
    aLoginBtn->setCursor(Qt::PointingHandCursor);

    auto* aError = new QLabel("", adminTab);
    aError->setStyleSheet("color: #EF4444; font-size: 12px;");
    aError->setAlignment(Qt::AlignCenter);
    aError->hide();

    aLayout->addWidget(aEmailEdit);
    aLayout->addWidget(aPassEdit);
    aLayout->addWidget(aError);
    aLayout->addWidget(aLoginBtn);

    tabs->addTab(studentTab, "Student");
    tabs->addTab(adminTab,   "Admin");
    cardLayout->addWidget(tabs);

    // Bottom links
    auto* bottomRow = new QHBoxLayout;
    bottomRow->setAlignment(Qt::AlignCenter);
    auto* noAccountLabel = new QLabel("Don't have an account?", card);
    noAccountLabel->setStyleSheet("font-size:13px;color:#64748B;");
    auto* signupLink = new QPushButton("Sign Up", card);
    signupLink->setObjectName("linkBtn");
    signupLink->setCursor(Qt::PointingHandCursor);
    bottomRow->addWidget(noAccountLabel);
    bottomRow->addWidget(signupLink);

    auto* backBtn = new QPushButton("Back to Home", card);
    backBtn->setObjectName("linkBtn");
    backBtn->setCursor(Qt::PointingHandCursor);

    cardLayout->addLayout(bottomRow);
    cardLayout->addWidget(backBtn, 0, Qt::AlignCenter);

    outerLayout->addWidget(card);

    // ---- Connections ----
    connect(sLoginBtn, &QPushButton::clicked, this, [=]() {
        sError->hide();
        auto& ds = DataStore::instance();
        Student* s = ds.findStudentByEmail(sEmailEdit->text().trimmed());
        if (!s || s->getPassword() != sPassEdit->text()) {
            sError->setText("Invalid email or password.");
            sError->show();
            return;
        }
        ds.setCurrentUser(s);
        emit loginSuccess(false);
    });

    connect(aLoginBtn, &QPushButton::clicked, this, [=]() {
        aError->hide();
        auto& ds = DataStore::instance();
        Admin* a = ds.findAdminByEmail(aEmailEdit->text().trimmed());
        if (!a || a->getPassword() != aPassEdit->text()) {
            aError->setText("Invalid email or password.");
            aError->show();
            return;
        }
        ds.setCurrentUser(a);
        emit loginSuccess(true);
    });

    connect(signupLink, &QPushButton::clicked, this, &LoginPage::signupClicked);
    connect(backBtn,    &QPushButton::clicked, this, &LoginPage::backClicked);
}
