#include "User.h"

User::User()
    : m_id(""), m_name(""), m_email(""), m_password(""), m_role(UserRole::Student)
{}

User::User(const QString& id, const QString& name,
           const QString& email, const QString& password,
           UserRole role)
    : m_id(id), m_name(name), m_email(email),
      m_password(password), m_role(role)
{}

QString User::getRoleString() const {
    return (m_role == UserRole::Admin) ? "Admin" : "Student";
}
