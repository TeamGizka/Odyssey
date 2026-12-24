#include "swguiskillflowchart.h"
#include "guiingame.h"
#include "exoresman.h"
#include "nwccreaturestats.h"
#include "nwscreaturestats.h"
#include "nwrules.h"
#include "nwfeat.h"
#include "nwspell.h"

#define SWGUISKILLFLOWCHART_DEBUG 0

// PC 0x006CCC40  Xbox 0x000EF170
void CSWGuiSkillFlow::Draw(float fElapsed)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        if (m_aSkills[i].m_nSkill != -1)
        {
            m_aSkills[i].m_cRightImage.Draw(fElapsed);
            m_aSkills[i].m_cLeftImage.Draw(fElapsed);
            m_aSkills[i].m_cBorder.Draw(fElapsed);
        }
    }
    for (i = 0; i < 2; i++)
    {
        if (m_aSkills[i + 1].m_nSkill != -1)
        {
            m_aArrows[i].Draw(fElapsed);
        }
    }
}
// PC 0x006CCCC0  Xbox 0x000EF6C0
CSWGuiSkillFlow::CSWGuiSkillFlow()
{
    int i;

    for (i = 0; i < 3; i++)
    {
#ifdef _XBOX
        m_aSkills[i].m_cBorder.m_cParams.SetCornerImage("border2d", FALSE);
        m_aSkills[i].m_cBorder.m_cParams.SetEdgeImage("border1d", FALSE);
#else
        CResRef cCorner("border2d");
        m_aSkills[i].m_cBorder.m_cParams.SetCornerImage(cCorner, FALSE);
        CResRef cEdge("border1d");
        m_aSkills[i].m_cBorder.m_cParams.SetEdgeImage(cEdge, FALSE);
#endif
        m_aSkills[i].m_cLeftImage.m_cParams.SetDrawStyle(1);
        m_aSkills[i].m_cLeftImage.m_cParams.SetAlignment(CSWGuiTextParams::ALIGNMENT_CENTER);
#ifdef _XBOX
        m_aSkills[i].m_cRightImage.m_cParams.SetImage("lbl_indent", FALSE);
#else
        CResRef cIndent("lbl_indent");
        m_aSkills[i].m_cRightImage.m_cParams.SetImage(cIndent, FALSE);
#endif
    }
    for (i = 0; i < 2; i++)
    {
        m_aArrows[i].m_cParams.SetDrawStyle(1);
        m_aArrows[i].m_cParams.SetAlignment(CSWGuiTextParams::ALIGNMENT_CENTER);
#ifdef _XBOX
        m_aArrows[i].m_cParams.SetImage("lbl_skarr", FALSE);
#else
        CResRef cArrow("lbl_skarr");
        m_aArrows[i].m_cParams.SetImage(cArrow, FALSE);
#endif
    }
    for (i = 0; i < 3; i++)
    {
        m_aSkills[i].m_bSelected = 0;
        m_aSkills[i].m_nSkill = -1;
        m_aSkills[i].m_nStatus = 0;
    }
}
// Dead code: not in the PC executable
void CSWGuiSkillFlow::Clear()
{
    int i;

    for (i = 0; i < 3; i++)
    {
        m_aSkills[i].m_bSelected = 0;
        m_aSkills[i].m_nSkill = -1;
        m_aSkills[i].m_nStatus = 0;
    }
}
// PC 0x006CCE30  Xbox 0x000EF1F0
void CSWGuiSkillFlow::SetExtent(const CSWGuiExtent& cExtent)
{
#ifndef _XBOX
    if (SWGUISKILLFLOWCHART_DEBUG)
    {
        EXOLOG("CSWGuiSkillFlow::SetExtent() children contains %d\n", m_lChildren.Contains(NULL));
    }
#endif
    CSWGuiExtent cSkillExtent;
    cSkillExtent.m_nLeft = cExtent.m_nLeft;
    cSkillExtent.m_nTop = cExtent.m_nTop;
    cSkillExtent.m_nWidth = cExtent.m_nHeight;
    cSkillExtent.m_nHeight = cExtent.m_nHeight;
    CSWGuiExtent cArrowExtent;
    cArrowExtent.m_nLeft = 0;
    cArrowExtent.m_nTop = 0;
    cArrowExtent.m_nWidth = 32;
    cArrowExtent.m_nHeight = 32;
    int i;

    m_aSkills[0].m_cBorder.SetExtent(cSkillExtent);
    m_aSkills[0].m_cRightImage.SetExtent(cSkillExtent);

    cSkillExtent.m_nLeft =
        cExtent.m_nLeft + (cExtent.m_nWidth - cExtent.m_nHeight) / 2;
    m_aSkills[1].m_cBorder.SetExtent(cSkillExtent);
    m_aSkills[1].m_cRightImage.SetExtent(cSkillExtent);

    cSkillExtent.m_nLeft =
        cExtent.m_nLeft + cExtent.m_nWidth - cExtent.m_nHeight;
    m_aSkills[2].m_cBorder.SetExtent(cSkillExtent);
    m_aSkills[2].m_cRightImage.SetExtent(cSkillExtent);

    cArrowExtent.m_nTop = cExtent.m_nTop + (cExtent.m_nHeight - 32) / 2;
    cArrowExtent.m_nLeft =
        cExtent.m_nLeft + (cExtent.m_nWidth + cExtent.m_nHeight) / 4 - 16;
    m_aArrows[0].SetExtent(cArrowExtent);

    cArrowExtent.m_nLeft =
        cExtent.m_nLeft + (3 * cExtent.m_nWidth - cExtent.m_nHeight) / 4 - 16;
    m_aArrows[1].SetExtent(cArrowExtent);

    for (i = 0; i < 3; i++)
    {
        m_aSkills[i].m_cLeftImage.SetExtent(
            m_aSkills[i].m_cBorder.GetInnerExtent());
    }
    m_cExtent = cExtent;
}
// PC 0x006CD4C0  Xbox 0x000EF8D0
void CSWGuiSkillFlow::SetSkillSelected(unsigned char nSkill, BOOL bSelected)
{
    if (SWGUISKILLFLOWCHART_DEBUG)
    {
        EXOLOG("CSWGuiSkillFlow::SetSkillSelected() selected %d\n", bSelected);
    }
    if (m_aSkills[nSkill].m_bSelected != bSelected)
    {
        m_aSkills[nSkill].m_bSelected = bSelected;
        SetSkillStatus(nSkill, m_aSkills[nSkill].m_nStatus);
    }
}
// PC 0x006CD510  Xbox 0x000EF920
CSWGuiSkillFlowChart::CSWGuiSkillFlowChart()
{
    m_nSelectedCol = 0;
    m_nSelectedRow = 0;
}
// PC 0x006CD530  Xbox 0x000EF940
CSWGuiSkillFlowChart::~CSWGuiSkillFlowChart()
{
    ClearChart();
}
// PC 0x006CD590  Xbox 0x000EF9A0
void CSWGuiSkillFlowChart::BuildSortedPowerList(
    CExoArrayList<unsigned long>& lstPowers)
{
    int nSpell;
    int i;
    BOOL bInserted;
    CSWSpell* pSpell;
    CSWSpell* pOther;

    for (nSpell = 0; nSpell < g_pRules->m_pSpellArray->m_nNumSpells; nSpell++)
    {
        pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
        if (pSpell == NULL ||
            pSpell->m_nUserType != CSWSpell::USER_TYPE_FORCE_POWER ||
            pSpell->m_nNameStrRef == 0)
        {
            continue;
        }
        bInserted = FALSE;
        for (i = 0; i < lstPowers.num; i++)
        {
            unsigned long nPower = lstPowers[i];
            pOther = g_pRules->m_pSpellArray->GetSpell(nPower);
            if (pOther != NULL)
            {
                if (pOther->GetPriority(0) > pSpell->GetPriority(0))
                {
                    bInserted = TRUE;
                    break;
                }
                if (pOther->GetPriority(0) == pSpell->GetPriority(0))
                {
                    int nPowerTier = pSpell->GetSubRadialSpell(0) / CSWSpell::SUBRADIAL_TYPE_SCALE;
                    if ((pOther->GetSubRadialSpell(0) / CSWSpell::SUBRADIAL_TYPE_SCALE) < nPowerTier)
                    {
                        bInserted = TRUE;
                        break;
                    }
                    nPowerTier = pSpell->GetSubRadialSpell(0) / CSWSpell::SUBRADIAL_TYPE_SCALE;
                    if ((pOther->GetSubRadialSpell(0) / CSWSpell::SUBRADIAL_TYPE_SCALE) == nPowerTier &&
                        pOther->GetSlot(0) > pSpell->GetSlot(0))
                    {
                        bInserted = TRUE;
                        break;
                    }
                }
            }
        }
        if (bInserted)
        {
            lstPowers.Insert(nSpell, i);
        }
        else
        {
            lstPowers.Add(nSpell);
        }
    }
}
// PC 0x006CD7E0  Xbox 0x000EFBF0
void CSWGuiSkillFlowChart::AddPowerSet(unsigned long nPower1,
                                      unsigned long nPower2,
                                      unsigned long nPower3)
{
    CResRef resIcon;
    CSWGuiSkillFlow* pFlow = new CSWGuiSkillFlow;
    unsigned long aPowers[3] = {nPower1, nPower2, nPower3};

    for (int i = 0; i < 3; i++)
    {
        CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(aPowers[i]);
        if (pSpell != NULL)
            resIcon = pSpell->m_resIcon;
        else
            resIcon = "";
        pFlow->SetSkillInfo(i, aPowers[i], resIcon);
    }
    {
        CSWGuiExtent cExtent;
        cExtent.m_nLeft = 0;
        cExtent.m_nTop = 0;
        cExtent.m_nWidth = 242;
        cExtent.m_nHeight = 40;
        pFlow->SetExtent(cExtent);
    }
    m_cFlows.Add(pFlow);
}
// PC 0x006CD960  Xbox 0x000EFD80
void CSWGuiSkillFlowChart::BuildSortedFeatList(
    CExoArrayList<unsigned short>& cFeats)
{
    for (int nFeat = 0; nFeat < g_pRules->m_nNumFeats; nFeat++)
    {
        CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
        if (pFeat != NULL && pFeat->m_nNameStrRef != 0)
        {
            int nDepth = pFeat->m_nPrereqFeat1 == CSWFeat::FEAT_INVALID ? 0 :
                (pFeat->m_nPrereqFeat2 == CSWFeat::FEAT_INVALID ? 1 : 2);
            int nIndex;
            for (nIndex = 0; ; nIndex++)
            {
                if (nIndex < cFeats.num)
                {
                    CSWFeat* pListedFeat = g_pRules->GetFeat(cFeats[nIndex]);
                    if (pListedFeat != NULL)
                    {
                        int nListedDepth =
                            pListedFeat->m_nPrereqFeat1 == CSWFeat::FEAT_INVALID ? 0 :
                            (pListedFeat->m_nPrereqFeat2 == CSWFeat::FEAT_INVALID ? 1 : 2);
                        if (nListedDepth > nDepth)
                        {
                            cFeats.Insert(nFeat, nIndex);
                            break;
                        }
                    }
                }
                else
                {
                    cFeats.Add(nFeat);
                    break;
                }
            }
        }
    }
}

// PC 0x006CDA80  Xbox 0x000EFEA0
void CSWGuiSkillFlowChart::AddFeatSet(unsigned long nFeat1,
                                     unsigned long nFeat2,
                                     unsigned long nFeat3)
{
    CResRef resIcon;
    CSWGuiSkillFlow* pFlow = new CSWGuiSkillFlow;
    unsigned long aFeats[3] = {nFeat1, nFeat2, nFeat3};

    for (int i = 0; i < 3; i++)
    {
        CSWFeat* pFeat = g_pRules->GetFeat(aFeats[i]);
        if (pFeat != NULL)
            resIcon = pFeat->m_cIcon;
        else
            resIcon = "";
        pFlow->SetSkillInfo(i, aFeats[i], resIcon);
    }
    {
        CSWGuiExtent cExtent;
        cExtent.m_nLeft = 0;
        cExtent.m_nTop = 0;
        cExtent.m_nWidth = 242;
        cExtent.m_nHeight = 40;
        pFlow->SetExtent(cExtent);
    }
    m_cFlows.Add(pFlow);
}
// PC 0x006CDC00  Xbox 0x000F0030
void CSWGuiSkillFlowChart::SetSelectedSkill(unsigned long nSkill)
{
    int i;
    int nIndex;
    int j;

    for (i = 0; i < m_cFlows.num; i++)
    {
        nIndex = -1;
        for (j = 0; j < 3; j++)
        {
            if (static_cast<CSWGuiSkillFlow*>(m_cFlows[i])
                    ->m_aSkills[j]
                    .m_nSkill == nSkill)
            {
                nIndex = j;
                break;
            }
        }
        if (nIndex != -1)
        {
            if (m_nSelectedCol != nIndex || m_nSelectedRow != i)
            {
                static_cast<CSWGuiSkillFlow*>(m_cFlows[m_nSelectedRow])
                    ->SetSkillSelected(m_nSelectedCol, FALSE);
                m_nSelectedCol = nIndex;
                m_nSelectedRow = i;
            }
            static_cast<CSWGuiSkillFlow*>(m_cFlows[m_nSelectedRow])
                ->SetSkillSelected(m_nSelectedCol, TRUE);
            return;
        }
    }
}
// PC 0x006CDD10  Xbox 0x000F0140
int CSWGuiSkillFlowChart::SetTopLeft()
{
    CSWGuiSkillFlow* pFlow;

    if (m_nSelectedCol != 0 || m_nSelectedRow != 0)
    {
        if (m_nSelectedRow < m_cFlows.num)
        {
            static_cast<CSWGuiSkillFlow*>(m_cFlows[m_nSelectedRow])
                ->SetSkillSelected(m_nSelectedCol, FALSE);
        }
        m_nSelectedRow = 0;
        m_nSelectedCol = 0;
    }
    if (m_cFlows.num > 0)
    {
        pFlow = static_cast<CSWGuiSkillFlow*>(m_cFlows[0]);
        if (!pFlow->m_aSkills[0].m_bSelected)
        {
            pFlow->m_aSkills[0].m_bSelected = 1;
            pFlow->SetSkillStatus(0, pFlow->m_aSkills[0].m_nStatus);
        }
        return static_cast<CSWGuiSkillFlow*>(m_cFlows[0])
            ->m_aSkills[0]
            .m_nSkill;
    }
    return -1;
}
// PC 0x006CDD80  Xbox 0x000F01B0
int CSWGuiSkillFlowChart::HandleInput(int nEvent)
{
    int nOldRow = m_nSelectedRow;
    int nOldCol = m_nSelectedCol;

    switch (nEvent)
    {
    case GUIEVENT_DPAD_DOWN:
    case GUIEVENT_LEFT_STICK_DOWN:
        if (m_nSelectedRow == m_cFlows.num - 1)
            m_nSelectedRow = 0;
        else
            m_nSelectedRow++;
        while (m_cFlows[m_nSelectedRow]->m_aSkills[m_nSelectedCol].m_nSkill == CSWGuiSkillFlow::SKILL_INVALID)
            m_nSelectedCol--;
        break;

    case GUIEVENT_DPAD_UP:
    case GUIEVENT_LEFT_STICK_UP:
        if (m_nSelectedRow > 0)
            m_nSelectedRow--;
        else
            m_nSelectedRow = m_cFlows.num - 1;
        while (m_cFlows[m_nSelectedRow]->m_aSkills[m_nSelectedCol].m_nSkill == CSWGuiSkillFlow::SKILL_INVALID)
            m_nSelectedCol--;
        break;

    case GUIEVENT_DPAD_RIGHT:
    case GUIEVENT_LEFT_STICK_RIGHT:
        if (m_nSelectedCol < 2 &&
            m_cFlows[m_nSelectedRow]->m_aSkills[(unsigned char)(m_nSelectedCol + 1)].m_nSkill != CSWGuiSkillFlow::SKILL_INVALID)
        {
            g_pAppManager->GetClientExoApp()->GetSWGuiManager()->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            m_nSelectedCol++;
        }
        break;

    case GUIEVENT_DPAD_LEFT:
    case GUIEVENT_LEFT_STICK_LEFT:
        if (m_nSelectedCol > 0)
        {
            g_pAppManager->GetClientExoApp()->GetSWGuiManager()->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            m_nSelectedCol--;
        }
        break;
    }

    if (nOldRow != m_nSelectedRow || nOldCol != m_nSelectedCol)
    {
        m_cFlows[nOldRow]->SetSkillSelected(nOldCol, FALSE);
        m_cFlows[m_nSelectedRow]->SetSkillSelected(m_nSelectedCol, TRUE);
    }
    return m_cFlows[m_nSelectedRow]->m_aSkills[m_nSelectedCol].m_nSkill;
}
// PC 0x006CE7C0  Xbox 0x000F0C90
CSWGuiSkillInfoBox::CSWGuiSkillInfoBox(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    if (SWGUISKILLFLOWCHART_DEBUG)
    {
        EXOLOG("CSWGuiSkillInfoBox::CSWGuiSkillInfoBox() manager %p\n", pManager);
    }
#ifdef _XBOX
    StartLoadFromLayout("skillinfo");
#else
    {
        CResRef resLayout("skillinfo");
        StartLoadFromLayout(resLayout);
    }
#endif
    InitControl(m_lbSkills, "LB_SKILLS", TRUE);
    InitControl(m_lblMessage, "LBL_MESSAGE", TRUE);
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblOk, "LBL_OK", TRUE);
#else
    InitControl(m_btnOk, "BTN_OK", TRUE);
#endif
    StopLoadFromLayout();

    m_lbSkills.SetScrollOnly(TRUE);
    m_lbSkills.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
#ifndef _XBOX
    m_lbSkills.SetEnabled(FALSE);
#endif
    CSWGuiLabelHilight* pProto = m_lbSkills.m_pProtoItem->AsLabelHilight();
    int nWidth = m_lbSkills.GetItemWidth();
    for (int i = 0; i < 10; i++)
    {
        m_aSkillEntries[i].Initialize(pProto->m_cText, pProto->m_cBorder,
                                     pProto->m_cHilite, nWidth);
    }
#ifndef _XBOX
    m_btnOk.SetFocusable(FALSE);
    m_btnOk.AddEvent(GUIEVENT_A_BUTTON, this,
                     (CSWGuiHandler)&CSWGuiPanel::OnAButtonPressed);
#endif
    CenterPanel();
}
// PC 0x006CCFD0  Xbox 0x000EF390
void CSWGuiSkillFlow::SetSkillStatus(unsigned char nSkill, unsigned char nStatus)
{
#ifndef _XBOX
    if (SWGUISKILLFLOWCHART_DEBUG)
    {
        EXOLOG("CSWGuiSkillFlow::SetSkillStatus() children contains %d\n", m_lChildren.Contains(NULL));
    }
#endif
    m_aSkills[nSkill].m_nStatus = nStatus;
    m_aSkills[nSkill].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
    m_aSkills[nSkill].m_cLeftImage.m_cParams.m_fAlpha = 1.0f;
    m_aSkills[nSkill].m_cRightImage.m_cParams.m_fAlpha = 1.0f;
    if (nSkill > 0)
        m_aArrows[nSkill - 1].m_cParams.m_fAlpha = 1.0f;

    switch (nStatus)
    {
    case STATUS_GRANTED:
    case STATUS_GRANTED_ALTERNATE:
        m_aSkills[nSkill].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
        if (!m_aSkills[nSkill].m_bSelected)
            m_aSkills[nSkill].m_cBorder.m_cParams.m_fHilightAlpha = 0.5f;
        break;
    case STATUS_CHOSEN:
        m_aSkills[nSkill].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
        break;
    case STATUS_UNAVAILABLE:
        m_aSkills[nSkill].m_cLeftImage.m_cParams.m_fAlpha = 0.25f;
        m_aSkills[nSkill].m_cRightImage.m_cParams.m_fAlpha = 0.25f;
        if (m_aSkills[nSkill].m_bSelected)
            m_aSkills[nSkill].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_RED;
        else
            m_aSkills[nSkill].m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
        if (nSkill > 0)
            m_aArrows[nSkill - 1].m_cParams.m_fAlpha = 0.0f;
        break;
    case STATUS_YELLOW_DIM_ARROW:
        if (m_aSkills[nSkill].m_bSelected)
            m_aSkills[nSkill].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        else
            m_aSkills[nSkill].m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
        if (nSkill > 0)
            m_aArrows[nSkill - 1].m_cParams.m_fAlpha = 0.25f;
        break;
    case STATUS_AVAILABLE:
        m_aSkills[nSkill].m_cLeftImage.m_cParams.m_fAlpha = 0.25f;

    case STATUS_YELLOW:
        if (m_aSkills[nSkill].m_bSelected)
            m_aSkills[nSkill].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        else
            m_aSkills[nSkill].m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
        break;
    }
    if (m_aSkills[nSkill].m_bSelected)
        m_aSkills[nSkill].m_cBorder.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    else
        m_aSkills[nSkill].m_cBorder.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
}
// PC 0x006CD1C0
unsigned int CSWGuiSkillFlow::SkillHitCheckMouse(int nX, int nY)
{
#ifndef _XBOX
    if (SWGUISKILLFLOWCHART_DEBUG)
    {
        EXOLOG("CSWGuiSkillFlow::SkillHitCheckMouse() children contains %d\n", m_lChildren.Contains(NULL));
    }
#endif
    int nHit;
    int i;
    CSWGuiExtent cExtent;

    nHit = 0;
    for (i = 0; i < 3 && m_aSkills[i].m_nSkill != -1; i++)
    {
        cExtent = m_aSkills[i].m_cBorder.m_cExtent;
        if (nX >= cExtent.m_nLeft && nX <= cExtent.m_nLeft + cExtent.m_nWidth &&
            nY >= cExtent.m_nTop && nY <= cExtent.m_nTop + cExtent.m_nHeight)
        {
            nHit = i;
            break;
        }
    }
    return m_aSkills[nHit].m_nSkill;
}
// PC 0x006CD240  Xbox 0x000EF580
int CSWGuiSkillFlowChart::ClearChart()
{
    int nResult;
    int i;

    nResult = m_cFlows.num;
    for (i = 0; i < nResult; i++)
    {
        if (m_cFlows[i] != NULL)
        {
            delete static_cast<CSWGuiSkillFlow*>(m_cFlows[i]);
        }
        m_cFlows[i] = NULL;
        nResult = m_cFlows.num;
    }
    m_cFlows.num = 0;
    return nResult;
}
// PC 0x006CD280  Xbox 0x000EF5C0
void CSWGuiSkillFlowChart::SetSkillStatus(unsigned long nSkill,
                                          unsigned char nStatus)
{
    int i;
    int nIndex;
    int j;

    for (i = 0; i < m_cFlows.num; i++)
    {
        nIndex = -1;
        for (j = 0; j < 3; j++)
        {
            if (static_cast<CSWGuiSkillFlow*>(m_cFlows[i])
                    ->m_aSkills[j]
                    .m_nSkill == nSkill)
            {
                nIndex = j;
                break;
            }
        }
        if (nIndex != -1)
        {
            static_cast<CSWGuiSkillFlow*>(m_cFlows[i])
                ->SetSkillStatus(nIndex, nStatus);
            return;
        }
    }
}
// PC 0x006CDFC0  Xbox 0x000F0480
void CSWGuiSkillInfoBox::SetSkillList(const CExoArrayList<unsigned long>& lSkills,
                                      unsigned char nState)
{
    CExoArrayList<CSWGuiControl*> lControls;
    EXOXBOXASSERT(lSkills.num <= MAX_SKILL_ENTRIES);
    for (int i = 0; i < lSkills.num; i++)
    {
        m_aSkillEntries[i].SetSkill(lSkills.element[i], nState);
        lControls.Add(&m_aSkillEntries[i]);
    }
    m_lbSkills.AddControls(lControls, FALSE, FALSE, FALSE);
    SetActiveControl(&m_lbSkills, FALSE);
}
// PC 0x006CE0F0  Xbox 0x000F05C0
void CSWGuiSkillFlowChart::CreatePowerChart(CSWSCreatureStats* pStats,
                                          BOOL bAllPowers)
{
    if (SWGUISKILLFLOWCHART_DEBUG)
    {
        EXOLOG("CSWGuiSkillFlowChart::CreatePowerChart() all powers %d\n", bAllPowers);
    }
    CSWSpell* pSpell;
    CSWSpell* pNextSpell;
    CExoArrayList<unsigned long> aPowers;
    unsigned long nNextPower;
    unsigned long nAltPower;
    BOOL bContinue;
    int i;
    int j;

    ClearChart();
    BuildSortedPowerList(aPowers);

    bContinue = TRUE;
    for (i = 0; bContinue && i < aPowers.num; i++)
    {
        unsigned long nPower = aPowers[i];
        pSpell = g_pRules->m_pSpellArray->GetSpell(nPower);
        if (pSpell == NULL)
        {
            continue;
        }
        if (pSpell->GetPriority(0) > CSWSpell::POWER_PRIORITY_BASE)
        {
            bContinue = FALSE;
            continue;
        }
        if (!bAllPowers && !pStats->HasSpell(0, aPowers[i], FALSE))
        {
            continue;
        }

        nNextPower = CSWGuiSkillFlow::SKILL_INVALID;
        nAltPower = CSWGuiSkillFlow::SKILL_INVALID;
        for (j = i + 1; j < aPowers.num &&
                        (nNextPower == CSWGuiSkillFlow::SKILL_INVALID ||
                         nAltPower == CSWGuiSkillFlow::SKILL_INVALID); j++)
        {
            if (!bAllPowers && !pStats->HasSpell(0, aPowers[j], TRUE))
            {
                continue;
            }
            unsigned long nNext = aPowers[j];
            pNextSpell = g_pRules->m_pSpellArray->GetSpell(nNext);
            if (pNextSpell != NULL)
            {
                int nPowerType = pSpell->GetSubRadialSpell(0) / CSWSpell::SUBRADIAL_TYPE_SCALE;
                if (pNextSpell->GetSubRadialSpell(0) / CSWSpell::SUBRADIAL_TYPE_SCALE != nPowerType)
                {
                    continue;
                }
                if (pNextSpell->GetSlot(0) != pSpell->GetSlot(0))
                {
                    continue;
                }
                if (pNextSpell->GetPriority(0) == CSWSpell::POWER_PRIORITY_FIRST_UPGRADE)
                {
                    nNextPower = aPowers[j];
                }
                else if (pNextSpell->GetPriority(0) == CSWSpell::POWER_PRIORITY_SECOND_UPGRADE)
                {
                    nAltPower = aPowers[j];
                }
            }
        }
        AddPowerSet(aPowers[i], nNextPower, nAltPower);
    }
}
// PC 0x006CE370  Xbox 0x000F0840
void CSWGuiSkillFlowChart::CreateFeatChart(CSWSCreatureStats* pStats)
{
    if (SWGUISKILLFLOWCHART_DEBUG)
    {
        EXOLOG("CSWGuiSkillFlowChart::CreateFeatChart() stats %p\n", pStats);
    }
    CSWClass* pClass;
    CSWFeat* pFeat;
    CSWFeat* pNextFeat;
    CExoArrayList<unsigned short> aFeats;
    unsigned long nNextFeat;
    unsigned long nAltFeat;
    BOOL bContinue;
    int i;
    int j;

    pClass = &g_pRules->m_lstClasses[pStats->GetClass(
        pStats->GetNumClasses() - 1)];
    ClearChart();
    BuildSortedFeatList(aFeats);

    bContinue = TRUE;
    for (i = 0; bContinue && i < aFeats.num; i++)
    {
        pFeat = g_pRules->GetFeat(aFeats[i]);
        if (pFeat == NULL)
        {
            continue;
        }
        if (pFeat->GetPrereqFeat1() != CSWFeat::FEAT_INVALID)
        {
            bContinue = FALSE;
            continue;
        }
        if (!pStats->HasFeat(aFeats[i]))
        {
            continue;
        }

        nNextFeat = CSWGuiSkillFlow::SKILL_INVALID;
        nAltFeat = CSWGuiSkillFlow::SKILL_INVALID;
        for (j = i + 1; j < aFeats.num &&
                        (nNextFeat == CSWGuiSkillFlow::SKILL_INVALID ||
                         nAltFeat == CSWGuiSkillFlow::SKILL_INVALID); j++)
        {
            if (!pStats->HasFeat(aFeats[j]))
            {
                continue;
            }
            pNextFeat = g_pRules->GetFeat(aFeats[j]);
            if (pNextFeat != NULL)
            {
                unsigned short nPrereqFeat = pNextFeat->m_nPrereqFeat1;
                if (nPrereqFeat != aFeats[i])
                {
                    continue;
                }
                if (pClass->IsFeatUseable(aFeats[j]) ||
                    pStats->HasFeat(aFeats[j]))
                {
                    if (pNextFeat->GetPrereqFeat2() == CSWFeat::FEAT_INVALID)
                    {
                        nNextFeat = aFeats[j];
                    }
                    else
                    {
                        nAltFeat = aFeats[j];
                    }
                }
            }
        }
        AddFeatSet(aFeats[i], nNextFeat, nAltFeat);
    }
}
// PC 0x006CE570  Xbox 0x000F0A40
void CSWGuiSkillFlowChart::CreateFeatChart(CSWCCreatureStats* pStats,
                                           BOOL bBonusFeats)
{
    if (SWGUISKILLFLOWCHART_DEBUG)
    {
        EXOLOG("CSWGuiSkillFlowChart::CreateFeatChart() bonus feats %d\n", bBonusFeats);
    }
    CSWClass* pClass;
    CSWFeat* pFeat;
    CSWFeat* pNextFeat;
    CExoArrayList<unsigned short> aFeats;
    unsigned long nNextFeat;
    unsigned long nAltFeat;
    unsigned char nLevel;
    BOOL bContinue;
    int i;
    int j;

    pClass = &g_pRules->m_lstClasses[pStats->GetClass(
        pStats->GetNumClasses() - 1)];
    ClearChart();
    BuildSortedFeatList(aFeats);

    bContinue = TRUE;
    for (i = 0; bContinue && i < aFeats.num; i++)
    {
        pFeat = g_pRules->GetFeat(aFeats[i]);
        if (pFeat == NULL)
        {
            continue;
        }
        if (pFeat->m_nPrereqFeat1 != CSWFeat::FEAT_INVALID)
        {
            bContinue = FALSE;
            continue;
        }
        if (!pStats->HasFeat(aFeats[i]) &&
            !pClass->IsFeatUseable(aFeats[i]))
        {
            continue;
        }
        if (!(pClass->IsGrantedFeat(aFeats[i], nLevel) &&
              pStats->HasFeat(aFeats[i])))
        {
            if (!((bBonusFeats && pClass->IsBonusFeat(aFeats[i])) ||
                  (!bBonusFeats && pClass->IsNormalFeat(aFeats[i]))))
            {
                continue;
            }
        }

        nNextFeat = CSWGuiSkillFlow::SKILL_INVALID;
        nAltFeat = CSWGuiSkillFlow::SKILL_INVALID;
        for (j = i + 1; j < aFeats.num &&
                        (nNextFeat == CSWGuiSkillFlow::SKILL_INVALID || nAltFeat == CSWGuiSkillFlow::SKILL_INVALID);
             j++)
        {
            pNextFeat = g_pRules->GetFeat(aFeats[j]);
            if (pNextFeat != NULL)
            {
                unsigned short nPrereqFeat = pNextFeat->m_nPrereqFeat1;
                if (nPrereqFeat != aFeats[i])
                {
                    continue;
                }
                if (pStats->HasFeat(aFeats[j]) ||
                    pClass->IsFeatUseable(aFeats[j]))
                {
                    if (pNextFeat->m_nPrereqFeat2 == CSWFeat::FEAT_INVALID)
                    {
                        nNextFeat = aFeats[j];
                    }
                    else
                    {
                        nAltFeat = aFeats[j];
                    }
                }
            }
        }
        AddFeatSet(aFeats[i], nNextFeat, nAltFeat);
    }
}
// Dead code: not in the PC executable
unsigned char CSWGuiSkillFlowChart::GetSkillStatus(unsigned long nSkill)
{
    for (int i = 0; i < m_cFlows.num; i++)
    {
        CSWGuiSkillFlow* pFlow = static_cast<CSWGuiSkillFlow*>(m_cFlows[i]);
        for (int j = 0; j < 3; j++)
        {
            if (pFlow->m_aSkills[j].m_nSkill == nSkill)
            {
                return pFlow->m_aSkills[j].m_nStatus;
            }
        }
    }
    return 0xFF;
}
// PC 0x006CD2E0  Xbox 0x000EF620
int CSWGuiSkillFlowChart::SetSkillStatusAll(unsigned char nStatus)
{
    int nResult;
    int i;
    int j;

    nResult = m_cFlows.num;
    for (i = 0; i < nResult; i++)
    {
        for (j = 0; j < 3; j++)
        {
            static_cast<CSWGuiSkillFlow*>(m_cFlows[i])
                ->SetSkillStatus(j, nStatus);
        }
        nResult = m_cFlows.num;
    }
    return nResult;
}
// PC 0x006CD320  Xbox 0x000F03D0
CSWGuiSkillInfoBox::~CSWGuiSkillInfoBox()
{
    m_lbSkills.ClearItems();
}
// PC 0x006CD3C0  Xbox 0x000EF660
void CSWGuiSkillInfoBox::HandleInputEvent(int nEvent, int nState)
{
    if (SWGUISKILLFLOWCHART_DEBUG)
    {
        EXOLOG("CSWGuiSkillInfoBox::HandleInputEvent() controls contains %d\n", m_lControls.Contains(NULL));
    }
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            SetModal(FALSE);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
