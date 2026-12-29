#ifndef _CGUIKEYBOARD_H_
#define _CGUIKEYBOARD_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cguimanager.h"
#include "cnamegen.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cguikeyboard.h
//
//  The on-screen keyboards: the name keyboard and its symbols page.
///////////////////////////////////////////////////////////////////////////////

#define KEYBOARD_MAX_TEXT_LENGTH    20
#define KEYBOARD_SYMBOLS_PER_ROW    12
#define NUM_KEYBOARD_SYMBOLS        72

typedef void (CGuiObject::*PFNKEYBOARDEVENT)(const CExoString& sText);

///////////////////////////////////////////////////////////////////////////////
//  CGuiKeyBoard
//
//  The keyboard that asks for a name (6040 bytes).
///////////////////////////////////////////////////////////////////////////////
class CGuiKeyBoard : public CGuiPanel
{
public:
    CGuiKeyBoard(CManagerWarriors* pManager, unsigned long nTitleStrRef);

    // PC 0x0052F6B0
    void OnSymbolsCancel(const CExoString& sText)
    {
        SetVisible(TRUE);
    }
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    CExoString GetRandomName();
    void OnCancelAccept(CGuiControl* pControl, long nParam);
    void OnDoneButton(CGuiControl* pControl, long nParam);
    void AddEventDONE(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent);
    void AddEventCANCEL(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent);
    void SetDefaultText(const CExoString& sText);
    void SetOriginalText(CExoString sText);
    void OnSymbolsDone(const CExoString& sText);
    void OnSymbols(CGuiControl* pControl, long nParam);
    void OnClear(CGuiControl* pControl, long nParam);
    void OnRandom(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void AddCharacter(char* pCharacter);
    void OnBackSpace(CGuiControl* pControl, long nParam);
    void OnDefault(CGuiControl* pControl, long nParam);
    void ClearTriggerPressed();
    void OnAlphaButton(CGuiControl* pControl, long nParam);
    void OnCaps(CGuiControl* pControl, long nParam);
    void OnNumberButton(CGuiControl* pControl, long nParam);
    void OnSpaceBar(CGuiControl* pControl, long nParam);
    void SetAlphaLabels();
    void SetMoveTo();
    void OnCapsTrigger(CGuiControl* pControl, long nParam) {}
    void OnTextClicked(CGuiControl* pControl, long nParam) {}

    CGuiLabel m_lblLegend;                  // +212
    CGuiLabel m_lblTitle;                   // +708
    CGuiLabel m_lblText;                    // +1204
    CGuiButton m_btnDone;                   // +1700
    CGuiButton m_btnSymbols;                // +2408
    CGuiButton m_btnDefault;                // +3116
    CGuiButton m_btnRandom;                 // +3824
    CGuiButton m_btnClear;                  // +4532
    CGuiButton m_btnBack;                   // +5240
    CExoString m_sText;                     // +5948
    CExoString m_sOriginalText;             // +5960
    CGuiObject* m_pDoneObject;              // +5972
    CGuiObject* m_pCancelObject;            // +5976
    PFNKEYBOARDEVENT m_pfnDone;             // +5980
    PFNKEYBOARDEVENT m_pfnCancel;           // +5984
    int m_nReserved5988;                    // +5988, not named yet
    BOOL m_bFemale;                          // +5992
    BOOL m_bTriggerPressed;                  // +5996
    BOOL m_bSymbolsEnabled;                  // +6000
    CNameGen m_cNameGen;                    // +6004
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiKeyBoardSymbols
//
//  The page of extended characters of the keyboard (58396 bytes).
///////////////////////////////////////////////////////////////////////////////
// PC 0x0053C2A0
inline void CManagerWarriors::NewKeyBoard(unsigned int nTitleStrRef)
{
    m_pKeyBoard = new CGuiKeyBoard(this, nTitleStrRef);
    AddPanel(m_pKeyBoard, TRUE, TRUE);
}

inline void CManagerWarriors::DeleteKeyBoard()
{
    if (m_pKeyBoard != NULL)
    {
        m_pKeyBoard->SetToBeDeleted(FALSE);
        m_pKeyBoard = NULL;
    }
}

class CGuiKeyBoardSymbols : public CGuiPanel
{
public:
    CGuiKeyBoardSymbols(CManagerWarriors* pManager);

    void AddEventBACK(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent)
    {
        m_pBackObject = pObject;
        m_pfnBack = pfnEvent;
    }
    void AddEventDONE(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent)
    {
        m_pDoneObject = pObject;
        m_pfnDone = pfnEvent;
    }
    void AddEventCANCEL(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent)
    {
        m_pCancelObject = pObject;
        m_pfnCancel = pfnEvent;
    }

    void SetOriginalText(CExoString sText);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void SetSymbolLabels();
    void SetMoveTo();
    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnCancelAccept(CGuiControl* pControl, long nParam);
    void OnDoneButton(CGuiControl* pControl, long nParam);
    void SetDefaultText(const CExoString& sText);
    void OnExitKeyboard(CGuiControl* pControl, long nParam);
    void OnSpaceBar(CGuiControl* pControl, long nParam);
    void OnSymbolButton(CGuiControl* pControl, long nParam);
    void OnBackSpace(CGuiControl* pControl, long nParam);
    void OnClear(CGuiControl* pControl, long nParam);
    void OnDefault(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblLegend;                  // +212
    CGuiLabel m_lblTitle;                   // +708
    CGuiLabel m_lblText;                    // +1204
    CGuiButton m_btnSymbolProto;            // +1700
    CGuiButton m_abtnSymbols[NUM_KEYBOARD_SYMBOLS]; // +2408
    CGuiButton m_btnSpace;                  // +53384
    CGuiButton m_btnDone;                   // +54092
    CGuiButton m_btnCancel;                 // +54800
    CGuiButton m_btnDefault;                // +55508
    CGuiButton m_btnAlpha;                  // +56216
    CGuiButton m_btnBackspace;              // +56924
    CGuiButton m_btnClear;                  // +57632
    CExoString m_sText;                     // +58340
    CExoString m_sOriginalText;             // +58352
    CGuiObject* m_pDoneObject;              // +58364
    CGuiObject* m_pCancelObject;            // +58368
    CGuiObject* m_pBackObject;              // +58372
    PFNKEYBOARDEVENT m_pfnDone;             // +58376
    PFNKEYBOARDEVENT m_pfnCancel;           // +58380
    PFNKEYBOARDEVENT m_pfnBack;             // +58384
    int m_nNumRows;                         // +58388
    int m_nNumSymbols;                      // +58392
};

#endif
