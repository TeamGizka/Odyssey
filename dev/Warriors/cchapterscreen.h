#ifndef _CCHAPTERSCREEN_H_
#define _CCHAPTERSCREEN_H_

#include "exobase.h"
#include "exoresman.h"
#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cchapterscreen.h
//
//  The title and the text shown between two chapters of the game. A screen
//  asked for while one is shown waits in the list of the first.
///////////////////////////////////////////////////////////////////////////////

class CChapterInfo
{
public:
    unsigned int m_nTitle;                  // +0
    unsigned int m_nText;                   // +4
    CExoString m_sSound;                    // +8
    float m_fScrollSpeed;                   // +20
    BOOL m_bSkippable;                       // +24
    CResRef m_cBackground;                  // +28
    BOOL m_bOverrideTitleColor;              // +44
    Vector m_vTitleColor;                   // +48
    BOOL m_bOverrideTextColor;               // +60
    Vector m_vTextColor;                    // +64
    BOOL m_bCenter;                          // +76
};

class CGuiChapterScreen : public CGuiPanel
{
public:
    CGuiChapterScreen(CManagerWarriors* pManager, CResRef& cLayout);
    virtual ~CGuiChapterScreen();

    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnSkip(CGuiControl* pControl, long nParam);
    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnMouseMove(CGuiControl* pControl, long nParam);
    void Display(unsigned long nTitle, unsigned long nText, const CExoString& sSound, float fScrollSpeed, BOOL bSkippable, CResRef cBackground, BOOL bOverrideTitleColor, const Vector& vTitleColor, BOOL bOverrideTextColor, const Vector& vTextColor, BOOL bCenter);
    void OnMouseWheelDown(CGuiControl* pControl, long nParam);
    void OnMouseWheelUp(CGuiControl* pControl, long nParam);
    void OnScrollDone(CGuiControl* pControl, long nParam);

    CGuiButton m_btnDone;                   // +212
    CGuiListBox m_lbText;                   // +920
    CGamePause m_cGamePause;                // +2276
    CGuiLabel m_lblText;                    // +2280
    CGuiLabel m_lblTitle;                   // +2776
    CResRef m_cReserved3272;                // +3272, not named yet
    unsigned char m_pReserved3288[16];      // +3288, not named yet
    int m_nReserved3304;                    // +3304, not named yet
    BOOL m_bSkippable;                       // +3308
    int m_nReserved3312;                    // +3312, not named yet
    CExoLinkedList m_lChapters;             // +3316, the screens still to show
};

#endif
