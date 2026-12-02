#include "appsettings.h"

#include <QSettings>
#include <QCoreApplication>


AppSettings& AppSettings::instance()
{
    static AppSettings instance;

    return instance;
}


//--------------------------------------------------
// Constructeur
//--------------------------------------------------

AppSettings::AppSettings()
    :
    m_databasePath("serre.db"),
    m_darkTheme(true)
{
    load();
}


//--------------------------------------------------
// BDD
//--------------------------------------------------

QString AppSettings::databasePath() const
{
    return m_databasePath;
}


void AppSettings::setDatabasePath(const QString& path)
{
    m_databasePath = path;

    save();
}


//--------------------------------------------------
// Theme
//--------------------------------------------------

bool AppSettings::darkTheme() const
{
    return m_darkTheme;
}


void AppSettings::setDarkTheme(bool enabled)
{
    m_darkTheme = enabled;

    save();
}


//--------------------------------------------------
// Sauvegarde
//--------------------------------------------------

void AppSettings::save()
{
    QSettings settings(
        QCoreApplication::organizationName(),
        QCoreApplication::applicationName()
        );


    settings.setValue(
        "database/path",
        m_databasePath
        );


    settings.setValue(
        "theme/dark",
        m_darkTheme
        );
}


//--------------------------------------------------
// Chargement
//--------------------------------------------------

void AppSettings::load()
{
    QSettings settings(
        QCoreApplication::organizationName(),
        QCoreApplication::applicationName()
        );


    m_databasePath =
        settings.value(
                    "database/path",
                    "serre.db"
                    )
            .toString();


    m_darkTheme =
        settings.value(
                    "theme/dark",
                    true
                    )
            .toBool();
}
