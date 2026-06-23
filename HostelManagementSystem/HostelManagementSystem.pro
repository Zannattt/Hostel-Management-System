QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET   = HostelManagementSystem
TEMPLATE = app

# Disable deprecated Qt API warnings
DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

# ── Sources ───────────────────────────────────────────────────────────────────
SOURCES += \
    main.cpp \
    models/User.cpp \
    models/Student.cpp \
    models/Admin.cpp \
    models/Room.cpp \
    models/Fee.cpp \
    models/Complaint.cpp \
    models/Notice.cpp \
    models/DataStore.cpp \
    widgets/UserAvatarWidget.cpp \
    widgets/DashboardCardWidget.cpp \
    widgets/SidebarWidget.cpp \
    widgets/TopBarWidget.cpp \
    pages/HomePage.cpp \
    pages/LoginPage.cpp \
    pages/SignupPage.cpp \
    pages/AdminDashboard.cpp \
    pages/StudentDashboard.cpp

# ── Headers ───────────────────────────────────────────────────────────────────
HEADERS += \
    models/User.h \
    models/Student.h \
    models/Admin.h \
    models/Room.h \
    models/Fee.h \
    models/Complaint.h \
    models/Notice.h \
    models/DataStore.h \
    widgets/UserAvatarWidget.h \
    widgets/DashboardCardWidget.h \
    widgets/SidebarWidget.h \
    widgets/TopBarWidget.h \
    pages/HomePage.h \
    pages/LoginPage.h \
    pages/SignupPage.h \
    pages/AdminDashboard.h \
    pages/StudentDashboard.h


# ── Default rules for deployment ──────────────────────────────────────────────
qnx:  target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
