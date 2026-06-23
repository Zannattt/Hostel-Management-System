#pragma once
#include <QWidget>
#include <QString>

class UserAvatarWidget : public QWidget {
    Q_OBJECT
public:
    explicit UserAvatarWidget(const QString& name, int size = 36, QWidget* parent = nullptr);
    void setName(const QString& name);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString m_initials;
    int     m_size;
    QString m_bgColor;

    QString extractInitials(const QString& name);
    QString colorForName(const QString& name);
};
