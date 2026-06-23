#include "Complaint.h"

Complaint::Complaint()
    : m_complaintId(""), m_studentId(""), m_studentName(""),
      m_title(""), m_description(""),
      m_date(QDate::currentDate()), m_status(ComplaintStatus::Pending)
{}

Complaint::Complaint(const QString& complaintId, const QString& studentId,
                     const QString& studentName, const QString& title,
                     const QString& description)
    : m_complaintId(complaintId), m_studentId(studentId),
      m_studentName(studentName), m_title(title),
      m_description(description),
      m_date(QDate::currentDate()), m_status(ComplaintStatus::Pending)
{}

QString Complaint::getStatusString() const {
    switch (m_status) {
        case ComplaintStatus::Pending:    return "Pending";
        case ComplaintStatus::InProgress: return "In Progress";
        case ComplaintStatus::Resolved:   return "Resolved";
    }
    return "Unknown";
}
