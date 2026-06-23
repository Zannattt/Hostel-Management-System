#include "SidebarWidget.h"
#include "UserAvatarWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QStyle>

SidebarWidget::SidebarWidget(const QString& userName,
                             const QString& role,
                             const QVector<MenuItem>& items,
                             QWidget* parent)
    : QFrame(parent)
{
    setObjectName("sidebar");
    setFixedWidth(220);
    buildUI(userName, role, items);
}

void SidebarWidget::buildUI(const QString& userName,
                             const QString& role,
                             const QVector<MenuItem>& items) {
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(12, 20, 12, 20);
    mainLayout->setSpacing(0);

    // ---- Logo area ----
    auto* logoLayout = new QHBoxLayout;
    logoLayout->setSpacing(10);
    auto* logoIcon = new QLabel("H", this);
    logoIcon->setFixedSize(36, 36);
    logoIcon->setAlignment(Qt::AlignCenter);
    logoIcon->setStyleSheet(R"(
        QLabel {
            background: #7C8CF8;
            color: white;
            font-size: 18px;
            font-weight: 700;
            border-radius: 10px;
        }
    )");
    auto* logoText = new QLabel("HostelMS", this);
    logoText->setStyleSheet("font-size: 15px; font-weight: 700; color: #1E293B;");
    logoLayout->addWidget(logoIcon);
    logoLayout->addWidget(logoText);
    logoLayout->addStretch();
    mainLayout->addLayout(logoLayout);
    mainLayout->addSpacing(24);

    // ---- User info ----
    auto* userFrame = new QFrame(this);
    userFrame->setStyleSheet(R"(
        QFrame {
            background: #F8FAFC;
            border-radius: 10px;
            border: 1.5px solid #E2E8F0;
        }
    )");
    auto* userLayout = new QHBoxLayout(userFrame);
    userLayout->setContentsMargins(10, 10, 10, 10);
    userLayout->setSpacing(10);

    m_avatar = new UserAvatarWidget(userName, 36, this);
    auto* userTextLayout = new QVBoxLayout;
    userTextLayout->setSpacing(2);
    auto* nameLabel = new QLabel(userName, this);
    nameLabel->setStyleSheet("font-size: 12px; font-weight: 600; color: #1E293B;");
    nameLabel->setWordWrap(true);
    auto* roleLabel = new QLabel(role, this);
    roleLabel->setStyleSheet("font-size: 11px; color: #64748B;");

    userTextLayout->addWidget(nameLabel);
    userTextLayout->addWidget(roleLabel);
    userLayout->addWidget(m_avatar);
    userLayout->addLayout(userTextLayout);
    userLayout->addStretch();
    mainLayout->addWidget(userFrame);
    mainLayout->addSpacing(20);

    // ---- Nav label ----
    auto* navLabel = new QLabel("NAVIGATION", this);
    navLabel->setStyleSheet("font-size: 10px; color: #94A3B8; font-weight: 600; letter-spacing: 1px;");
    navLabel->setContentsMargins(8, 0, 0, 6);
    mainLayout->addWidget(navLabel);

    // ---- Nav items ----
    for (const auto& item : items) {
        auto* btn = new QPushButton(item.icon + "  " + item.label, this);
        btn->setObjectName("sidebarBtn");
        btn->setFixedHeight(42);
        btn->setCursor(Qt::PointingHandCursor);

        const QString key = item.key;
        connect(btn, &QPushButton::clicked, this, [this, key]() {
            emit navItemClicked(key);
        });

        m_buttons.append({key, btn});
        mainLayout->addWidget(btn);
        mainLayout->addSpacing(2);
    }

    mainLayout->addStretch();

    // ---- Logout ----
    auto* separator = new QFrame(this);
    separator->setFrameShape(QFrame::HLine);
    separator->setStyleSheet("color: #E2E8F0;");
    mainLayout->addWidget(separator);
    mainLayout->addSpacing(8);

    auto* logoutBtn = new QPushButton("  Logout", this);
    logoutBtn->setObjectName("sidebarBtnLogout");
    logoutBtn->setFixedHeight(42);
    logoutBtn->setCursor(Qt::PointingHandCursor);
    connect(logoutBtn, &QPushButton::clicked, this, &SidebarWidget::logoutClicked);
    mainLayout->addWidget(logoutBtn);
}

void SidebarWidget::setActiveItem(const QString& key) {
    for (auto& [k, btn] : m_buttons) {
        btn->setObjectName(k == key ? "sidebarBtnActive" : "sidebarBtn");
        btn->style()->unpolish(btn);
        btn->style()->polish(btn);
    }
}
