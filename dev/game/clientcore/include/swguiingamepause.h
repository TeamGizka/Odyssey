#ifndef __SWGUIINGAMEPAUSE_H__
#define __SWGUIINGAMEPAUSE_H__

#include "swgui.h"
class CSWGuiControl;
class CSWGuiManager;

class CSWGuiInGamePause : public CSWGuiPanel
{
public:
    enum
    {
        STRREF_END_OF_COMBAT_ROUND = 42432,
        STRREF_MENU_USED = 42482,
        STRREF_TARGET_CHANGED = 42481,
        STRREF_PARTY_MEMBER_DOWN = 42397,
#ifdef _XBOX
        STRREF_ENEMY_SIGHTED = 41895,
        STRREF_ACTION_QUEUED = 42579,
#else
        STRREF_ENEMY_SIGHTED = 48212,
        STRREF_ACTION_QUEUED = 48423,
        STRREF_MINE_SIGHTED = 49118,
#endif
        STRREF_PAUSED = 1508
    };
    CSWGuiLabel m_lblPauseReason;
    CSWGuiLabel m_lblPress;
#ifndef _XBOX
    CSWGuiButton m_btnUnpause;
#endif
    int m_nOriginalTop;
    int m_nOriginalLeft;

    virtual void Draw(float fElapsed);
    void SetPauseReason(unsigned char nReason);
    virtual void OnPanelAdded();
    void OnUnpauseButtonPressed(CSWGuiControl* pControl);
    CSWGuiInGamePause(CSWGuiManager*);

};

#endif
