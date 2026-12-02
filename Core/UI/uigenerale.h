#pragma once

#include <QObject>
#include <QWidget>
#include <QLabel>
#include <QCheckBox>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include "Core/Communs/editablelabel.h"

class UIGenerale : public QObject
{
    Q_OBJECT

public:

    enum class TextStyle
    {
        PageTitle,
        SectionTitle,
        Value,
        Body,
        Description,
        Muted
    };

    enum class ButtonStyle
    {
        Primary,
        Secondary
    };

    static UIGenerale& instance();

    static void applyPage(QWidget* widget);

    static void applyCard(QWidget* widget);

    static void applyTransparent(QWidget* widget);

    static void applyText(
        QLabel* label,
        TextStyle style);

    static void applyText(
        EditableLabel* label,
        TextStyle style);

    static void applyButton(
        QPushButton* button,
        ButtonStyle style);

    static QWidget* createSeparator();

    static void applyCheckBox(
        QCheckBox* checkbox
        );


    static void applyComboBox(
        QComboBox* combo
        );


    static void applyLineEdit(
        QLineEdit* edit
        );

    // Applique la stylesheet globale (scrollbars, tooltips) selon le thème
    static void applyGlobalStyle();

signals:
    void themeChanged();

private:
    explicit UIGenerale(QObject* parent = nullptr);
};
