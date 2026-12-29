///////////////////////////////////////////////////////////////////////////////
//  cchapterscreen.cpp
//
//  The title and the text shown between two chapters of the game.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include "exobase.h"
#include "exotlktable.h"
#include "cchapterscreen.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cflashinggem.h"

#define STRREF_HELP_DONE            130068

#define CHAPTER_TEXT_ALIGNMENT_TOP_LEFT     9
#define CHAPTER_TEXT_ALIGNMENT_TOP_CENTER   10

// PC 0x00517D50
void CGuiChapterScreen::OnEnter(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        if (pControl == &m_btnDone)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_DONE);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText("");
        }
    }
}

// PC 0x00517DF0
void CGuiChapterScreen::OnExit(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText("");
    }
}

// PC 0x00518380
CGuiChapterScreen::CGuiChapterScreen(CManagerWarriors* pManager, CResRef& cLayout)
    : CGuiPanel(pManager)
{
    if (stricmp(cLayout.GetResRefStr(), "chapnarrow") == 0)
    {
        StartLoadFromLayout("lti_chapnarrow");
    }
    else
    {
        StartLoadFromLayout(cLayout);
    }
    InitControl(m_lbText, "ListBoxText", TRUE);
    m_lbText.SetOversizedScrolling();
    InitControl(m_btnDone, "ButtonDone", TRUE);
    m_btnDone.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiChapterScreen::OnSkip);
    m_btnDone.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiChapterScreen::OnSkip);
    m_btnDone.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiChapterScreen::OnEnter);
    m_btnDone.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiChapterScreen::OnExit);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CGuiChapterScreen::OnSkip);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CGuiChapterScreen::OnSkip);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiChapterScreen::OnSkip);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CGuiChapterScreen::OnRStickUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CGuiChapterScreen::OnRStickDown);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CGuiChapterScreen::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CGuiChapterScreen::OnRStickDown);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CGuiChapterScreen::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CGuiChapterScreen::OnPageDown);
    AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CGuiChapterScreen::OnMouseMove);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lblText, "LabelText", TRUE);
    StopLoadFromLayout();
    m_lblText.SetEnabledFlag(FALSE);
    m_nReserved3312 = 0;
    CGuiManager::m_MouseInfo.ShowMouseCursor();
}

// PC 0x00517E60
void CGuiChapterScreen::OnMouseMove(CGuiControl* pControl, long nParam)
{
    CGuiManager::m_MouseInfo.ShowMouseCursor();
}

// PC 0x00517E70
void CGuiChapterScreen::OnRStickUp(CGuiControl* pControl, long nParam)
{
    m_lbText.HandleInputEvent(GUIEVENT_UP, 1);
}

// PC 0x00517E90
void CGuiChapterScreen::OnRStickDown(CGuiControl* pControl, long nParam)
{
    m_lbText.HandleInputEvent(GUIEVENT_DOWN, 1);
}

// PC 0x00517EB0
void CGuiChapterScreen::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbText.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x00517ED0
void CGuiChapterScreen::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbText.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x00517FD0
CGuiChapterScreen::~CGuiChapterScreen()
{
}

// PC 0x005182A0
void CGuiChapterScreen::OnSkip(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_bPassInputToControl = FALSE;
        if (m_bSkippable)
        {
            if (m_lChapters.Count() > 0)
            {
                CChapterInfo* pChapter = (CChapterInfo*)m_lChapters.GetHead();
                m_lChapters.RemoveHead();
                Display(pChapter->m_nTitle, pChapter->m_nText, pChapter->m_sSound, pChapter->m_fScrollSpeed, pChapter->m_bSkippable, pChapter->m_cBackground, pChapter->m_bOverrideTitleColor, pChapter->m_vTitleColor, pChapter->m_bOverrideTextColor, pChapter->m_vTextColor, pChapter->m_bCenter);
                delete pChapter;
            }
            else
            {
                g_pAppBase->GetGuiManager()->HideChapterScreen();
            }
        }
    }
}

// PC 0x00518080
void CGuiChapterScreen::Display(unsigned long nTitle, unsigned long nText, const CExoString& sSound, float fScrollSpeed, BOOL bSkippable, CResRef cBackground, BOOL bOverrideTitleColor, const Vector& vTitleColor, BOOL bOverrideTextColor, const Vector& vTextColor, BOOL bCenter)
{
    m_bSkippable = bSkippable;
    m_nReserved3304 = -1;
    m_lblTitle.m_cText.m_cParams.SetStrRef(nTitle);
    if (bOverrideTitleColor)
    {
        m_lblTitle.m_cText.m_cParams.SetColor(vTitleColor);
    }
    STR_RES strText;
    if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetPlayerCreature())
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
        pTlkTable->Fetch(nText, strText, pPlayer->GetGender(), TRUE, FALSE);
    }
    else
    {
        g_pExoBase->GetTlkTable()->Fetch(nText, strText, 0, TRUE, FALSE);
    }
    m_lblText.m_cText.m_cParams.SetText(strText.m_sString);
    CGuiExtent cExtent = m_lbText.m_cExtent;
    int nHeight = m_lblText.m_cText.GetIdealHeight(-1);
    if (nHeight == 0)
    {
        nHeight = 1;
    }
    cExtent.m_nHeight = nHeight;
    m_lblText.SetExtent(cExtent);
    CGuiControl* pText = &m_lblText;
    m_lbText.AddControls(&pText, 1, FALSE, FALSE, FALSE, TRUE);
    if (bOverrideTextColor)
    {
        m_lblText.m_cText.m_cParams.SetColor(vTextColor);
        m_btnDone.m_cText.m_cParams.SetColor(vTextColor);
    }
    if (bCenter)
    {
        m_lblText.m_cText.SetAlignment(CHAPTER_TEXT_ALIGNMENT_TOP_CENTER);
    }
    else
    {
        m_lblText.m_cText.SetAlignment(CHAPTER_TEXT_ALIGNMENT_TOP_LEFT);
    }
    m_btnDone.SetEnabledFlag(m_bSkippable);
    if (cBackground.IsValid())
    {
        SetBackground(cBackground);
    }
    SetActiveControl(&m_btnDone, FALSE);
    CGuiManager::m_MouseInfo.ShowMouseCursor();
}

void CGuiChapterScreen::OnScrollDone(CGuiControl* pControl, long nParam)
{
    m_bSkippable = TRUE;
    m_btnDone.SetEnabledFlag(TRUE);
}

void CGuiChapterScreen::OnMouseWheelUp(CGuiControl* pControl, long nParam)
{
}

void CGuiChapterScreen::OnMouseWheelDown(CGuiControl* pControl, long nParam)
{
}
