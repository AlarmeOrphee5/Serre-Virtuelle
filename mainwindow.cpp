#include "mainwindow.h"
#include "WidgetPage/Sidebar/sidebar.h"
#include "WidgetPage/Dashboard/dashboardpage.h"
#include "WidgetPage/PageTable/tablespage.h"
#include "WidgetPage/Dashboard/tablesection.h"
#include "WidgetPage/Dashboard/topmodulebar.h"
#include "WidgetPage/TableCulture/tableculturewidget.h"
#include "WidgetPage/Settings/settingspage.h"

#include "Core/Export/exportpdf.h"
#include "Core/UI/theme.h"
#include "Core/UI/uigenerale.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent)
{
    setupUi();
}

void MainWindow::setupUi()
{
    resize(1400, 900);

    QWidget* central = new QWidget;
    central->setAttribute(Qt::WA_StyledBackground, true);
    central->setStyleSheet("background-color:" + Theme::pageBackground() + ";");
    setCentralWidget(central);

    QHBoxLayout* root = new QHBoxLayout(central);
    root->setContentsMargins(0,0,0,0);
    root->setSpacing(0);

    // =========================
    // SIDEBAR
    // =========================
    SideBar* sidebar = new SideBar;
    root->addWidget(sidebar);

    // =========================
    // STACK DE PAGES
    // =========================
    m_stack = new QStackedWidget;
    m_stack->setStyleSheet("background:transparent;");

    // Dashboard — on récupère ses membres pour les connexions
    DashboardPage* dashboard = new DashboardPage;
    m_topModulesBar = dashboard->topModulesBar();
    m_tableSection  = dashboard->tableSection();

    m_stack->addWidget(dashboard);   // index 0

    // TablesPage — créée une fois, rechargée via loadTable()
    m_tablesPage = new TablesPage;
    m_stack->addWidget(m_tablesPage); // index 1

    // StatsPage temporaire
    QWidget* statsPage = new QWidget;
    m_stack->addWidget(statsPage); // index 2

    // SettingsPage
    SettingsPage* settingsPage = new SettingsPage;
    m_stack->addWidget(settingsPage); // index 3

    m_tablesPage->setTablesData(
        &m_tableSection->tablesData()
    );

    m_stack->setCurrentIndex(0);
    root->addWidget(m_stack, 1);

    // =========================
    // CONNEXIONS
    // =========================

    // Navigation sidebar
    connect(sidebar, &SideBar::pageChanged,
            this,    &MainWindow::onPageChanged);

    // Clic sur une table → TablesPage
    connect(m_tableSection, &TableSection::tableClicked,
            this,           &MainWindow::onTableClicked);

    // Retour depuis TablesPage → Dashboard
    connect(m_tablesPage, &TablesPage::backRequested,
            this, [this]() { m_stack->setCurrentIndex(0); });

    connect(m_tablesPage,
            &TablesPage::deleteRequested,m_tableSection,
            &TableSection::deleteTable);

    connect(m_tablesPage,
            &TablesPage::tableUpdated,m_tableSection,
            &TableSection::refreshTable);

    connect(m_tablesPage,   &TablesPage::duplicateRequested,
            m_tableSection, &TableSection::addTable);

    connect(dashboard,
            &DashboardPage::exportSerreRequested,
            this,
            &MainWindow::exportSerre);

    // Changement de thème → reconstruction complète de l'UI.
    // On passe par une file d'attente (QueuedConnection) : la reconstruction
    // (qui détruit la page courante) s'exécute une fois que saveSettings()
    // a fini de s'exécuter, évitant un use-after-free.
    UIGenerale::setThemeChangeHandler([this]() {
        QMetaObject::invokeMethod(this, "onThemeChanged", Qt::QueuedConnection);
    });
}

void MainWindow::onThemeChanged()
{
    // Reconstruit toute l'interface avec le nouveau thème.
    // L'ancien central widget (et tous ses enfants) est détruit par Qt.
    setupUi();
}

void MainWindow::onPageChanged(const QString& page)
{
    if      (page == "Dashboard") m_stack->setCurrentIndex(0);
    else if (page == "Tables")    m_stack->setCurrentIndex(1);
    else if (page == "Stats")     m_stack->setCurrentIndex(2);
    else if (page == "Settings")  m_stack->setCurrentIndex(3);
}

void MainWindow::onTableClicked(TableCultureWidget* table)
{
    m_tablesPage->loadTable(table);
    m_stack->setCurrentIndex(1);
}

void MainWindow::exportSerre()
{
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Exporter la serre",
        "Serre.pdf",
        "Fichiers PDF (*.pdf)"
        );

    if (fileName.isEmpty())
        return;

    bool ok = PdfExporter::exporterSerre(
        m_tableSection->tablesData(),
        fileName
        );

    if (ok)
    {
        QMessageBox::information(
            this,
            "Export terminé",
            "Le rapport de la serre a été exporté avec succès."
            );
    }
    else
    {
        QMessageBox::critical(
            this,
            "Erreur",
            "Impossible de générer le fichier PDF."
            );
    }
}