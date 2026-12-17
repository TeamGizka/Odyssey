#ifndef _CGUIMANAGER_H_
#define _CGUIMANAGER_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CGuiManager
//
//  The interface screens: the manager is declared with the panels in cgui.h.
///////////////////////////////////////////////////////////////////////////////

#define GUI_SOUND_HEAL_DENIED   13

///////////////////////////////////////////////////////////////////////////////
//  CManagerWarriors
//
//  The game's interface manager and its panels.
///////////////////////////////////////////////////////////////////////////////

class CGuiPanel;

enum ePanelTypes
{
    PANEL_FOCUS_MODE = 79,
    PANEL_IMPROV_WEAPON = 89
};

class CManagerWarriors : public CGuiManager
{
public:
    CGuiPanel* NewPanel(ePanelTypes nPanel, unsigned int nFlags);
    CGuiPanel* GetPanel(ePanelTypes nPanel);
    void DeletePanel(ePanelTypes nPanel);
    void SetFade(int bFadeIn, float fFadeDelay, float fFadeLength, Vector vFadeColor);
};

class CPanelImprovWeapon
{
public:
    void ModValue(int nValue);
};

#endif
