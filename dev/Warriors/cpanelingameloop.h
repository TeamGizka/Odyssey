#ifndef _CPANELINGAMELOOP_H_
#define _CPANELINGAMELOOP_H_

#include "cgui.h"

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
