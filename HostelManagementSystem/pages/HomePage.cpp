#include "HomePage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QFrame>
#include <QPainter>
#include <QPainterPath>

// Hero banner widget (drawn with shapes)
class HeroBanner : public QWidget {
public:
    explicit HeroBanner(QWidget* parent = nullptr) : QWidget(parent) {
        setFixedHeight(260);
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        // Background gradient-like fill using layered rects
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#EEF2FF"));
        p.drawRoundedRect(0, 0, width(), height(), 16, 16);

        // Decorative circles
        p.setBrush(QColor("#DDE4FF"));
        p.drawEllipse(width() - 180, -60, 220, 220);
        p.setBrush(QColor("#E0E7FF"));
        p.drawEllipse(width() - 80, height() - 60, 160, 160);
        p.setBrush(QColor("#C7D2FE"));
        p.drawEllipse(-40, height() - 100, 180, 180);

        // Building silhouette (simplified)
        p.setBrush(QColor("#A5B4FC"));
        // Main building
        p.drawRect(width()/2 - 80, 80, 160, 140);
        // Windows
        p.setBrush(QColor("#E0E7FF"));
        for (int col = 0; col < 4; col++)
            for (int row = 0; row < 3; row++)
                p.drawRoundedRect(width()/2 - 68 + col*38, 98 + row*38, 22, 22, 3, 3);
        // Door
        p.setBrush(QColor("#818CF8"));
        p.drawRoundedRect(width()/2 - 16, 186, 32, 34, 3, 3);
        // Roof
        QPainterPath roof;
        roof.moveTo(width()/2 - 100, 80);
        roof.lineTo(width()/2, 30);
        roof.lineTo(width()/2 + 100, 80);
        p.setBrush(QColor("#818CF8"));
        p.drawPath(roof);

        // Left small building
        p.setBrush(QColor("#C4B5FD"));
        p.drawRect(width()/2 - 200, 110, 100, 110);
        p.setBrush(QColor("#EDE9FE"));
        for (int col = 0; col < 2; col++)
            for (int row = 0; row < 2; row++)
                p.drawRoundedRect(width()/2 - 192 + col*42, 124 + row*38, 26, 22, 2, 2);

        // Right small building
        p.setBrush(QColor("#A5B4FC"));
        p.drawRect(width()/2 + 100, 120, 90, 100);
        p.setBrush(QColor("#EEF2FF"));
        for (int col = 0; col < 2; col++)
            for (int row = 0; row < 2; row++)
                p.drawRoundedRect(width()/2 + 108 + col*36, 134 + row*36, 22, 20, 2, 2);

        // Ground line
        p.setBrush(QColor("#818CF8"));
        p.setOpacity(0.3);
        p.drawRect(0, 218, width(), 6);
        p.setOpacity(0.15);
        p.drawRect(0, 224, width(), 36);
        p.setOpacity(1.0);

        // Hostel name on banner
        p.setPen(QColor("#312E81"));
        QFont titleFont;
        titleFont.setPixelSize(28);
        titleFont.setWeight(QFont::Bold);
        p.setFont(titleFont);
        p.drawText(QRect(0, 20, width()/2 - 100, 50), Qt::AlignCenter, "IIUC Women's Hostel");

        QFont subtitleFont;
        subtitleFont.setPixelSize(14);
        p.setFont(subtitleFont);
        p.setPen(QColor("#4338CA"));
        p.drawText(QRect(0, 52, width()/2 - 100, 30), Qt::AlignCenter, "International Islamic University Chittagong");
    }
};

HomePage::HomePage(QWidget* parent) : QWidget(parent) {
    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setStyleSheet("QScrollArea { background: #F8FAFC; }");

    auto* content = new QWidget;
    content->setStyleSheet("background: #F8FAFC;");
    auto* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(scroll);

    auto* mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // ---- Top navigation bar ----
    auto* navBar = new QFrame(content);
    navBar->setFixedHeight(60);
    navBar->setStyleSheet("QFrame { background: #FFFFFF; border-bottom: 1.5px solid #E2E8F0; }");
    auto* navLayout = new QHBoxLayout(navBar);
    navLayout->setContentsMargins(32, 0, 32, 0);

    auto* logoLabel = new QLabel("H", navBar);
    logoLabel->setFixedSize(34, 34);
    logoLabel->setAlignment(Qt::AlignCenter);
    logoLabel->setStyleSheet("background:#7C8CF8;color:white;font-size:17px;font-weight:700;border-radius:10px;");

    auto* brandLabel = new QLabel("HostelMS", navBar);
    brandLabel->setStyleSheet("font-size:15px;font-weight:700;color:#1E293B;");

    auto* loginBtn = new QPushButton("Login", navBar);
    loginBtn->setFixedSize(90, 36);
    loginBtn->setObjectName("secondaryBtn");
    loginBtn->setCursor(Qt::PointingHandCursor);

    auto* signupBtn = new QPushButton("Sign Up", navBar);
    signupBtn->setFixedSize(90, 36);
    signupBtn->setCursor(Qt::PointingHandCursor);

    navLayout->addWidget(logoLabel);
    navLayout->addSpacing(10);
    navLayout->addWidget(brandLabel);
    navLayout->addStretch();
    navLayout->addWidget(loginBtn);
    navLayout->addSpacing(8);
    navLayout->addWidget(signupBtn);

    connect(loginBtn,  &QPushButton::clicked, this, &HomePage::loginClicked);
    connect(signupBtn, &QPushButton::clicked, this, &HomePage::signupClicked);

    mainLayout->addWidget(navBar);

    // ---- Hero section ----
    auto* heroSection = new QWidget(content);
    heroSection->setStyleSheet("background: #F0F4FF;");
    auto* heroLayout = new QVBoxLayout(heroSection);
    heroLayout->setContentsMargins(48, 40, 48, 40);
    heroLayout->setSpacing(20);

    auto* heroBanner = new HeroBanner(heroSection);
    heroLayout->addWidget(heroBanner);

    auto* heroTitle = new QLabel("Welcome to IIUC Women's Hostel", heroSection);
    heroTitle->setStyleSheet("font-size:28px;font-weight:700;color:#1E293B;");
    heroTitle->setAlignment(Qt::AlignCenter);

    auto* heroSubtitle = new QLabel(
        "A safe, comfortable, and well-managed residence\n"
        "for students of International Islamic University Chittagong",
        heroSection);
    heroSubtitle->setStyleSheet("font-size:14px;color:#64748B;line-height:1.6;");
    heroSubtitle->setAlignment(Qt::AlignCenter);

    auto* heroBtnLayout = new QHBoxLayout;
    heroBtnLayout->setSpacing(12);
    heroBtnLayout->setAlignment(Qt::AlignCenter);

    auto* heroLoginBtn  = new QPushButton("  Login to Dashboard", heroSection);
    heroLoginBtn->setFixedSize(200, 44);
    heroLoginBtn->setCursor(Qt::PointingHandCursor);

    auto* heroSignupBtn = new QPushButton("  Register Now", heroSection);
    heroSignupBtn->setObjectName("secondaryBtn");
    heroSignupBtn->setFixedSize(160, 44);
    heroSignupBtn->setCursor(Qt::PointingHandCursor);

    heroBtnLayout->addWidget(heroLoginBtn);
    heroBtnLayout->addWidget(heroSignupBtn);

    connect(heroLoginBtn,  &QPushButton::clicked, this, &HomePage::loginClicked);
    connect(heroSignupBtn, &QPushButton::clicked, this, &HomePage::signupClicked);

    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(heroSubtitle);
    heroLayout->addLayout(heroBtnLayout);
    mainLayout->addWidget(heroSection);

    // ---- Stats strip ----
    auto* statsStrip = new QFrame(content);
    statsStrip->setStyleSheet("background:#7C8CF8;");
    auto* statsLayout = new QHBoxLayout(statsStrip);
    statsLayout->setContentsMargins(40, 20, 40, 20);
    statsLayout->setSpacing(0);

    auto makeStat = [&](const QString& num, const QString& lbl) {
        auto* col = new QVBoxLayout;
        col->setSpacing(4);
        auto* n = new QLabel(num, statsStrip);
        n->setStyleSheet("font-size:24px;font-weight:700;color:#FFFFFF;");
        n->setAlignment(Qt::AlignCenter);
        auto* l = new QLabel(lbl, statsStrip);
        l->setStyleSheet("font-size:12px;color:#C7D2FE;");
        l->setAlignment(Qt::AlignCenter);
        col->addWidget(n);
        col->addWidget(l);
        return col;
    };

    statsLayout->addLayout(makeStat("200+", "Total Capacity"));
    statsLayout->addStretch();
    statsLayout->addLayout(makeStat("8", "Room Types"));
    statsLayout->addStretch();
    statsLayout->addLayout(makeStat("24/7", "Security"));
    statsLayout->addStretch();
    statsLayout->addLayout(makeStat("100%", "WiFi Coverage"));
    mainLayout->addWidget(statsStrip);

    // ---- About section ----
    auto* aboutSection = new QWidget(content);
    aboutSection->setStyleSheet("background:#FFFFFF;");
    auto* aboutLayout = new QVBoxLayout(aboutSection);
    aboutLayout->setContentsMargins(48, 40, 48, 40);
    aboutLayout->setSpacing(24);

    auto* aboutTitle = new QLabel("About Our Hostel", aboutSection);
    aboutTitle->setStyleSheet("font-size:20px;font-weight:700;color:#1E293B;");

    auto* separator = new QFrame(aboutSection);
    separator->setFixedSize(48, 3);
    separator->setStyleSheet("background:#7C8CF8;border-radius:2px;");

    auto* aboutText = new QLabel(
        "IIUC Women's Hostel provides a safe, comfortable, and academically focused residential "
        "environment for female students of International Islamic University Chittagong. Our "
        "hostel is equipped with modern amenities, reliable internet, clean dining facilities, "
        "and a dedicated management team to ensure your stay is pleasant and productive.",
        aboutSection);
    aboutText->setStyleSheet("font-size:13px;color:#64748B;line-height:1.7;");
    aboutText->setWordWrap(true);

    // Feature cards
    auto* featuresLayout = new QHBoxLayout;
    featuresLayout->setSpacing(16);

    auto makeFeature = [&](const QString& icon, const QString& title, const QString& desc) {
        auto* card = new QFrame(aboutSection);
        card->setObjectName("card");
        card->setMinimumHeight(120);
        auto* cl = new QVBoxLayout(card);
        cl->setContentsMargins(18, 16, 18, 16);
        cl->setSpacing(8);
        auto* il = new QLabel(icon, card);
        il->setStyleSheet("font-size:20px;");
        auto* tl = new QLabel(title, card);
        tl->setStyleSheet("font-size:13px;font-weight:600;color:#1E293B;");
        auto* dl = new QLabel(desc, card);
        dl->setStyleSheet("font-size:12px;color:#64748B;");
        dl->setWordWrap(true);
        cl->addWidget(il);
        cl->addWidget(tl);
        cl->addWidget(dl);
        cl->addStretch();
        return card;
    };

    featuresLayout->addWidget(makeFeature("*", "24/7 Security", "Round-the-clock security with controlled entry"));
    featuresLayout->addWidget(makeFeature("*", "High-Speed WiFi", "Campus-wide internet coverage in all rooms"));
    featuresLayout->addWidget(makeFeature("*", "Clean Dining", "Nutritious meals prepared fresh daily"));
    featuresLayout->addWidget(makeFeature("*", "Medical Support", "On-call nurse and first aid facilities"));

    aboutLayout->addWidget(aboutTitle);
    aboutLayout->addWidget(separator);
    aboutLayout->addWidget(aboutText);
    aboutLayout->addLayout(featuresLayout);
    mainLayout->addWidget(aboutSection);

    // ---- Contact section ----
    auto* contactSection = new QWidget(content);
    contactSection->setStyleSheet("background:#F8FAFC;");
    auto* contactLayout = new QVBoxLayout(contactSection);
    contactLayout->setContentsMargins(48, 36, 48, 36);
    contactLayout->setSpacing(16);

    auto* contactTitle = new QLabel("Contact Information", contactSection);
    contactTitle->setStyleSheet("font-size:18px;font-weight:700;color:#1E293B;");

    auto* contactGrid = new QHBoxLayout;
    contactGrid->setSpacing(24);

    auto makeContact = [&](const QString& label, const QString& value) {
        auto* col = new QVBoxLayout;
        auto* l = new QLabel(label, contactSection);
        l->setStyleSheet("font-size:11px;color:#94A3B8;font-weight:600;letter-spacing:0.5px;");
        auto* v = new QLabel(value, contactSection);
        v->setStyleSheet("font-size:13px;color:#1E293B;font-weight:500;");
        col->addWidget(l);
        col->addWidget(v);
        return col;
    };

    contactGrid->addLayout(makeContact("ADDRESS", "IIUC Campus, Kumira, Chittagong, Bangladesh"));
    contactGrid->addLayout(makeContact("PHONE", "+880 31 2600001"));
    contactGrid->addLayout(makeContact("EMAIL", "hostel@iiuc.edu.bd"));
    contactGrid->addLayout(makeContact("OFFICE HOURS", "Sun - Thu: 8:00 AM - 4:00 PM"));
    contactGrid->addStretch();

    contactLayout->addWidget(contactTitle);
    contactLayout->addLayout(contactGrid);
    mainLayout->addWidget(contactSection);

    // ---- Footer ----
    auto* footer = new QFrame(content);
    footer->setStyleSheet("background:#1E293B;");
    auto* footerLayout = new QHBoxLayout(footer);
    footerLayout->setContentsMargins(48, 20, 48, 20);

    auto* footerLeft = new QLabel("c 2025 IIUC Women's Hostel. All rights reserved.", footer);
    footerLeft->setStyleSheet("font-size:12px;color:#94A3B8;");

    auto* footerRight = new QLabel("Hostel Management System v1.0", footer);
    footerRight->setStyleSheet("font-size:12px;color:#64748B;");

    footerLayout->addWidget(footerLeft);
    footerLayout->addStretch();
    footerLayout->addWidget(footerRight);

    mainLayout->addWidget(footer);
    mainLayout->addStretch();

    scroll->setWidget(content);
}
