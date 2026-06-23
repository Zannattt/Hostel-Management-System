#pragma once
#include "User.h"

class Student : public User {
public:
    Student();
    Student(const QString& id, const QString& name,
            const QString& email, const QString& password,
            const QString& department, const QString& session,
            const QString& phone, const QString& roomNumber,
            const QString& guardianName, const QString& guardianPhone);

    // Getters
    QString getDepartment()    const { return m_department; }
    QString getSession()       const { return m_session; }
    QString getPhone()         const { return m_phone; }
    QString getRoomNumber()    const { return m_roomNumber; }
    QString getGuardianName()  const { return m_guardianName; }
    QString getGuardianPhone() const { return m_guardianPhone; }

    // Setters
    void setDepartment(const QString& d)   { m_department = d; }
    void setSession(const QString& s)      { m_session = s; }
    void setPhone(const QString& p)        { m_phone = p; }
    void setRoomNumber(const QString& r)   { m_roomNumber = r; }
    void setGuardianName(const QString& g) { m_guardianName = g; }
    void setGuardianPhone(const QString& g){ m_guardianPhone = g; }

    QString getRoleString() const override { return "Student"; }

private:
    QString m_department;
    QString m_session;
    QString m_phone;
    QString m_roomNumber;
    QString m_guardianName;
    QString m_guardianPhone;
};
