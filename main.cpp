#include "mainwindow.h"
#include "Core/Database/databasemanager.h"

#include "Core/Database/tableculturerepository.h"
#include "DataManager/TableCulture/tableculturedata.h"
#include "Core/Database/potrepository.h"

#include "DataManager/Settings/appsettings.h"
#include "Core/UI/theme.h"
#include "Core/UI/uigenerale.h"

#include <QDateTime>
#include <QDebug>

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    a.setStyle("Fusion");
    QCoreApplication::setOrganizationName("SerreVirtuelle");
    QCoreApplication::setApplicationName("SerreVirtuelle");

    // Charger les paramètres sauvegardés (chemin BDD, thème…)
    AppSettings::instance();

    // Appliquer le thème sauvegardé AVANT toute création de widget
    Theme::setDark(AppSettings::instance().darkTheme());
    UIGenerale::applyGlobalStyle();

    QString dbPath = AppSettings::instance().databasePath();
    if (dbPath.isEmpty())
    {
        dbPath = QCoreApplication::applicationDirPath() + "/serre.db";
        AppSettings::instance().setDatabasePath(dbPath);
    }

    if (!DatabaseManager::getInstance().initialize(dbPath))
    {
        return -1;
    }

    MainWindow w;
    w.show();
    int result = a.exec();

    DatabaseManager::getInstance().close();

    return result;
}