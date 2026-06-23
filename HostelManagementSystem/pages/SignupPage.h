#pragma once
#include <QWidget>

class SignupPage : public QWidget {
    Q_OBJECT
public:
    explicit SignupPage(QWidget* parent = nullptr);

signals:
    void signupSuccess(bool isAdmin);
    void loginClicked();
    void backClicked();
};
