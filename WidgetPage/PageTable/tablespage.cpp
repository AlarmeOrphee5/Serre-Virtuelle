#include "tablespage.h"
#include "Core/Communs/couleurconversion.h"
#include "Core/Database/tableculturerepository.h"
#include "Core/UI/uigenerale.h"
#include "Core/UI/theme.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QScrollArea>

// =========================
// HELPERS
// =========================
static QLabel* makeLabel(const QString& text, const QString& style)
{
    QLabel* l = new QLabel(text);
    l->setStyleSheet(style + " background:transparent;");
    return l;
}

static QWidget* makeSeparator()
{
    QFrame* f = new QFrame;
    f->setFrameShape(QFrame::HLine);
    f->setFixedHeight(1);
    f->setStyleSheet(QString("background:%1; border:none;").arg(Theme::separator()));
    return f;
}

static QWidget* makeCard(const QString& objectName)
{
    QWidget* w = new QWidget;
    w->setAttribute(Qt::WA_StyledBackground, true);
    w->setObjectName(objectName);
    w->setAutoFillBackground(true);
    w->setStyleSheet(QString("QWidget#%1 { background-color:%2; border-radius:14px; border:1px solid %3; }")
                     .arg(objectName, Theme::cardBackground(), Theme::border()));
    return w;
}

// =========================
// CONSTRUCTOR
// =========================
TablesPage::TablesPage(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet("TablesPage { background:transparent; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(0);

    setupHeader(layout);
    setupTabs(layout);
    setupBody(layout);
}

// =========================
// loadTable — point d'entrée
// =========================

void TablesPage::loadTable(TableCultureWidget* widget)
{
    if(!widget)
        return;

    m_tableId = widget->data().id();

    m_potIdx = -1;

    refreshInfos();
    refreshHeader();
    refreshGrid();
    refreshPotPanel();
}

TableCultureData* TablesPage::currentTable() const
{
    if (!m_tablesData)
        return nullptr;

    for (TableCultureData* table : *m_tablesData)
    {
        if (table && table->id() == m_tableId)
            return table;
    }
    return nullptr;
}

PotData* TablesPage::currentPot() const
{
    TableCultureData* table = currentTable();
    if (!table)
        return nullptr;

    const QVector<PotData>& pots = table->pots();
    if (m_potIdx < 0 || m_potIdx >= pots.size())
        return nullptr;

    QVector<PotData>& mutablePots = table->pots();
    return &mutablePots[m_potIdx];
}

void TablesPage::refreshHeader()
{
    TableCultureData* table = currentTable();
    if (!table) return;

    m_titleLabel->setText(table->name());
    m_breadcrumbTable->setText(table->name());

    if (table->estActive())
    {
        m_badgeLabel->setText("Active");
        m_badgeLabel->setStyleSheet(R"(
            color:#5fbf66;
            background:rgba(95,191,102,0.15);
            border:1px solid rgba(95,191,102,0.3);
            border-radius:6px;
            padding:2px 10px;
            font-size:11px;
            font-weight:600;
        )");
        m_toggleTableBtn->setText("⏸ Désactiver");
    }
    else
    {
        m_badgeLabel->setText("Inactive");
        m_badgeLabel->setStyleSheet(R"(
            color:#910707;
            background:rgba(145,7,7,0.15);
            border:1px solid rgba(145,7,7,0.3);
            border-radius:6px;
            padding:2px 10px;
            font-size:11px;
            font-weight:600;
        )");
        m_toggleTableBtn->setText("▶ Activer");
    }

}

void TablesPage::refreshPotPanel()
{
    // Aucun pot sélectionné -> on cache le panneau
    if (!currentPot() || !currentTable())
    {
        m_potDetailPanel->setVisible(false);
        return;
    }

    m_potDetailPanel->setVisible(true);

    // Activation / désactivation suivant l'état de la table
    bool enabled = currentTable()->estActive();
    m_potDetailPanel->setEnabled(enabled);

    for (QPushButton* btn : std::as_const(m_etatButtons))
    {
        btn->setEnabled(enabled);
        btn->setChecked(false);
    }

    // Remplissage des informations
    m_potDetailNumero->setText(
        "Détails du pot " + QString::number(currentPot()->numeroPot()));

    m_potDetailNom->setText(
        currentPot()->nomPlante().isEmpty()
            ? "Vide"
            : currentPot()->nomPlante()
        );

    m_potDetailDate->setText(
        currentPot()->datePlantation().isEmpty()
            ? "—"
            : currentPot()->datePlantation());

    // Sélection du bon état
    for (auto it = m_buttonToEtat.begin(); it != m_buttonToEtat.end(); ++it)
    {
        if (it.value() == currentPot()->etat())
        {
            it.key()->setChecked(true);
            break;
        }
    }
}

void TablesPage::clearPotSelection()
{
    m_potIdx = -1;

    if (m_potDetailPanel)
        m_potDetailPanel->setVisible(false);

    for (QPushButton* btn : std::as_const(m_etatButtons))
        btn->setChecked(false);
}

void TablesPage::refreshGrid()
{
    if (!currentTable())
        return;

    // Vider l'ancienne grille
    QLayoutItem* item;
    while ((item = m_potGrid->takeAt(0)) != nullptr)
    {
        if (item->widget())
            item->widget()->setParent(nullptr);

        delete item;
    }


    const QVector<PotData>& pots = currentTable()->pots();

    for (int i = 0; i < pots.size() && i < 24; i++)
    {
        QPushButton* potBtn = new QPushButton(
            QString("%1").arg(i + 1, 2, 10, QChar('0'))
            );


        connect(potBtn, &QPushButton::clicked, this, [this, i]()
                {
                    showPotDetail(i);
                });


        potBtn->setFixedSize(44, 44);

        potBtn->setStyleSheet(QString(R"(
            QPushButton {
                background:%1;
                border-radius:22px;
                border:2px solid %2;
                color:%3;
                font-size:10px;
                font-weight:600;
            }

            QPushButton:hover {
                border:2px solid %4;
            }
        )")
                                  .arg(colorFromEtat(pots[i].etat()), Theme::border(), Theme::textPrimary(), Theme::textPrimary()));


        potBtn->setToolTip(pots[i].toString());

        m_potGrid->addWidget(
            potBtn,
            i / 4,
            (i % 4) + 1
            );
    }
}

/*void TablesPage::refreshInfos()
{
    if (!currentTable()) return;

    m_infoNom->setText(currentTable()->name());
    m_infoStatut->setText(currentTable()->estActive() ? "● Active" : "● Inactive");
    m_infoStatut->setStyleSheet(QString("color:%1; background:rgba(%2,0.1); border:1px solid rgba(%2,0.25); border-radius:5px; padding:2px 8px; font-size:12px;")
                                    .arg(currentTable()->estActive() ? "#5fbf66" : "#910707")
                                    .arg(currentTable()->estActive() ? "95,191,102" : "145,7,7"));
    m_infoPotsCount->setText(QString("⊞  %1 (6x4)").arg(currentTable()->nombrePots()));
}*/
void TablesPage::refreshInfos()
{
    if (!currentTable())
        return;

    m_infoNom->setText(currentTable()->name());

    m_infoStatut->setText(
        currentTable()->estActive()
            ? "● Active"
            : "● Inactive"
        );

    m_infoStatut->setStyleSheet(
        QString(
            "color:%1; "
            "background:rgba(%2,0.1); "
            "border:1px solid rgba(%2,0.25); "
            "border-radius:5px; "
            "padding:2px 8px; "
            "font-size:12px;"
            )
            .arg(
                currentTable()->estActive()
                    ? "#5fbf66"
                    : "#910707"
                )
            .arg(
                currentTable()->estActive()
                    ? "95,191,102"
                    : "145,7,7"
                )
        );

    m_infoPotsCount->setText(
        QString("⊞  %1 (6x4)")
            .arg(currentTable()->nombrePots())
        );


    // Date de création
    m_infoDateCreation->setText(
        currentTable()->dateCreation().isEmpty()
            ? "—"
            : currentTable()->dateCreation()
        );
}

// =========================
// HEADER
// =========================
void TablesPage::setupHeader(QVBoxLayout* layout)
{
    QWidget* header = new QWidget;
    header->setAttribute(Qt::WA_StyledBackground, true);
    header->setStyleSheet("background:transparent;");

    QVBoxLayout* vl = new QVBoxLayout(header);
    vl->setContentsMargins(0,0,0,16);
    vl->setSpacing(6);

    // Breadcrumb
    QWidget* breadcrumb = new QWidget;
    breadcrumb->setStyleSheet("background:transparent;");
    QHBoxLayout* bl = new QHBoxLayout(breadcrumb);
    bl->setContentsMargins(0,0,0,0);
    bl->setSpacing(6);

    auto crumb = [](const QString& t, bool active = false) {
        QLabel* l = new QLabel(t);
        l->setStyleSheet(QString("color:%1; font-size:12px; background:transparent;")
                             .arg(active ? Theme::textSecondary() : Theme::textMuted()));
        return l;
    };

    bl->addWidget(crumb("Dashboard"));
    bl->addWidget(crumb(" > "));
    bl->addWidget(crumb("Mes plateaux"));
    bl->addWidget(crumb(" > "));

    m_breadcrumbTable = crumb("—", true);
    bl->addWidget(m_breadcrumbTable);
    bl->addStretch();

    // Titre + badge + actions
    QWidget* titleRow = new QWidget;
    titleRow->setStyleSheet("background:transparent;");
    QHBoxLayout* tl = new QHBoxLayout(titleRow);
    tl->setContentsMargins(0,0,0,0);
    tl->setSpacing(12);

    // Bouton retour
    QPushButton* backBtn = new QPushButton("←");
    backBtn->setFixedSize(32, 32);
    backBtn->setStyleSheet(QString(R"(
        QPushButton { background:%1; color:%2; border-radius:8px; border:none; font-size:14px; }
        QPushButton:hover { background:%3; }
    )").arg(Theme::cardHoverBackground(), Theme::textPrimary(), Theme::border()));
    connect(backBtn, &QPushButton::clicked, this, &TablesPage::backRequested);

    m_titleLabel = new EditableLabel();
    UIGenerale::applyText(
        m_titleLabel,
        UIGenerale::TextStyle::PageTitle
        );

    connect(
        m_titleLabel,
        &EditableLabel::textEdited,
        this,
        [this](const QString& text)
        {
            if(!currentTable())
                return;


            if(text.isEmpty())
                return;


            currentTable()->setName(text);


            TableCultureRepository repository;


            if(repository.save(*currentTable()))
            {
                qDebug()
                << "[TABLE] Nom modifié :"
                << text;
                emit tableUpdated(currentTable()->id());
            }
            else
            {
                qDebug()
                << "[TABLE] Erreur sauvegarde nom";
            }
        }
        );

    m_badgeLabel = new QLabel;

    tl->addWidget(backBtn);
    tl->addWidget(m_titleLabel);
    tl->addWidget(m_badgeLabel);
    tl->addStretch();

    auto makeActionBtn = [this](const QString& icon, const QString& text, bool primary = false) {
        QPushButton* b = new QPushButton(icon + "  " + text);
        b->setStyleSheet(primary ? QString(R"(
            QPushButton { background:%1; color:%2; border:none; border-radius:8px; padding:8px 16px; font-weight:600; font-size:12px; }
            QPushButton:hover { background:%3; }
        )").arg(Theme::success(), Theme::textPrimary(), Theme::successHover()) : QString(R"(
            QPushButton { background:%1; color:%2; border:1px solid %3; border-radius:8px; padding:8px 16px; font-size:12px; }
            QPushButton:hover { background:%4; }
        )").arg(Theme::cardHoverBackground(), Theme::textPrimary(), Theme::border(), Theme::border()));
        return b;
    };
    m_toggleTableBtn = makeActionBtn("", "Init");
    QObject::connect(m_toggleTableBtn, &QPushButton::clicked, m_toggleTableBtn, [=](){
        qDebug() << QString("Bouton %1 appuyé").arg(m_toggleTableBtn->text());
        toggleTableState();
    });
    tl->addWidget(m_toggleTableBtn);
    tl->addWidget(makeActionBtn("✓", "Enregistrer", true));

    vl->addWidget(breadcrumb);
    vl->addWidget(titleRow);

    layout->addWidget(header);
    layout->addWidget(makeSeparator());
}

// =========================
// ONGLETS
// =========================
void TablesPage::setupTabs(QVBoxLayout* layout)
{
    QWidget* tabBar = new QWidget;
    tabBar->setStyleSheet("background:transparent;");
    QHBoxLayout* tl = new QHBoxLayout(tabBar);
    tl->setContentsMargins(0, 12, 0, 0);
    tl->setSpacing(0);

    //QStringList tabs  = {"Vue d'ensemble", "Configuration", "Nutrition / Eau", "Historique", "Notes"};
    //QStringList icons = {"⊞", "⚙", "💧", "📋", "📝"};

    QStringList tabs  = {"Vue d'ensemble", "Historique", "Notes"};
    QStringList icons = {"⊞", "📋", "📝"};

    for (int i = 0; i < tabs.size(); i++)
    {
        QPushButton* tab = new QPushButton(icons[i] + "  " + tabs[i]);
        bool active = (i == 0);
        tab->setStyleSheet(active ? QString(R"(
            QPushButton { color:%1; background:transparent; border:none; border-bottom:2px solid %2; padding:10px 18px; font-size:13px; font-weight:600; }
        )").arg(Theme::textPrimary(), Theme::success()) : QString(R"(
            QPushButton { color:%1; background:transparent; border:none; border-bottom:2px solid transparent; padding:10px 18px; font-size:13px; }
            QPushButton:hover { color:%2; }
        )").arg(Theme::textMuted(), Theme::textSecondary()));
        tl->addWidget(tab);
    }
    tl->addStretch();

    layout->addWidget(tabBar);
    layout->addWidget(makeSeparator());
    layout->addSpacing(16);
}

// =========================
// CORPS
// =========================
void TablesPage::setupBody(QVBoxLayout* layout)
{
    QScrollArea* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet("border:none; background:transparent;");
    scroll->viewport()->setStyleSheet("background:transparent;");
    scroll->viewport()->setAttribute(Qt::WA_NoSystemBackground, true);

    QWidget* body = new QWidget;
    body->setAttribute(Qt::WA_NoSystemBackground, true);
    body->setStyleSheet("background:transparent;");

    QHBoxLayout* bodyLayout = new QHBoxLayout(body);
    bodyLayout->setContentsMargins(0,0,0,0);
    bodyLayout->setSpacing(16);

    // =========================
    // COLONNE GAUCHE
    // =========================
    QWidget* leftCol = new QWidget;
    leftCol->setStyleSheet("background:transparent;");
    QVBoxLayout* leftLayout = new QVBoxLayout(leftCol);
    leftLayout->setContentsMargins(0,0,0,0);
    leftLayout->setSpacing(16);

    // Carte grille de pots
    QWidget* gridCard = makeCard("GridCard");
    QVBoxLayout* gcl = new QVBoxLayout(gridCard);
    gcl->setContentsMargins(16,16,16,16);
    gcl->setSpacing(12);

    QWidget* gcHeader = new QWidget;
    gcHeader->setStyleSheet("background:transparent;");
    QHBoxLayout* gchl = new QHBoxLayout(gcHeader);
    gchl->setContentsMargins(0,0,0,0);
    gchl->addWidget(makeLabel("Aperçu de la table", QString("color:%1; font-size:15px; font-weight:600;").arg(Theme::textPrimary())));
    gchl->addWidget(makeLabel("24 pots (6x4)", QString("color:%1; font-size:11px;").arg(Theme::textMuted())));

    //essaie non pertinant pour mettre a jour le nombre de pots via lz donnée stocké et non ecrite en dur.
    gchl->addStretch();

    QPushButton* btnArroser = new QPushButton("✎  Arrosé");
    btnArroser->setStyleSheet(QString(R"(
        QPushButton { background:%1; color:%2; border:1px solid %3; border-radius:7px; padding:6px 12px; font-size:11px; }
        QPushButton:hover { background:%4; }
    )").arg(Theme::cardHoverBackground(), Theme::textSecondary(), Theme::border(), Theme::border()));
    gchl->addWidget(btnArroser);
    gcl->addWidget(gcHeader);

    // Grille — sera remplie par refreshGrid()
    m_potGridContainer = new QWidget;
    m_potGridContainer->setStyleSheet("background:transparent;");
    m_potGrid = new QGridLayout(m_potGridContainer);
    m_potGrid->setSpacing(8);
    m_potGrid->setContentsMargins(0,0,0,0);

    gcl->addWidget(m_potGridContainer);

    // Légende
    QWidget* legendRow = new QWidget;
    legendRow->setStyleSheet("background:transparent;");
    QHBoxLayout* ll = new QHBoxLayout(legendRow);
    ll->setContentsMargins(0,4,0,0);
    ll->setSpacing(16);

    auto addLegItem = [&](const QString& color, const QString& text) {
        QWidget* item = new QWidget;
        item->setStyleSheet("background:transparent;");
        QHBoxLayout* il = new QHBoxLayout(item);
        il->setContentsMargins(0,0,0,0);
        il->setSpacing(5);
        QFrame* dot = new QFrame;
        dot->setFixedSize(8,8);
        dot->setStyleSheet(QString("background:%1; border-radius:4px;").arg(color));
        il->addWidget(dot);
        il->addWidget(makeLabel(text, QString("color:%1; font-size:11px;").arg(Theme::textSecondary())));
        ll->addWidget(item);
    };

    QList<EtatPot> etats = tousLesEtats();
    for (EtatPot etat : tousLesEtats())
        addLegItem(colorFromEtat(etat), labelFromEtat(etat));
    ll->addStretch();
    gcl->addWidget(legendRow);

    // =========================
    // DETAIL DU POT CADRE
    // =========================
    m_potDetailPanel = makeCard("PotDetailCard");
    m_potDetailPanel->setMinimumWidth(320);
    m_potDetailPanel->setMaximumWidth(500);
    m_potDetailPanel->setVisible(false); // caché au départ

    QVBoxLayout* detailsLayout = new QVBoxLayout(m_potDetailPanel);
    detailsLayout->setContentsMargins(20, 20, 20, 20);
    detailsLayout->setSpacing(14);

    // =====================
    // TITRE
    // =====================
    m_potDetailNumero = new QLabel("Détails du pot");
    m_potDetailNumero->setObjectName("detailsTitle");

    detailsLayout->addWidget(m_potDetailNumero);
    detailsLayout->addSpacing(20);

    // =====================
    // PLANTE
    // =====================
    QLabel* planteLabel = new QLabel("Plante");
    planteLabel->setObjectName("sectionLabel");

    m_potDetailNom = new EditableLabel;
    m_potDetailNom->setObjectName("valueLabel");
    UIGenerale::applyText(
        m_potDetailNom,
        UIGenerale::TextStyle::Value
        );
    connect(m_potDetailNom,
            &EditableLabel::textEdited,
            this,
            [this](const QString& nom)
            {
                if(!currentPot() || !currentTable())
                    return;

                currentPot()->setNomPlante(nom);

                PotRepository repo;

                if(repo.save(*currentPot(), currentTable()->id()))
                {
                    qDebug() << "[BDD] Nom plante sauvegardé";
                    emit tableUpdated(currentTable()->id());
                }
            });

    detailsLayout->addWidget(planteLabel);
    detailsLayout->addWidget(m_potDetailNom);

    // =====================
    // DATE
    // =====================
    QLabel* dateLabel = new QLabel("Date plantation");
    dateLabel->setObjectName("sectionLabel");

    m_potDetailDate = new QLabel("—");
    m_potDetailDate->setObjectName("valueLabel");

    detailsLayout->addWidget(dateLabel);
    detailsLayout->addWidget(m_potDetailDate);

    // =====================
    // ETAT (optionnel mais utile)
    // =====================
    QLabel* etatLabel = new QLabel("État");
    etatLabel->setObjectName("sectionLabel");
    detailsLayout->addWidget(etatLabel);

    // Mise en forme de l'UI
    m_potDetailPanel->setStyleSheet(QString(R"(
QWidget#PotDetailCard {
    background-color:%1;
    border:1px solid %2;
    border-radius:14px;
}

QLabel#detailsTitle {
    color: %3;
    font-size: 20px;
    font-weight: bold;
}

QLabel#sectionLabel {
    color: %4;
    font-size: 13px;
    font-weight: 600;
}

QLabel#valueLabel {
    color: %3;
    font-size: 17px;
    font-weight: 500;
    background-color: %5;
    border-radius: 10px;
    padding: 10px;
}
)").arg(Theme::cardBackground(), Theme::border(), Theme::textPrimary(),
        Theme::textSecondary(), Theme::inputBackground()));

    // reset
    m_etatButtons.clear();
    m_buttonToEtat.clear();

    m_etatGroup = new QButtonGroup(this);
    m_etatGroup->setExclusive(true);

    QGridLayout* etatLayout = new QGridLayout();
    etatLayout->setSpacing(8);
    etatLayout->setContentsMargins(0, 0, 0, 0);

    // FACTORY bouton
    auto makeBtn = [](const QString& text, const QString& color) {
        QPushButton* b = new QPushButton(text);
        b->setCheckable(true);
        b->setStyleSheet(QString(R"(
        QPushButton {
            background: rgba(255,255,255,0.04);
            border: 1px solid rgba(255,255,255,0.08);
            border-radius: 10px;
            padding: 10px;
            color: white;
            font-size: 12px;
        }
        QPushButton:checked {
            background: %1;
            border: 2px solid white;
            font-weight: bold;
        }
        QPushButton:hover {
            border: 1px solid rgba(255,255,255,0.25);
        }
    )").arg(color));
        return b;
    };

    // création dynamique depuis ton enum
    int id = 0;
    for (const EtatPot& etat : etats)
    {
        QString label = labelFromEtat(etat);
        QString color = colorFromEtat(etat);

        QPushButton* btn = makeBtn(label, color);

        m_etatGroup->addButton(btn, id);
        m_buttonToEtat[btn] = etat;

        m_etatButtons.push_back(btn);
        //etatLayout->addWidget(btn);

        id++;
    }

    int row = 0;
    int col = 0;

    for (int i = 0; i < m_etatButtons.size(); i++)
    {
        QPushButton* btn = m_etatButtons[i];

        etatLayout->addWidget(btn, row, col);

        col++;
        if (col >= 4)
        {
            col = 0;
            row++;
        }
    }

    detailsLayout->addLayout(etatLayout);

    // =========================
    // CONNECT (UNE SEULE FOIS)
    // =========================
    connect(m_etatGroup, &QButtonGroup::idClicked, this, [=](int id)
            {
                if (!currentPot())
                    return;


                QPushButton* btn = m_etatButtons.value(id);

                if (!btn)
                    return;


                EtatPot newEtat =
                    m_buttonToEtat[btn];


                currentPot()->setEtat(newEtat);


                PotRepository repository;


                if(!repository.save(*currentPot(), currentTable()->id()))
                {
                    qDebug()
                    << "[BDD] Impossible de sauvegarder le pot";

                    return;
                }


                refreshGrid();
                refreshPotPanel();


                emit tableUpdated(
                    currentTable()->id()
                    );
            });

    detailsLayout->addStretch();

    // =========================
    // EMPILEMENT DES COUCHES D'OBJECT
    // =========================
    leftLayout->addWidget(gridCard);
    leftLayout->addWidget(m_potDetailPanel);
    leftLayout->addStretch();

    // =========================
    // COLONNE DROITE
    // =========================
    QWidget* rightCol = new QWidget;
    rightCol->setFixedWidth(340);
    rightCol->setStyleSheet("background:transparent;");
    QVBoxLayout* rightLayout = new QVBoxLayout(rightCol);
    rightLayout->setContentsMargins(0,0,0,0);
    rightLayout->setSpacing(16);

    // Carré infos de la table
    QWidget* infoCard = makeCard("InfoCard");
    QVBoxLayout* infl = new QVBoxLayout(infoCard);
    infl->setContentsMargins(16,16,16,16);
    infl->setSpacing(14);

    infl->addWidget(makeLabel("Informations de la table", QString("color:%1; font-size:15px; font-weight:600;").arg(Theme::textPrimary())));

    // Nom + statut
    QWidget* nomRow = new QWidget;
    nomRow->setStyleSheet("background:transparent;");
    QHBoxLayout* nrl = new QHBoxLayout(nomRow);
    nrl->setContentsMargins(0,0,0,0);
    nrl->setSpacing(8);

    QWidget* nomLeft = new QWidget;
    nomLeft->setStyleSheet("background:transparent;");
    QVBoxLayout* nll = new QVBoxLayout(nomLeft);
    nll->setContentsMargins(0,0,0,0);
    nll->setSpacing(3);
    nll->addWidget(makeLabel("Nom", QString("color:%1; font-size:11px;").arg(Theme::textMuted())));
    m_infoNom = makeLabel("—", QString("color:%1; font-size:13px;").arg(Theme::textPrimary()));
    nll->addWidget(m_infoNom);
    nrl->addWidget(nomLeft, 1);

    QWidget* statRight = new QWidget;
    statRight->setStyleSheet("background:transparent;");
    QVBoxLayout* srl = new QVBoxLayout(statRight);
    srl->setContentsMargins(0,0,0,0);
    srl->setSpacing(3);
    srl->addWidget(makeLabel("Statut", QString("color:%1; font-size:11px;").arg(Theme::textMuted())));
    m_infoStatut = new QLabel("—");
    srl->addWidget(m_infoStatut);
    nrl->addWidget(statRight, 1);
    infl->addWidget(nomRow);

    // Nombre de pots + Date création
    QWidget* infoRow = new QWidget;
    infoRow->setStyleSheet("background:transparent;");

    QHBoxLayout* irl = new QHBoxLayout(infoRow);
    irl->setContentsMargins(0,0,0,0);
    irl->setSpacing(8);


    // Nombre de pots
    QWidget* potsLeft = new QWidget;
    potsLeft->setStyleSheet("background:transparent;");

    QVBoxLayout* pll = new QVBoxLayout(potsLeft);
    pll->setContentsMargins(0,0,0,0);
    pll->setSpacing(3);

    pll->addWidget(
        makeLabel("Nombre de pots",
                  QString("color:%1; font-size:11px;").arg(Theme::textMuted()))
        );

    m_infoPotsCount = makeLabel(
        "—",
        QString("color:%1; font-size:13px;").arg(Theme::textPrimary())
        );

    pll->addWidget(m_infoPotsCount);

    irl->addWidget(potsLeft, 1);


    // Date de création
    QWidget* dateRight = new QWidget;
    dateRight->setStyleSheet("background:transparent;");

    QVBoxLayout* drl = new QVBoxLayout(dateRight);
    drl->setContentsMargins(0,0,0,0);
    drl->setSpacing(3);

    drl->addWidget(
        makeLabel("Date de création",
                  QString("color:%1; font-size:11px;").arg(Theme::textMuted()))
        );

    m_infoDateCreation = makeLabel(
        "—",
        QString("color:%1; font-size:13px;").arg(Theme::textPrimary())
        );

    drl->addWidget(m_infoDateCreation);

    irl->addWidget(dateRight, 1);


    infl->addWidget(infoRow);

    rightLayout->addWidget(infoCard);

    //Carré Actions rapides
    QWidget* actCard = makeCard("ActCard");
    QVBoxLayout* actl = new QVBoxLayout(actCard);
    actl->setContentsMargins(16,16,16,16);
    actl->setSpacing(10);

    actl->addWidget(makeLabel("Actions rapides", QString("color:%1; font-size:15px; font-weight:600;").arg(Theme::textPrimary())));

    QGridLayout* actGrid = new QGridLayout;
    actGrid->setSpacing(8);

    auto makeActBtn = [](const QString& icon, const QString& text, bool danger = false) {
        QPushButton* b = new QPushButton(icon + "  " + text);
        b->setStyleSheet(danger ? QString(R"(
            QPushButton { background:rgba(231,76,60,0.1); color:%1; border:1px solid rgba(231,76,60,0.2); border-radius:8px; padding:10px; font-size:12px; }
            QPushButton:hover { background:rgba(231,76,60,0.2); }
        )").arg(Theme::danger()) : QString(R"(
            QPushButton { background:%1; color:%2; border:1px solid %3; border-radius:8px; padding:10px; font-size:12px; }
            QPushButton:hover { background:%4; }
        )").arg(Theme::inputBackground(), Theme::textPrimary(), Theme::border(), Theme::cardHoverBackground()));
        return b;
    };

    //actGrid->addWidget(makeActBtn("+",  "Ajouter des pots"),    0, 0);
    //actGrid->addWidget(makeActBtn("💧", "Planifier irrigation"), 0, 1);
    //actGrid->addWidget(makeActBtn("⧉",  "Dupliquer la table"),  1, 0);
    QPushButton* exportBtn = makeActBtn("↓", "Exporter les données");
    connect(exportBtn, &QPushButton::clicked,
            this, &TablesPage::exportPDF);

    actGrid->addWidget(exportBtn, 1, 1);
    actl->addLayout(actGrid);

    this->m_duplicateTableBtn = makeActBtn("⧉", "Dupliquer la table", true);
    QObject::connect(m_duplicateTableBtn, &QPushButton::clicked, m_duplicateTableBtn, [=](){
        qDebug() << QString("Bouton %1 appuyé").arg(m_duplicateTableBtn->text());
        emit duplicateRequested(currentTable());
        emit backRequested();
    });
    actl->addWidget(m_duplicateTableBtn);

    this->m_deleteTableBtn = makeActBtn("🗑", "Supprimer la table", true);
    m_deleteTableBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    QObject::connect(m_deleteTableBtn, &QPushButton::clicked, m_deleteTableBtn, [=](){
        qDebug() << QString("Bouton %1 appuyé").arg(m_deleteTableBtn->text());
        emit deleteRequested(currentTable()->id());
        emit backRequested();  // ← retour automatique au dashboard
    });
    actl->addWidget(m_deleteTableBtn);

    //Montage de la view
    rightLayout->addWidget(actCard);
    rightLayout->addStretch();

    bodyLayout->addWidget(leftCol, 1); //Affichage complet pots
    bodyLayout->addWidget(rightCol); //action et infos rapides

    scroll->setWidget(body);
    layout->addWidget(scroll, 1);
}

//Fonction pour le bouton activer/désactiver et les changements de states
void TablesPage::toggleTableState()
{
    if (!currentTable())
        return;

    TableCultureRepository repository;

    currentTable()->setActive(!currentTable()->estActive());

    if(!repository.save(*currentTable()))
    {
        qDebug() << "[BDD] Impossible de sauvegarder la table";
        return;
    }

    emit tableUpdated(currentTable()->id());

    refreshGrid();
    refreshInfos();
    refreshHeader();
    refreshPotPanel();
}

void TablesPage::showPotDetail(int index)
{
    if (!currentTable())
        return;


    QVector<PotData>& pots = currentTable()->pots();


    if (index < 0 || index >= pots.size())
        return;


    m_potIdx = index;

    refreshPotPanel();
}

void TablesPage::exportPDF()
{
    if (!m_tablesData || !currentTable())
    {
        QMessageBox::warning(
            this,
            "Erreur",
            "Aucune donnée disponible pour l'export."
            );
        return;
    }


    QString chemin = QFileDialog::getSaveFileName(
        this,
        "Exporter la table",
        currentTable()->name() + ".pdf",
        "PDF (*.pdf)");


    if(!chemin.isEmpty())
    {
        PdfExporter::exporterTable(
            *currentTable(),
            chemin);
    }
    else
    {
        QMessageBox::warning(
            window(),
            "Erreur",
            "Impossible de créer le PDF."
            );
    }
}
void TablesPage::setTablesData(QVector<TableCultureData*>* data)
{
    m_tablesData = data;
}
