#ifndef _CPANELPLAYERSTATUS_H_
#define _CPANELPLAYERSTATUS_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

// The status icons of the player status panel
enum ePlayerStatus
{
    PLAYER_STATUS_JOURNAL_UPDATED = 1,
    PLAYER_STATUS_QUEST_COMPLETE = 2,
    PLAYER_STATUS_CUTSCENE = 4,
    PLAYER_STATUS_PAUSED = 5,
    PLAYER_STATUS_LEVEL_UP = 6,
    PLAYER_STATUS_MONEY = 7,
    PLAYER_STATUS_GOOD = 8,
    PLAYER_STATUS_EVIL = 9,
    PLAYER_STATUS_NUM_TYPES = 10
};

// The icons stand in a column, one below the other
#define PLAYER_STATUS_ICON_SIZE         32
#define PLAYER_STATUS_ICON_SPACING      37

// CPanelPlayerStatus::m_nRepositionFrom when no icon needs to move
#define PLAYER_STATUS_NO_REPOSITION     0xFFFF

///////////////////////////////////////////////////////////////////////////////
//  CPlayerStatusData
//
//  One icon of the player status panel (520 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPlayerStatusData
{
public:
    ePlayerStatus m_nStatus;                // +0
    CGuiLabel m_lblIcon;                    // +4
    unsigned __int64 m_nExpireTime;         // +504, the snapshot time the icon goes away, -1 for never
    int m_nValue;                           // +512
    int m_nAmount;                          // +516, the money gained for PLAYER_STATUS_MONEY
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
    virtual void Draw(float fElapsed);

    void AddStatus(ePlayerStatus nStatus, float fDuration, int nValue, const char* szIcon = NULL, int nAmount = -1);
    void RemoveStatus(ePlayerStatus nStatus);
    BOOL IsStatusActive(ePlayerStatus nStatus);
    int GetIndexOfStatus(ePlayerStatus nStatus);
    BOOL GetExtentOfStatusIcon(ePlayerStatus nStatus, CGuiExtent* pExtent);
    void AddFarRightStatus(ePlayerStatus nStatus);
    void AddStandardStatus(ePlayerStatus nStatus, float fDuration, int nValue, const char* szIcon, int nAmount);
    void SetMoneyTextExtent(CGuiExtent cExtent);
    void PositionMoneyText();
    void InitMoneyText(int nAmount);
    void RepositionLabels(int nFrom);
    void RemoveStatusAtIndex(int nIndex);
    void UpdateListToTime(unsigned __int64 nTime);
    void CreateBlinkingEvents(int);

    CGuiLabel m_lblMoneyText;                           // +212
    CGuiLabel m_lblMoneyTextB;                          // +708, the shadow of the money text
    CExoArrayList<CPlayerStatusData*> m_lStatus;        // +1204
    CExoString m_asIcons[PLAYER_STATUS_NUM_TYPES];      // +1216
    int m_nRepositionFrom;                              // +1336
};

#endif
