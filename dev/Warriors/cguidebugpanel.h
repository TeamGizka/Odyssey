#ifndef _CGUIDEBUGPANEL_H_
#define _CGUIDEBUGPANEL_H_

#include "exobase.h"
#include "cgui.h"
#include "cguicontrol.h"
#include "cguimanager.h"

///////////////////////////////////////////////////////////////////////////////
//  cguidebugpanel.h
//
//  The list of debug commands: the sections of an .ini file, one file a page.
///////////////////////////////////////////////////////////////////////////////

class CPanelDebug : public CGuiPanel
{
public:
    CPanelDebug(CManagerWarriors* pManager, char* szFile);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnTrueButton(CGuiControl* pControl, long nParam);
    void OnFalseButton(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void LoadPanel(char* szFile, char* szTitle);
    BOOL LoadArtPlaceablePanel();

    CGuiLabel m_lblLegend;                  // +212
    CGuiLabel m_lblTitle;                   // +708
    CGuiListBox m_lbChoices;                // +1204
    BOOL m_bWasPaused;                       // +2560
    BOOL m_bWasCombatPaused;                 // +2564
    CExoString m_sFile;                     // +2568
    int m_nCurrentFile;                     // +2580
    CExoArrayList<CExoString> m_lFiles;     // +2584
    CExoArrayList<CExoString> m_lTitles;    // +2596
};

// PC 0x00448870
inline void CManagerWarriors::OpenDebugPanel(char* szFile)
{
    m_pDebugPanel = new CPanelDebug(this, szFile);
    AddPanel(m_pDebugPanel, 0, TRUE);
    m_pDebugPanel->SetWantsInput(TRUE);
}

#endif
