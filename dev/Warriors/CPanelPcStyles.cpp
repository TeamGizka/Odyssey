// CPanelPcStyles.cpp: the page of the player's styles
#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cpanelpcstyles.h"
#include "cpanelingameloop.h"
#include "cpanelcombatstyleselector.h"
#include "cguimessagebox.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cstyledescriptor.h"
#include "cstyletreestorage.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include "cstatuslist.h"
#include "crules.h"
#include "cwartlktable.h"
#define STRREF_STYLE_POINTS         30195
#define STRREF_INFO                 52422
#define STRREF_NO_FILTER            53609
#define STRREF_LEVEL_UP             77512
#define STRREF_HELP_BACK            88618
#define STRREF_EXIT                 115254
#define STRREF_HELP_LEVEL_UP        130132
#define STRREF_HELP_INFO            130133
#define STRREF_HELP_REMAP           130134

int CPanelStyle::m_nNumReminderCountdown = 4;
int CPanelStyle::cm_nStyleRowHeight = 25;
// PC 0x0057D070
CPanelStyle::CPanelStyle(CManagerWarriors* pManager, BOOL bInGame)
    : CGuiPanel(pManager)
{
    m_bInGame = bInGame;
    m_vNormalColor = Vector(0.91f, 0.91f, 0.91f);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    StartLoadFromLayout("lti_stance");
    InitControl(m_btnInfo, "ButtonInfo", TRUE);
    InitControl(m_btnRemap, "ButtonRemap", TRUE);
    if (!pPlayer->GetLevelUpDisabled())
    {
        m_btnInfo.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyle::OnActionButton);
        m_btnInfo.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStyle::OnActionButton);
        m_btnInfo.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyle::OnControlSelect);
        m_btnRemap.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyle::OnMapStyles);
        m_btnRemap.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStyle::OnMapStyles);
        m_btnRemap.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyle::OnControlSelect);
    }
    else
    {
        m_btnInfo.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnRemap.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnInfo.SetIgnoreMouse(TRUE);
        m_btnRemap.SetIgnoreMouse(TRUE);
    }
    InitControl(m_btnBack, "ButtonBack", TRUE);
    if (g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        CGuiButton* pButton = m_btnBack.AsButton();
        pButton->m_cText.SetStrRef(STRREF_EXIT);
    }
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyle::OnControlSelect);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelStyle::OnRStickUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelStyle::OnRStickDown);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelStyle::OnPageDown);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelStyle::OnPageUp);
    AddEvent(GUIEVENT_BACK, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    InitControl(m_lblName, "lName", TRUE);
    InitControl(m_lblLevel, "lLevel", TRUE);
    InitControl(m_lblSchool, "lSchool", TRUE);
    InitControl(m_lblPoints, "lPoints", TRUE);
    InitControl(m_lblAdvancementPoints, "lAdvancementPoints", TRUE);
    InitControl(m_lbDesc, "ListBoxDesc", TRUE);
    InitControl(m_lblLegend, "Llegend", TRUE);
    InitControl(m_lblStance, "Lsta", TRUE);
    char* aListNames[STYLE_NUM_LISTS] = { "lsStanceIcons", "lsStanceNames", "lsStanceSchools", "lsStanceLevels" };
    for (int nList = 0; nList < STYLE_NUM_LISTS; nList++)
    {
        InitControl(m_lbStances[nList], aListNames[nList], TRUE);
        m_lbStances[nList].m_fAutoScrollRepeat = 0.3f;
        m_lbStances[nList].m_fAutoScrollDelay = 0.3f;
        if (nList != STYLE_LIST_ICONS && !pPlayer->GetLevelUpDisabled())
            m_lbStances[nList].AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelStyle::OnActionButton);
        m_lbStances[nList].SetClickSelectItems(TRUE);
        m_lbStances[nList].SetActivateSelection(TRUE);
    }
    StopLoadFromLayout();
    if (pPlayer->GetLevelUpDisabled())
        SetActiveControl(&m_btnBack, FALSE);
    else
        SetActiveControl(&m_btnInfo, FALSE);
    LoadPage();
}

// PC 0x0057B810
CPanelStyle::~CPanelStyle()
{
    m_lStyles.SetSize(0);
}
// PC 0x0057B4D0
void CPanelStyle::PostCreation()
{
    CGuiPanel::PostCreation();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer && pPlayer->m_cStyleMapping.m_nCombatStylePoints > 0 && !pPlayer->GetLevelUpDisabled())
    {
        if (--m_nNumReminderCountdown <= 0)
            ReportStylePoints();
    }
}

// PC 0x0057B520
void CPanelStyle::OnControlSelect(CGuiControl* pControl, long nParam)
{
    static BOOL bSyncing = FALSE;
    if (pControl == &m_btnInfo)
    {
        if (m_btnInfo.m_cText.m_cParams.m_bHilightText)
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEVEL_UP);
        else
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_INFO);
    }
    else if (pControl == &m_btnRemap)
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_REMAP);
    else if (pControl == &m_btnBack)
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    else if (!bSyncing && pControl->AsButton() && pControl->m_pParent->AsCGuiListBox())
    {
        bSyncing = TRUE;
        CGuiListBox* pList = pControl->m_pParent->AsCGuiListBox();
        int nSelected = pList->GetSelectedItem();
        for (int nList = 0; nList < STYLE_NUM_LISTS; nList++)
        {
            if (pList != &m_lbStances[nList])
            {
                m_lbStances[nList].SetSelectedControl(nSelected, FALSE);
                m_lbStances[nList].SetTopVisible(pList->m_nTopVisibleItem, TRUE);
            }
        }
        if (g_pAppBase->GetCampaign()->GetPlayerCreature())
        {
            CStyleDescriptor* pStyle = m_lStyles[nSelected];
        }
        bSyncing = FALSE;
    }
}

// PC 0x0057B670
void CPanelStyle::OnActionButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        int nIndex = m_lbStances[STYLE_LIST_NAMES].GetSelectedItem();
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        CStyleDescriptor* pStyle = m_lStyles[nIndex];
        if (pPlayer && pStyle)
        {
            g_pAppBase->GetGuiManager()->NewStyleLevelUp(pStyle);
        }
    }
}

// PC 0x0057B6F0
void CPanelStyle::OnMapStyles(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        int nIndex = m_lbStances[STYLE_LIST_NAMES].GetSelectedItem();
        if (g_pAppBase->GetCampaign()->GetPlayerCreature())
        {
            CStyleDescriptor* pStyle = m_lStyles[nIndex];
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_PC_STYLE_MAP, 0);
        }
    }
}

// PC 0x0057B270
void CPanelStyle::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (nParam)
    {
        m_lbStances[STYLE_LIST_ICONS].HandleInputEvent(GUIEVENT_UP, nParam);
    }
}

// PC 0x0057B2A0
void CPanelStyle::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (nParam)
    {
        m_lbStances[STYLE_LIST_ICONS].HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
}

// PC 0x0057B2D0
void CPanelStyle::OnPageUp(CGuiControl* pControl, long nParam)
{
    if (nParam)
    {
        m_lbStances[STYLE_LIST_ICONS].HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
    }
}

// PC 0x0057B300
void CPanelStyle::OnPageDown(CGuiControl* pControl, long nParam)
{
    if (nParam)
    {
        m_lbStances[STYLE_LIST_ICONS].HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
    }
}

// PC 0x0057CC40
int CPanelStyle::LoadPage()
{
    int nCurrentStyle;
    int nIndex = m_lbStances[STYLE_LIST_NAMES].GetSelectedItem();
    if (nIndex >= 0)
    {
        nCurrentStyle = m_lStyles[nIndex]->m_nStyle;
    }
    else
    {
        nCurrentStyle = -1;
    }
    int nSortMode = g_pAppBase->m_nStyleSortMode;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    for (int nList = 0; nList < STYLE_NUM_LISTS; nList++)
    {
        m_lbStances[nList].ClearItems();
    }
    if (m_lStyles.num == 0)
        PopulateListWithStyleID();
    switch (nSortMode)
    {
        case STYLE_SORT_QUICK_MAPPING:
            SortListByQuickMapping();
            break;
        case STYLE_SORT_NAME:
            SortListByName();
            break;
        case STYLE_SORT_SCHOOL:
            SortListBySchool();
            break;
        case STYLE_SORT_MASTERY:
            SortListByMastery();
            break;
    }
    unsigned int nFilterStrRef;
    if (nSortMode == STYLE_SORT_NONE)
    {
        nFilterStrRef = STRREF_NO_FILTER;
    }
    else
    {
        C2DA* pStyleTypes = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES);
        int nValue;
        nFilterStrRef = pStyleTypes->GetINTEntry(nSortMode, STYLETYPES_COLUMN_FILTERTEXT, &nValue) ? nValue : 0;
    }
    m_lblFilter.m_cText.m_cParams.SetStrRef(nFilterStrRef);
    if (pPlayer)
    {
        CExoString sPoints;
        int nPoints = pPlayer->m_cStyleMapping.m_nCombatStylePoints;
        sPoints.Format("%d", nPoints);
        CGuiTextParams& cPointsText = m_lblAdvancementPoints.m_cText.m_cParams;
        cPointsText.SetText(sPoints);
        cPointsText.m_bHilightText = (nPoints > 0);
        m_lblPoints.m_cText.m_cParams.m_bHilightText = (nPoints > 0);
        if (nPoints)
        {
            CGuiTextParams& cInfoText = m_btnInfo.m_cText.m_cParams;
            cInfoText.SetStrRef(STRREF_LEVEL_UP);
            cInfoText.m_bHilightText = TRUE;
        }
        else
        {
            CGuiTextParams& cInfoText = m_btnInfo.m_cText.m_cParams;
            cInfoText.SetStrRef(STRREF_INFO);
            cInfoText.m_bHilightText = FALSE;
        }
    }
    int nNumStyles = m_lStyles.num;
    if (nNumStyles != 0)
    {
        CExoArrayList<CGuiControl*> alControls[STYLE_NUM_LISTS];
        int nSelected = 0;
        for (int nStyle = 0; nStyle < nNumStyles; nStyle++)
        {
            CreateStyleRow(nStyle, alControls);
            if (m_lStyles[nStyle]->m_nStyle == nCurrentStyle)
            {
                nSelected = nStyle;
            }
        }
        for (int nList = 0; nList < STYLE_NUM_LISTS; nList++)
        {
            m_lbStances[nList].AddControls(alControls[nList], TRUE, FALSE, FALSE, TRUE);
            if (nList == STYLE_LIST_ICONS)
            {
                for (int nItem = 0; nItem < alControls[STYLE_LIST_ICONS].num; nItem++)
                {
                    CGuiControl* pControl = m_lbStances[STYLE_LIST_ICONS].GetControl(nItem);
                    pControl->SetHilightOnOver(FALSE);
                }
            }
        }
        m_lbStances[STYLE_LIST_ICONS].SetSelectedControl(nSelected, FALSE);
    }
    return nNumStyles;
}

// PC 0x0057B330
void CPanelStyle::ReportStylePoints()
{
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    if (pManager->GetPanel(PANEL_CONFIRMATION) == NULL)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CExoString sText;
        int nPoints = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cStyleMapping.m_nCombatStylePoints;
        CExoString sFormat = g_pAppBase->GetTlkTable()->GetSimpleString(STRREF_STYLE_POINTS, TRUE, 0);
        sText.Format(sFormat.CStr(), nPoints);
        pManager = m_pManager->AsWarriorsManager();
        CPanelConfirmation* pConfirmation = (CPanelConfirmation*)pManager->GetPanel(PANEL_CONFIRMATION);
        pConfirmation->HideCancelButton(TRUE);
        pConfirmation->SetTextLabel(sText);
        m_nNumReminderCountdown = 4;
    }
}
// PC 0x0057B9C0
void CPanelStyle::PopulateListWithStyleID()
{
    BOOL bDisplay;
    C2DA* pStyleTypes = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        int nNumStyles = pPlayer->GetStyleList().num;
        for (int nStyle = 0; nStyle < nNumStyles; nStyle++)
        {
            CStyleDescriptor* pStyle = pPlayer->m_lStyles[nStyle];
            if (pStyle->IsValid())
            {
                CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(pStyle->m_nStyle);
                if (pGroup && pStyleTypes->GetINTEntry(pGroup->GetType(), STYLETYPES_COLUMN_DISPLAY, &bDisplay) && bDisplay)
                {
                    m_lStyles.Add(pStyle);
                }
            }
        }
    }
}
// PC 0x0057CB50
void CPanelStyle::SortListByQuickMapping()
{
    int nNumStyles = m_lStyles.num;
    if (nNumStyles > 0)
    {
        SortListByName();
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        for (int nSlot = 0; nSlot < STYLE_NUM_QUICK_SLOTS; nSlot++)
        {
            int nMapped = pPlayer->m_cStyleMapping.m_anStyle[nSlot];
            for (int nStyle = nSlot; nStyle < nNumStyles; nStyle++)
            {
                if (m_lStyles[nStyle]->m_nStyle == nMapped)
                {
                    CStyleDescriptor* pStyle = m_lStyles[nStyle];
                    m_lStyles.DelIndex(nStyle);
                    m_lStyles.Insert(pStyle, m_lStyles.num < nSlot ? m_lStyles.num : nSlot);
                    break;
                }
            }
        }
    }
}
// PC 0x0057C710
void CPanelStyle::SortListByName()
{
    int nNumStyles = m_lStyles.num;
    if (nNumStyles > 0)
    {
        CTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
        CExoArrayList<CExoString> lNames;
        lNames.SetSize(nNumStyles);
        for (int nStyle = 0; nStyle < nNumStyles; nStyle++)
        {
            lNames[nStyle] = pTlkTable->GetSimpleString(m_lStyles[nStyle]->m_nNameStrRef, TRUE, 0);
        }
        SortListsByFirstList(lNames, m_lStyles);
    }
}

// PC 0x0057BAC0
void CPanelStyle::CreateStyleRow(int nIndex, CExoArrayList<CGuiControl*>* plControls)
{
    EXOASSERT(nIndex >= 0 && nIndex < m_lStyles.num);

    CGuiButton* pProto = (CGuiButton*)m_lbStances[STYLE_LIST_NAMES].GetProtoItem();
    CGuiBorderParams& cBorderParams = pProto->m_cBorder.m_cParams;
    CGuiBorderParams& cHiliteParams = pProto->m_cHilite.m_cParams;
    CGuiTextParams& cTextParams = pProto->m_cText.m_cParams;
    CGuiExtent cItemExtent = m_lbStances[STYLE_LIST_NAMES].m_cItemExtent;
    CStyleDescriptor* pStyle = m_lStyles[nIndex];
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nStyle = pStyle->m_nStyle;

    {
        CGuiTextParams cText(cTextParams);
        unsigned int nNameStrRef = pStyle->m_nNameStrRef;
        cText.SetStrRef(nNameStrRef);
        Vector vColor = m_vNormalColor;
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            if (nStyle == pPlayer->m_cStyleMapping.m_anStyle[nSlot])
            {
                vColor = m_vMappedColor;
                break;
            }
        }
        cText.SetColor(vColor);

        CGuiExtent cExtent = cItemExtent;
        cExtent.m_nHeight = cm_nStyleRowHeight;
        CGuiIconTextButton* pButton = new CGuiIconTextButton;
        pButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, cExtent.m_nWidth, cExtent.m_nHeight, 0);
        pButton->m_cText.m_cParams.SetStrRef(nNameStrRef);
        CResRef cIcon(pStyle->m_sIcon);
        CResRef cIconHilite = cIcon;
        pButton->InitializeIcon(cIcon.GetResRefStr(), cIconHilite.GetResRefStr(), FALSE);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyle::OnControlSelect);
        plControls[STYLE_LIST_NAMES].Add(pButton);
    }

    {
        CResRef cFillImage;
        CExoString sHotKey;
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            if (nStyle == pPlayer->m_cStyleMapping.m_anStyle[nSlot])
            {
                sHotKey = CExoString((nSlot + 1) % 10);
                cFillImage = ((CGuiButton*)m_lbStances[STYLE_LIST_ICONS].GetProtoItem())->m_cBorder.m_cParams.m_cFillImage;
                break;
            }
        }
        CGuiBorderParams cBorder(cBorderParams);
        cBorder.SetFillImage(cFillImage);
        CGuiTextParams cText(cTextParams);
        cText.SetText(sHotKey);
        cText.SetAlignment(CGuiTextParams::ALIGNMENT_CENTER);
        cText.SetColor(Vector(0.1f, 0.1f, 0.1f));
        CGuiBorderParams cHilite(cHiliteParams);
        cHilite.SetFillImage(cFillImage);

        CGuiExtent cExtent = m_lbStances[STYLE_LIST_ICONS].m_cItemExtent;
        cExtent.m_nHeight = cm_nStyleRowHeight;
        CGuiButton* pButton = new CGuiButton;
        pButton->Initialize(cExtent, cText, cBorder, cHilite);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyle::OnControlSelect);
        plControls[STYLE_LIST_ICONS].Add(pButton);
    }

    {
        CGuiButton* pLevelProto = (CGuiButton*)m_lbStances[STYLE_LIST_LEVELS].GetProtoItem();
        CGuiTextParams cText(pLevelProto->m_cText.m_cParams);
        CGuiBorderParams cBorder(pLevelProto->m_cBorder.m_cParams);
        CGuiBorderParams cHilite(pLevelProto->m_cHilite.m_cParams);
        CExoString sImage = CExoString("ui_spoints_") + CExoString(pStyle->m_nLevel - 1);
        CExoString sText;
        cBorder.SetFillImage(sImage);
        cHilite.SetFillImage(sImage);

        CGuiExtent cExtent = m_lbStances[STYLE_LIST_LEVELS].m_cItemExtent;
        cExtent.m_nHeight = cm_nStyleRowHeight;
        CGuiButton* pButton = new CGuiButton;
        pButton->Initialize(cExtent, cText, cBorder, cHilite);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyle::OnControlSelect);
        plControls[STYLE_LIST_LEVELS].Add(pButton);
    }

    {
        CGuiButton* pSchoolProto = (CGuiButton*)m_lbStances[STYLE_LIST_SCHOOLS].GetProtoItem();
        CGuiTextParams cText(pSchoolProto->m_cText.m_cParams);
        CGuiBorderParams cBorder(pSchoolProto->m_cBorder.m_cParams);
        CGuiBorderParams cHilite(pSchoolProto->m_cHilite.m_cParams);
        CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(pStyle->m_nStyle);
        int nType = 0;
        CExoString sText;
        CExoString sIcon;
        if (pGroup)
        {
            nType = pGroup->GetType();
        }
        g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES)->GetCExoStringEntry(nType, STYLETYPES_COLUMN_ICON, &sIcon);
        cBorder.SetFillImage(sIcon);
        cHilite.SetFillImage(sIcon);

        CGuiExtent cExtent = m_lbStances[STYLE_LIST_SCHOOLS].m_cItemExtent;
        cExtent.m_nHeight = cm_nStyleRowHeight;
        CGuiButton* pButton = new CGuiButton;
        pButton->Initialize(cExtent, cText, cBorder, cHilite);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyle::OnControlSelect);
        plControls[STYLE_LIST_SCHOOLS].Add(pButton);
    }
}

// PC 0x0057C880
void CPanelStyle::SortListBySchool()
{
    int nNumStyles = m_lStyles.num;
    if (nNumStyles > 0)
    {
        SortListByName();
        CExoArrayList<CExoString> lSchools;
        lSchools.SetSize(nNumStyles);
        C2DA* pStyleTypes = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES);
        CTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
        for (int nStyle = 0; nStyle < nNumStyles; nStyle++)
        {
            CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(m_lStyles[nStyle]->m_nStyle);
            int nType = 0;
            if (pGroup)
            {
                nType = pGroup->GetType();
            }
            int nNameStrRef;
            unsigned int nStrRef = pStyleTypes->GetINTEntry(nType, STYLETYPES_COLUMN_NAME, &nNameStrRef) ? nNameStrRef : 0;
            lSchools[nStyle] = pTlkTable->GetSimpleString(nStrRef, TRUE, 0);
        }
        SortListsByFirstList(lSchools, m_lStyles);
    }
}

// PC 0x0057C530
void CPanelStyle::SortListsByFirstList(CExoArrayList<CExoString>& lKeys,
                                       CExoArrayList<CStyleDescriptor*>& lStyles)
{
    int nNumKeys = lKeys.num;
    for (int nStart = 0; nStart < nNumKeys; nStart++)
    {
        int nBest = nStart;
        for (int nNext = nStart + 1; nNext < nNumKeys; nNext++)
        {
            if (lKeys[nBest] > lKeys[nNext])
            {
                nBest = nNext;
            }
        }
        if (nBest > nStart)
        {
            CExoString sKey = lKeys[nBest];
            lKeys.DelIndex(nBest);
            lKeys.Insert(sKey, nStart);
            CStyleDescriptor* pStyle = lStyles[nBest];
            lStyles.DelIndex(nBest);
            lStyles.Insert(pStyle, nStart);
        }
    }
}

// PC 0x0057CA50
void CPanelStyle::SortListByMastery()
{
    int nNumStyles = m_lStyles.num;
    if (nNumStyles > 0)
    {
        SortListByName();
        for (int nStart = 0; nStart < nNumStyles; nStart++)
        {
            int nBest = nStart;
            for (int nNext = nStart + 1; nNext < nNumStyles; nNext++)
            {
                if (m_lStyles[nBest]->m_nLevel < m_lStyles[nNext]->m_nLevel)
                {
                    nBest = nNext;
                }
            }
            if (nBest > nStart)
            {
                CStyleDescriptor* pStyle = m_lStyles[nBest];
                m_lStyles.DelIndex(nBest);
                m_lStyles.Insert(pStyle, nStart);
            }
        }
    }
}

void CPanelStyle::SetDescription(unsigned long nStrRef)
{
}

void CPanelStyle::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STYLE);
    }
}

void CPanelStyle::Resort(CGuiControl* pControl, long nParam)
{
    g_pAppBase->m_nStyleSortMode = (g_pAppBase->m_nStyleSortMode + 1) % 4;
    LoadPage();
}

// PC 0x0057CF80
void CPanelStyle::MapCurrentStyle(unsigned char nSlot)
{
    int nIndex = m_lbStances[STYLE_LIST_NAMES].GetSelectedItem();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        CStyleDescriptor* pStyle = m_lStyles[nIndex];
        if (pPlayer->m_cStyleMapping.m_anStyle[nSlot] == pPlayer->GetCurrentStyle())
        {
            if (pPlayer->GetCombatState() && pPlayer->CanAffordStyleSwitch(pStyle->m_nStyle, TRUE) &&
                !pPlayer->GetStatus(STATUS_TRANSFORMATION_DONE))
            {
                pPlayer->StartStyleSwitch(pStyle->m_nStyle, FALSE, TRUE);
            }
            else
            {
                pPlayer->m_cStyleMapping.m_nCurrentSlot = pStyle->m_nStyle;
            }
        }
        pPlayer->m_cStyleMapping.m_anStyle[nSlot] = pStyle->m_nStyle;
    }
    LoadPage();
    if (m_pManager->AsWarriorsManager()->GetCombatStyleSelector())
    {
        m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->SetupIcons(TRUE);
    }
}
