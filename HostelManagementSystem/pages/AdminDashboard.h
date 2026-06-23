#pragma once
#include <QWidget>

class SidebarWidget;
class TopBarWidget;
class QStackedWidget;
class DashboardCardWidget;
class QTableWidget;

class AdminDashboard : public QWidget {
    Q_OBJECT
public:
    explicit AdminDashboard(QWidget* parent = nullptr);
    void refresh();

signals:
    void logoutClicked();

private slots:
    void onNavItemClicked(const QString& key);
    void onSearch(const QString& text);

private:
    void buildOverviewPage();
    void buildStudentPage();
    void buildRoomPage();
    void buildFeePage();
    void buildComplaintPage();
    void buildNoticePage();
    void buildProfilePage();

    void refreshOverviewCards();
    void refreshStudentTable();
    void refreshRoomTable();
    void refreshFeeTable();
    void refreshComplaintTable();
    void refreshNoticePanel();

    SidebarWidget*  m_sidebar      = nullptr;
    TopBarWidget*   m_topBar       = nullptr;
    QStackedWidget* m_contentStack = nullptr;

    DashboardCardWidget* m_cardStudents   = nullptr;
    DashboardCardWidget* m_cardRooms      = nullptr;
    DashboardCardWidget* m_cardOccupied   = nullptr;
    DashboardCardWidget* m_cardAvailable  = nullptr;
    DashboardCardWidget* m_cardComplaints = nullptr;
    DashboardCardWidget* m_cardNotices    = nullptr;

    QTableWidget* m_studentTable   = nullptr;
    QTableWidget* m_roomTable      = nullptr;
    QTableWidget* m_feeTable       = nullptr;
    QTableWidget* m_complaintTable = nullptr;
    QWidget*      m_noticePanel    = nullptr;

    QString m_currentPage = "dashboard";
};
