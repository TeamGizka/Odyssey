///////////////////////////////////////////////////////////////////////////////
//  cguikeyboard.cpp
//
//  The on-screen keyboards: the name keyboard and its symbols page.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cguikeyboard.h"
#include "cguimessagebox.h"
#include "cappbase.h"
#include "crules.h"
#define STRREF_HELP_BACKSPACE       302
#define STRREF_HELP_SPACE           65953
#define STRREF_ENTER_NAME           84327
#define STRREF_DISCARD_NAME         123705
#define STRREF_HELP_BACK            130059
#define STRREF_HELP_ACCEPT          130126
#define STRREF_HELP_CLEAR           130269
#define STRREF_HELP_DEFAULT         130270
#define STRREF_HELP_RANDOM          130271
#define STRREF_HELP_KEYBOARD        130272

// PC 0x0052F6C0
void CGuiKeyBoardSymbols::SetOriginalText(CExoString sText)
{
    m_sOriginalText = sText;
}

// PC 0x00530D00
CGuiKeyBoard::CGuiKeyBoard(CManagerWarriors* pManager, unsigned long nTitleStrRef)
    : CGuiPanel(pManager)
{
    CExoString sUnused;
    m_pfnDone = m_pfnCancel = NULL;
    m_pDoneObject = m_pCancelObject = NULL;
    m_nReserved5988 = 0;
    m_bFemale = FALSE;
    m_bTriggerPressed = FALSE;
    m_bSymbolsEnabled = TRUE;

    StartLoadFromLayout("lti_keyboard");
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CGuiKeyBoard::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CGuiKeyBoard::OnBackButton);
    AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CGuiKeyBoard::OnBackSpace);
    if (m_bSymbolsEnabled)
    {
        AddEvent(GUIEVENT_Y, this, (PFNGUIEVENT)&CGuiKeyBoard::OnSymbols);
    }
    AddEvent(GUIEVENT_LTRIGGER, this, (PFNGUIEVENT)&CGuiKeyBoard::OnCapsTrigger);
    AddEvent(GUIEVENT_RTRIGGER, this, (PFNGUIEVENT)&CGuiKeyBoard::OnCapsTrigger);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CGuiKeyBoard::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoard::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoard::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoard::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoard::OnExit);
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_KEYBOARD);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    m_lblTitle.m_cText.m_cParams.SetStrRef(nTitleStrRef);
    InitControl(m_lblText, "LabelText", TRUE);
    InitControl(m_btnDone, "ButtonDone", TRUE);
    m_btnDone.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoard::OnDoneButton);
    m_btnDone.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiKeyBoard::OnDoneButton);
    InitControl(m_btnRandom, "ButtonRandom", TRUE);
    m_btnRandom.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoard::OnRandom);
    m_btnRandom.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiKeyBoard::OnRandom);
    InitControl(m_btnClear, "bClear", TRUE);
    m_btnClear.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoard::OnClear);
    m_btnClear.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiKeyBoard::OnClear);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoard::OnDefault);
    m_btnDefault.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiKeyBoard::OnDefault);
    m_btnDone.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoard::OnDoneButton);
    m_btnRandom.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoard::OnRandom);
    m_btnClear.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoard::OnClear);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoard::OnDefault);
    m_btnDone.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoard::OnEnter);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoard::OnEnter);
    m_btnRandom.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoard::OnEnter);
    m_btnClear.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoard::OnEnter);
    m_btnDone.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoard::OnExit);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoard::OnExit);
    m_btnRandom.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoard::OnExit);
    m_btnClear.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoard::OnExit);
    StopLoadFromLayout();
    SetActiveControl(&m_btnDone, FALSE);
}

void CGuiKeyBoard::SetAlphaLabels()
{
}

void CGuiKeyBoard::SetMoveTo()
{
}

void CGuiKeyBoard::ClearTriggerPressed()
{
    m_bTriggerPressed = FALSE;
}

void CGuiKeyBoard::OnCaps(CGuiControl* pControl, long nParam)
{
}

// PC 0x0052F710
void CGuiKeyBoard::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else if (pControl == &m_btnDone)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
    }
    else if (pControl == &m_btnClear)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CLEAR);
    }
    else if (pControl == &m_btnDefault)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_DEFAULT);
    }
    else if (pControl == &m_btnRandom)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_RANDOM);
    }
}

void CGuiKeyBoard::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_KEYBOARD);
}

// PC 0x0052F7C0
CExoString CGuiKeyBoard::GetRandomName()
{
    CExoLocString sName;
    C2DA* pNames = g_pRules->Get2DArrays()->Get2DA(TWODA_NAMELIST);
    if (pNames != NULL)
    {
        int nColumn = m_bFemale ? pNames->GetColumnIndex("Female") : pNames->GetColumnIndex("Male");
        int nRows = pNames->GetNumRows();
        int nStrRef;
        int nTries = 0;
        int nRow = rand() % nRows;
        while (!pNames->GetINTEntry(nRow, nColumn, &nStrRef))
        {
            nRow = rand() % nRows;
            if (++nTries > 100)
            {
                break;
            }
        }
        sName.SetStringRef(nStrRef);
    }
    return sName.GetString(m_bFemale != FALSE);
}

// PC 0x0052F960
void CGuiKeyBoard::OnCancelAccept(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONFIRMATION);
    if (m_pCancelObject != NULL && m_pfnCancel != NULL)
    {
        (m_pCancelObject->*m_pfnCancel)(m_sText);
    }
    CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
    if (pManager->m_pKeyBoard != NULL)
    {
        pManager->m_pKeyBoard->SetToBeDeleted(FALSE);
        pManager->m_pKeyBoard = NULL;
    }
}

void CGuiKeyBoard::OnNumberButton(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1 && pControl->AsButton() != NULL)
    {
        CGuiButton* pButton = pControl->AsButton();
        if (m_sText.GetLength() < KEYBOARD_MAX_TEXT_LENGTH)
        {
            SetDefaultText(m_sText + pButton->m_cText.m_cParams.m_sText);
        }
    }
}

void CGuiKeyBoard::OnAlphaButton(CGuiControl* pControl, long nParam)
{
}

// PC 0x00530770
void CGuiKeyBoard::AddCharacter(char* pCharacter)
{
    if (m_sText.GetLength() < KEYBOARD_MAX_TEXT_LENGTH)
    {
        CExoString sCharacter(pCharacter);
        SetDefaultText(m_sText + sCharacter);
    }
}

// PC 0x0052F9C0
void CGuiKeyBoard::OnDoneButton(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        CExoString sText = m_sText;
        while (sText.GetLength() > 0 && sText[0] == ' ')
        {
            CExoString sRest = sText.SubString(1, -1);
            sText = sRest;
        }
        if (sText.GetLength() <= 0)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CManagerWarriors* pWarriorsManager = m_pManager->AsWarriorsManager();
            CPanelConfirmation* pConfirm = (CPanelConfirmation*)pWarriorsManager->GetPanel(PANEL_CONFIRMATION);
            pConfirm->SetTextLabel(STRREF_ENTER_NAME);
            pConfirm->HideCancelButton(TRUE);
        }
        else
        {
            g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_A_BUTTON);
            if (m_pDoneObject != NULL && m_pfnDone != NULL)
            {
                (m_pDoneObject->*m_pfnDone)(m_sText);
            }
            CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
            if (pManager->m_pKeyBoard != NULL)
            {
                pManager->m_pKeyBoard->SetToBeDeleted(FALSE);
                pManager->m_pKeyBoard = NULL;
            }
        }
    }
}

// PC 0x0052FB10
void CGuiKeyBoard::AddEventDONE(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent)
{
    m_pDoneObject = pObject;
    m_pfnDone = pfnEvent;
}

// PC 0x0052FB30
void CGuiKeyBoard::AddEventCANCEL(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent)
{
    m_pCancelObject = pObject;
    m_pfnCancel = pfnEvent;
}

void CGuiKeyBoard::OnSpaceBar(CGuiControl* pControl, long nParam)
{
    if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && m_sText.GetLength() < KEYBOARD_MAX_TEXT_LENGTH)
    {
        CExoString sSpace(" ");
        SetDefaultText(m_sText + sSpace);
    }
}

// PC 0x00530810
void CGuiKeyBoard::OnBackSpace(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        int nLength = m_sText.GetLength();
        if (nLength > 6)
        {
            nLength = 6;
        }
        int nCharacterLength = 1;
        CExoString sEnd = m_sText.Right(nLength);
        if (nLength == 0)
        {
            return;
        }
        if (!(sEnd.CStr()[nLength - 1] & 0x80))
        {
            nCharacterLength = 1;
        }
        else
        {
            if (nLength > 1)
            {
                int nPosition = nLength - 1;
                do
                {
                    if (sEnd.CStr()[nPosition] & 0x80)
                    {
                        nCharacterLength++;
                        nPosition--;
                    }
                }
                while ((sEnd.CStr()[nPosition] & 0xC0) != 0xC0 && nCharacterLength < nLength);
            }
        }
        SetDefaultText(m_sText.Left(m_sText.GetLength() - nCharacterLength));
    }
}

// PC 0x00530950
void CGuiKeyBoard::OnDefault(CGuiControl* pControl, long nParam)
{
    SetDefaultText(m_sOriginalText);
}

// PC 0x0052FB50
void CGuiKeyBoard::SetDefaultText(const CExoString& sText)
{
    m_sText = sText;
    CExoString sDisplay = m_sText;
    if (sDisplay.GetLength() < KEYBOARD_MAX_TEXT_LENGTH)
    {
        CExoString sCursor("_");
        sDisplay = sDisplay + sCursor;
    }
    m_lblText.m_cText.m_cParams.SetText(sDisplay);
}

// PC 0x0052FC30
void CGuiKeyBoard::SetOriginalText(CExoString sText)
{
    m_sOriginalText = sText;
    SetDefaultText(sText);
}

// PC 0x005313C0
CGuiKeyBoardSymbols::CGuiKeyBoardSymbols(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CExoString sUnused;
    CGuiExtent cExtent;
    m_pfnDone = m_pfnCancel = NULL;
    m_pDoneObject = m_pCancelObject = NULL;
    m_nNumRows = 0;

    StartLoadFromLayout("lti_symbols");
    AddEvent(GUIEVENT_Y, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnBackButton);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExitKeyboard);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExitKeyboard);
    AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnBackSpace);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lblText, "LabelText", TRUE);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    InitControl(m_btnBackspace, "ButtonBackspace", TRUE);
    InitControl(m_btnAlpha, "ButtonAlpha", TRUE);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnBackButton);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExitKeyboard);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExitKeyboard);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnEnter);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExit);
    m_btnBackspace.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnBackSpace);
    m_btnBackspace.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnBackSpace);
    m_btnBackspace.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnEnter);
    m_btnBackspace.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExit);
    m_btnAlpha.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnBackButton);
    m_btnAlpha.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnBackButton);
    m_btnAlpha.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnEnter);
    m_btnAlpha.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExit);
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_KEYBOARD);
    InitControl(m_btnSpace, "SpaceButton", TRUE);
    m_btnSpace.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnSpaceBar);
    m_btnSpace.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnSpaceBar);
    InitControl(m_btnDone, "ButtonDone", TRUE);
    m_btnDone.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnDoneButton);
    m_btnDone.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnDoneButton);
    InitControl(m_btnClear, "bClear", TRUE);
    m_btnClear.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnClear);
    m_btnClear.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnClear);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnDefault);
    m_btnDefault.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnDefault);
    m_btnSpace.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnSpaceBar);
    m_btnSpace.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnEnter);
    m_btnSpace.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExit);
    m_btnDone.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnDoneButton);
    m_btnDone.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnEnter);
    m_btnDone.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExit);
    m_btnClear.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnClear);
    m_btnClear.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnEnter);
    m_btnClear.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExit);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnDefault);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnEnter);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnExit);
    InitControl(m_btnSymbolProto, "LabelAlpha", TRUE);

    cExtent = m_btnSymbolProto.m_cExtent;
    int nLeft = cExtent.m_nLeft;
    int nTop = cExtent.m_nTop;
    C2DA* pSymbols = g_pRules->Get2DArrays()->Get2DA(TWODA_EXTENDCHARS);
    if (pSymbols == NULL)
    {
        m_nNumSymbols = NUM_KEYBOARD_SYMBOLS;
    }
    else
    {
        m_nNumSymbols = pSymbols->GetNumRows();
    }
    m_nNumRows = m_nNumSymbols / KEYBOARD_SYMBOLS_PER_ROW;
    for (int nIndex = 0; nIndex < m_nNumSymbols; nIndex++)
    {
        int nX = nLeft + nIndex % KEYBOARD_SYMBOLS_PER_ROW * (cExtent.m_nWidth + 1);
        int nY = nTop + 27 * (nIndex / KEYBOARD_SYMBOLS_PER_ROW);
        cExtent.m_nLeft = nX;
        cExtent.m_nTop = nY;
        m_abtnSymbols[nIndex] = m_btnSymbolProto;
        m_abtnSymbols[nIndex].SetExtent(cExtent);
        m_abtnSymbols[nIndex].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnSymbolButton);
        m_abtnSymbols[nIndex].AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnSymbolButton);
        m_abtnSymbols[nIndex].AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnSymbolButton);
        AddControl(&m_abtnSymbols[nIndex]);
    }
    StopLoadFromLayout();
    SetSymbolLabels();
    SetMoveTo();
    SetActiveControl(&m_abtnSymbols[0], FALSE);
}

// PC 0x0052FC90
void CGuiKeyBoardSymbols::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnCancel)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else if (pControl == &m_btnBackspace)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACKSPACE);
    }
    else if (pControl == &m_btnAlpha)
    {
        CExoString sHelp("Select alphabet characters");
        m_pManager->AsWarriorsManager()->SetHelpBarText(sHelp);
    }
    else if (pControl == &m_btnDone)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
    }
    else if (pControl == &m_btnSpace)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SPACE);
    }
    else if (pControl == &m_btnClear)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CLEAR);
    }
    else if (pControl == &m_btnDefault)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_DEFAULT);
    }
}

// PC 0x0052FD90
void CGuiKeyBoardSymbols::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_KEYBOARD);
}

// PC 0x0052FDB0
void CGuiKeyBoardSymbols::SetSymbolLabels()
{
    CExoString sText("                          ");
    CExoString sColumn("Label");
    C2DA* pSymbols = g_pRules->Get2DArrays()->Get2DA(TWODA_EXTENDCHARS);
    if (pSymbols == NULL)
    {
        for (int nIndex = 0; nIndex < m_nNumSymbols; nIndex++)
        {
            sText.Format("%c", nIndex + 'A');
            m_abtnSymbols[nIndex].m_cText.m_cParams.SetText(sText);
        }
    }
    else
    {
        CExoString sUnused;
        WCHAR wsCharacter[2] = L" ";
        char sCharacter[5];
        for (int nIndex = 0; nIndex < m_nNumSymbols; nIndex++)
        {
            int nCharacter;
            pSymbols->GetINTEntry(nIndex, sColumn, &nCharacter);
            wsCharacter[0] = (WCHAR)nCharacter;
            int nLength = WideCharToMultiByte(CP_UTF8, 0, wsCharacter, 1, sCharacter, 0, NULL, NULL);
            if (nLength > 0)
            {
                WideCharToMultiByte(CP_UTF8, 0, wsCharacter, 1, sCharacter, 5, NULL, NULL);
                sCharacter[nLength] = 0;
                sText = sCharacter;
                m_abtnSymbols[nIndex].m_cText.m_cParams.SetText(sText);
            }
        }
    }
}

// PC 0x00530960
void CGuiKeyBoardSymbols::OnExitKeyboard(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        if (m_sText != m_sOriginalText)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CManagerWarriors* pWarriorsManager = m_pManager->AsWarriorsManager();
            CPanelConfirmation* pConfirm = (CPanelConfirmation*)pWarriorsManager->GetPanel(PANEL_CONFIRMATION);
            pConfirm->SetTextLabel(STRREF_DISCARD_NAME);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoardSymbols::OnCancelAccept);
        }
        else
        {
            OnCancelAccept(NULL, 1);
        }
    }
}

// PC 0x0052FF80
void CGuiKeyBoardSymbols::SetMoveTo()
{
    m_btnClear.SetMoveToControl(GUI_NAVIGATE_UP, &m_btnDefault);
    m_btnClear.SetMoveToControl(GUI_NAVIGATE_DOWN, &m_btnBackspace);
    m_btnDefault.SetMoveToControl(GUI_NAVIGATE_DOWN, &m_btnClear);
    m_btnSpace.SetMoveToControl(GUI_NAVIGATE_UP, &m_abtnSymbols[m_nNumSymbols - 1]);
    m_btnSpace.SetMoveToControl(GUI_NAVIGATE_DOWN, &m_btnDefault);
    m_btnBackspace.SetMoveToControl(GUI_NAVIGATE_DOWN, &m_btnCancel);
    m_btnCancel.SetMoveToControl(GUI_NAVIGATE_UP, &m_btnBackspace);
    m_btnCancel.SetMoveToControl(GUI_NAVIGATE_DOWN, &m_abtnSymbols[0]);
    m_btnCancel.SetMoveToControl(GUI_NAVIGATE_RIGHT, &m_btnDone);
    m_btnDone.SetMoveToControl(GUI_NAVIGATE_UP, &m_btnBackspace);
    m_btnDone.SetMoveToControl(GUI_NAVIGATE_DOWN, &m_abtnSymbols[0]);
    m_btnDone.SetMoveToControl(GUI_NAVIGATE_RIGHT, &m_btnAlpha);
    m_btnDone.SetMoveToControl(GUI_NAVIGATE_LEFT, &m_btnCancel);
    m_btnAlpha.SetMoveToControl(GUI_NAVIGATE_UP, &m_btnBackspace);
    m_btnAlpha.SetMoveToControl(GUI_NAVIGATE_DOWN, &m_abtnSymbols[0]);
    m_btnAlpha.SetMoveToControl(GUI_NAVIGATE_LEFT, &m_btnDone);

    for (int nIndex = 0; nIndex < m_nNumSymbols; nIndex++)
    {
        int nRow = nIndex / KEYBOARD_SYMBOLS_PER_ROW;
        int nColumn = nIndex % KEYBOARD_SYMBOLS_PER_ROW;
        if (nRow == 0)
        {
            m_abtnSymbols[nIndex].SetMoveToControl(GUI_NAVIGATE_UP, &m_btnCancel);
        }
        else
        {
            m_abtnSymbols[nIndex].SetMoveToControl(GUI_NAVIGATE_UP, &m_abtnSymbols[(m_nNumRows + nRow - 1) % m_nNumRows * KEYBOARD_SYMBOLS_PER_ROW + nColumn]);
        }
        if (nRow == m_nNumRows - 1)
        {
            m_abtnSymbols[nIndex].SetMoveToControl(GUI_NAVIGATE_DOWN, &m_btnSpace);
        }
        else
        {
            m_abtnSymbols[nIndex].SetMoveToControl(GUI_NAVIGATE_DOWN, &m_abtnSymbols[(nRow + 1) % m_nNumRows * KEYBOARD_SYMBOLS_PER_ROW + nColumn]);
        }
        m_abtnSymbols[nIndex].SetMoveToControl(GUI_NAVIGATE_LEFT, nColumn == 0 ? &m_abtnSymbols[nRow * KEYBOARD_SYMBOLS_PER_ROW + KEYBOARD_SYMBOLS_PER_ROW - 1] : &m_abtnSymbols[nIndex - 1]);
        m_abtnSymbols[nIndex].SetMoveToControl(GUI_NAVIGATE_RIGHT, nColumn == KEYBOARD_SYMBOLS_PER_ROW - 1 ? &m_abtnSymbols[nRow * KEYBOARD_SYMBOLS_PER_ROW] : &m_abtnSymbols[nIndex + 1]);
    }
}

// PC 0x005301B0
void CGuiKeyBoardSymbols::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        if (m_pBackObject != NULL && m_pfnBack != NULL)
        {
            (m_pBackObject->*m_pfnBack)(m_sText);
        }
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_KEYBOARD_SYMBOLS);
    }
}

// PC 0x005309F0
void CGuiKeyBoardSymbols::OnSpaceBar(CGuiControl* pControl, long nParam)
{
    if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && m_sText.GetLength() < KEYBOARD_MAX_TEXT_LENGTH)
    {
        CExoString sSpace(" ");
        SetDefaultText(m_sText + sSpace);
    }
}

// PC 0x00530200
void CGuiKeyBoardSymbols::OnCancelAccept(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONFIRMATION);
    if (m_pCancelObject != NULL && m_pfnCancel != NULL)
    {
        (m_pCancelObject->*m_pfnCancel)(m_sText);
    }
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_KEYBOARD_SYMBOLS);
    CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
    if (pManager->m_pKeyBoard != NULL)
    {
        pManager->m_pKeyBoard->SetToBeDeleted(FALSE);
        pManager->m_pKeyBoard = NULL;
    }
}

void CGuiKeyBoardSymbols::OnSelectButton(CGuiControl* pControl, long nParam)
{
}

// PC 0x00530AA0
void CGuiKeyBoardSymbols::OnSymbolButton(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1 && pControl->AsButton() != NULL)
    {
        CGuiButton* pButton = pControl->AsButton();
        if (m_sText.GetLength() < KEYBOARD_MAX_TEXT_LENGTH)
        {
            SetDefaultText(m_sText + pButton->m_cText.m_cParams.m_sText);
        }
    }
}

// PC 0x00530270
void CGuiKeyBoardSymbols::OnDoneButton(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        CExoString sText = m_sText;
        while (sText.GetLength() > 0 && sText[0] == ' ')
        {
            CExoString sRest = sText.SubString(1, -1);
            sText = sRest;
        }
        if (sText.GetLength() <= 0)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CManagerWarriors* pWarriorsManager = m_pManager->AsWarriorsManager();
            CPanelConfirmation* pConfirm = (CPanelConfirmation*)pWarriorsManager->GetPanel(PANEL_CONFIRMATION);
            pConfirm->SetTextLabel(STRREF_ENTER_NAME);
            pConfirm->HideCancelButton(TRUE);
        }
        else
        {
            g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_A_BUTTON);
            if (m_pDoneObject != NULL && m_pfnDone != NULL)
            {
                (m_pDoneObject->*m_pfnDone)(m_sText);
            }
            CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
            if (pManager->m_pKeyBoard != NULL)
            {
                pManager->m_pKeyBoard->SetToBeDeleted(FALSE);
                pManager->m_pKeyBoard = NULL;
            }
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_KEYBOARD_SYMBOLS);
        }
    }
}

// PC 0x00530B40
void CGuiKeyBoardSymbols::OnBackSpace(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        int nLength = m_sText.GetLength();
        if (nLength > 6)
        {
            nLength = 6;
        }
        int nCharacterLength = 1;
        CExoString sEnd = m_sText.Right(nLength);
        if (nLength == 0)
        {
            return;
        }
        if (!(sEnd.CStr()[nLength - 1] & 0x80))
        {
            nCharacterLength = 1;
        }
        else
        {
            if (nLength > 1)
            {
                int nPosition = nLength - 1;
                do
                {
                    if (sEnd.CStr()[nPosition] & 0x80)
                    {
                        nCharacterLength++;
                        nPosition--;
                    }
                }
                while ((sEnd.CStr()[nPosition] & 0xC0) != 0xC0 && nCharacterLength < nLength);
            }
        }
        SetDefaultText(m_sText.Left(m_sText.GetLength() - nCharacterLength));
    }
}

// PC 0x00530C80
void CGuiKeyBoardSymbols::OnClear(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        CExoString sEmpty("");
        SetDefaultText(sEmpty);
    }
}

// PC 0x00530CF0
void CGuiKeyBoardSymbols::OnDefault(CGuiControl* pControl, long nParam)
{
    SetDefaultText(m_sOriginalText);
}

// PC 0x005303D0
void CGuiKeyBoardSymbols::SetDefaultText(const CExoString& sText)
{
    m_sText = sText;
    CExoString sDisplay = m_sText;
    if (sDisplay.GetLength() < KEYBOARD_MAX_TEXT_LENGTH)
    {
        CExoString sCursor("_");
        sDisplay = sDisplay + sCursor;
    }
    m_lblText.m_cText.m_cParams.SetText(sDisplay);
}

void CGuiKeyBoardSymbols::AddEventBACK(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent)
{
    m_pBackObject = pObject;
    m_pfnBack = pfnEvent;
}

void CGuiKeyBoardSymbols::AddEventDONE(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent)
{
    m_pDoneObject = pObject;
    m_pfnDone = pfnEvent;
}

void CGuiKeyBoardSymbols::AddEventCANCEL(CGuiObject* pObject, PFNKEYBOARDEVENT pfnEvent)
{
    m_pCancelObject = pObject;
    m_pfnCancel = pfnEvent;
}

// PC 0x005304B0
inline void CGuiKeyBoard::OnSymbolsDone(const CExoString& sText)
{
    SetVisible(TRUE);
    SetDefaultText(sText);
}

// PC 0x005304D0
void CGuiKeyBoard::OnSymbols(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_KEYBOARD_SYMBOLS, 0);
        g_pAppBase->GetGuiManager()->GetKeyBoardSymbols()->SetOriginalText(m_sOriginalText);
        g_pAppBase->GetGuiManager()->GetKeyBoardSymbols()->SetDefaultText(m_sText);
        CGuiKeyBoardSymbols* pSymbols = (CGuiKeyBoardSymbols*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_KEYBOARD_SYMBOLS);
        pSymbols->AddEventBACK(this, (PFNKEYBOARDEVENT)&CGuiKeyBoard::OnSymbolsDone);
        pSymbols = (CGuiKeyBoardSymbols*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_KEYBOARD_SYMBOLS);
        pSymbols->AddEventDONE(m_pDoneObject, m_pfnDone);
        pSymbols = (CGuiKeyBoardSymbols*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_KEYBOARD_SYMBOLS);
        pSymbols->AddEventCANCEL(this, (PFNKEYBOARDEVENT)&CGuiKeyBoard::OnSymbolsCancel);
        SetVisible(FALSE);
        m_bTriggerPressed = FALSE;
    }
}

void CGuiKeyBoard::OnCapsTrigger(CGuiControl* pControl, long nParam)
{
}

// PC 0x00530600
void CGuiKeyBoard::OnClear(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        CExoString sEmpty("");
        SetDefaultText(sEmpty);
    }
}

// PC 0x00530670
void CGuiKeyBoard::OnRandom(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        SetDefaultText(GetRandomName());
    }
}

// PC 0x005306D0
void CGuiKeyBoard::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        if (m_sText != m_sOriginalText)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CManagerWarriors* pWarriorsManager = m_pManager->AsWarriorsManager();
            CPanelConfirmation* pConfirm = (CPanelConfirmation*)pWarriorsManager->GetPanel(PANEL_CONFIRMATION);
            pConfirm->SetTextLabel(STRREF_DISCARD_NAME);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiKeyBoard::OnCancelAccept);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiKeyBoard::OnCancelAccept);
        }
        else
        {
            OnCancelAccept(NULL, 1);
        }
    }
}
