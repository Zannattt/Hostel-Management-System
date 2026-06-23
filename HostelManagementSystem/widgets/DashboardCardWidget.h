#pragma once
#include <QFrame>
#include <QString>

class QLabel;

class DashboardCardWidget : public QFrame {
    Q_OBJECT
public:
    explicit DashboardCardWidget(const QString& title,
                                 const QString& value,
                                 const QString& icon,
                                 const QString& accentColor,
                                 QWidget* parent = nullptr);
    void setValue(const QString& value);
    void setTitle(const QString& title);

private:
    QLabel* m_iconLabel   = nullptr;
    QLabel* m_valueLabel  = nullptr;
    QLabel* m_titleLabel  = nullptr;
    QString m_accentColor;
};
