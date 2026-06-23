#pragma once
#include <QString>
#include <QDate>

enum class FeeStatus { Paid, Pending, Overdue };

class Fee {
public:
    Fee();
    Fee(const QString& feeId, const QString& studentId,
        const QString& studentName, double amount,
        const QDate& dueDate, FeeStatus status = FeeStatus::Pending);

    QString getFeeId()       const { return m_feeId; }
    QString getStudentId()   const { return m_studentId; }
    QString getStudentName() const { return m_studentName; }
    double  getAmount()      const { return m_amount; }
    QDate   getDueDate()     const { return m_dueDate; }
    FeeStatus getStatus()    const { return m_status; }

    void setStudentName(const QString& n) { m_studentName = n; }
    void setAmount(double a)              { m_amount = a; }
    void setDueDate(const QDate& d)       { m_dueDate = d; }
    void setStatus(FeeStatus s)           { m_status = s; }

    QString getStatusString() const;
    void checkAndUpdateOverdue();

private:
    QString   m_feeId;
    QString   m_studentId;
    QString   m_studentName;
    double    m_amount;
    QDate     m_dueDate;
    FeeStatus m_status;
};
