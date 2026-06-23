#pragma once
#include <QWidget>

class SidebarWidget;
class TopBarWidget;
class QStackedWidget;

class StudentDashboard : public QWidget {
    Q_OBJECT
public:
    explicit StudentDashboard(QWidget* parent = nullptr);
    void refresh();

signals:
    void logoutClicked();

private slots:
    void onNavItemClicked(const QString& key);

private:
    void buildOverviewPage();
    void buildProfilePage();
    void buildRoomPage();
    void buildFeePage();
    void buildComplaintPage();
    void buildNoticePage();

    SidebarWidget*  m_sidebar      = nullptr;
    TopBarWidget*   m_topBar       = nullptr;
    QStackedWidget* m_contentStack = nullptr;

    QString m_currentPage = "dashboard";
};
