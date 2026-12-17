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

#define NUM_PANEL_TYPES 109

class CGuiFade;
class CRoom;

class CManagerWarriors : public CGuiManager
{
public:
    CManagerWarriors();
    virtual CManagerWarriors* AsWarriorsManager()
    {
        return this;
    }
    virtual void DeletePanel(CGuiPanel* pPanel);
    virtual void InputEventPassThrough(int nEvent, int nParam);
    virtual void ClearSelfDestroyingPanels()
    {
    }
    virtual ~CManagerWarriors();

    CGuiPanel* NewPanel(ePanelTypes nPanel, unsigned int nFlags);
    CGuiPanel* GetPanel(ePanelTypes nPanel);
    void DeletePanel(ePanelTypes nPanel);
    void SetFade(int bFadeIn, float fFadeDelay, float fFadeLength, Vector vFadeColor);

    CGuiFade* m_pFade;                      // +80
    CGuiPanel* m_pPanel84;                  // +84, not named yet
    CGuiPanel* m_pChapterScreen;            // +88
    unsigned char m_pReserved92[4];         // +92, not named yet
    CGuiPanel* m_pPanel96;                  // +96, not named yet
    CGuiPanel* m_pPanel100;                 // +100, not named yet
    CGuiPanel* m_pPanel104;                 // +104, not named yet
    CGuiPanel* m_pPanel108;                 // +108, not named yet
    CGuiPanel* m_pPanel112;                 // +112, not named yet
    CGuiPanel* m_pPanel116;                 // +116, not named yet
    CGuiPanel* m_pPanel120;                 // +120, not named yet
    CGuiPanel* m_pPanel124;                 // +124, not named yet
    CGuiPanel* m_pPanel128;                 // +128, not named yet
    CGuiPanel* m_pPanel132;                 // +132, not named yet
    int m_bGameSceneSaved;                  // +136
    CGuiPanel** m_pPanels;                  // +140, NUM_PANEL_TYPES entries
    CInputTypeManager* m_pInputTypeManager; // +144
    unsigned int m_nHiddenInGameGUIs;       // +148
    CRoom* m_pSavedRoom;                    // +152
};

class CPanelImprovWeapon
{
public:
    void ModValue(int nValue);
};

#endif
