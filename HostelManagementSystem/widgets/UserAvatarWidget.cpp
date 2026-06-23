#include "UserAvatarWidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QFontMetrics>

UserAvatarWidget::UserAvatarWidget(const QString& name, int size, QWidget* parent)
    : QWidget(parent), m_size(size)
{
    setFixedSize(size, size);
    setName(name);
}

void UserAvatarWidget::setName(const QString& name) {
    m_initials = extractInitials(name);
    m_bgColor  = colorForName(name);
    update();
}

void UserAvatarWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // Circle background
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(m_bgColor));
    p.drawEllipse(0, 0, m_size, m_size);

    // Initials text
    p.setPen(Qt::white);
    QFont font = p.font();
    font.setPixelSize(m_size / 3);
    font.setWeight(QFont::DemiBold);
    p.setFont(font);
    p.drawText(QRect(0, 0, m_size, m_size), Qt::AlignCenter, m_initials);
}

QString UserAvatarWidget::extractInitials(const QString& name) {
    if (name.isEmpty()) return "?";
    QStringList parts = name.split(' ', Qt::SkipEmptyParts);
    if (parts.size() >= 2)
        return QString(parts[0][0]).toUpper() + QString(parts[1][0]).toUpper();
    return QString(name[0]).toUpper();
}

QString UserAvatarWidget::colorForName(const QString& name) {
    static const QStringList colors = {
        "#7C8CF8","#A78BFA","#34D399","#60A5FA",
        "#F472B6","#FBBF24","#FB923C","#38BDF8"
    };
    if (name.isEmpty()) return colors[0];
    int idx = 0;
    for (const QChar& c : name) idx += c.unicode();
    return colors[idx % colors.size()];
}
