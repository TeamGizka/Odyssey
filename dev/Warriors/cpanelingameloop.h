#ifndef _CPANELINGAMELOOP_H_
#define _CPANELINGAMELOOP_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CGuiButton_OverlayHilite
//
//  A button that draws its border over the hilite while it is active.
///////////////////////////////////////////////////////////////////////////////

class CGuiButton_OverlayHilite : public CGuiButton
{
public:
    virtual void Draw(float fElapsed)
    {
        if (m_bActive)
        {
            m_cBorder.Draw(fElapsed);
        }
        CGuiButton::Draw(fElapsed);
    }
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelInGameLoop
//
//  The ring of the in-game pages: the declaration the scripts need.
///////////////////////////////////////////////////////////////////////////////

class CPanelInGameLoop : public CGuiPanel
{
public:
    void SetActivePage(int nPage);
    void SetExitScript(CExoString sExitScript);
    void LockCurrentPage(int bLock);
    void OnBackButton(CGuiControl* pControl, long nParam);
    static void SetCurrentTab(int nTab);
};

#endif
