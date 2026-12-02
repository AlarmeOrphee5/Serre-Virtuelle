#include "theme.h"


// =========================
// GESTION DU THEME
// =========================

namespace {
    bool g_dark = true;
}

void Theme::setDark(bool dark)
{
    g_dark = dark;
}

bool Theme::isDark()
{
    return g_dark;
}


// =========================
// BACKGROUNDS
// =========================

QString Theme::pageBackground()
{
    return g_dark ? "#0f141b" : "#f5f7fa";
}


QString Theme::sidebarBackground()
{
    return g_dark ? "#121720" : "#ffffff";
}


QString Theme::cardBackground()
{
    return g_dark ? "#151922" : "#ffffff";
}


QString Theme::inputBackground()
{
    return g_dark ? "#151922" : "#ffffff";
}


QString Theme::cardHoverBackground()
{
    return g_dark ? "#1f2633" : "#eef1f5";
}


// =========================
// TEXTES
// =========================

QString Theme::textPrimary()
{
    return g_dark ? "#ffffff" : "#1a1d23";
}


QString Theme::textSecondary()
{
    return g_dark ? "#9aa4b2" : "#5c6370";
}


QString Theme::textMuted()
{
    return g_dark ? "#5c6370" : "#8b929e";
}


// =========================
// ELEMENTS UI
// =========================

QString Theme::border()
{
    return g_dark ? "rgba(255,255,255,0.08)" : "rgba(0,0,0,0.10)";
}


QString Theme::separator()
{
    return g_dark ? "rgba(255,255,255,0.08)" : "rgba(0,0,0,0.10)";
}


// =========================
// ETATS
// =========================

QString Theme::success()
{
    return "#5fbf66";
}


QString Theme::successHover()
{
    return "#7ed68a";
}


QString Theme::danger()
{
    return "#e74c3c";
}


QString Theme::warning()
{
    return "#d99b32";
}


// =========================
// DIMENSIONS
// =========================

int Theme::radiusCard()
{
    return 14;
}


int Theme::radiusButton()
{
    return 8;
}


int Theme::spacingSmall()
{
    return 6;
}


int Theme::spacingNormal()
{
    return 12;
}


int Theme::spacingLarge()
{
    return 18;
}


// =========================
// TAILLES TEXTE
// =========================

int Theme::fontPageTitle()
{
    return 26;
}


int Theme::fontSectionTitle()
{
    return 16;
}


int Theme::fontValue()
{
    return 22;
}


int Theme::fontBody()
{
    return 13;
}


int Theme::fontDescription()
{
    return 13;
}


int Theme::fontMuted()
{
    return 11;
}