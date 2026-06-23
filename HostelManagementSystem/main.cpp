#include <QApplication>
#include <QMainWindow>
#include <QStackedWidget>
#include <QScreen>

#include "pages/HomePage.h"
#include "pages/LoginPage.h"
#include "pages/SignupPage.h"
#include "pages/AdminDashboard.h"
#include "pages/StudentDashboard.h"
#include "models/DataStore.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // Apply inline minimal theme (no file I/O)
    app.setStyleSheet(R"(
        QWidget { font-family: "Segoe UI", Arial, sans-serif; font-size: 13px; color: #1E293B; background-color: #F8FAFC; }
        QMainWindow { background-color: #F8FAFC; }
        QLabel { background: transparent; color: #1E293B; }
        QPushButton { background-color: #7C8CF8; color: #FFFFFF; border: none; border-radius: 8px; padding: 10px 22px; font-size: 13px; font-weight: 600; }
        QPushButton:hover { background-color: #6675E8; }
        QPushButton:pressed { background-color: #5563D0; }
        QPushButton#secondaryBtn { background-color: transparent; color: #7C8CF8; border: 1.5px solid #7C8CF8; border-radius: 8px; padding: 9px 20px; }
        QPushButton#secondaryBtn:hover { background-color: #DDE4FF; }
        QPushButton#dangerBtn { background-color: #FCA5A5; color: #991B1B; border: none; border-radius: 8px; padding: 9px 20px; }
        QPushButton#dangerBtn:hover { background-color: #F87171; color: #FFFFFF; }
        QPushButton#successBtn { background-color: #86EFAC; color: #14532D; border: none; border-radius: 8px; padding: 9px 20px; }
        QPushButton#linkBtn { background: transparent; color: #7C8CF8; border: none; padding: 4px 8px; }
        QPushButton#sidebarBtn { background: transparent; color: #64748B; border: none; border-radius: 8px; padding: 11px 16px; text-align: left; font-size: 13px; }
        QPushButton#sidebarBtn:hover { background-color: #F1F5F9; color: #1E293B; }
        QPushButton#sidebarBtnActive { background-color: #DDE4FF; color: #5563D0; border: none; border-radius: 8px; padding: 11px 16px; text-align: left; font-size: 13px; font-weight: 600; }
        QPushButton#sidebarBtnLogout { background: transparent; color: #EF4444; border: none; border-radius: 8px; padding: 11px 16px; text-align: left; }
        QPushButton#sidebarBtnLogout:hover { background-color: #FEF2F2; }
        QLineEdit { background-color: #FFFFFF; border: 1.5px solid #E2E8F0; border-radius: 8px; padding: 9px 12px; font-size: 13px; color: #1E293B; }
        QLineEdit:focus { border: 1.5px solid #7C8CF8; }
        QComboBox { background-color: #FFFFFF; border: 1.5px solid #E2E8F0; border-radius: 8px; padding: 8px 12px; }
        QComboBox:focus { border: 1.5px solid #7C8CF8; }
        QComboBox QAbstractItemView { background: #FFFFFF; border: 1.5px solid #E2E8F0; selection-background-color: #DDE4FF; }
        QTableWidget { background-color: #FFFFFF; border: 1.5px solid #E2E8F0; border-radius: 10px; gridline-color: #F1F5F9; selection-background-color: #DDE4FF; }
        QTableWidget::item { padding: 10px 14px; }
        QTableWidget::item:selected { background-color: #DDE4FF; color: #1E293B; }
        QHeaderView::section { background-color: #F8FAFC; color: #64748B; font-size: 11px; font-weight: 600; padding: 10px 14px; border: none; border-bottom: 1.5px solid #E2E8F0; }
        QScrollBar:vertical { background: transparent; width: 6px; }
        QScrollBar::handle:vertical { background-color: #CBD5E1; border-radius: 3px; min-height: 30px; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; background: transparent; }
        QTextEdit { background-color: #FFFFFF; border: 1.5px solid #E2E8F0; border-radius: 8px; padding: 8px; }
        QTextEdit:focus { border: 1.5px solid #7C8CF8; }
        QFrame#sidebar { background-color: #FFFFFF; border-right: 1.5px solid #E2E8F0; }
        QFrame#topBar { background-color: #FFFFFF; border-bottom: 1.5px solid #E2E8F0; }
        QFrame#card { background-color: #FFFFFF; border: 1.5px solid #E2E8F0; border-radius: 12px; }
        QStackedWidget { background-color: #F8FAFC; }
        QMessageBox { background-color: #FFFFFF; }
        QDialog { background-color: #FFFFFF; }
        QTabWidget::pane { border: none; background: transparent; }
        QTabBar::tab { background: #F1F5F9; color: #64748B; border: none; border-radius: 8px; padding: 8px 24px; font-size: 13px; margin-right: 4px; }
        QTabBar::tab:selected { background: #7C8CF8; color: #FFFFFF; font-weight: 600; }
        QLabel#sectionLabel { font-size: 15px; font-weight: 600; color: #1E293B; }
        QDateEdit { background-color: #FFFFFF; border: 1.5px solid #E2E8F0; border-radius: 8px; padding: 8px 12px; }
    )");

    QMainWindow mainWindow;
    mainWindow.setWindowTitle("Hostel Management System — IIUC");
    mainWindow.resize(1280, 780);
    mainWindow.setMinimumSize(900, 600);

    QScreen* screen = QGuiApplication::primaryScreen();
    QRect sg = screen->availableGeometry();
    mainWindow.move((sg.width()  - mainWindow.width())  / 2,
                    (sg.height() - mainWindow.height()) / 2);

    auto* stack = new QStackedWidget(&mainWindow);
    mainWindow.setCentralWidget(stack);

    constexpr int PAGE_HOME    = 0;
    constexpr int PAGE_LOGIN   = 1;
    constexpr int PAGE_SIGNUP  = 2;
    constexpr int PAGE_ADMIN   = 3;
    constexpr int PAGE_STUDENT = 4;

    auto* homePage    = new HomePage(&mainWindow);
    auto* loginPage   = new LoginPage(&mainWindow);
    auto* signupPage  = new SignupPage(&mainWindow);
    auto* adminDash   = new AdminDashboard(&mainWindow);
    auto* studentDash = new StudentDashboard(&mainWindow);

    stack->addWidget(homePage);
    stack->addWidget(loginPage);
    stack->addWidget(signupPage);
    stack->addWidget(adminDash);
    stack->addWidget(studentDash);

    stack->setCurrentIndex(PAGE_HOME);

    QObject::connect(homePage, &HomePage::loginClicked,  [&]() { stack->setCurrentIndex(PAGE_LOGIN); });
    QObject::connect(homePage, &HomePage::signupClicked, [&]() { stack->setCurrentIndex(PAGE_SIGNUP); });

    QObject::connect(loginPage, &LoginPage::backClicked,   [&]() { stack->setCurrentIndex(PAGE_HOME); });
    QObject::connect(loginPage, &LoginPage::signupClicked, [&]() { stack->setCurrentIndex(PAGE_SIGNUP); });
    QObject::connect(loginPage, &LoginPage::loginSuccess,  [&](bool isAdmin) {
        if (isAdmin) { adminDash->refresh(); stack->setCurrentIndex(PAGE_ADMIN); }
        else         { studentDash->refresh(); stack->setCurrentIndex(PAGE_STUDENT); }
    });

    QObject::connect(signupPage, &SignupPage::backClicked,   [&]() { stack->setCurrentIndex(PAGE_HOME); });
    QObject::connect(signupPage, &SignupPage::loginClicked,  [&]() { stack->setCurrentIndex(PAGE_LOGIN); });
    QObject::connect(signupPage, &SignupPage::signupSuccess, [&](bool isAdmin) {
        if (isAdmin) { adminDash->refresh(); stack->setCurrentIndex(PAGE_ADMIN); }
        else         { studentDash->refresh(); stack->setCurrentIndex(PAGE_STUDENT); }
    });

    QObject::connect(adminDash,   &AdminDashboard::logoutClicked,   [&]() {
        DataStore::instance().clearCurrentUser();
        stack->setCurrentIndex(PAGE_HOME);
    });
    QObject::connect(studentDash, &StudentDashboard::logoutClicked, [&]() {
        DataStore::instance().clearCurrentUser();
        stack->setCurrentIndex(PAGE_HOME);
    });

    mainWindow.show();
    return app.exec();
}
