#include "SignupPage.h"
#include "../models/DataStore.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QFrame>
#include <QTabWidget>
#include <QScrollArea>
#include <QComboBox>

SignupPage::SignupPage(QWidget* parent) : QWidget(parent) {
    setStyleSheet("background: #F0F4FF;");

    auto* outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setContentsMargins(0, 0, 0, 0);

    auto* card = new QFrame(this);
    card->setFixedWidth(480);
    card->setObjectName("card");
    card->setStyleSheet("QFrame#card { background:#FFFFFF; border:1.5px solid #E2E8F0; border-radius:16px; }");

    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(36, 28, 36, 28);
    cardLayout->setSpacing(18);

    // Header
    auto* titleLabel = new QLabel("Create Account", card);
    titleLabel->setStyleSheet("font-size:20px;font-weight:700;color:#1E293B;");
    auto* subtitleLabel = new QLabel("Fill in your details to register", card);
    subtitleLabel->setStyleSheet("font-size:13px;color:#64748B;");
    cardLayout->addWidget(titleLabel);
    cardLayout->addWidget(subtitleLabel);

    // Tabs
    auto* tabs = new QTabWidget(card);
    tabs->setStyleSheet(R"(
        QTabWidget::pane { border:none; background:transparent; }
        QTabBar::tab { background:#F1F5F9; color:#64748B; border:none; border-radius:8px; padding:8px 20px; font-size:13px; margin-right:4px; }
        QTabBar::tab:selected { background:#7C8CF8; color:#FFFFFF; font-weight:600; }
    )");

    // ---- Student signup ----
    auto* sTab = new QWidget;
    auto* sLayout = new QVBoxLayout(sTab);
    sLayout->setSpacing(10);
    sLayout->setContentsMargins(0, 16, 0, 0);

    auto makeField = [](QWidget* parent, const QString& placeholder, bool password = false) {
        auto* edit = new QLineEdit(parent);
        edit->setPlaceholderText(placeholder);
        edit->setFixedHeight(40);
        if (password) edit->setEchoMode(QLineEdit::Password);
        return edit;
    };

    auto* sName    = makeField(sTab, "Full Name");
    auto* sEmail   = makeField(sTab, "Email Address");
    auto* sPass    = makeField(sTab, "Password", true);
    auto* sDept    = makeField(sTab, "Department (e.g. CSE, EEE, BBA)");
    auto* sSession = makeField(sTab, "Session (e.g. 2023-24)");
    auto* sPhone   = makeField(sTab, "Phone Number");
    auto* sRoom    = makeField(sTab, "Requested Room Number");
    auto* sGName   = makeField(sTab, "Guardian Name");
    auto* sGPhone  = makeField(sTab, "Guardian Phone");

    auto* sError = new QLabel("", sTab);
    sError->setStyleSheet("color:#EF4444;font-size:12px;");
    sError->setAlignment(Qt::AlignCenter);
    sError->hide();

    auto* sBtn = new QPushButton("Register as Student", sTab);
    sBtn->setFixedHeight(44);
    sBtn->setCursor(Qt::PointingHandCursor);

    auto* twoColA = new QHBoxLayout;
    twoColA->setSpacing(10);
    twoColA->addWidget(sSession);
    twoColA->addWidget(sPhone);

    auto* twoColB = new QHBoxLayout;
    twoColB->setSpacing(10);
    twoColB->addWidget(sGName);
    twoColB->addWidget(sGPhone);

    sLayout->addWidget(sName);
    sLayout->addWidget(sEmail);
    sLayout->addWidget(sPass);
    sLayout->addWidget(sDept);
    sLayout->addLayout(twoColA);
    sLayout->addWidget(sRoom);
    sLayout->addLayout(twoColB);
    sLayout->addWidget(sError);
    sLayout->addWidget(sBtn);

    // ---- Admin signup ----
    auto* aTab = new QWidget;
    auto* aLayout = new QVBoxLayout(aTab);
    aLayout->setSpacing(10);
    aLayout->setContentsMargins(0, 16, 0, 0);

    auto* aName  = makeField(aTab, "Full Name");
    auto* aEmail = makeField(aTab, "Email Address");
    auto* aPass  = makeField(aTab, "Password", true);
    auto* aDesig = makeField(aTab, "Designation (e.g. Warden, Assistant Warden)");

    auto* aError = new QLabel("", aTab);
    aError->setStyleSheet("color:#EF4444;font-size:12px;");
    aError->setAlignment(Qt::AlignCenter);
    aError->hide();

    auto* aBtn = new QPushButton("Register as Admin", aTab);
    aBtn->setFixedHeight(44);
    aBtn->setCursor(Qt::PointingHandCursor);

    aLayout->addWidget(aName);
    aLayout->addWidget(aEmail);
    aLayout->addWidget(aPass);
    aLayout->addWidget(aDesig);
    aLayout->addWidget(aError);
    aLayout->addWidget(aBtn);
    aLayout->addStretch();

    tabs->addTab(sTab, "Student");
    tabs->addTab(aTab, "Admin");
    cardLayout->addWidget(tabs);

    // Bottom links
    auto* bottomRow = new QHBoxLayout;
    bottomRow->setAlignment(Qt::AlignCenter);
    auto* haveAccountLabel = new QLabel("Already have an account?", card);
    haveAccountLabel->setStyleSheet("font-size:13px;color:#64748B;");
    auto* loginLink = new QPushButton("Login", card);
    loginLink->setObjectName("linkBtn");
    loginLink->setCursor(Qt::PointingHandCursor);
    bottomRow->addWidget(haveAccountLabel);
    bottomRow->addWidget(loginLink);

    auto* backBtn = new QPushButton("Back to Home", card);
    backBtn->setObjectName("linkBtn");
    backBtn->setCursor(Qt::PointingHandCursor);

    cardLayout->addLayout(bottomRow);
    cardLayout->addWidget(backBtn, 0, Qt::AlignCenter);
    outerLayout->addWidget(card);

    // ---- Connections ----
    connect(sBtn, &QPushButton::clicked, this, [=]() {
        sError->hide();
        auto& ds = DataStore::instance();

        if (sName->text().isEmpty() || sEmail->text().isEmpty() || sPass->text().isEmpty()) {
            sError->setText("Name, email, and password are required.");
            sError->show(); return;
        }
        if (ds.findStudentByEmail(sEmail->text().trimmed())) {
            sError->setText("An account with this email already exists.");
            sError->show(); return;
        }

        QString id = ds.generateStudentId();
        Student s(id, sName->text().trimmed(), sEmail->text().trimmed(),
                  sPass->text(), sDept->text().trimmed(), sSession->text().trimmed(),
                  sPhone->text().trimmed(), sRoom->text().trimmed(),
                  sGName->text().trimmed(), sGPhone->text().trimmed());
        ds.addStudent(s);
        ds.setCurrentUser(ds.findStudentByEmail(sEmail->text().trimmed()));
        emit signupSuccess(false);
    });

    connect(aBtn, &QPushButton::clicked, this, [=]() {
        aError->hide();
        auto& ds = DataStore::instance();

        if (aName->text().isEmpty() || aEmail->text().isEmpty() || aPass->text().isEmpty()) {
            aError->setText("Name, email, and password are required.");
            aError->show(); return;
        }
        if (ds.findAdminByEmail(aEmail->text().trimmed())) {
            aError->setText("An account with this email already exists.");
            aError->show(); return;
        }

        QString id = ds.generateAdminId();
        Admin a(id, aName->text().trimmed(), aEmail->text().trimmed(),
                aPass->text(), aDesig->text().trimmed());
        ds.addAdmin(a);
        ds.setCurrentUser(ds.findAdminByEmail(aEmail->text().trimmed()));
        emit signupSuccess(true);
    });

    connect(loginLink, &QPushButton::clicked, this, &SignupPage::loginClicked);
    connect(backBtn,   &QPushButton::clicked, this, &SignupPage::backClicked);
}
