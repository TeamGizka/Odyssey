#ifndef _CPANELREWARD_H_
#define _CPANELREWARD_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cpanelreward.h
//
//  The reward screen: one row for each reward a script hands out (experience,
//  silver, items, styles, text) and a second list of the items taken away.
///////////////////////////////////////////////////////////////////////////////

// The height of a reward row and of its icon
#define REWARD_ROW_HEIGHT           32

///////////////////////////////////////////////////////////////////////////////
//  CPanelReward
///////////////////////////////////////////////////////////////////////////////
class CPanelReward : public CGuiPanel
{
public:
    CPanelReward(CManagerWarriors* pManager);
    ~CPanelReward();
    virtual void Draw(float fElapsed);

    void OnDone(CGuiControl* pControl, long nParam);
    STRREF GetItemStrRefFromIndex(int nIndex);
    CExoString GetItemIconFromIndex(int nIndex);
    int GetIdealHeightForListbox(CGuiListBox& lbList);
    void ResizeForCurrentControls();
    void AddButtonToArray(CExoString sText, CExoString sIcon, CExoArrayList<CGuiControl*>* plControls);
    void AddDescLabel(CExoString sText, CExoString sIcon);
    void AddRewardXP(int nXP);
    void AddRewardSilver(int nSilver);
    void AddRewardItem(int nItem);
    void AddRewardStyle(unsigned long nStyle);
    void RemoveItem(int nItem);
    void AddText(int nStrRef, CExoString sText);
    void AddIconLabel(CExoString);
    void AddRewards(int, int, int);
    void SetScript(CExoString sScript)
    {
        m_sScript = sScript;
    }

    CGuiListBox m_lbText;                   // +212, the rewards
    CGuiListBox m_lbRemoved;                // +1568, the items taken away
    CGuiButton m_btnDone;                   // +2924
    CGuiLabel m_lblUnused3632;              // +3632, never loaded
    CGuiLabel m_lblHeader;                  // +4128
    CGuiLabel m_lblRemoved;                 // +4624
    CExoArrayList<CGuiControl*> m_lRewards; // +5120, rows not yet in m_lbText
    CExoArrayList<CGuiControl*> m_lRemoved; // +5132, rows not yet in m_lbRemoved
    CExoString m_sScript;                   // +5144, run on the player when the screen closes
    CGamePause m_cGamePause;                // +5156
};

#endif
