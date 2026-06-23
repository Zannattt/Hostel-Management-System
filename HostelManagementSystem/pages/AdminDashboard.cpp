#include "AdminDashboard.h"
#include "../models/DataStore.h"
#include "../widgets/SidebarWidget.h"
#include "../widgets/TopBarWidget.h"
#include "../widgets/DashboardCardWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QStackedWidget>
#include <QLineEdit>
#include <QFrame>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QComboBox>
#include <QTextEdit>
#include <QScrollArea>
#include <QMessageBox>
#include <QDateEdit>

static QLabel* makeFieldLabel(const QString& text, QWidget* parent) {
    auto* lbl = new QLabel(text, parent);
    lbl->setStyleSheet("font-size:12px;color:#64748B;font-weight:600;");
    return lbl;
}

static QPushButton* makeActionBtn(const QString& label, const QString& obj, QWidget* parent) {
    auto* btn = new QPushButton(label, parent);
    btn->setObjectName(obj);
    btn->setFixedHeight(32);
    btn->setCursor(Qt::PointingHandCursor);
    return btn;
}

// ─────────────────────────────────────────────────────────────────────────────
AdminDashboard::AdminDashboard(QWidget* parent) : QWidget(parent) {
    auto* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);

    User* user = DataStore::instance().getCurrentUser();
    QString userName = user ? user->getName() : "Admin";

    QVector<SidebarWidget::MenuItem> items = {
        {"[=]","Dashboard",  "dashboard"},
        {"[S]","Students",   "students"},
        {"[R]","Rooms",      "rooms"},
        {"[$]","Fees",       "fees"},
        {"[!]","Complaints", "complaints"},
        {"[N]","Notices",    "notices"},
        {"[@]","Profile",    "profile"},
    };

    m_sidebar = new SidebarWidget(userName, "Admin", items, this);
    m_sidebar->setActiveItem("dashboard");

    auto* rightWidget = new QWidget(this);
    auto* rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(0,0,0,0);
    rightLayout->setSpacing(0);

    m_topBar = new TopBarWidget(userName, "Dashboard", rightWidget);
    m_contentStack = new QStackedWidget(rightWidget);
    m_contentStack->setStyleSheet("background:#F8FAFC;");

    rightLayout->addWidget(m_topBar);
    rightLayout->addWidget(m_contentStack, 1);

    mainLayout->addWidget(m_sidebar);
    mainLayout->addWidget(rightWidget, 1);

    buildOverviewPage();
    buildStudentPage();
    buildRoomPage();
    buildFeePage();
    buildComplaintPage();
    buildNoticePage();
    buildProfilePage();

    connect(m_sidebar, &SidebarWidget::navItemClicked, this, &AdminDashboard::onNavItemClicked);
    connect(m_sidebar, &SidebarWidget::logoutClicked,  this, &AdminDashboard::logoutClicked);
    connect(m_topBar,  &TopBarWidget::searchTextChanged, this, &AdminDashboard::onSearch);
}

void AdminDashboard::onNavItemClicked(const QString& key) {
    m_currentPage = key;
    m_sidebar->setActiveItem(key);

    const QMap<QString,int> idx = {
        {"dashboard",0},{"students",1},{"rooms",2},
        {"fees",3},{"complaints",4},{"notices",5},{"profile",6}
    };
    const QMap<QString,QString> titles = {
        {"dashboard","Dashboard"},{"students","Student Management"},
        {"rooms","Room Management"},{"fees","Fee Management"},
        {"complaints","Complaint Management"},{"notices","Notice Board"},
        {"profile","Profile"}
    };

    if (idx.contains(key)) m_contentStack->setCurrentIndex(idx[key]);
    if (m_topBar) m_topBar->setPageTitle(titles.value(key,"Dashboard"));
    if (key == "dashboard") refreshOverviewCards();
    if (key == "students")  refreshStudentTable();
    if (key == "rooms")     refreshRoomTable();
    if (key == "fees")      refreshFeeTable();
    if (key == "complaints")refreshComplaintTable();
    if (key == "notices")   refreshNoticePanel();
}

void AdminDashboard::onSearch(const QString& text) {
    if (!m_studentTable || m_currentPage != "students") return;
    for (int r = 0; r < m_studentTable->rowCount(); ++r) {
        bool match = false;
        for (int c = 0; c < m_studentTable->columnCount(); ++c) {
            auto* item = m_studentTable->item(r, c);
            if (item && item->text().contains(text, Qt::CaseInsensitive)) { match = true; break; }
        }
        m_studentTable->setRowHidden(r, !text.isEmpty() && !match);
    }
}

void AdminDashboard::refresh() { refreshOverviewCards(); }

// ── OVERVIEW ─────────────────────────────────────────────────────────────────
void AdminDashboard::buildOverviewPage() {
    auto* page   = new QWidget;
    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet("QScrollArea{background:#F8FAFC;}");
    scroll->setWidget(page);

    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28,24,28,24);
    layout->setSpacing(24);

    auto* sLabel = new QLabel("Overview", page);
    sLabel->setObjectName("sectionLabel");
    layout->addWidget(sLabel);

    auto* grid = new QGridLayout;
    grid->setSpacing(16);

    m_cardStudents   = new DashboardCardWidget("Total Students",    "0","S","#7C8CF8",page);
    m_cardRooms      = new DashboardCardWidget("Total Rooms",       "0","R","#60A5FA",page);
    m_cardOccupied   = new DashboardCardWidget("Occupied Rooms",    "0","O","#F472B6",page);
    m_cardAvailable  = new DashboardCardWidget("Available Rooms",   "0","A","#34D399",page);
    m_cardComplaints = new DashboardCardWidget("Pending Complaints", "0","!","#FBBF24",page);
    m_cardNotices    = new DashboardCardWidget("Active Notices",    "0","N","#A78BFA",page);

    grid->addWidget(m_cardStudents,  0,0);
    grid->addWidget(m_cardRooms,     0,1);
    grid->addWidget(m_cardOccupied,  0,2);
    grid->addWidget(m_cardAvailable, 1,0);
    grid->addWidget(m_cardComplaints,1,1);
    grid->addWidget(m_cardNotices,   1,2);
    layout->addLayout(grid);
    layout->addStretch();

    refreshOverviewCards();
    m_contentStack->addWidget(scroll); // 0
}

void AdminDashboard::refreshOverviewCards() {
    auto& ds = DataStore::instance();
    if (m_cardStudents)   m_cardStudents->setValue(QString::number(ds.getStudents().size()));
    if (m_cardRooms)      m_cardRooms->setValue(QString::number(ds.getRooms().size()));
    if (m_cardOccupied)   m_cardOccupied->setValue(QString::number(ds.getOccupiedRoomsCount()));
    if (m_cardAvailable)  m_cardAvailable->setValue(QString::number(ds.getAvailableRoomsCount()));
    if (m_cardComplaints) m_cardComplaints->setValue(QString::number(ds.getPendingComplaintsCount()));
    if (m_cardNotices)    m_cardNotices->setValue(QString::number(ds.getNotices().size()));
}

// ── STUDENTS ─────────────────────────────────────────────────────────────────
void AdminDashboard::buildStudentPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28,24,28,24);
    layout->setSpacing(16);

    auto* toolbar = new QHBoxLayout;
    auto* sLabel = new QLabel("All Students", page);
    sLabel->setObjectName("sectionLabel");
    auto* addBtn = new QPushButton("+ Add Student", page);
    addBtn->setFixedHeight(36);
    addBtn->setCursor(Qt::PointingHandCursor);
    toolbar->addWidget(sLabel);
    toolbar->addStretch();
    toolbar->addWidget(addBtn);
    layout->addLayout(toolbar);

    m_studentTable = new QTableWidget(page);
    m_studentTable->setColumnCount(7);
    m_studentTable->setHorizontalHeaderLabels({"ID","Name","Department","Session","Phone","Room","Actions"});
    m_studentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_studentTable->horizontalHeader()->setSectionResizeMode(6, QHeaderView::Fixed);
    m_studentTable->setColumnWidth(6, 160);
    m_studentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_studentTable->verticalHeader()->hide();
    m_studentTable->setShowGrid(false);
    layout->addWidget(m_studentTable, 1);

    connect(addBtn, &QPushButton::clicked, this, [this]() {
        auto* dlg = new QDialog(this);
        dlg->setWindowTitle("Add New Student");
        dlg->setFixedWidth(440);
        dlg->setStyleSheet("QDialog{background:#FFFFFF;}");
        auto* form = new QFormLayout(dlg);
        form->setContentsMargins(24,20,24,20);
        form->setSpacing(12);

        auto makeEdit = [&](const QString& ph) {
            auto* e = new QLineEdit(dlg); e->setPlaceholderText(ph); e->setFixedHeight(38); return e;
        };
        auto* fName  = makeEdit("Full Name");
        auto* fEmail = makeEdit("Email");
        auto* fPass  = makeEdit("Password"); fPass->setEchoMode(QLineEdit::Password);
        auto* fDept  = makeEdit("Department");
        auto* fSess  = makeEdit("Session");
        auto* fPhone = makeEdit("Phone");
        auto* fRoom  = makeEdit("Room Number");
        auto* fGuard = makeEdit("Guardian Name");
        auto* fGPh   = makeEdit("Guardian Phone");
        auto* errLbl = new QLabel("",dlg);
        errLbl->setStyleSheet("color:#EF4444;font-size:12px;");
        errLbl->hide();

        form->addRow(makeFieldLabel("Name",dlg),fName);
        form->addRow(makeFieldLabel("Email",dlg),fEmail);
        form->addRow(makeFieldLabel("Password",dlg),fPass);
        form->addRow(makeFieldLabel("Department",dlg),fDept);
        form->addRow(makeFieldLabel("Session",dlg),fSess);
        form->addRow(makeFieldLabel("Phone",dlg),fPhone);
        form->addRow(makeFieldLabel("Room",dlg),fRoom);
        form->addRow(makeFieldLabel("Guardian Name",dlg),fGuard);
        form->addRow(makeFieldLabel("Guardian Phone",dlg),fGPh);
        form->addRow(errLbl);

        auto* btns = new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel,dlg);
        btns->button(QDialogButtonBox::Save)->setStyleSheet("background:#7C8CF8;color:white;border-radius:6px;padding:8px 20px;");
        form->addRow(btns);

        connect(btns, &QDialogButtonBox::accepted, dlg, [=](){
            errLbl->hide();
            if (fName->text().isEmpty()||fEmail->text().isEmpty()||fPass->text().isEmpty()) {
                errLbl->setText("Name, email, password required."); errLbl->show(); return;
            }
            auto& ds = DataStore::instance();
            if (ds.findStudentByEmail(fEmail->text().trimmed())) {
                errLbl->setText("Email already registered."); errLbl->show(); return;
            }
            Student s(ds.generateStudentId(), fName->text().trimmed(), fEmail->text().trimmed(),
                      fPass->text(), fDept->text().trimmed(), fSess->text().trimmed(),
                      fPhone->text().trimmed(), fRoom->text().trimmed(),
                      fGuard->text().trimmed(), fGPh->text().trimmed());
            ds.addStudent(s);
            dlg->accept();
            refreshStudentTable();
            refreshOverviewCards();
        });
        connect(btns,&QDialogButtonBox::rejected,dlg,&QDialog::reject);
        dlg->exec();
    });

    refreshStudentTable();
    m_contentStack->addWidget(page); // 1
}

void AdminDashboard::refreshStudentTable() {
    if (!m_studentTable) return;
    auto& students = DataStore::instance().getStudents();
    m_studentTable->setRowCount(students.size());
    for (int i = 0; i < students.size(); ++i) {
        const Student& s = students[i];
        m_studentTable->setRowHeight(i, 48);
        m_studentTable->setItem(i,0,new QTableWidgetItem(s.getId()));
        m_studentTable->setItem(i,1,new QTableWidgetItem(s.getName()));
        m_studentTable->setItem(i,2,new QTableWidgetItem(s.getDepartment()));
        m_studentTable->setItem(i,3,new QTableWidgetItem(s.getSession()));
        m_studentTable->setItem(i,4,new QTableWidgetItem(s.getPhone()));
        m_studentTable->setItem(i,5,new QTableWidgetItem(s.getRoomNumber()));

        auto* aw = new QWidget;
        auto* al = new QHBoxLayout(aw);
        al->setContentsMargins(6,6,6,6); al->setSpacing(6);
        auto* editBtn = makeActionBtn("Edit","secondaryBtn",aw); editBtn->setFixedWidth(60);
        auto* delBtn  = makeActionBtn("Delete","dangerBtn",aw);  delBtn->setFixedWidth(66);
        al->addWidget(editBtn); al->addWidget(delBtn);
        m_studentTable->setCellWidget(i,6,aw);

        const QString sid = s.getId();
        connect(editBtn, &QPushButton::clicked, this, [this, sid](){
            Student* st = DataStore::instance().findStudentById(sid);
            if (!st) return;
            auto* dlg = new QDialog(this);
            dlg->setWindowTitle("Edit Student");
            dlg->setFixedWidth(420);
            dlg->setStyleSheet("QDialog{background:#FFFFFF;}");
            auto* form = new QFormLayout(dlg);
            form->setContentsMargins(24,20,24,20); form->setSpacing(12);

            auto makeEdit = [&](const QString& val) {
                auto* e = new QLineEdit(val,dlg); e->setFixedHeight(38); return e;
            };
            auto* fName  = makeEdit(st->getName());
            auto* fEmail = makeEdit(st->getEmail());
            auto* fDept  = makeEdit(st->getDepartment());
            auto* fSess  = makeEdit(st->getSession());
            auto* fPhone = makeEdit(st->getPhone());
            auto* fRoom  = makeEdit(st->getRoomNumber());
            auto* fGuard = makeEdit(st->getGuardianName());
            auto* fGPh   = makeEdit(st->getGuardianPhone());

            form->addRow(makeFieldLabel("Name",dlg),fName);
            form->addRow(makeFieldLabel("Email",dlg),fEmail);
            form->addRow(makeFieldLabel("Department",dlg),fDept);
            form->addRow(makeFieldLabel("Session",dlg),fSess);
            form->addRow(makeFieldLabel("Phone",dlg),fPhone);
            form->addRow(makeFieldLabel("Room",dlg),fRoom);
            form->addRow(makeFieldLabel("Guardian Name",dlg),fGuard);
            form->addRow(makeFieldLabel("Guardian Phone",dlg),fGPh);

            auto* btns = new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel,dlg);
            btns->button(QDialogButtonBox::Save)->setStyleSheet("background:#7C8CF8;color:white;border-radius:6px;padding:8px 20px;");
            form->addRow(btns);

            connect(btns,&QDialogButtonBox::accepted,dlg,[=](){
                st->setName(fName->text().trimmed());
                st->setEmail(fEmail->text().trimmed());
                st->setDepartment(fDept->text().trimmed());
                st->setSession(fSess->text().trimmed());
                st->setPhone(fPhone->text().trimmed());
                st->setRoomNumber(fRoom->text().trimmed());
                st->setGuardianName(fGuard->text().trimmed());
                st->setGuardianPhone(fGPh->text().trimmed());
                dlg->accept();
                refreshStudentTable();
            });
            connect(btns,&QDialogButtonBox::rejected,dlg,&QDialog::reject);
            dlg->exec();
        });

        connect(delBtn, &QPushButton::clicked, this, [this, sid](){
            auto ans = QMessageBox::question(this,"Delete Student",
                "Remove this student?",QMessageBox::Yes|QMessageBox::No);
            if (ans == QMessageBox::Yes) {
                DataStore::instance().removeStudent(sid);
                refreshStudentTable();
                refreshOverviewCards();
            }
        });
    }
}

// ── ROOMS ─────────────────────────────────────────────────────────────────────
void AdminDashboard::buildRoomPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28,24,28,24); layout->setSpacing(16);

    auto* toolbar = new QHBoxLayout;
    auto* sLabel = new QLabel("Room Management",page); sLabel->setObjectName("sectionLabel");
    auto* addBtn = new QPushButton("+ Add Room",page); addBtn->setFixedHeight(36); addBtn->setCursor(Qt::PointingHandCursor);
    toolbar->addWidget(sLabel); toolbar->addStretch(); toolbar->addWidget(addBtn);
    layout->addLayout(toolbar);

    m_roomTable = new QTableWidget(page);
    m_roomTable->setColumnCount(6);
    m_roomTable->setHorizontalHeaderLabels({"Room No.","Type","Capacity","Occupied","Available","Actions"});
    m_roomTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_roomTable->horizontalHeader()->setSectionResizeMode(5,QHeaderView::Fixed);
    m_roomTable->setColumnWidth(5,120);
    m_roomTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_roomTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_roomTable->verticalHeader()->hide();
    m_roomTable->setShowGrid(false);
    layout->addWidget(m_roomTable,1);

    connect(addBtn,&QPushButton::clicked,this,[this](){
        auto* dlg = new QDialog(this);
        dlg->setWindowTitle("Add Room"); dlg->setFixedWidth(360);
        dlg->setStyleSheet("QDialog{background:#FFFFFF;}");
        auto* form = new QFormLayout(dlg);
        form->setContentsMargins(24,20,24,20); form->setSpacing(12);

        auto* fNum  = new QLineEdit(dlg); fNum->setPlaceholderText("e.g. 301"); fNum->setFixedHeight(38);
        auto* fType = new QComboBox(dlg); fType->addItems({"Single","Double","Triple","Quad"});
        auto* fCap  = new QLineEdit(dlg); fCap->setPlaceholderText("Capacity"); fCap->setFixedHeight(38);

        form->addRow(makeFieldLabel("Room Number",dlg),fNum);
        form->addRow(makeFieldLabel("Type",dlg),fType);
        form->addRow(makeFieldLabel("Capacity",dlg),fCap);

        auto* btns = new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel,dlg);
        btns->button(QDialogButtonBox::Save)->setStyleSheet("background:#7C8CF8;color:white;border-radius:6px;padding:8px 20px;");
        form->addRow(btns);

        connect(btns,&QDialogButtonBox::accepted,dlg,[=](){
            if (fNum->text().isEmpty()) return;
            static const QMap<QString,RoomType> tm={{"Single",RoomType::Single},{"Double",RoomType::Double},{"Triple",RoomType::Triple},{"Quad",RoomType::Quad}};
            DataStore::instance().addRoom(Room(fNum->text().trimmed(),tm.value(fType->currentText(),RoomType::Single),fCap->text().toInt()));
            dlg->accept(); refreshRoomTable(); refreshOverviewCards();
        });
        connect(btns,&QDialogButtonBox::rejected,dlg,&QDialog::reject);
        dlg->exec();
    });

    refreshRoomTable();
    m_contentStack->addWidget(page); // 2
}

void AdminDashboard::refreshRoomTable() {
    if (!m_roomTable) return;
    auto& rooms = DataStore::instance().getRooms();
    m_roomTable->setRowCount(rooms.size());
    for (int i = 0; i < rooms.size(); ++i) {
        const Room& r = rooms[i];
        m_roomTable->setRowHeight(i,48);
        m_roomTable->setItem(i,0,new QTableWidgetItem(r.getRoomNumber()));
        m_roomTable->setItem(i,1,new QTableWidgetItem(r.getRoomTypeString()));
        m_roomTable->setItem(i,2,new QTableWidgetItem(QString::number(r.getCapacity())));
        m_roomTable->setItem(i,3,new QTableWidgetItem(QString::number(r.getOccupiedSeats())));
        m_roomTable->setItem(i,4,new QTableWidgetItem(QString::number(r.getAvailableSeats())));

        auto* aw = new QWidget; auto* al = new QHBoxLayout(aw);
        al->setContentsMargins(6,6,6,6);
        auto* delBtn = makeActionBtn("Delete","dangerBtn",aw); delBtn->setFixedWidth(66);
        al->addWidget(delBtn);
        m_roomTable->setCellWidget(i,5,aw);

        const QString rnum = r.getRoomNumber();
        connect(delBtn,&QPushButton::clicked,this,[this,rnum](){
            auto ans = QMessageBox::question(this,"Delete Room","Delete room "+rnum+"?",QMessageBox::Yes|QMessageBox::No);
            if (ans==QMessageBox::Yes){ DataStore::instance().removeRoom(rnum); refreshRoomTable(); refreshOverviewCards(); }
        });
    }
}

// ── FEES ──────────────────────────────────────────────────────────────────────
void AdminDashboard::buildFeePage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28,24,28,24); layout->setSpacing(16);

    auto* toolbar = new QHBoxLayout;
    auto* sLabel = new QLabel("Fee Management",page); sLabel->setObjectName("sectionLabel");
    auto* addBtn = new QPushButton("+ Add Fee Record",page); addBtn->setFixedHeight(36); addBtn->setCursor(Qt::PointingHandCursor);
    toolbar->addWidget(sLabel); toolbar->addStretch(); toolbar->addWidget(addBtn);
    layout->addLayout(toolbar);

    m_feeTable = new QTableWidget(page);
    m_feeTable->setColumnCount(5);
    m_feeTable->setHorizontalHeaderLabels({"Fee ID","Student Name","Amount (BDT)","Due Date","Status"});
    m_feeTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_feeTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_feeTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_feeTable->verticalHeader()->hide();
    m_feeTable->setShowGrid(false);
    layout->addWidget(m_feeTable,1);

    connect(addBtn,&QPushButton::clicked,this,[this](){
        auto* dlg = new QDialog(this);
        dlg->setWindowTitle("Add Fee Record"); dlg->setFixedWidth(380);
        dlg->setStyleSheet("QDialog{background:#FFFFFF;}");
        auto* form = new QFormLayout(dlg);
        form->setContentsMargins(24,20,24,20); form->setSpacing(12);

        auto* fSid   = new QLineEdit(dlg); fSid->setPlaceholderText("Student ID");    fSid->setFixedHeight(38);
        auto* fSname = new QLineEdit(dlg); fSname->setPlaceholderText("Student Name");fSname->setFixedHeight(38);
        auto* fAmt   = new QLineEdit(dlg); fAmt->setPlaceholderText("Amount (BDT)");  fAmt->setFixedHeight(38);
        auto* fDate  = new QDateEdit(QDate::currentDate().addMonths(1),dlg); fDate->setCalendarPopup(true); fDate->setFixedHeight(38);
        auto* fStat  = new QComboBox(dlg); fStat->addItems({"Pending","Paid","Overdue"});

        form->addRow(makeFieldLabel("Student ID",dlg),fSid);
        form->addRow(makeFieldLabel("Student Name",dlg),fSname);
        form->addRow(makeFieldLabel("Amount",dlg),fAmt);
        form->addRow(makeFieldLabel("Due Date",dlg),fDate);
        form->addRow(makeFieldLabel("Status",dlg),fStat);

        auto* btns = new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel,dlg);
        btns->button(QDialogButtonBox::Save)->setStyleSheet("background:#7C8CF8;color:white;border-radius:6px;padding:8px 20px;");
        form->addRow(btns);

        connect(btns,&QDialogButtonBox::accepted,dlg,[=](){
            static const QMap<QString,FeeStatus> sm={{"Pending",FeeStatus::Pending},{"Paid",FeeStatus::Paid},{"Overdue",FeeStatus::Overdue}};
            auto& ds=DataStore::instance();
            ds.addFee(Fee(ds.generateFeeId(),fSid->text().trimmed(),fSname->text().trimmed(),
                          fAmt->text().toDouble(),fDate->date(),sm.value(fStat->currentText(),FeeStatus::Pending)));
            dlg->accept(); refreshFeeTable();
        });
        connect(btns,&QDialogButtonBox::rejected,dlg,&QDialog::reject);
        dlg->exec();
    });

    refreshFeeTable();
    m_contentStack->addWidget(page); // 3
}

void AdminDashboard::refreshFeeTable() {
    if (!m_feeTable) return;
    auto& fees = DataStore::instance().getFees();
    m_feeTable->setRowCount(fees.size());
    for (int i = 0; i < fees.size(); ++i) {
        Fee f = fees[i]; f.checkAndUpdateOverdue();
        m_feeTable->setRowHeight(i,48);
        m_feeTable->setItem(i,0,new QTableWidgetItem(f.getFeeId()));
        m_feeTable->setItem(i,1,new QTableWidgetItem(f.getStudentName()));
        m_feeTable->setItem(i,2,new QTableWidgetItem(QString::number(f.getAmount(),'f',0)));
        m_feeTable->setItem(i,3,new QTableWidgetItem(f.getDueDate().toString("MMM d, yyyy")));
        auto* si = new QTableWidgetItem(f.getStatusString());
        if (f.getStatus()==FeeStatus::Paid) si->setBackground(QColor("#DCFCE7"));
        else if (f.getStatus()==FeeStatus::Overdue) si->setBackground(QColor("#FEE2E2"));
        else si->setBackground(QColor("#FEF9C3"));
        m_feeTable->setItem(i,4,si);
    }
}

// ── COMPLAINTS ────────────────────────────────────────────────────────────────
void AdminDashboard::buildComplaintPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28,24,28,24); layout->setSpacing(16);

    auto* sLabel = new QLabel("Complaint Management",page); sLabel->setObjectName("sectionLabel");
    layout->addWidget(sLabel);

    m_complaintTable = new QTableWidget(page);
    m_complaintTable->setColumnCount(6);
    m_complaintTable->setHorizontalHeaderLabels({"ID","Student","Title","Date","Status","Actions"});
    m_complaintTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_complaintTable->horizontalHeader()->setSectionResizeMode(5,QHeaderView::Fixed);
    m_complaintTable->setColumnWidth(5,210);
    m_complaintTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_complaintTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_complaintTable->verticalHeader()->hide();
    m_complaintTable->setShowGrid(false);
    layout->addWidget(m_complaintTable,1);

    refreshComplaintTable();
    m_contentStack->addWidget(page); // 4
}

void AdminDashboard::refreshComplaintTable() {
    if (!m_complaintTable) return;
    auto& complaints = DataStore::instance().getComplaints();
    m_complaintTable->setRowCount(complaints.size());
    for (int i = 0; i < complaints.size(); ++i) {
        const Complaint& c = complaints[i];
        m_complaintTable->setRowHeight(i,48);
        m_complaintTable->setItem(i,0,new QTableWidgetItem(c.getComplaintId()));
        m_complaintTable->setItem(i,1,new QTableWidgetItem(c.getStudentName()));
        m_complaintTable->setItem(i,2,new QTableWidgetItem(c.getTitle()));
        m_complaintTable->setItem(i,3,new QTableWidgetItem(c.getDate().toString("MMM d, yyyy")));
        auto* si = new QTableWidgetItem(c.getStatusString());
        if (c.getStatus()==ComplaintStatus::Resolved) si->setBackground(QColor("#DCFCE7"));
        else if (c.getStatus()==ComplaintStatus::InProgress) si->setBackground(QColor("#FEF9C3"));
        else si->setBackground(QColor("#FEE2E2"));
        m_complaintTable->setItem(i,4,si);

        auto* aw = new QWidget; auto* al = new QHBoxLayout(aw);
        al->setContentsMargins(4,4,4,4); al->setSpacing(4);
        auto* pBtn = makeActionBtn("In Progress","secondaryBtn",aw); pBtn->setFixedWidth(84);
        auto* rBtn = makeActionBtn("Resolve","successBtn",aw);       rBtn->setFixedWidth(64);
        auto* dBtn = makeActionBtn("Delete","dangerBtn",aw);         dBtn->setFixedWidth(58);
        al->addWidget(pBtn); al->addWidget(rBtn); al->addWidget(dBtn);
        m_complaintTable->setCellWidget(i,5,aw);

        const QString cid = c.getComplaintId();
        connect(pBtn,&QPushButton::clicked,this,[this,cid](){
            Complaint* cc=DataStore::instance().findComplaintById(cid);
            if(cc){cc->setStatus(ComplaintStatus::InProgress);refreshComplaintTable();refreshOverviewCards();}
        });
        connect(rBtn,&QPushButton::clicked,this,[this,cid](){
            Complaint* cc=DataStore::instance().findComplaintById(cid);
            if(cc){cc->setStatus(ComplaintStatus::Resolved);refreshComplaintTable();refreshOverviewCards();}
        });
        connect(dBtn,&QPushButton::clicked,this,[this,cid](){
            auto ans=QMessageBox::question(this,"Delete","Remove complaint?",QMessageBox::Yes|QMessageBox::No);
            if(ans==QMessageBox::Yes){DataStore::instance().removeComplaint(cid);refreshComplaintTable();refreshOverviewCards();}
        });
    }
}

// ── NOTICES ───────────────────────────────────────────────────────────────────
void AdminDashboard::buildNoticePage() {
    auto* wrapper = new QWidget;
    auto* wLayout = new QVBoxLayout(wrapper);
    wLayout->setContentsMargins(0,0,0,0); wLayout->setSpacing(0);

    auto* toolbarWidget = new QWidget(wrapper);
    auto* toolbar = new QHBoxLayout(toolbarWidget);
    toolbar->setContentsMargins(28,24,28,12);
    auto* sLabel = new QLabel("Notice Board",toolbarWidget); sLabel->setObjectName("sectionLabel");
    auto* addBtn = new QPushButton("+ Post Notice",toolbarWidget); addBtn->setFixedHeight(36); addBtn->setCursor(Qt::PointingHandCursor);
    toolbar->addWidget(sLabel); toolbar->addStretch(); toolbar->addWidget(addBtn);

    auto* scroll = new QScrollArea(wrapper);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet("QScrollArea{background:#F8FAFC;}");

    m_noticePanel = new QWidget;
    m_noticePanel->setStyleSheet("background:#F8FAFC;");
    scroll->setWidget(m_noticePanel);

    wLayout->addWidget(toolbarWidget);
    wLayout->addWidget(scroll,1);

    connect(addBtn,&QPushButton::clicked,this,[this](){
        auto* dlg = new QDialog(this);
        dlg->setWindowTitle("Post Notice"); dlg->setFixedWidth(440);
        dlg->setStyleSheet("QDialog{background:#FFFFFF;}");
        auto* form = new QFormLayout(dlg);
        form->setContentsMargins(24,20,24,20); form->setSpacing(12);

        auto* fTitle = new QLineEdit(dlg); fTitle->setPlaceholderText("Notice Title"); fTitle->setFixedHeight(38);
        auto* fDesc  = new QTextEdit(dlg); fDesc->setPlaceholderText("Notice content..."); fDesc->setFixedHeight(100);

        form->addRow(makeFieldLabel("Title",dlg),fTitle);
        form->addRow(makeFieldLabel("Description",dlg),fDesc);

        auto* btns = new QDialogButtonBox(QDialogButtonBox::Save|QDialogButtonBox::Cancel,dlg);
        btns->button(QDialogButtonBox::Save)->setStyleSheet("background:#7C8CF8;color:white;border-radius:6px;padding:8px 20px;");
        form->addRow(btns);

        connect(btns,&QDialogButtonBox::accepted,dlg,[=](){
            if(fTitle->text().isEmpty()) return;
            auto& ds=DataStore::instance();
            ds.addNotice(Notice(ds.generateNoticeId(),fTitle->text().trimmed(),fDesc->toPlainText().trimmed()));
            dlg->accept(); refreshNoticePanel(); refreshOverviewCards();
        });
        connect(btns,&QDialogButtonBox::rejected,dlg,&QDialog::reject);
        dlg->exec();
    });

    refreshNoticePanel();
    m_contentStack->addWidget(wrapper); // 5
}

void AdminDashboard::refreshNoticePanel() {
    if (!m_noticePanel) return;
    QLayout* old = m_noticePanel->layout();
    if (old) { QLayoutItem* item; while((item=old->takeAt(0))!=nullptr){if(item->widget())delete item->widget();delete item;} delete old; }

    auto* layout = new QVBoxLayout(m_noticePanel);
    layout->setContentsMargins(28,12,28,24); layout->setSpacing(12);

    auto& notices = DataStore::instance().getNotices();
    if (notices.isEmpty()) {
        auto* lbl = new QLabel("No notices posted yet.",m_noticePanel);
        lbl->setStyleSheet("color:#94A3B8;font-size:13px;"); lbl->setAlignment(Qt::AlignCenter);
        layout->addWidget(lbl);
    }
    for (const auto& n : notices) {
        auto* card = new QFrame(m_noticePanel); card->setObjectName("card");
        auto* cl = new QVBoxLayout(card); cl->setContentsMargins(20,16,20,16); cl->setSpacing(8);

        auto* row = new QHBoxLayout;
        auto* tl = new QLabel(n.getTitle(),card); tl->setStyleSheet("font-size:14px;font-weight:700;color:#1E293B;");
        auto* dl = new QLabel(n.getPublishDate().toString("MMMM d, yyyy"),card); dl->setStyleSheet("font-size:11px;color:#94A3B8;");
        auto* db = makeActionBtn("Delete","dangerBtn",card); db->setFixedSize(66,28);
        row->addWidget(tl); row->addStretch(); row->addWidget(dl); row->addSpacing(12); row->addWidget(db);

        auto* desc = new QLabel(n.getDescription(),card);
        desc->setStyleSheet("font-size:13px;color:#64748B;"); desc->setWordWrap(true);

        cl->addLayout(row); cl->addWidget(desc);
        layout->addWidget(card);

        const QString nid = n.getNoticeId();
        connect(db,&QPushButton::clicked,this,[this,nid](){
            auto ans=QMessageBox::question(this,"Delete Notice","Remove notice?",QMessageBox::Yes|QMessageBox::No);
            if(ans==QMessageBox::Yes){DataStore::instance().removeNotice(nid);refreshNoticePanel();refreshOverviewCards();}
        });
    }
    layout->addStretch();
}

// ── PROFILE ───────────────────────────────────────────────────────────────────
void AdminDashboard::buildProfilePage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28,24,28,24); layout->setSpacing(20);

    auto* sLabel = new QLabel("Admin Profile",page); sLabel->setObjectName("sectionLabel");
    layout->addWidget(sLabel);

    auto* card = new QFrame(page); card->setObjectName("card");
    auto* cl = new QVBoxLayout(card); cl->setContentsMargins(28,24,28,24); cl->setSpacing(14);

    User* u = DataStore::instance().getCurrentUser();

    auto addRow = [&](const QString& lbl, const QString& val){
        auto* row = new QHBoxLayout;
        auto* l = new QLabel(lbl,card); l->setFixedWidth(160);
        l->setStyleSheet("font-size:11px;color:#94A3B8;font-weight:600;letter-spacing:0.5px;");
        auto* v = new QLabel(val.isEmpty()?"—":val,card);
        v->setStyleSheet("font-size:13px;color:#1E293B;");
        row->addWidget(l); row->addWidget(v); row->addStretch();
        cl->addLayout(row);
    };

    addRow("NAME",  u ? u->getName()  : "");
    addRow("EMAIL", u ? u->getEmail() : "");
    addRow("ROLE",  u ? u->getRoleString() : "Admin");
    if (u && u->getRole()==UserRole::Admin)
        addRow("DESIGNATION", static_cast<Admin*>(u)->getDesignation());

    layout->addWidget(card);
    layout->addStretch();
    m_contentStack->addWidget(page); // 6
}
