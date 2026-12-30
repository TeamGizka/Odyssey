#ifndef _CPANELREWARD_H_
#define _CPANELREWARD_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;

//
//
//
//
//
//

//
#define REWARD_ROW_HEIGHT           32

//
//
//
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
    void AddText(int nStrRef, CExoString sIcon);
    void AddIconLabel(CExoString sIcon);
    void AddRewards(int nXP, int nSilver, int nItem);
    void SetScript(CExoString sScript)
    {
        m_sScript = sScript;
    }

    CGuiListBox m_lbText;                   // +212
    CGuiListBox m_lbRemoved;                // +1568
    CGuiButton m_btnDone;                   // +2924
    CGuiLabel m_lblButtonA;                 // +3632
    CGuiLabel m_lblHeader;                  // +4128
    CGuiLabel m_lblRemoved;                 // +4624
    CExoArrayList<CGuiControl*> m_lRewards; // +5120
    CExoArrayList<CGuiControl*> m_lRemoved; // +5132
    CExoString m_sScript;                   // +5144
    CGamePause m_cGamePause;                // +5156
};

#endif
