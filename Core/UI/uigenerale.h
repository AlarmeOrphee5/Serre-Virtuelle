#pragma once

#include <QWidget>
#include <QLabel>
#include <QCheckBox>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include "Core/Communs/editablelabel.h"

#include <functional>

class UIGenerale
{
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

    // Gestion du rechargement de l'UI au changement de thème (sans moc)
    using ThemeChangeHandler = std::function<void()>;
    static void setThemeChangeHandler(const ThemeChangeHandler& handler);
    static void notifyThemeChanged();

private:
    static ThemeChangeHandler s_themeChangeHandler;
};