#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include <QString>


class AppSettings
{

public:

    static AppSettings& instance();


    // ----------------------------
    // Base de données
    // ----------------------------

    QString databasePath() const;
    void setDatabasePath(const QString& path);


    // ----------------------------
    // Thème
    // ----------------------------

    bool darkTheme() const;
    void setDarkTheme(bool enabled);


    // ----------------------------
    // Chargement / sauvegarde
    // ----------------------------

    void load();
    void save();


private:

    AppSettings();


private:

    QString m_databasePath;
    bool m_darkTheme;

};

#endif
