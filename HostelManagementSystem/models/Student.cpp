#include "Student.h"

Student::Student()
    : User()
{}

Student::Student(const QString& id, const QString& name,
                 const QString& email, const QString& password,
                 const QString& department, const QString& session,
                 const QString& phone, const QString& roomNumber,
                 const QString& guardianName, const QString& guardianPhone)
    : User(id, name, email, password, UserRole::Student),
      m_department(department), m_session(session),
      m_phone(phone), m_roomNumber(roomNumber),
      m_guardianName(guardianName), m_guardianPhone(guardianPhone)
{}
