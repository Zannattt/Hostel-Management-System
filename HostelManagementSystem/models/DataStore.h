#pragma once
#include <QVector>
#include <QList>
#include <QString>
#include "Student.h"
#include "Admin.h"
#include "Room.h"
#include "Fee.h"
#include "Complaint.h"
#include "Notice.h"

class DataStore {
public:
    static DataStore& instance();

    // Current session user
    void  setCurrentUser(User* user)       { m_currentUser = user; }
    User* getCurrentUser()                 { return m_currentUser; }
    void  clearCurrentUser()               { m_currentUser = nullptr; }

    // ---- Students ----
    QVector<Student>& getStudents()        { return m_students; }
    void addStudent(const Student& s)      { m_students.append(s); }
    bool removeStudent(const QString& id);
    Student* findStudentById(const QString& id);
    Student* findStudentByEmail(const QString& email);

    // ---- Admins ----
    QVector<Admin>& getAdmins()            { return m_admins; }
    void addAdmin(const Admin& a)          { m_admins.append(a); }
    Admin* findAdminByEmail(const QString& email);

    // ---- Rooms ----
    QVector<Room>& getRooms()              { return m_rooms; }
    void addRoom(const Room& r)            { m_rooms.append(r); }
    bool removeRoom(const QString& roomNumber);
    Room* findRoomByNumber(const QString& number);
    int   getAvailableRoomsCount()         const;
    int   getOccupiedRoomsCount()          const;

    // ---- Fees ----
    QVector<Fee>& getFees()                { return m_fees; }
    void addFee(const Fee& f)              { m_fees.append(f); }
    bool removeFee(const QString& feeId);
    Fee* findFeeById(const QString& id);
    QVector<Fee> getFeesForStudent(const QString& studentId) const;

    // ---- Complaints ----
    QVector<Complaint>& getComplaints()    { return m_complaints; }
    void addComplaint(const Complaint& c)  { m_complaints.append(c); }
    bool removeComplaint(const QString& id);
    Complaint* findComplaintById(const QString& id);
    QVector<Complaint> getComplaintsForStudent(const QString& studentId) const;
    int getPendingComplaintsCount()        const;

    // ---- Notices ----
    QVector<Notice>& getNotices()          { return m_notices; }
    void addNotice(const Notice& n)        { m_notices.append(n); }
    bool removeNotice(const QString& id);
    Notice* findNoticeById(const QString& id);

    // ---- ID generation ----
    QString generateStudentId();
    QString generateRoomId();
    QString generateFeeId();
    QString generateComplaintId();
    QString generateNoticeId();
    QString generateAdminId();

private:
    DataStore();
    DataStore(const DataStore&) = delete;
    DataStore& operator=(const DataStore&) = delete;

    void seedSampleData();

    User*             m_currentUser = nullptr;
    QVector<Student>  m_students;
    QVector<Admin>    m_admins;
    QVector<Room>     m_rooms;
    QVector<Fee>      m_fees;
    QVector<Complaint> m_complaints;
    QVector<Notice>   m_notices;

    int m_studentCounter  = 0;
    int m_feeCounter      = 0;
    int m_complaintCounter= 0;
    int m_noticeCounter   = 0;
    int m_adminCounter    = 0;
};
