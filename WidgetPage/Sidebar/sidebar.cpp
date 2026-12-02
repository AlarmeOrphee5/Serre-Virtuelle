#include "sidebar.h"
#include "Core/Communs/appinfo.h"
#include "Core/UI/theme.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QPushButton>

SideBar::SideBar(QWidget* parent)
    : QFrame(parent)
{
    setFrameShape(QFrame::NoFrame);
    setFixedWidth(220);
    setStyleSheet(QString("background-color:%1;").arg(Theme::sidebarBackground()));

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(12,12,12,12);
    layout->setSpacing(8);

    setupBrand(layout);

    QFrame* line = new QFrame;
    line->setFrameShape(QFrame::NoFrame);
    line->setFixedHeight(1);
    line->setStyleSheet(QString("background:%1;").arg(Theme::separator()));
    layout->addWidget(line);

    setupNav(layout);

    layout->addStretch();

    setupVersion(layout);
}

void SideBar::setupBrand(QVBoxLayout* layout)
{
    QFrame* brand = new QFrame;
    brand->setFrameShape(QFrame::NoFrame);
    brand->setStyleSheet("background:transparent;");

    QVBoxLayout* brandLayout = new QVBoxLayout(brand);
    brandLayout->setContentsMargins(0,0,0,10);
    brandLayout->setSpacing(4);

    QLabel* icon = new QLabel("🌿");
    icon->setAlignment(Qt::AlignCenter);
    icon->setStyleSheet("font-size:22px; background:transparent;");

    QLabel* title = new QLabel("SERRE");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(QString("color:%1; font-weight:700; font-size:14px; background:transparent;").arg(Theme::textPrimary()));

    QLabel* subtitle = new QLabel("VIRTUELLE");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(QString("color:%1; font-size:12px; font-weight:600; background:transparent;").arg(Theme::success()));

    brandLayout->addWidget(icon);
    brandLayout->addWidget(title);
    brandLayout->addWidget(subtitle);

    layout->addWidget(brand);
}

void SideBar::setupNav(QVBoxLayout* layout)
{
    QString btnStyle = QString(R"(
        QPushButton {
            color:%1;
            background:transparent;
            padding:10px;
            text-align:left;
            border-radius:8px;
        }
        QPushButton:hover {
            background-color:%2;
        }
    )").arg(Theme::textPrimary(), Theme::cardHoverBackground());

    QStringList pages = {"Dashboard", "Mes plateaux", "Stats", "Settings"};
    for (const QString& page : pages)
    {
        QPushButton* btn = new QPushButton(page);
        btn->setStyleSheet(btnStyle);

        connect(btn, &QPushButton::clicked, this, [this, page]() {
            emit pageChanged(page);
        });

        layout->addWidget(btn);
    }
}

void SideBar::setupVersion(QVBoxLayout* layout)
{
    QLabel* version = new QLabel(AppInfo::version()+"\n"+AppInfo::build()+"\nSuceptible d'être modifié");
    version->setAlignment(Qt::AlignCenter);
    version->setStyleSheet(QString("color:%1; font-size:11px; padding-top:8px; background:transparent;").arg(Theme::textMuted()));
    layout->addWidget(version);
}
