#include "DashboardCardWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

DashboardCardWidget::DashboardCardWidget(const QString& title,
                                         const QString& value,
                                         const QString& icon,
                                         const QString& accentColor,
                                         QWidget* parent)
    : QFrame(parent), m_accentColor(accentColor)
{
    setObjectName("card");
    setFixedHeight(110);
    setMinimumWidth(160);

    // Left accent bar
    setStyleSheet(QString(R"(
        QFrame#card {
            background: #FFFFFF;
            border: 1.5px solid #E2E8F0;
            border-radius: 12px;
            border-left: 4px solid %1;
        }
    )").arg(accentColor));

    auto* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(18, 16, 18, 16);
    mainLayout->setSpacing(14);

    // Icon circle
    m_iconLabel = new QLabel(icon, this);
    m_iconLabel->setFixedSize(46, 46);
    m_iconLabel->setAlignment(Qt::AlignCenter);
    m_iconLabel->setStyleSheet(QString(R"(
        QLabel {
            background-color: %1;
            border-radius: 23px;
            font-size: 20px;
            color: white;
        }
    )").arg(accentColor));

    // Text section
    auto* textLayout = new QVBoxLayout;
    textLayout->setSpacing(4);
    textLayout->setContentsMargins(0, 0, 0, 0);

    m_valueLabel = new QLabel(value, this);
    m_valueLabel->setStyleSheet(
        "font-size: 26px; font-weight: 700; color: #1E293B; background: transparent;");

    m_titleLabel = new QLabel(title, this);
    m_titleLabel->setStyleSheet(
        "font-size: 12px; color: #64748B; background: transparent;");
    m_titleLabel->setWordWrap(true);

    textLayout->addWidget(m_valueLabel);
    textLayout->addWidget(m_titleLabel);
    textLayout->addStretch();

    mainLayout->addWidget(m_iconLabel);
    mainLayout->addLayout(textLayout);
    mainLayout->addStretch();
}

void DashboardCardWidget::setValue(const QString& value) {
    if (m_valueLabel) m_valueLabel->setText(value);
}

void DashboardCardWidget::setTitle(const QString& title) {
    if (m_titleLabel) m_titleLabel->setText(title);
}
