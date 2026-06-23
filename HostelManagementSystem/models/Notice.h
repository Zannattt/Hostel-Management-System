#pragma once
#include <QString>
#include <QDate>

class Notice {
public:
    Notice();
    Notice(const QString& noticeId, const QString& title,
           const QString& description);

    QString getNoticeId()    const { return m_noticeId; }
    QString getTitle()       const { return m_title; }
    QString getDescription() const { return m_description; }
    QDate   getPublishDate() const { return m_publishDate; }

    void setTitle(const QString& t)       { m_title = t; }
    void setDescription(const QString& d) { m_description = d; }

private:
    QString m_noticeId;
    QString m_title;
    QString m_description;
    QDate   m_publishDate;
};
