#ifndef _CGUIMESSAGEBOX_H_
#define _CGUIMESSAGEBOX_H_

#include "cguicontrol.h"
#include "cguidrawable.h"
#include "cgamepause.h"

class CTrigger;
class CManagerWarriors;

// The button labels of the minigame confirmation
#define TLK_STRREF_MG_CONFIRMATION_YES  28504
#define TLK_STRREF_MG_CONFIRMATION_NO   109492

///////////////////////////////////////////////////////////////////////////////
//  CPanelConfirmation
//
//  A message box the player confirms.
///////////////////////////////////////////////////////////////////////////////

class CPanelConfirmation : public CGuiPanel
{
public:
    CPanelConfirmation(CManagerWarriors* pManager);
    virtual ~CPanelConfirmation();

    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void InitSize();
    void RecenterButtons();
    void CenterPanel();
    void HideCancelButton(BOOL bHide = TRUE);
    void DoAutoPause();
    void SetTextLabel(STRREF nStrRef);
    void SetTextLabel(CExoString sText);
    // PC 0x0047A220
    void SetNoScript(CResRef cNoScript) { m_cNoScript = cNoScript; }
    // PC 0x00408C20
    void SetMGData(int nGroupId, const CExoString& sArea, const CExoString& sWaypoint)
    {
        m_nMGGroupId = nGroupId;
        m_sMGArea = sArea;
        m_sMGWaypoint = sWaypoint;
        m_bMGConfirmation = TRUE;
    }

    CGuiLabel m_lblConfirmation;            // +212
    CGuiButton m_btnYes;                    // +708
    CGuiButton m_btnNo;                     // +1416
    CGamePause* m_pGamePause;               // +2124
    CResRef m_cNoScript;                    // +2128
    CExoString m_sMGArea;                   // +2144
    CExoString m_sMGWaypoint;               // +2156
    int m_nMGGroupId;                       // +2168
    CTrigger* m_pTransitionTrigger;         // +2172
    BOOL m_bMGConfirmation;                  // +2176
};

#endif
