#ifndef _CPANELPLAYERSTATUS_H_
#define _CPANELPLAYERSTATUS_H_

#include "cgui.h"

class CManagerWarriors;

// The status icons of the player status panel
enum ePlayerStatus
{
    PLAYER_STATUS_JOURNAL_UPDATED = 1,
    PLAYER_STATUS_QUEST_COMPLETE = 2,
    PLAYER_STATUS_LEVEL_UP = 6,
    PLAYER_STATUS_MONEY = 7
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelPlayerStatus
//
//  The player status panel: the icons that tell the player of a change
//  (journal, quests, money).
///////////////////////////////////////////////////////////////////////////////

class CPanelPlayerStatus : public CGuiPanel
{
public:
    CPanelPlayerStatus(CManagerWarriors* pManager);
    virtual ~CPanelPlayerStatus();

    void AddStatus(ePlayerStatus nStatus, float fDuration, int nValue, const char* szText, int nSound);
    void RemoveStatus(ePlayerStatus nStatus);
    int IsStatusActive(ePlayerStatus nStatus);
};

#endif
