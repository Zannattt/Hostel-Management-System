#pragma once
#include "User.h"

class Admin : public User {
public:
    Admin();
    Admin(const QString& id, const QString& name,
          const QString& email, const QString& password,
          const QString& designation);

    QString getDesignation() const { return m_designation; }
    void setDesignation(const QString& d) { m_designation = d; }

    QString getRoleString() const override { return "Admin"; }

private:
    QString m_designation;
};
