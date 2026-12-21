///////////////////////////////////////////////////////////////////////////////
//  cpanelfocusstats.cpp
//
//  The effects of the focus of the player.
///////////////////////////////////////////////////////////////////////////////

#include "cpanelfocusstats.h"

#include "cappbase.h"
#include "ccampaign.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cplayercreature.h"
#include "exo2da.h"

// The columns of focuseffects.2da
#define FOCUSEFFECTS_FOCUS          1
#define FOCUSEFFECTS_TITLE          4
#define FOCUSEFFECTS_DESCRIPTION    5

// PC 0x00551430
void CPanelFocusStats::Update(float fElapsed)
{
    CGuiPanel::Update(fElapsed);
    if (m_bPlaceCurFocus && m_pbFocus.m_cFill.m_cEventScheduler.GetNumPendingEvents() == 0)
    {
        CGuiExtent cExtent = m_lblCurFocus.m_cExtent;
        CGuiExtent cFill = m_pbFocus.m_cFill.m_cExtent;
        cExtent.m_nWidth = m_lblCurFocus.m_cText.GetIdealWidth(1);
        cExtent.m_nLeft = cFill.m_nLeft + cFill.m_nWidth - cExtent.m_nWidth;
        if (cExtent.m_nLeft < cFill.m_nLeft)
        {
            cExtent.m_nLeft = cFill.m_nLeft;
        }
        m_lblCurFocus.SetExtent(cExtent);
        m_bPlaceCurFocus = FALSE;
    }
}

// PC 0x005514E0
void CPanelFocusStats::OnB(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_FOCUS_STATS);
}

// PC 0x00551500
void CPanelFocusStats::OnStatButton(CGuiControl* pControl, long nParam)
{
    unsigned int nStrRef = pControl->m_nUserData;
    m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirmation = m_pManager->AsWarriorsManager()->GetConfirmation();
    pConfirmation->SetTextLabel(nStrRef);
    pConfirmation->HideCancelButton(TRUE);
}

// PC 0x00551550
void CPanelFocusStats::InitBar()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nCount = m_p2DA->GetNumRows();
    int nValue;
    int nMaxFocus = m_p2DA->GetINTEntry(nCount - 1, FOCUSEFFECTS_FOCUS, &nValue) ? nValue : 0;
    int nFocus = pPlayer->m_cFocus.m_fStatMax;
    m_pbFocus.SetMaxValue(nMaxFocus);
    m_pbFocus.SetCurValue(nFocus, 0.0f);
    m_lblCurFocus.m_cText.m_cParams.SetText(CExoString(nFocus));
    m_bPlaceCurFocus = TRUE;
}

// PC 0x00551640
CPanelFocusStats::~CPanelFocusStats()
{
    delete m_p2DA;
    m_p2DA = NULL;
}

// PC 0x005517D0
void CPanelFocusStats::InitStats()
{
    int nFocus = (int)g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cFocus.m_fStatMax;
    int nCount = m_p2DA->GetNumRows();
    int nStat = 0;
    m_lButtons.SetSize(nCount);
    m_lValues.SetSize(nCount);
    CExoString sButton("bStat");
    CExoString sLabel("LabelStatNum");
    CExoString sName;
    for (int nRow = 0; nRow < nCount; nRow++)
    {
        int nTitle;
        if (m_p2DA->GetINTEntry(nRow, FOCUSEFFECTS_TITLE, &nTitle) && nTitle != 0)
        {
            int nStrRef;
            int nDescription = m_p2DA->GetINTEntry(nRow, FOCUSEFFECTS_DESCRIPTION, &nStrRef) ? nStrRef : 0;
            int nValue;
            int nStatFocus = m_p2DA->GetINTEntry(nRow, FOCUSEFFECTS_FOCUS, &nValue) ? nValue : 0;
            sName = CExoString(nStat) + sButton;
            InitControl(m_lButtons[nStat], sName, TRUE);
            m_lButtons[nStat].m_cText.m_cParams.SetStrRef(nTitle);
            CGuiButton& cButton = m_lButtons[nStat];
            cButton.m_nUserData = nDescription;
            AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelFocusStats::OnStatButton);
            sName = sLabel + CExoString(nStat);
            InitControl(m_lValues.element[nStat], sName, TRUE);
            m_lValues[nStat].m_cText.m_cParams.SetText(CExoString(nStatFocus));
            if (nStat == 0)
            {
                m_vDefaultColor = m_lValues[0].m_cText.m_cParams.m_vColor;
            }
            if (nFocus >= nStatFocus)
            {
                m_lButtons[nStat].m_cText.m_cParams.SetColor(Vector(0.91f, 0.91f, 0.91f));
                m_lValues[nStat].m_cText.m_cParams.SetColor(Vector(0.91f, 0.91f, 0.91f));
            }
            else
            {
                m_lButtons[nStat].m_cText.m_cParams.SetColor(m_vDefaultColor);
                m_lValues[nStat].m_cText.m_cParams.SetColor(m_vDefaultColor);
            }
            nStat++;
        }
    }
}

// PC 0x00551D20
CPanelFocusStats::CPanelFocusStats(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_bPlaceCurFocus = FALSE;
    m_p2DA = new C2DA("focuseffects", FALSE);
    m_p2DA->Load2DArray();
    StartLoadFromLayout("focusstat");
    InitControl(m_lblTitle, "lTitle", TRUE);
    InitControl(m_pbFocus, "pbFocus", TRUE);
    m_pbFocus.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    InitControl(m_lblStatTitle, "lStatTitle", TRUE);
    InitControl(m_lblCurFocus, "lCurFocus", TRUE);
    InitControl(m_lblB, "lB", TRUE);
    InitControl(m_lblBText, "lBText", TRUE);
    InitControl(m_lblA, "la", TRUE);
    InitControl(m_lblAText, "latext", TRUE);
    InitControl(m_lblDPad, "ldpad", TRUE);
    InitControl(m_lblDPadText, "ldpadtext", TRUE);
    InitStats();
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelFocusStats::OnB);
    StopLoadFromLayout();
    InitBar();
    SetActiveControl(&m_lButtons[0], FALSE);
}
