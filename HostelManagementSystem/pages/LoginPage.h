#pragma once
#include <QWidget>

class LoginPage : public QWidget {
    Q_OBJECT
public:
    explicit LoginPage(QWidget* parent = nullptr);

signals:
    void loginSuccess(bool isAdmin);
    void signupClicked();
    void backClicked();
};
