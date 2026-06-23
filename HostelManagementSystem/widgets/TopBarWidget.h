#pragma once
#include <QFrame>

class QLabel;
class QLineEdit;
class UserAvatarWidget;

class TopBarWidget : public QFrame {
    Q_OBJECT
public:
    explicit TopBarWidget(const QString& userName,
                          const QString& pageTitle,
                          QWidget* parent = nullptr);

    void setPageTitle(const QString& title);
    void setSearchPlaceholder(const QString& placeholder);

signals:
    void searchTextChanged(const QString& text);

private:
    QLabel*           m_pageTitleLabel = nullptr;
    QLabel*           m_dateLabel      = nullptr;
    QLineEdit*        m_searchEdit     = nullptr;
    UserAvatarWidget* m_avatar         = nullptr;
    QLabel*           m_userNameLabel  = nullptr;
};
