#pragma once
#include <QString>
#include <QDate>

enum class ComplaintStatus { Pending, InProgress, Resolved };

class Complaint {
public:
    Complaint();
    Complaint(const QString& complaintId, const QString& studentId,
              const QString& studentName, const QString& title,
              const QString& description);

    QString getComplaintId()  const { return m_complaintId; }
    QString getStudentId()    const { return m_studentId; }
    QString getStudentName()  const { return m_studentName; }
    QString getTitle()        const { return m_title; }
    QString getDescription()  const { return m_description; }
    QDate   getDate()         const { return m_date; }
    ComplaintStatus getStatus() const { return m_status; }

    void setTitle(const QString& t)       { m_title = t; }
    void setDescription(const QString& d) { m_description = d; }
    void setStatus(ComplaintStatus s)     { m_status = s; }

    QString getStatusString() const;

private:
    QString         m_complaintId;
    QString         m_studentId;
    QString         m_studentName;
    QString         m_title;
    QString         m_description;
    QDate           m_date;
    ComplaintStatus m_status;
};
