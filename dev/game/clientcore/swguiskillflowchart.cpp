#include "swguiskillflowchart.h"
#include "guiingame.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "exoresman.h"
#include "nwccreaturestats.h"
#include "nwscreaturestats.h"
#include "nwsobject.h"
#include "nwrules.h"
#include "nwfeat.h"

#include "nwspell.h"

// PC 0x0073B1B0 GOG 0x0073AA90 Xbox 0x00102190
CSWGuiSkillFlow::CSWGuiSkillFlow()
{
    int i;

    for (i = 0; i < 3; i++)
    {
        m_aSkills[i].m_cLeftImage.m_cParams.SetDrawStyle(1);
        m_aSkills[i].m_cLeftImage.m_cParams.SetAlignment(CSWGuiTextParams::ALIGNMENT_CENTER);
#ifdef _XBOX
        m_aSkills[i].m_cRightImage.m_cParams.SetImage("UIBIT_ABI_BACK", FALSE);
#else
        CResRef cIndent("UIBIT_ABI_BACK");
        m_aSkills[i].m_cRightImage.m_cParams.SetImage(cIndent, FALSE);
#endif
    }
    for (i = 0; i < 2; i++)
    {
        m_aArrows[i].m_cParams.SetDrawStyle(1);
        m_aArrows[i].m_cParams.SetAlignment(CSWGuiTextParams::ALIGNMENT_CENTER);
#ifdef _XBOX
        m_aArrows[i].m_cParams.SetImage("UIBIT_ABI_ARROW", FALSE);
#else
        CResRef cArrow("UIBIT_ABI_ARROW");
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

// PC 0x0073AC90 GOG 0x0073ABC0 Xbox 0x00101D30
void CSWGuiSkillFlow::SetExtent(const CSWGuiExtent& cExtent)
{
    CSWGuiExtent cFlowExtent = cExtent;
#ifdef _XBOX
    cFlowExtent.m_nWidth = FLOW_WIDTH;
#else
    float fScale = 1.0f;
    if (g_pAppManager->GetClientExoApp()->GetSWGuiManager() != NULL)
    {
        fScale = (float)g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth / (float)g_nGUIWidth;
    }
    cFlowExtent.m_nWidth = (int)(fScale * FLOW_WIDTH);
#endif
    cFlowExtent.m_nHeight = FLOW_HEIGHT;
    CSWGuiExtent cSkillExtent;
    cSkillExtent.m_nLeft = cFlowExtent.m_nLeft;
    cSkillExtent.m_nHeight = SKILL_ICON_SIZE;
    cSkillExtent.m_nWidth = SKILL_ICON_SIZE;
    cSkillExtent.m_nTop = cFlowExtent.m_nTop + (cFlowExtent.m_nHeight - SKILL_ICON_SIZE) / 2;
    CSWGuiExtent cArrowExtent;
    cArrowExtent.m_nLeft = 0;
    cArrowExtent.m_nTop = 0;
    cArrowExtent.m_nWidth = 32;
    cArrowExtent.m_nHeight = 32;
    int i;

    m_aSkills[0].m_cRightImage.SetExtent(cSkillExtent);

    cSkillExtent.m_nLeft =
        cFlowExtent.m_nLeft + (cFlowExtent.m_nWidth - cFlowExtent.m_nHeight) / 2;
    m_aSkills[1].m_cRightImage.SetExtent(cSkillExtent);

    cSkillExtent.m_nLeft =
        cFlowExtent.m_nLeft + cFlowExtent.m_nWidth - cFlowExtent.m_nHeight;
    m_aSkills[2].m_cRightImage.SetExtent(cSkillExtent);

    cArrowExtent.m_nTop = cFlowExtent.m_nTop + (cFlowExtent.m_nHeight - 32) / 2;
    cArrowExtent.m_nLeft =
        cFlowExtent.m_nLeft + (cFlowExtent.m_nWidth + cFlowExtent.m_nHeight) / 4 - 16;
    m_aArrows[0].SetExtent(cArrowExtent);

    cArrowExtent.m_nLeft =
        cFlowExtent.m_nLeft + (3 * cFlowExtent.m_nWidth - cFlowExtent.m_nHeight) / 4 - 16;
    m_aArrows[1].SetExtent(cArrowExtent);

    for (i = 0; i < 3; i++)
    {
        m_aSkills[i].m_cLeftImage.SetExtent(
            m_aSkills[i].m_cRightImage.m_cExtent);
    }
    m_cExtent = cFlowExtent;
}
// PC 0x0073AE40 GOG 0x0073A9F0 Xbox 0x00101C90
void CSWGuiSkillFlow::Draw(float fElapsed)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        if (m_aSkills[i].m_nSkill != -1)
        {
            m_aSkills[i].m_cRightImage.Draw(fElapsed);
            m_aSkills[i].m_cLeftImage.Draw(fElapsed);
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
// PC 0x0073B2E0 GOG 0x0073B260 Xbox 0x00102320
void CSWGuiSkillFlow::SetSkillSelected(unsigned char nSkill, BOOL bSelected)
{
    if (m_aSkills[nSkill].m_bSelected != bSelected)
    {
        m_aSkills[nSkill].m_bSelected = bSelected;
        SetSkillStatus(nSkill, m_aSkills[nSkill].m_nStatus);
    }
}
// PC 0x0073B8F0 GOG 0x0073B2B0 Xbox 0x00102370
CSWGuiSkillFlowChart::CSWGuiSkillFlowChart()
{
    m_nSelectedCol = 0;
    m_nSelectedRow = 0;
}
// PC 0x0073B910 GOG 0x0073B2D0 Xbox 0x00102390
CSWGuiSkillFlowChart::~CSWGuiSkillFlowChart()
{
    ClearChart();
}
// PC 0x0073BE80 GOG 0x0073BBE0 Xbox 0x00102D20
void CSWGuiSkillFlowChart::BuildSortedPowerList(
    CExoArrayList<unsigned long>& lstPowers)
{
    int nSpell;
    int i;
    BOOL bInserted;
    CSWSpell* pSpell;
    CSWSpell* pOther;

    CExoArrayList<unsigned long>* pCachedPowers =
        &g_pAppManager->m_pClientExoApp->GetInGameGui()->m_aSortedPowers;
    if (pCachedPowers != NULL && pCachedPowers->num > 0)
    {
        lstPowers = *pCachedPowers;
        return;
    }
    for (nSpell = 0; nSpell < g_pRules->m_pSpellArray->m_nNumSpells; nSpell++)
    {
        pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
        if (pSpell == NULL ||
            (pSpell->m_nUserType != CSWSpell::USER_TYPE_FORCE_POWER &&
             pSpell->m_nUserType != USER_TYPE_FORM) ||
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
    CGuiInGame* pInGameGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
    pInGameGui->m_aSortedPowers = lstPowers;
}
// PC 0x0073B970 GOG 0x0073B330 Xbox 0x001023B0
void CSWGuiSkillFlowChart::AddPowerSet(unsigned long nPower1,
                                      unsigned long nPower2,
                                      unsigned long nPower3, BOOL bSecret)
{
    CResRef resIcon;
    CSWGuiSkillFlow* pFlow = new CSWGuiSkillFlow;
    unsigned long aPowers[3] = {nPower1, nPower2, nPower3};

    for (int i = 0; i < 3; i++)
    {
        CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(aPowers[i]);
        if (bSecret)
            resIcon = "ip_secret";
        else if (pSpell != NULL)
            resIcon = pSpell->m_resIcon;
        else
            resIcon = "";
        pFlow->SetSkillInfo(i, aPowers[i], resIcon);
    }
    {
        CSWGuiExtent cExtent;
        cExtent.m_nLeft = 0;
        cExtent.m_nTop = 0;
        cExtent.m_nWidth = CSWGuiSkillFlow::FLOW_WIDTH;
        cExtent.m_nHeight = 40;
        pFlow->SetExtent(cExtent);
    }
    m_cFlows.Add(pFlow);
}
// PC 0x0073BB10 GOG 0x0073B4D0 Xbox 0x00102530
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
        cExtent.m_nWidth = CSWGuiSkillFlow::FLOW_WIDTH;
        cExtent.m_nHeight = 40;
        pFlow->SetExtent(cExtent);
    }
    m_cFlows.Add(pFlow);
}
// PC 0x0073AEB0 GOG 0x0073AD70 Xbox 0x00101E60
void CSWGuiSkillFlow::SetSkillStatus(unsigned char nSkill, unsigned char nStatus)
{
    m_aSkills[nSkill].m_nStatus = nStatus;
    m_aSkills[nSkill].m_cLeftImage.m_cParams.m_fAlpha = 1.0f;
    m_aSkills[nSkill].m_cRightImage.m_cParams.m_fAlpha = 1.0f;
    if (nSkill > 0)
        m_aArrows[nSkill - 1].m_cParams.m_fAlpha = 1.0f;

    switch (nStatus)
    {
    case STATUS_GRANTED:
    case STATUS_GRANTED_ALTERNATE:
        m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
        if (m_aSkills[nSkill].m_bSelected)
            m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
        else
            m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
        break;
    case STATUS_CHOSEN:
        m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        break;
    case STATUS_UNAVAILABLE:
        m_aSkills[nSkill].m_cLeftImage.m_cParams.m_fAlpha = 0.25f;
        m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_RED;
        if (nSkill > 0)
            m_aArrows[nSkill - 1].m_cParams.m_fAlpha = 0.0f;
        break;
    case STATUS_YELLOW_DIM_ARROW:
        m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_BONUS;
        if (nSkill > 0)
            m_aArrows[nSkill - 1].m_cParams.m_fAlpha = 0.25f;
        break;
    case STATUS_AVAILABLE:
        m_aSkills[nSkill].m_cLeftImage.m_cParams.m_fAlpha = 0.25f;
        if (m_aSkills[nSkill].m_bSelected)
            m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        else
            m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        break;
    case STATUS_YELLOW:
        if (m_aSkills[nSkill].m_bSelected)
            m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        else
            m_aSkills[nSkill].m_cRightImage.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        break;
    }
    if (m_aSkills[nSkill].m_bSelected)
        m_aSkills[nSkill].m_cRightImage.m_cParams.m_bPulsing = 1;
    else
        m_aSkills[nSkill].m_cRightImage.m_cParams.m_bPulsing = 0;
}
// PC 0x0073B070 GOG 0x0073AF30
unsigned int CSWGuiSkillFlow::SkillHitCheckMouse(int nX, int nY)
{
    int nHit;
    int i;
    CSWGuiExtent cExtent;

    nHit = 0;
    for (i = 0; i < 3 && m_aSkills[i].m_nSkill != -1; i++)
    {
        cExtent = m_aSkills[i].m_cRightImage.m_cExtent;
        if (nX >= cExtent.m_nLeft && nX <= cExtent.m_nLeft + cExtent.m_nWidth &&
            nY >= cExtent.m_nTop && nY <= cExtent.m_nTop + cExtent.m_nHeight)
        {
            nHit = i;
            break;
        }
    }
    return m_aSkills[nHit].m_nSkill;
}
// PC 0x0073B330 GOG 0x0073AFB0 Xbox 0x00102030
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
// PC 0x0073B370 GOG 0x0073B650 Xbox 0x00102690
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
// PC 0x0073B480 GOG 0x0073AFF0 Xbox 0x00102070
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
// PC 0x0073C120 GOG 0x0073BE80 Xbox 0x00102FB0
void CSWGuiSkillFlowChart::CreatePowerChart(CSWSCreatureStats* pStats,
                                          BOOL bAllPowers)
{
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
        BOOL bAvailable = TRUE;
        if (bAllPowers)
        {
            if (pSpell->GetSpellLevel(pStats->GetClass(pStats->GetNumClasses() - 1)) ==
                CSWSpell::SPELL_LEVEL_INVALID)
            {
                bAvailable = FALSE;
            }
        }
        if ((bAllPowers && bAvailable) ||
            (!bAllPowers && pStats->HasSpell(0, aPowers[i], FALSE)))
        {
            nNextPower = CSWGuiSkillFlow::SKILL_INVALID;
            nAltPower = CSWGuiSkillFlow::SKILL_INVALID;
            for (j = i + 1; j < aPowers.num &&
                            (nNextPower == CSWGuiSkillFlow::SKILL_INVALID ||
                             nAltPower == CSWGuiSkillFlow::SKILL_INVALID); j++)
            {
                if (!bAllPowers && !pStats->HasSpell(0, aPowers[j], FALSE))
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
            AddPowerSet(aPowers[i], nNextPower, nAltPower, FALSE);
        }
        else
        {
            CSWSCreature* pCreature = pStats->m_pCreature;
            if (pCreature->m_bPlayerCreated && !bAllPowers && bAvailable &&
                !pStats->HasSpell(0, aPowers[i], FALSE) &&
                (aPowers[i] == FORCE_POWER_FORCE_CRUSH ||
                 aPowers[i] == FORCE_POWER_PRECOGNITION ||
                 aPowers[i] == CSWSpell::FORCE_POWER_BATTLE_PRECOGNITION ||
                 aPowers[i] == FORCE_POWER_FORCE_ENLIGHTENMENT ||
                 aPowers[i] == CSWSpell::FORCE_POWER_BEAST_TRICK ||
                 aPowers[i] == FORCE_POWER_BREATH_CONTROL ||
                 aPowers[i] == FORCE_POWER_FORCE_SIGHT))
            {
                AddPowerSet(aPowers[i], CSWGuiSkillFlow::SKILL_INVALID,
                            CSWGuiSkillFlow::SKILL_INVALID, TRUE);
            }
        }
    }
}
// PC 0x0073C440 GOG 0x0073C1A0 Xbox 0x00103290
void CSWGuiSkillFlowChart::BuildSortedFeatList(
    CExoArrayList<unsigned short>& cFeats)
{
    CExoArrayList<unsigned short>* pCachedFeats =
        &g_pAppManager->m_pClientExoApp->GetInGameGui()->m_aSortedFeats;
    if (pCachedFeats != NULL && pCachedFeats->num > 0)
    {
        cFeats = *pCachedFeats;
        return;
    }
    for (int nFeat = 0; nFeat < g_pRules->m_nNumFeats; nFeat++)
    {
        CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
        if (nFeat != CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS &&
            nFeat != CSWFeat::FEAT_MINE_IMMUNITY &&
            pFeat != NULL && pFeat->m_nNameStrRef != 0)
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
    CGuiInGame* pInGameGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
    pInGameGui->m_aSortedFeats = cFeats;
}
// PC 0x0073C580 GOG 0x0073C2E0 Xbox 0x001033D0
void CSWGuiSkillFlowChart::CreateFeatChart(CSWSCreatureStats* pStats)
{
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
        if (aFeats[i] == CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS ||
            aFeats[i] == CSWFeat::FEAT_MINE_IMMUNITY)
        {
            continue;
        }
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
// PC 0x0073C7A0 GOG 0x0073C500 Xbox 0x001035B0
void CSWGuiSkillFlowChart::CreateFeatChart(CSWCCreatureStats* pStats,
                                           BOOL bBonusFeats)
{
    CSWClass* pClass;
    CSWFeat* pFeat;
    CSWFeat* pNextFeat;
    CExoArrayList<unsigned short> aFeats;
    unsigned long nNextFeat;
    unsigned long nAltFeat;
    unsigned char nLevel;
    BOOL bContinue;
    BOOL bCompanionFeat;
    int i;
    int j;

    pClass = &g_pRules->m_lstClasses[pStats->GetClass(
        pStats->GetNumClasses() - 1)];
    ClearChart();
    BuildSortedFeatList(aFeats);

    bContinue = TRUE;
    bCompanionFeat = FALSE;
    for (i = 0; bContinue && i < aFeats.num; i++)
    {
        pFeat = g_pRules->GetFeat(aFeats[i]);
        if (aFeats[i] == CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS ||
            aFeats[i] == CSWFeat::FEAT_MINE_IMMUNITY)
        {
            continue;
        }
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
        BOOL bSelectable = FALSE;
        if ((pClass->IsGrantedFeat(aFeats[i], nLevel) &&
             pStats->HasFeat(aFeats[i])) ||
            (bBonusFeats && pClass->IsBonusFeat(aFeats[i])) ||
            (!bBonusFeats && pClass->IsNormalFeat(aFeats[i])))
        {
            bSelectable = TRUE;
        }
        if (pStats->GetTag().CompareNoCase("handmaiden"))
        {
            if (pFeat->m_nHandmaiden > 0)
            {
                bCompanionFeat = TRUE;
                bSelectable = TRUE;
            }
        }
        else if (pStats->GetTag().CompareNoCase("baodur"))
        {
            if (pFeat->m_nBaoDur == 0xff)
            {
                continue;
            }
            if (pFeat->m_nBaoDur > 0)
            {
                bCompanionFeat = TRUE;
                bSelectable = TRUE;
            }
        }
        else if (pStats->GetTag().CompareNoCase("kreia"))
        {
            if (pFeat->m_nKreia == 0xff)
            {
                continue;
            }
            if (!bSelectable)
            {
                continue;
            }
        }
        else if (pStats->GetTag().CompareNoCase("hanharr"))
        {
            if (pFeat->m_nHanharr > 0)
            {
                bCompanionFeat = TRUE;
                bSelectable = TRUE;
            }
        }
        else if (pStats->GetTag().CompareNoCase("hk47"))
        {
            if (pFeat->m_nHK47 > 0)
            {
                bCompanionFeat = TRUE;
                bSelectable = TRUE;
            }
        }
        else if (pStats->GetTag().CompareNoCase("g0t0"))
        {
            if (pFeat->m_nG0T0 > 0)
            {
                bCompanionFeat = TRUE;
                bSelectable = TRUE;
            }
        }
        else if (pStats->GetTag().CompareNoCase("atton"))
        {
            if (pFeat->m_nAtton > 0)
            {
                bCompanionFeat = TRUE;
                bSelectable = TRUE;
            }
        }
        if (!bSelectable)
        {
            continue;
        }

        nNextFeat = CSWGuiSkillFlow::SKILL_INVALID;
        nAltFeat = CSWGuiSkillFlow::SKILL_INVALID;
        for (j = i + 1; j < aFeats.num &&
                        (nNextFeat == CSWGuiSkillFlow::SKILL_INVALID || nAltFeat == CSWGuiSkillFlow::SKILL_INVALID);
             j++)
        {
            pNextFeat = g_pRules->GetFeat(aFeats[j]);
            BOOL bExcluded = FALSE;
            if (pStats->GetTag().CompareNoCase("baodur") &&
                pNextFeat->m_nBaoDur == 0xff)
            {
                bExcluded = TRUE;
            }
            else if (pStats->GetTag().CompareNoCase("kreia") &&
                     pNextFeat->m_nKreia == 0xff)
            {
                bExcluded = TRUE;
            }
            if (pNextFeat != NULL)
            {
                unsigned short nPrereqFeat = pNextFeat->m_nPrereqFeat1;
                if (nPrereqFeat != aFeats[i])
                {
                    continue;
                }
                if (pStats->HasFeat(aFeats[j]) ||
                    pClass->IsFeatUseable(aFeats[j]) || bCompanionFeat)
                {
                    if (pNextFeat->m_nPrereqFeat2 == CSWFeat::FEAT_INVALID)
                    {
                        if (!bExcluded)
                        {
                            nNextFeat = aFeats[j];
                        }
                    }
                    else
                    {
                        if (!bExcluded)
                        {
                            nAltFeat = aFeats[j];
                        }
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
        int nIndex = pFlow->GetSkillIDIndex(nSkill);
        if (nIndex != -1)
        {
            return pFlow->m_aSkills[nIndex].m_nStatus;
        }
    }
    return 0xFF;
}

// Dead code: not in the PC executable
int CSWGuiSkillFlow::GetSkillIDIndex(unsigned long nSkill)
{
    for (int i = 0; i < 3; i++)
    {
        if (m_aSkills[i].m_nSkill == nSkill)
        {
            return i;
        }
    }
    return -1;
}
// PC 0x0073B4E0 GOG 0x0073B050 Xbox 0x001020D0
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
// PC 0x0073B520 GOG 0x0073B760 Xbox 0x001027A0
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

// PC 0x0073CD10 GOG 0x0073CA70 Xbox 0x00103AE0
CSWGuiSkillInfoBox::CSWGuiSkillInfoBox(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("skillinfo_x");
#else
    {
        CResRef resLayout("skillinfo_p");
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
    for (int i = 0; i < MAX_SKILL_ENTRIES; i++)
    {
#ifdef _XBOX
        m_aSkillEntries[i].Initialize(pProto->m_cText, pProto->m_cBorder,
                                     pProto->m_cHilite, nWidth,
                                     Vector(0.05f, 0.35f, 0.27f),
                                     Vector(0.7f, 0.7f, 0.6f));
#else
        m_aSkillEntries[i].Initialize(pProto->m_cText, pProto->m_cBorder,
                                     pProto->m_cHilite, nWidth);
#endif
    }
#ifndef _XBOX
    m_btnOk.SetFocusable(FALSE);
    m_btnOk.AddEvent(GUIEVENT_A_BUTTON, this,
                     (CSWGuiHandler)&CSWGuiPanel::OnAButtonPressed);
#endif
    CenterPanel();
    m_pCallbackObject = NULL;
    m_pCallback = NULL;
}
// PC 0x0073B590 GOG 0x0073B7D0 Xbox 0x00102810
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
// PC 0x0073B7B0 GOG 0x0073B090 Xbox 0x00102A30
CSWGuiSkillInfoBox::~CSWGuiSkillInfoBox()
{
    m_lbSkills.ClearItems();
}
// PC 0x0073B0F0 GOG 0x0073B130 Xbox 0x00102110
void CSWGuiSkillInfoBox::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            SetToBeRemoved(FALSE);
            m_pManager->PopModalPanel();
            if (m_pCallbackObject != NULL && m_pCallback != NULL)
            {
                (m_pCallbackObject->*m_pCallback)(NULL);
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x0073B180 GOG 0x0073AA60 Xbox 0x00101D00
void CSWGuiSkillInfoBox::SetCallback(CSWGuiObject* pObject, CSWGuiHandler pfnCallback)
{
    m_pCallback = pfnCallback;
    m_pCallbackObject = pObject;
}

// PC 0x0073BCB0 GOG 0x0073BA10 Xbox 0x00102B60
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
    m_lbSkills.AddControls(lControls, FALSE, TRUE, FALSE);
    SetActiveControl(&m_lbSkills, FALSE);
}
// PC 0x0073B1A0 GOG 0x0073AA80 Xbox 0x00101D20
void CSWGuiSkillInfoBox::OnPanelRemoved()
{
    m_pCallback = NULL;
    m_pCallbackObject = NULL;
}
