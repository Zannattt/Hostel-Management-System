#include "Admin.h"

Admin::Admin() : User() {}

Admin::Admin(const QString& id, const QString& name,
             const QString& email, const QString& password,
             const QString& designation)
    : User(id, name, email, password, UserRole::Admin),
      m_designation(designation)
{}
