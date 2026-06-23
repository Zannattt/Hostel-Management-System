#pragma once
#include <QString>

enum class UserRole { Student, Admin };

class User {
public:
    User();
    User(const QString& id, const QString& name,
         const QString& email, const QString& password,
         UserRole role);
    virtual ~User() = default;

    // Getters
    QString getId()       const { return m_id; }
    QString getName()     const { return m_name; }
    QString getEmail()    const { return m_email; }
    QString getPassword() const { return m_password; }
    UserRole getRole()    const { return m_role; }

    // Setters
    void setName(const QString& name)         { m_name = name; }
    void setEmail(const QString& email)       { m_email = email; }
    void setPassword(const QString& password) { m_password = password; }

    virtual QString getRoleString() const;

protected:
    QString  m_id;
    QString  m_name;
    QString  m_email;
    QString  m_password;
    UserRole m_role;
};
