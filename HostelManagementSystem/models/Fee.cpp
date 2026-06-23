#include "Fee.h"

Fee::Fee()
    : m_feeId(""), m_studentId(""), m_studentName(""),
      m_amount(0.0), m_dueDate(QDate::currentDate()), m_status(FeeStatus::Pending)
{}

Fee::Fee(const QString& feeId, const QString& studentId,
         const QString& studentName, double amount,
         const QDate& dueDate, FeeStatus status)
    : m_feeId(feeId), m_studentId(studentId), m_studentName(studentName),
      m_amount(amount), m_dueDate(dueDate), m_status(status)
{}

QString Fee::getStatusString() const {
    switch (m_status) {
        case FeeStatus::Paid:    return "Paid";
        case FeeStatus::Pending: return "Pending";
        case FeeStatus::Overdue: return "Overdue";
    }
    return "Unknown";
}

void Fee::checkAndUpdateOverdue() {
    if (m_status == FeeStatus::Pending && m_dueDate < QDate::currentDate()) {
        m_status = FeeStatus::Overdue;
    }
}
