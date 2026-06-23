#include "TopBarWidget.h"
#include "UserAvatarWidget.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QDate>

TopBarWidget::TopBarWidget(const QString& userName,
                           const QString& pageTitle,
                           QWidget* parent)
    : QFrame(parent)
{
    setObjectName("topBar");
    setFixedHeight(64);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(24, 0, 24, 0);
    layout->setSpacing(16);

    // Page title
    m_pageTitleLabel = new QLabel(pageTitle, this);
    m_pageTitleLabel->setStyleSheet("font-size: 17px; font-weight: 700; color: #1E293B;");

    // Search bar
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Search...");
    m_searchEdit->setFixedWidth(260);
    m_searchEdit->setFixedHeight(36);
    m_searchEdit->setStyleSheet(R"(
        QLineEdit {
            background: #F8FAFC;
            border: 1.5px solid #E2E8F0;
            border-radius: 18px;
            padding: 0 14px;
            font-size: 13px;
            color: #1E293B;
        }
        QLineEdit:focus {
            border: 1.5px solid #7C8CF8;
            background: #FFFFFF;
        }
    )");
    connect(m_searchEdit, &QLineEdit::textChanged,
            this, &TopBarWidget::searchTextChanged);

    // Date label
    m_dateLabel = new QLabel(QDate::currentDate().toString("MMMM d, yyyy"), this);
    m_dateLabel->setStyleSheet("font-size: 12px; color: #64748B;");

    // User info
    m_avatar = new UserAvatarWidget(userName, 34, this);
    m_userNameLabel = new QLabel("Welcome, " + userName, this);
    m_userNameLabel->setStyleSheet("font-size: 13px; font-weight: 600; color: #1E293B;");

    layout->addWidget(m_pageTitleLabel);
    layout->addStretch();
    layout->addWidget(m_searchEdit);
    layout->addSpacing(8);
    layout->addWidget(m_dateLabel);
    layout->addSpacing(8);
    layout->addWidget(m_avatar);
    layout->addWidget(m_userNameLabel);
}

void TopBarWidget::setPageTitle(const QString& title) {
    if (m_pageTitleLabel) m_pageTitleLabel->setText(title);
}

void TopBarWidget::setSearchPlaceholder(const QString& placeholder) {
    if (m_searchEdit) m_searchEdit->setPlaceholderText(placeholder);
}
