#ifndef _CGUIMESSAGEBOX_H_
#define _CGUIMESSAGEBOX_H_

#include "cgui.h"
#include "cguidrawable.h"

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
    void HideCancelButton(int bHide);
    void DoAutoPause();
    void SetTextLabel(unsigned int nStrRef);
    void SetTextLabel(CExoString sText);
    void SetNoScript(CResRef cNoScript);
    void SetMGData(int nGroupId, const CExoString& sArea, const CExoString& sWaypoint);

    unsigned char m_pReserved212[1148];     // +212, not named yet
    CGuiTextParams m_cYesText;              // +1360
    unsigned char m_pReserved1416[652];     // +1416, not named yet
    CGuiTextParams m_cNoText;               // +2068
    unsigned char m_pReserved2124[4];       // +2124, not named yet
    CResRef m_cNoScript;                    // +2128
    CExoString m_sMGArea;                   // +2144
    CExoString m_sMGWaypoint;               // +2156
    int m_nMGGroupId;                       // +2168
    unsigned char m_pReserved2172[4];       // +2172, not named yet
    int m_bMGConfirmation;                  // +2176
};

#endif
