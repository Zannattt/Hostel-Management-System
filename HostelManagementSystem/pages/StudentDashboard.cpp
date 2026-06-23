#include "StudentDashboard.h"
#include "../models/DataStore.h"
#include "../widgets/SidebarWidget.h"
#include "../widgets/TopBarWidget.h"
#include "../widgets/DashboardCardWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QStackedWidget>
#include <QFrame>
#include <QScrollArea>
#include <QTextEdit>
#include <QLineEdit>
#include <QFormLayout>
#include <QDialog>
#include <QDialogButtonBox>
#include <QMessageBox>

static QLabel* sMakeFieldLabel(const QString& text, QWidget* parent) {
    auto* lbl = new QLabel(text, parent);
    lbl->setStyleSheet("font-size:12px;color:#64748B;font-weight:600;");
    return lbl;
}

StudentDashboard::StudentDashboard(QWidget* parent) : QWidget(parent) {
    auto* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    User* user = DataStore::instance().getCurrentUser();
    QString userName = user ? user->getName() : "Student";

    QVector<SidebarWidget::MenuItem> items = {
        {"[=]", "Dashboard",    "dashboard"},
        {"[@]", "Profile",      "profile"},
        {"[R]", "Room Details", "room"},
        {"[$]", "Fee Status",   "fees"},
        {"[!]", "Complaints",   "complaints"},
        {"[N]", "Notices",      "notices"},
    };

    m_sidebar = new SidebarWidget(userName, "Student", items, this);
    m_sidebar->setActiveItem("dashboard");

    auto* rightWidget = new QWidget(this);
    auto* rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(0);

    m_topBar = new TopBarWidget(userName, "Dashboard", rightWidget);

    m_contentStack = new QStackedWidget(rightWidget);
    m_contentStack->setStyleSheet("background:#F8FAFC;");

    rightLayout->addWidget(m_topBar);
    rightLayout->addWidget(m_contentStack, 1);

    mainLayout->addWidget(m_sidebar);
    mainLayout->addWidget(rightWidget, 1);

    buildOverviewPage();
    buildProfilePage();
    buildRoomPage();
    buildFeePage();
    buildComplaintPage();
    buildNoticePage();

    connect(m_sidebar, &SidebarWidget::navItemClicked, this, &StudentDashboard::onNavItemClicked);
    connect(m_sidebar, &SidebarWidget::logoutClicked,  this, &StudentDashboard::logoutClicked);
}

void StudentDashboard::onNavItemClicked(const QString& key) {
    m_currentPage = key;
    m_sidebar->setActiveItem(key);

    const QMap<QString, int> pageIndex = {
        {"dashboard", 0}, {"profile", 1}, {"room", 2},
        {"fees", 3}, {"complaints", 4}, {"notices", 5}
    };
    const QMap<QString, QString> pageTitles = {
        {"dashboard", "Dashboard"}, {"profile", "My Profile"},
        {"room", "Room Details"}, {"fees", "Fee Status"},
        {"complaints", "My Complaints"}, {"notices", "Notice Board"}
    };

    if (pageIndex.contains(key)) {
        m_contentStack->setCurrentIndex(pageIndex[key]);
        if (m_topBar) m_topBar->setPageTitle(pageTitles.value(key, "Dashboard"));
    }
}

void StudentDashboard::refresh() {}

// ── OVERVIEW ──────────────────────────────────────────────────────────────────
void StudentDashboard::buildOverviewPage() {
    auto* page   = new QWidget;
    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet("QScrollArea{background:#F8FAFC;}");
    scroll->setWidget(page);

    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(24);

    Student* s = nullptr;
    User* user = DataStore::instance().getCurrentUser();
    if (user && user->getRole() == UserRole::Student)
        s = static_cast<Student*>(user);

    // Greeting
    auto* greetLabel = new QLabel("Good day, " + (s ? s->getName() : "Student") + "!", page);
    greetLabel->setStyleSheet("font-size:20px;font-weight:700;color:#1E293B;");
    layout->addWidget(greetLabel);
    auto* greetSub = new QLabel("Here's a summary of your hostel status.", page);
    greetSub->setStyleSheet("font-size:13px;color:#64748B;");
    layout->addWidget(greetSub);

    // ─── Info cards row ───
    auto* cardsRow = new QHBoxLayout;
    cardsRow->setSpacing(16);

    auto* cardRoom = new DashboardCardWidget("Assigned Room",
        s ? (s->getRoomNumber().isEmpty() ? "N/A" : s->getRoomNumber()) : "N/A",
        "R", "#7C8CF8", page);
    auto* cardDept = new DashboardCardWidget("Department",
        s ? s->getDepartment() : "—", "D", "#60A5FA", page);
    auto* cardSession = new DashboardCardWidget("Session",
        s ? s->getSession() : "—", "S", "#34D399", page);

    cardsRow->addWidget(cardRoom);
    cardsRow->addWidget(cardDept);
    cardsRow->addWidget(cardSession);
    layout->addLayout(cardsRow);

    // ─── Fee status ───
    auto* feeLabel = new QLabel("Fee Status", page);
    feeLabel->setObjectName("sectionLabel");
    layout->addWidget(feeLabel);

    auto* feeCard = new QFrame(page);
    feeCard->setObjectName("card");
    auto* feeCL = new QVBoxLayout(feeCard);
    feeCL->setContentsMargins(20, 16, 20, 16);
    feeCL->setSpacing(10);

    if (s) {
        auto fees = DataStore::instance().getFeesForStudent(s->getId());
        if (fees.isEmpty()) {
            auto* noFee = new QLabel("No fee records found.", feeCard);
            noFee->setStyleSheet("color:#94A3B8;font-size:13px;");
            feeCL->addWidget(noFee);
        } else {
            for (const auto& f : fees) {
                auto* row = new QHBoxLayout;
                auto* amtLbl = new QLabel(QString("BDT %1").arg(f.getAmount(), 0, 'f', 0), feeCard);
                amtLbl->setStyleSheet("font-size:14px;font-weight:700;color:#1E293B;");
                auto* dueLbl = new QLabel("Due: " + f.getDueDate().toString("MMM d, yyyy"), feeCard);
                dueLbl->setStyleSheet("font-size:12px;color:#64748B;");
                auto* statusLbl = new QLabel(f.getStatusString(), feeCard);
                QString sc;
                if (f.getStatus() == FeeStatus::Paid)
                    sc = "background:#DCFCE7;color:#166534;";
                else if (f.getStatus() == FeeStatus::Overdue)
                    sc = "background:#FEE2E2;color:#991B1B;";
                else
                    sc = "background:#FEF9C3;color:#854D0E;";
                statusLbl->setStyleSheet(sc + "border-radius:6px;padding:3px 10px;font-size:11px;font-weight:600;");
                row->addWidget(amtLbl);
                row->addWidget(dueLbl);
                row->addStretch();
                row->addWidget(statusLbl);
                feeCL->addLayout(row);
            }
        }
    }
    layout->addWidget(feeCard);

    // ─── Recent notices ───
    auto* noticesLabel = new QLabel("Recent Notices", page);
    noticesLabel->setObjectName("sectionLabel");
    layout->addWidget(noticesLabel);

    auto& notices = DataStore::instance().getNotices();
    int cnt = 0;
    for (const auto& n : notices) {
        if (cnt++ >= 3) break;
        auto* nCard = new QFrame(page);
        nCard->setObjectName("card");
        auto* nl = new QVBoxLayout(nCard);
        nl->setContentsMargins(16, 12, 16, 12);
        nl->setSpacing(4);

        auto* row = new QHBoxLayout;
        auto* ntitle = new QLabel(n.getTitle(), nCard);
        ntitle->setStyleSheet("font-size:13px;font-weight:600;color:#1E293B;");
        auto* ndate = new QLabel(n.getPublishDate().toString("MMM d, yyyy"), nCard);
        ndate->setStyleSheet("font-size:11px;color:#94A3B8;");
        row->addWidget(ntitle);
        row->addStretch();
        row->addWidget(ndate);

        auto* ndesc = new QLabel(n.getDescription().left(120) + (n.getDescription().length() > 120 ? "..." : ""), nCard);
        ndesc->setStyleSheet("font-size:12px;color:#64748B;");
        ndesc->setWordWrap(true);

        nl->addLayout(row);
        nl->addWidget(ndesc);
        layout->addWidget(nCard);
    }

    layout->addStretch();
    m_contentStack->addWidget(scroll); // index 0
}

// ── PROFILE ───────────────────────────────────────────────────────────────────
void StudentDashboard::buildProfilePage() {
    auto* page   = new QWidget;
    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet("QScrollArea{background:#F8FAFC;}");
    scroll->setWidget(page);

    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(20);

    auto* sLabel = new QLabel("My Profile", page);
    sLabel->setObjectName("sectionLabel");
    layout->addWidget(sLabel);

    Student* s = nullptr;
    User* user = DataStore::instance().getCurrentUser();
    if (user && user->getRole() == UserRole::Student)
        s = static_cast<Student*>(user);

    // Profile card
    auto* card = new QFrame(page);
    card->setObjectName("card");
    auto* cl = new QVBoxLayout(card);
    cl->setContentsMargins(28, 24, 28, 24);
    cl->setSpacing(0);

    // Avatar row
    auto* avatarRow = new QHBoxLayout;
    avatarRow->setSpacing(20);

    // Big initial circle
    auto* bigAvatar = new QLabel(s ? QString(s->getName()[0]).toUpper() : "S", card);
    bigAvatar->setFixedSize(72, 72);
    bigAvatar->setAlignment(Qt::AlignCenter);
    bigAvatar->setStyleSheet("background:#7C8CF8;color:white;font-size:28px;font-weight:700;border-radius:36px;");

    auto* nameCol = new QVBoxLayout;
    nameCol->setSpacing(4);
    auto* bigName = new QLabel(s ? s->getName() : "Student", card);
    bigName->setStyleSheet("font-size:18px;font-weight:700;color:#1E293B;");
    auto* bigId = new QLabel(s ? s->getId() : "", card);
    bigId->setStyleSheet("font-size:12px;color:#94A3B8;");
    auto* bigRole = new QLabel("Student", card);
    bigRole->setStyleSheet("background:#DDE4FF;color:#3730A3;border-radius:6px;padding:3px 10px;font-size:11px;font-weight:600;");
    bigRole->setFixedWidth(70);
    nameCol->addWidget(bigName);
    nameCol->addWidget(bigId);
    nameCol->addWidget(bigRole);

    avatarRow->addWidget(bigAvatar);
    avatarRow->addLayout(nameCol);
    avatarRow->addStretch();
    cl->addLayout(avatarRow);
    cl->addSpacing(20);

    // Divider
    auto* div = new QFrame(card);
    div->setFrameShape(QFrame::HLine);
    div->setStyleSheet("color:#E2E8F0;");
    cl->addWidget(div);
    cl->addSpacing(16);

    // Fields
    auto makeInfoRow = [&](const QString& lbl, const QString& val) {
        auto* row = new QHBoxLayout;
        auto* l = new QLabel(lbl, card);
        l->setFixedWidth(160);
        l->setStyleSheet("font-size:11px;color:#94A3B8;font-weight:600;letter-spacing:0.5px;");
        auto* v = new QLabel(val.isEmpty() ? "—" : val, card);
        v->setStyleSheet("font-size:13px;color:#1E293B;");
        row->addWidget(l);
        row->addWidget(v);
        row->addStretch();
        cl->addLayout(row);
        cl->addSpacing(10);
    };

    makeInfoRow("EMAIL",           s ? s->getEmail()       : "");
    makeInfoRow("DEPARTMENT",      s ? s->getDepartment()  : "");
    makeInfoRow("SESSION",         s ? s->getSession()     : "");
    makeInfoRow("PHONE",           s ? s->getPhone()       : "");
    makeInfoRow("ROOM NUMBER",     s ? s->getRoomNumber()  : "");
    makeInfoRow("GUARDIAN NAME",   s ? s->getGuardianName(): "");
    makeInfoRow("GUARDIAN PHONE",  s ? s->getGuardianPhone():"");

    layout->addWidget(card);

    // Edit button
    auto* editBtn = new QPushButton("Edit Profile", page);
    editBtn->setObjectName("secondaryBtn");
    editBtn->setFixedSize(140, 40);
    editBtn->setCursor(Qt::PointingHandCursor);
    layout->addWidget(editBtn, 0, Qt::AlignLeft);

    connect(editBtn, &QPushButton::clicked, page, [=]() {
        if (!s) return;
        auto* dlg = new QDialog(page);
        dlg->setWindowTitle("Edit Profile");
        dlg->setFixedWidth(400);
        dlg->setStyleSheet("QDialog{background:#FFFFFF;}");
        auto* form = new QFormLayout(dlg);
        form->setContentsMargins(24, 20, 24, 20);
        form->setSpacing(12);

        auto* fName  = new QLineEdit(s->getName(),        dlg); fName->setFixedHeight(38);
        auto* fPhone = new QLineEdit(s->getPhone(),       dlg); fPhone->setFixedHeight(38);
        auto* fGName = new QLineEdit(s->getGuardianName(),dlg); fGName->setFixedHeight(38);
        auto* fGPh   = new QLineEdit(s->getGuardianPhone(),dlg);fGPh->setFixedHeight(38);

        form->addRow(sMakeFieldLabel("Full Name", dlg),      fName);
        form->addRow(sMakeFieldLabel("Phone", dlg),          fPhone);
        form->addRow(sMakeFieldLabel("Guardian Name", dlg),  fGName);
        form->addRow(sMakeFieldLabel("Guardian Phone", dlg), fGPh);

        auto* btns = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, dlg);
        btns->button(QDialogButtonBox::Save)->setStyleSheet("background:#7C8CF8;color:white;border-radius:6px;padding:8px 20px;");
        form->addRow(btns);

        connect(btns, &QDialogButtonBox::accepted, dlg, [=]() {
            s->setName(fName->text().trimmed());
            s->setPhone(fPhone->text().trimmed());
            s->setGuardianName(fGName->text().trimmed());
            s->setGuardianPhone(fGPh->text().trimmed());
            dlg->accept();
            // Trigger re-build of profile info by re-populating labels
            bigName->setText(s->getName());
            bigId->setText(s->getId());
        });
        connect(btns, &QDialogButtonBox::rejected, dlg, &QDialog::reject);
        dlg->exec();
    });

    layout->addStretch();
    m_contentStack->addWidget(scroll); // index 1
}

// ── ROOM DETAILS ──────────────────────────────────────────────────────────────
void StudentDashboard::buildRoomPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(20);

    auto* sLabel = new QLabel("Room Details", page);
    sLabel->setObjectName("sectionLabel");
    layout->addWidget(sLabel);

    Student* s = nullptr;
    User* user = DataStore::instance().getCurrentUser();
    if (user && user->getRole() == UserRole::Student)
        s = static_cast<Student*>(user);

    Room* room = nullptr;
    if (s && !s->getRoomNumber().isEmpty())
        room = DataStore::instance().findRoomByNumber(s->getRoomNumber());

    auto* card = new QFrame(page);
    card->setObjectName("card");
    auto* cl = new QVBoxLayout(card);
    cl->setContentsMargins(28, 24, 28, 24);
    cl->setSpacing(14);

    if (!room) {
        auto* noRoom = new QLabel("No room assigned yet.\nPlease contact the hostel administration.", card);
        noRoom->setStyleSheet("color:#94A3B8;font-size:13px;");
        noRoom->setAlignment(Qt::AlignCenter);
        cl->addWidget(noRoom);
    } else {
        auto addRow = [&](const QString& lbl, const QString& val, const QString& valStyle = "") {
            auto* row = new QHBoxLayout;
            auto* l = new QLabel(lbl, card);
            l->setFixedWidth(180);
            l->setStyleSheet("font-size:11px;color:#94A3B8;font-weight:600;letter-spacing:0.5px;");
            auto* v = new QLabel(val, card);
            v->setStyleSheet(valStyle.isEmpty() ? "font-size:13px;color:#1E293B;" : valStyle);
            row->addWidget(l);
            row->addWidget(v);
            row->addStretch();
            cl->addLayout(row);
        };

        addRow("ROOM NUMBER",    room->getRoomNumber());
        addRow("ROOM TYPE",      room->getRoomTypeString());
        addRow("TOTAL CAPACITY", QString::number(room->getCapacity()) + " persons");
        addRow("OCCUPIED SEATS", QString::number(room->getOccupiedSeats()));
        addRow("AVAILABLE SEATS",QString::number(room->getAvailableSeats()));

        QString statusStyle;
        QString statusStr = room->getStatusString();
        if (statusStr == "Full")
            statusStyle = "font-size:12px;font-weight:600;background:#FEE2E2;color:#991B1B;border-radius:6px;padding:3px 10px;";
        else if (statusStr == "Partial")
            statusStyle = "font-size:12px;font-weight:600;background:#FEF9C3;color:#854D0E;border-radius:6px;padding:3px 10px;";
        else
            statusStyle = "font-size:12px;font-weight:600;background:#DCFCE7;color:#166534;border-radius:6px;padding:3px 10px;";

        addRow("STATUS", statusStr, statusStyle);
    }

    layout->addWidget(card);
    layout->addStretch();
    m_contentStack->addWidget(page); // index 2
}

// ── FEE STATUS ────────────────────────────────────────────────────────────────
void StudentDashboard::buildFeePage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(20);

    auto* sLabel = new QLabel("My Fee Records", page);
    sLabel->setObjectName("sectionLabel");
    layout->addWidget(sLabel);

    Student* s = nullptr;
    User* user = DataStore::instance().getCurrentUser();
    if (user && user->getRole() == UserRole::Student)
        s = static_cast<Student*>(user);

    auto* table = new QTableWidget(page);
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"Fee ID","Amount (BDT)","Due Date","Status"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->verticalHeader()->hide();
    table->setShowGrid(false);
    layout->addWidget(table, 1);

    if (s) {
        auto fees = DataStore::instance().getFeesForStudent(s->getId());
        table->setRowCount(fees.size());
        for (int i = 0; i < fees.size(); ++i) {
            Fee f = fees[i];
            f.checkAndUpdateOverdue();
            table->setRowHeight(i, 48);
            table->setItem(i, 0, new QTableWidgetItem(f.getFeeId()));
            table->setItem(i, 1, new QTableWidgetItem(QString::number(f.getAmount(), 'f', 0)));
            table->setItem(i, 2, new QTableWidgetItem(f.getDueDate().toString("MMMM d, yyyy")));
            auto* si = new QTableWidgetItem(f.getStatusString());
            QColor bg;
            if (f.getStatus() == FeeStatus::Paid)    bg = QColor("#DCFCE7");
            else if (f.getStatus() == FeeStatus::Overdue) bg = QColor("#FEE2E2");
            else bg = QColor("#FEF9C3");
            si->setBackground(bg);
            table->setItem(i, 3, si);
        }
    }

    m_contentStack->addWidget(page); // index 3
}

// ── COMPLAINTS ────────────────────────────────────────────────────────────────
void StudentDashboard::buildComplaintPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(16);

    auto* toolbar = new QHBoxLayout;
    auto* sLabel = new QLabel("My Complaints", page);
    sLabel->setObjectName("sectionLabel");
    auto* addBtn = new QPushButton("+ Submit Complaint", page);
    addBtn->setFixedHeight(36);
    addBtn->setCursor(Qt::PointingHandCursor);
    toolbar->addWidget(sLabel);
    toolbar->addStretch();
    toolbar->addWidget(addBtn);
    layout->addLayout(toolbar);

    auto* table = new QTableWidget(page);
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"Title","Description","Date","Status"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->verticalHeader()->hide();
    table->setShowGrid(false);
    layout->addWidget(table, 1);

    Student* s = nullptr;
    User* user = DataStore::instance().getCurrentUser();
    if (user && user->getRole() == UserRole::Student)
        s = static_cast<Student*>(user);

    auto populateComplaints = [=]() {
        if (!s) return;
        auto complaints = DataStore::instance().getComplaintsForStudent(s->getId());
        table->setRowCount(complaints.size());
        for (int i = 0; i < complaints.size(); ++i) {
            const Complaint& c = complaints[i];
            table->setRowHeight(i, 48);
            table->setItem(i, 0, new QTableWidgetItem(c.getTitle()));
            table->setItem(i, 1, new QTableWidgetItem(c.getDescription().left(60) + "..."));
            table->setItem(i, 2, new QTableWidgetItem(c.getDate().toString("MMM d, yyyy")));
            auto* si = new QTableWidgetItem(c.getStatusString());
            if (c.getStatus() == ComplaintStatus::Resolved)   si->setBackground(QColor("#DCFCE7"));
            else if (c.getStatus() == ComplaintStatus::InProgress) si->setBackground(QColor("#FEF9C3"));
            else si->setBackground(QColor("#FEE2E2"));
            table->setItem(i, 3, si);
        }
    };
    populateComplaints();

    connect(addBtn, &QPushButton::clicked, page, [=]() {
        if (!s) return;
        auto* dlg = new QDialog(page);
        dlg->setWindowTitle("Submit Complaint");
        dlg->setFixedWidth(420);
        dlg->setStyleSheet("QDialog{background:#FFFFFF;}");
        auto* form = new QFormLayout(dlg);
        form->setContentsMargins(24, 20, 24, 20);
        form->setSpacing(12);

        auto* fTitle = new QLineEdit(dlg); fTitle->setPlaceholderText("Complaint title"); fTitle->setFixedHeight(38);
        auto* fDesc  = new QTextEdit(dlg); fDesc->setPlaceholderText("Describe the issue..."); fDesc->setFixedHeight(100);

        auto* errLbl = new QLabel("", dlg);
        errLbl->setStyleSheet("color:#EF4444;font-size:12px;");
        errLbl->hide();

        form->addRow(sMakeFieldLabel("Title", dlg),       fTitle);
        form->addRow(sMakeFieldLabel("Description", dlg), fDesc);
        form->addRow(errLbl);

        auto* btns = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, dlg);
        btns->button(QDialogButtonBox::Save)->setStyleSheet("background:#7C8CF8;color:white;border-radius:6px;padding:8px 20px;");
        form->addRow(btns);

        connect(btns, &QDialogButtonBox::accepted, dlg, [=]() {
            errLbl->hide();
            if (fTitle->text().isEmpty()) {
                errLbl->setText("Title is required."); errLbl->show(); return;
            }
            auto& ds = DataStore::instance();
            Complaint c(ds.generateComplaintId(), s->getId(), s->getName(),
                        fTitle->text().trimmed(), fDesc->toPlainText().trimmed());
            ds.addComplaint(c);
            dlg->accept();
            populateComplaints();
        });
        connect(btns, &QDialogButtonBox::rejected, dlg, &QDialog::reject);
        dlg->exec();
    });

    m_contentStack->addWidget(page); // index 4
}

// ── NOTICES ───────────────────────────────────────────────────────────────────
void StudentDashboard::buildNoticePage() {
    auto* page   = new QWidget;
    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet("QScrollArea{background:#F8FAFC;}");

    auto* content = new QWidget;
    content->setStyleSheet("background:#F8FAFC;");
    auto* layout = new QVBoxLayout(content);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(12);

    auto& notices = DataStore::instance().getNotices();
    if (notices.isEmpty()) {
        auto* emptyLbl = new QLabel("No notices at this time.", content);
        emptyLbl->setStyleSheet("color:#94A3B8;font-size:13px;");
        emptyLbl->setAlignment(Qt::AlignCenter);
        layout->addWidget(emptyLbl);
    }
    for (const auto& n : notices) {
        auto* card = new QFrame(content);
        card->setObjectName("card");
        auto* cl = new QVBoxLayout(card);
        cl->setContentsMargins(20, 16, 20, 16);
        cl->setSpacing(8);

        auto* row = new QHBoxLayout;
        auto* titleLbl = new QLabel(n.getTitle(), card);
        titleLbl->setStyleSheet("font-size:14px;font-weight:700;color:#1E293B;");
        auto* dateLbl = new QLabel(n.getPublishDate().toString("MMMM d, yyyy"), card);
        dateLbl->setStyleSheet("font-size:11px;color:#94A3B8;");
        row->addWidget(titleLbl);
        row->addStretch();
        row->addWidget(dateLbl);

        auto* descLbl = new QLabel(n.getDescription(), card);
        descLbl->setStyleSheet("font-size:13px;color:#64748B;line-height:1.6;");
        descLbl->setWordWrap(true);

        cl->addLayout(row);
        cl->addWidget(descLbl);
        layout->addWidget(card);
    }
    layout->addStretch();

    scroll->setWidget(content);

    auto* outer = new QWidget;
    auto* outerL = new QVBoxLayout(outer);
    outerL->setContentsMargins(0, 0, 0, 0);
    auto* sLabel = new QLabel("Notice Board", outer);
    sLabel->setObjectName("sectionLabel");
    sLabel->setContentsMargins(28, 24, 0, 0);
    outerL->addWidget(sLabel);
    outerL->addWidget(scroll, 1);

    m_contentStack->addWidget(outer); // index 5
}
