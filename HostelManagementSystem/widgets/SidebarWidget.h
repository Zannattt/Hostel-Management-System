#pragma once
#include <QFrame>
#include <QVector>
#include <QPair>
#include <QString>

class QVBoxLayout;
class QPushButton;
class QLabel;
class UserAvatarWidget;

class SidebarWidget : public QFrame {
    Q_OBJECT
public:
    struct MenuItem {
        QString icon;
        QString label;
        QString key;
    };

    explicit SidebarWidget(const QString& userName,
                           const QString& role,
                           const QVector<MenuItem>& items,
                           QWidget* parent = nullptr);

    void setActiveItem(const QString& key);

signals:
    void navItemClicked(const QString& key);
    void logoutClicked();

private:
    void buildUI(const QString& userName, const QString& role,
                 const QVector<MenuItem>& items);

    QVector<QPair<QString, QPushButton*>> m_buttons; // key -> button
    UserAvatarWidget*                     m_avatar = nullptr;
};
