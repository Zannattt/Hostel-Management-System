#include "DataStore.h"

DataStore& DataStore::instance() {
    static DataStore inst;
    return inst;
}

DataStore::DataStore() {
    seedSampleData();
}

void DataStore::seedSampleData() {
    // Default admin
    Admin admin("ADM001", "Admin User", "admin@hostel.edu", "admin123", "Warden");
    m_admins.append(admin);
    m_adminCounter = 1;

    // Sample rooms
    m_rooms.append(Room("101", RoomType::Single, 1));
    m_rooms.append(Room("102", RoomType::Double, 2));
    m_rooms.append(Room("103", RoomType::Double, 2));
    m_rooms.append(Room("104", RoomType::Triple, 3));
    m_rooms.append(Room("105", RoomType::Quad,   4));
    m_rooms.append(Room("201", RoomType::Single, 1));
    m_rooms.append(Room("202", RoomType::Double, 2));
    m_rooms.append(Room("203", RoomType::Triple, 3));

    // Sample students
    Student s1("STU001","Aisha Rahman","aisha@iiuc.edu","pass123",
               "CSE","2023-24","01700000001","102","Karim Rahman","01700000010");
    Student s2("STU002","Nadia Islam","nadia@iiuc.edu","pass123",
               "EEE","2022-23","01700000002","102","Arif Islam","01700000011");
    Student s3("STU003","Fatema Begum","fatema@iiuc.edu","pass123",
               "BBA","2023-24","01700000003","104","Salam Begum","01700000012");
    m_students.append(s1);
    m_students.append(s2);
    m_students.append(s3);
    m_studentCounter = 3;

    // Update room occupancy
    if (Room* r = findRoomByNumber("102")) { r->setOccupiedSeats(2); }
    if (Room* r = findRoomByNumber("104")) { r->setOccupiedSeats(1); }

    // Sample fees
    m_fees.append(Fee("FEE001","STU001","Aisha Rahman",5000.0,
                      QDate(2025,12,31), FeeStatus::Paid));
    m_fees.append(Fee("FEE002","STU002","Nadia Islam",5000.0,
                      QDate(2025,12,31), FeeStatus::Pending));
    m_fees.append(Fee("FEE003","STU003","Fatema Begum",5000.0,
                      QDate(2025,6,30), FeeStatus::Overdue));
    m_feeCounter = 3;

    // Sample complaints
    m_complaints.append(Complaint("CMP001","STU001","Aisha Rahman",
                                  "Fan not working","The ceiling fan in room 102 is broken."));
    m_complaints.append(Complaint("CMP002","STU002","Nadia Islam",
                                  "Water supply issue","No water supply in the morning."));
    m_complaintCounter = 2;

    // Sample notices
    m_notices.append(Notice("NOT001","Fee Submission Deadline",
                            "All students must submit their hostel fees by December 31, 2025. Late fees will apply after the deadline."));
    m_notices.append(Notice("NOT002","Hostel Inspection",
                            "A routine inspection will be conducted on November 15. Please keep your rooms tidy."));
    m_notices.append(Notice("NOT003","Internet Maintenance",
                            "Internet services will be temporarily unavailable on Sunday from 2 AM to 6 AM for scheduled maintenance."));
    m_noticeCounter = 3;
}

// ---- Student CRUD ----
bool DataStore::removeStudent(const QString& id) {
    for (int i = 0; i < m_students.size(); ++i) {
        if (m_students[i].getId() == id) {
            m_students.removeAt(i);
            return true;
        }
    }
    return false;
}

Student* DataStore::findStudentById(const QString& id) {
    for (auto& s : m_students)
        if (s.getId() == id) return &s;
    return nullptr;
}

Student* DataStore::findStudentByEmail(const QString& email) {
    for (auto& s : m_students)
        if (s.getEmail() == email) return &s;
    return nullptr;
}

// ---- Admin ----
Admin* DataStore::findAdminByEmail(const QString& email) {
    for (auto& a : m_admins)
        if (a.getEmail() == email) return &a;
    return nullptr;
}

// ---- Room CRUD ----
bool DataStore::removeRoom(const QString& roomNumber) {
    for (int i = 0; i < m_rooms.size(); ++i) {
        if (m_rooms[i].getRoomNumber() == roomNumber) {
            m_rooms.removeAt(i);
            return true;
        }
    }
    return false;
}

Room* DataStore::findRoomByNumber(const QString& number) {
    for (auto& r : m_rooms)
        if (r.getRoomNumber() == number) return &r;
    return nullptr;
}

int DataStore::getAvailableRoomsCount() const {
    int count = 0;
    for (const auto& r : m_rooms)
        if (r.isAvailable()) count++;
    return count;
}

int DataStore::getOccupiedRoomsCount() const {
    int count = 0;
    for (const auto& r : m_rooms)
        if (!r.isAvailable()) count++;
    return count;
}

// ---- Fee CRUD ----
bool DataStore::removeFee(const QString& feeId) {
    for (int i = 0; i < m_fees.size(); ++i) {
        if (m_fees[i].getFeeId() == feeId) {
            m_fees.removeAt(i);
            return true;
        }
    }
    return false;
}

Fee* DataStore::findFeeById(const QString& id) {
    for (auto& f : m_fees)
        if (f.getFeeId() == id) return &f;
    return nullptr;
}

QVector<Fee> DataStore::getFeesForStudent(const QString& studentId) const {
    QVector<Fee> result;
    for (const auto& f : m_fees)
        if (f.getStudentId() == studentId) result.append(f);
    return result;
}

// ---- Complaint CRUD ----
bool DataStore::removeComplaint(const QString& id) {
    for (int i = 0; i < m_complaints.size(); ++i) {
        if (m_complaints[i].getComplaintId() == id) {
            m_complaints.removeAt(i);
            return true;
        }
    }
    return false;
}

Complaint* DataStore::findComplaintById(const QString& id) {
    for (auto& c : m_complaints)
        if (c.getComplaintId() == id) return &c;
    return nullptr;
}

QVector<Complaint> DataStore::getComplaintsForStudent(const QString& studentId) const {
    QVector<Complaint> result;
    for (const auto& c : m_complaints)
        if (c.getStudentId() == studentId) result.append(c);
    return result;
}

int DataStore::getPendingComplaintsCount() const {
    int count = 0;
    for (const auto& c : m_complaints)
        if (c.getStatus() == ComplaintStatus::Pending) count++;
    return count;
}

// ---- Notice CRUD ----
bool DataStore::removeNotice(const QString& id) {
    for (int i = 0; i < m_notices.size(); ++i) {
        if (m_notices[i].getNoticeId() == id) {
            m_notices.removeAt(i);
            return true;
        }
    }
    return false;
}

Notice* DataStore::findNoticeById(const QString& id) {
    for (auto& n : m_notices)
        if (n.getNoticeId() == id) return &n;
    return nullptr;
}

// ---- ID Generation ----
QString DataStore::generateStudentId() {
    return QString("STU%1").arg(++m_studentCounter, 3, 10, QChar('0'));
}

QString DataStore::generateFeeId() {
    return QString("FEE%1").arg(++m_feeCounter, 3, 10, QChar('0'));
}

QString DataStore::generateComplaintId() {
    return QString("CMP%1").arg(++m_complaintCounter, 3, 10, QChar('0'));
}

QString DataStore::generateNoticeId() {
    return QString("NOT%1").arg(++m_noticeCounter, 3, 10, QChar('0'));
}

QString DataStore::generateAdminId() {
    return QString("ADM%1").arg(++m_adminCounter, 3, 10, QChar('0'));
}
