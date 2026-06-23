#include "Notice.h"

Notice::Notice()
    : m_noticeId(""), m_title(""), m_description(""),
      m_publishDate(QDate::currentDate())
{}

Notice::Notice(const QString& noticeId, const QString& title,
               const QString& description)
    : m_noticeId(noticeId), m_title(title), m_description(description),
      m_publishDate(QDate::currentDate())
{}
