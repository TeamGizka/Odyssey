// CPanelPcStyleMap.cpp: the page that maps the player's styles to the quick slots
#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "Lti/RenderSystem.h"
#include "cguimanager.h"
#include "cpanelpcstylemap.h"
#include "cpanelpcstyles.h"
#include "cpanelcombatstyleselector.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cstyledescriptor.h"
#include "cstyletreestorage.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include "crules.h"
#include "cwartlktable.h"
#define STRREF_CANCEL               121
#define STRREF_DONE                 299
#define STRREF_HELP_BACK            130059
#define STRREF_HELP_CANCEL_REMAP    130060
#define STRREF_HELP_SELECT_SLOT     130061
#define STRREF_HELP_ASSIGN_STYLE    130062
#define STRREF_HELP_MAP_STYLE       130063
#define STRREF_HELP_SELECT_STYLE    130064
#define STRREF_HELP_ASSIGN_SLOT     130065
#define STRREF_HELP_MAP_SLOT        130066

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0057AD60
CPanelPcStyleMap::CPanelPcStyleMap(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_bInOnEnter = FALSE;
    StartLoadFromLayout("lti_stylemap2");
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblAvailable, "LabelAvailable", TRUE);
    InitControl(m_lblMapped, "LabelMapped", TRUE);
    InitControl(m_lbStyleIcons, "ListStyleIcons", TRUE);
    InitControl(m_lbStyleNames, "ListStyleNames", TRUE);
    InitControl(m_lbQuickMaps, "ListQuickMaps", TRUE);
    InitControl(m_lbQuickIcons, "ListQuickIcons", TRUE);
    InitControl(m_lbQuickNames, "ListQuickNames", TRUE);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnDoneButton);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnControlUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnControlDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnControlLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnControlRight);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnDoneButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnDoneButton);
    InitControl(m_btnDone, "ButtonDone", TRUE);
    m_btnDone.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnDoneButton);
    m_btnDone.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnDoneButton);
    m_btnDone.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnEnter);
    CGuiListBox& cStyleIcons = m_lbStyleIcons;
    cStyleIcons.AddEvent(GUIEVENT_SLIDER_CHANGED, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnListScroll);
    CGuiListBox& cQuickMaps = m_lbQuickMaps;
    cQuickMaps.AddEvent(GUIEVENT_SLIDER_CHANGED, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnListScroll);
    cStyleIcons.SetActivateSelection(TRUE);
    CGuiListBox& cStyleNames = m_lbStyleNames;
    cStyleNames.SetActivateSelection(TRUE);
    cQuickMaps.SetActivateSelection(TRUE);
    m_lbQuickIcons.SetActivateSelection(TRUE);
    m_lbQuickNames.SetActivateSelection(TRUE);
    StopLoadFromLayout();
    m_nSelectedStyle = STYLEMAP_NO_SELECTION;
    m_nSelectedSlot = STYLEMAP_NO_SELECTION;
    FillStyleLists();
    FillQuickLists();
    SetActiveControl(&cStyleNames, FALSE);
}

// PC 0x00579570
void CPanelPcStyleMap::OnEnter(CGuiControl* pControl, long nParam)
{
    if (m_bInOnEnter)
    {
        return;
    }
    m_bInOnEnter = TRUE;
    if (pControl == &m_btnDone)
    {
        if (m_nSelectedStyle < 0 && m_nSelectedSlot < 0)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CANCEL_REMAP);
        }
        if (m_nSelectedStyle < 0)
        {
            m_lbStyleIcons.SetSelectedControl(-1, FALSE);
            m_lbStyleNames.SetSelectedControl(-1, FALSE);
        }
        if (m_nSelectedSlot < 0)
        {
            m_lbQuickMaps.SetSelectedControl(-1, FALSE);
            m_lbQuickIcons.SetSelectedControl(-1, FALSE);
            m_lbQuickNames.SetSelectedControl(-1, FALSE);
        }
    }
    else
    {
        CGuiListBox* pList;
        if (pControl->AsButton())
        {
            pList = pControl->m_pParent->AsCGuiListBox();
        }
        else
        {
            pList = pControl->AsCGuiListBox();
        }
        if (pList != m_pActiveControl)
        {
            SetActiveControl(pList, FALSE);
        }
        if (pList == &m_lbStyleIcons || pList == &m_lbStyleNames)
        {
            CGuiListBox* pOther = &m_lbStyleIcons;
            if (pList == &m_lbStyleIcons)
            {
                pOther = &m_lbStyleNames;
            }
            if (m_nSelectedStyle >= 0)
            {
                m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELECT_SLOT);
                pList->SetTopVisible(pOther->m_nTopVisibleItem, false);
                pList->SetSelectedControl(pOther->GetSelectedItem(), FALSE);
            }
            else
            {
                pOther->SetTopVisible(pList->m_nTopVisibleItem, false);
                pOther->SetSelectedControl(pList->GetSelectedItem(), FALSE);
                if (m_nSelectedSlot >= 0)
                {
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ASSIGN_STYLE);
                }
                else
                {
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_MAP_STYLE);
                    m_lbQuickMaps.SetSelectedControl(-1, FALSE);
                    m_lbQuickIcons.SetSelectedControl(-1, FALSE);
                    m_lbQuickNames.SetSelectedControl(-1, FALSE);
                }
            }
        }
        else if (pList == &m_lbQuickMaps || pList == &m_lbQuickIcons || pList == &m_lbQuickNames)
        {
            CGuiListBox* pOther;
            CGuiListBox* pThird;
            if (pList == &m_lbQuickMaps)
            {
                pOther = &m_lbQuickIcons;
                pThird = &m_lbQuickNames;
            }
            else if (pList == &m_lbQuickIcons)
            {
                pOther = &m_lbQuickMaps;
                pThird = &m_lbQuickNames;
            }
            else
            {
                pOther = &m_lbQuickMaps;
                pThird = &m_lbQuickIcons;
            }
            if (m_nSelectedSlot >= 0)
            {
                m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELECT_STYLE);
                pList->SetTopVisible(pOther->m_nTopVisibleItem, false);
                pList->SetSelectedControl(pOther->GetSelectedItem(), FALSE);
            }
            else
            {
                pOther->SetTopVisible(pList->m_nTopVisibleItem, false);
                pOther->SetSelectedControl(pList->GetSelectedItem(), FALSE);
                pThird->SetTopVisible(pList->m_nTopVisibleItem, false);
                pThird->SetSelectedControl(pList->GetSelectedItem(), FALSE);
                if (m_nSelectedStyle >= 0)
                {
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ASSIGN_SLOT);
                }
                else
                {
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_MAP_SLOT);
                    m_lbStyleIcons.SetSelectedControl(-1, FALSE);
                    m_lbStyleNames.SetSelectedControl(-1, FALSE);
                }
            }
        }
    }
    m_bInOnEnter = FALSE;
}

// PC 0x00579880
void CPanelPcStyleMap::OnControlUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        if (pControl == &m_btnDone)
        {
            if (m_nSelectedStyle >= 0)
            {
                SetActiveControl(&m_lbQuickNames, TRUE);
                m_lbQuickNames.SetSelectedControl(m_lbQuickNames.GetNumItems() - 1, FALSE);
            }
            else
            {
                SetActiveControl(&m_lbStyleNames, TRUE);
                m_lbStyleNames.SetSelectedControl(m_lbStyleNames.GetNumItems() - 1, FALSE);
            }
        }
        else
        {
            CGuiListBox* pList = pControl->AsCGuiListBox();
            if (pList == NULL)
            {
                pList = pControl->m_pParent->AsCGuiListBox();
            }
            if (pList != NULL && pList->GetSelectedItem() == 0)
            {
                pList->SetSelectedControl(-1, FALSE);
                SetActiveControl(&m_btnDone, FALSE);
                m_bPassInputToControl = FALSE;
            }
        }
    }
}

// PC 0x00579940
void CPanelPcStyleMap::OnControlDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        if (pControl == &m_btnDone)
        {
            if (m_nSelectedStyle >= 0)
            {
                SetActiveControl(&m_lbQuickNames, TRUE);
                m_lbQuickNames.SetSelectedControl(0, FALSE);
            }
            else
            {
                SetActiveControl(&m_lbStyleNames, TRUE);
                m_lbStyleNames.SetSelectedControl(0, FALSE);
            }
        }
        else
        {
            CGuiListBox* pList = pControl->AsCGuiListBox();
            if (pList == NULL)
            {
                pList = pControl->m_pParent->AsCGuiListBox();
            }
            if (pList != NULL && pList->GetSelectedItem() == pList->GetNumItems() - 1)
            {
                pList->SetSelectedControl(-1, FALSE);
                SetActiveControl(&m_btnDone, FALSE);
                m_bPassInputToControl = FALSE;
            }
        }
    }
}

// PC 0x005799F0
void CPanelPcStyleMap::OnControlLeft(CGuiControl* pControl, long nParam)
{
    if (nParam != -1)
    {
        return;
    }
    CGuiListBox* pList = pControl->AsCGuiListBox();
    if (pList == NULL)
    {
        pList = pControl->m_pParent->AsCGuiListBox();
        if (pList == NULL)
        {
            return;
        }
    }
    if (m_nSelectedStyle < 0 && m_nSelectedSlot < 0)
    {
        int nItem = pList->GetSelectedItem();
        if (pList != &m_lbStyleIcons && pList != &m_lbStyleNames)
        {
            if (nItem >= m_lbStyleNames.GetNumItems())
            {
                nItem = m_lbStyleNames.GetNumItems() - 1;
            }
            m_lbStyleIcons.SetSelectedControl(nItem, FALSE);
            m_lbStyleNames.SetSelectedControl(nItem, FALSE);
            m_lbQuickMaps.SetSelectedControl(-1, FALSE);
            m_lbQuickIcons.SetSelectedControl(-1, FALSE);
            m_lbQuickNames.SetSelectedControl(-1, FALSE);
            SetActiveControl(&m_lbStyleNames, FALSE);
        }
        else
        {
            if (nItem >= m_lbQuickMaps.GetNumItems())
            {
                nItem = m_lbQuickMaps.GetNumItems() - 1;
            }
            m_lbQuickMaps.SetSelectedControl(nItem, FALSE);
            m_lbQuickIcons.SetSelectedControl(nItem, FALSE);
            m_lbQuickNames.SetSelectedControl(nItem, FALSE);
            m_lbStyleIcons.SetSelectedControl(-1, FALSE);
            m_lbStyleNames.SetSelectedControl(-1, FALSE);
            SetActiveControl(&m_lbQuickNames, FALSE);
        }
    }
    m_bPassInputToControl = FALSE;
}

// PC 0x00579B20
void CPanelPcStyleMap::OnControlRight(CGuiControl* pControl, long nParam)
{
    if (nParam != 1)
    {
        return;
    }
    CGuiListBox* pList = pControl->AsCGuiListBox();
    if (pList == NULL)
    {
        pList = pControl->m_pParent->AsCGuiListBox();
        if (pList == NULL)
        {
            return;
        }
    }
    if (m_nSelectedStyle < 0 && m_nSelectedSlot < 0)
    {
        int nItem = pList->GetSelectedItem();
        if (pList != &m_lbStyleIcons && pList != &m_lbStyleNames)
        {
            if (nItem >= m_lbStyleNames.GetNumItems())
            {
                nItem = m_lbStyleNames.GetNumItems() - 1;
            }
            m_lbStyleIcons.SetSelectedControl(nItem, FALSE);
            m_lbStyleNames.SetSelectedControl(nItem, FALSE);
            m_lbQuickMaps.SetSelectedControl(-1, FALSE);
            m_lbQuickIcons.SetSelectedControl(-1, FALSE);
            m_lbQuickNames.SetSelectedControl(-1, FALSE);
            SetActiveControl(&m_lbStyleNames, FALSE);
        }
        else
        {
            if (nItem >= m_lbQuickMaps.GetNumItems())
            {
                nItem = m_lbQuickMaps.GetNumItems() - 1;
            }
            m_lbQuickMaps.SetSelectedControl(nItem, FALSE);
            m_lbQuickIcons.SetSelectedControl(nItem, FALSE);
            m_lbQuickNames.SetSelectedControl(nItem, FALSE);
            m_lbStyleIcons.SetSelectedControl(-1, FALSE);
            m_lbStyleNames.SetSelectedControl(-1, FALSE);
            SetActiveControl(&m_lbQuickNames, FALSE);
        }
    }
    m_bPassInputToControl = FALSE;
}

// PC 0x00579520
void CPanelPcStyleMap::OnListScroll(CGuiControl* pControl, long nParam)
{
    if (pControl->AsCGuiListBox())
    {
        SetActiveControl(pControl, FALSE);
        short nTop = pControl->AsCGuiListBox()->m_nTopVisibleItem;
        pControl->AsCGuiListBox()->SetSelectedControl(nTop, FALSE);
    }
}

// PC 0x0057A7A0
void CPanelPcStyleMap::FillStyleLists()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    C2DA* pStyleTypes = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES);
    m_lStyles.num = 0;
    if (pPlayer)
    {
        int nNumStyles = pPlayer->GetStyleList().num;
        for (int nStyle = 0; nStyle < nNumStyles; nStyle++)
        {
            CStyleDescriptor* pStyle = pPlayer->m_lStyles[nStyle];
            unsigned int nStyleId = pStyle->m_nStyle;
            if (pStyle->IsValid())
            {
                CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(nStyleId);
                BOOL bDisplay;
                if (pGroup && pStyleTypes->GetINTEntry(pGroup->GetType(), STYLETYPES_COLUMN_DISPLAY, &bDisplay) && bDisplay)
                {
                    m_lStyles.Add(pStyle);
                }
            }
        }
    }

    CExoArrayList<CGuiControl*> lIcons;
    CExoArrayList<CGuiControl*> lNames;
    lIcons.SetSize(m_lStyles.num);
    lNames.SetSize(m_lStyles.num);
    for (int nIndex = 0; nIndex < m_lStyles.num; nIndex++)
    {
        CStyleDescriptor* pStyle = m_lStyles[nIndex];
        CGuiBorderParams cBorder(CResRef(), CResRef(), CResRef(), GUI_BORDER_FILL_MODE_STRETCH, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
        CGuiBorderParams cHilite(CResRef(), CResRef(), CResRef(), GUI_BORDER_FILL_MODE_STRETCH, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
        CGuiTextParams cText;

        CGuiButton* pProto = m_lbStyleIcons.GetProtoItem()->AsButton();
        cBorder = pProto->m_cBorder.m_cParams;
        cBorder.SetFillImage(pStyle->m_sIcon);
        cHilite = pProto->m_cHilite.m_cParams;
        cHilite.SetFillImage(pStyle->m_sIcon);
        CGuiButton* pButton = new CGuiButton;
        pButton->Initialize(pProto->m_cExtent, pProto->m_cText.m_cParams, cBorder, cHilite);
        pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnStyleActivate);
        pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnStyleActivate);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnEnter);
        lIcons[nIndex] = pButton;

        pProto = m_lbStyleNames.GetProtoItem()->AsButton();
        cBorder = pProto->m_cBorder.m_cParams;
        cHilite = pProto->m_cHilite.m_cParams;
        cText = pProto->m_cText.m_cParams;
        cText.SetStrRef(pStyle->m_nNameStrRef);
        pButton = new CGuiButton;
        pButton->Initialize(pProto->m_cExtent, cText, cBorder, cHilite);
        pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnStyleActivate);
        pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnStyleActivate);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnEnter);
        lNames[nIndex] = pButton;
    }
    m_lbStyleIcons.AddControls(lIcons, lIcons.num, FALSE, FALSE, TRUE);
    m_lbStyleNames.AddControls(lNames, lNames.num, FALSE, FALSE, TRUE);
}

// PC 0x00579E00
void CPanelPcStyleMap::FillQuickLists()
{
    if (m_lStyles.GetSize() == 0)
    {
        OutputDebugString("FillQuickLists(): Style list is empty, call FillStyleLists() first.\n");
        return;
    }

    CExoArrayList<CGuiControl*> lMaps;
    CExoArrayList<CGuiControl*> lIcons;
    CExoArrayList<CGuiControl*> lNames;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nSlots = STYLEMAPPING_NUM_SLOTS;
    lMaps.SetSize(nSlots);
    lIcons.SetSize(nSlots);
    lNames.SetSize(nSlots);
    for (int nSlot = 0; nSlot < nSlots; nSlot++)
    {
        CStyleDescriptor* pStyle = NULL;
        CGuiBorderParams cBorder(CResRef(), CResRef(), CResRef(), GUI_BORDER_FILL_MODE_STRETCH, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
        CGuiBorderParams cHilite(CResRef(), CResRef(), CResRef(), GUI_BORDER_FILL_MODE_STRETCH, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
        CGuiTextParams cText;

        int nMapped = pPlayer->m_cStyleMapping.m_anStyle[nSlot];
        for (int nStyle = 0; nStyle < m_lStyles.GetSize(); nStyle++)
        {
            if (m_lStyles[nStyle]->m_nStyle == nMapped)
            {
                pStyle = m_lStyles[nStyle];
                break;
            }
        }

        CGuiButton* pProto = m_lbQuickMaps.GetProtoItem()->AsButton();
        cBorder = pProto->m_cBorder.m_cParams;
        cHilite = pProto->m_cBorder.m_cParams;
        cText = pProto->m_cText.m_cParams;
        cText.SetText(CExoString((nSlot + 1) % 10));
        CGuiButton* pButton = new CGuiButton;
        pButton->Initialize(pProto->m_cExtent, cText, cBorder, cHilite);
        pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnQuickActivate);
        pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnQuickActivate);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnEnter);
        lMaps[nSlot] = pButton;

        pProto = m_lbQuickIcons.GetProtoItem()->AsButton();
        cBorder = pProto->m_cBorder.m_cParams;
        cHilite = pProto->m_cHilite.m_cParams;
        if (pStyle)
        {
            cBorder.SetFillImage(pStyle->m_sIcon);
            cHilite.SetFillImage(pStyle->m_sIcon);
        }
        else
        {
            cHilite.SetFillImage("");
        }
        pButton = new CGuiButton;
        pButton->Initialize(pProto->m_cExtent, pProto->m_cText.m_cParams, cBorder, cHilite);
        pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnQuickActivate);
        pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnQuickActivate);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnEnter);
        lIcons[nSlot] = pButton;

        pProto = m_lbQuickNames.GetProtoItem()->AsButton();
        cBorder = pProto->m_cBorder.m_cParams;
        cHilite = pProto->m_cHilite.m_cParams;
        cText = pProto->m_cText.m_cParams;
        if (pStyle)
        {
            cText.SetStrRef(pStyle->m_nNameStrRef);
        }
        else
        {
            cText.SetStrRef(STYLEMAP_STRREF_EMPTY_SLOT);
        }
        pButton = new CGuiButton;
        pButton->Initialize(pProto->m_cExtent, cText, cBorder, cHilite);
        pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnQuickActivate);
        pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnQuickActivate);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelPcStyleMap::OnEnter);
        lNames[nSlot] = pButton;
    }
    m_lbQuickMaps.AddControls(lMaps, lMaps.GetSize(), FALSE, FALSE, TRUE);
    m_lbQuickIcons.AddControls(lIcons, lIcons.GetSize(), FALSE, FALSE, TRUE);
    m_lbQuickNames.AddControls(lNames, lNames.GetSize(), FALSE, FALSE, TRUE);
}

// PC 0x0057A640
void CPanelPcStyleMap::OnDoneButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_nSelectedStyle < 0 && m_nSelectedSlot < 0)
        {
            m_pManager->AsWarriorsManager()->DeletePanel(PANEL_PC_STYLE_MAP);
            CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
            ((CPanelStyle*)pManager->GetPanel(PANEL_STYLE))->LoadPage();
            if (m_pManager->AsWarriorsManager()->GetCombatStyleSelector())
            {
                m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->SetupIcons(TRUE);
            }
        }
        else
        {
            DoStyleRemap();
            m_lbStyleIcons.SetSelectedControl(-1, FALSE);
            m_lbStyleNames.SetSelectedControl(-1, FALSE);
            m_lbQuickMaps.SetSelectedControl(-1, FALSE);
            m_lbQuickIcons.SetSelectedControl(-1, FALSE);
            m_lbQuickNames.SetSelectedControl(-1, FALSE);
        }
    }
}

// PC 0x0057A710
void CPanelPcStyleMap::OnStyleActivate(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_nSelectedStyle = pControl->m_pParent->AsCGuiListBox()->GetSelectedItem();
        if (m_nSelectedSlot >= 0)
        {
            DoStyleRemap();
        }
        else
        {
            FadeList(&m_lbStyleIcons, FALSE);
            FadeList(&m_lbStyleNames, FALSE);
            m_btnDone.m_cText.m_cParams.SetStrRef(STRREF_CANCEL);
            m_lbQuickNames.SetSelectedControl(0, FALSE);
            SetActiveControl(&m_lbQuickNames, FALSE);
        }
    }
}

// PC 0x00579D20
void CPanelPcStyleMap::OnQuickActivate(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        int nSlot = pControl->m_pParent->AsCGuiListBox()->GetSelectedItem();
        m_nSelectedSlot = nSlot;
        if (m_nSelectedStyle >= 0)
        {
            DoStyleRemap();
            m_lbQuickMaps.SetSelectedControl(nSlot, FALSE);
            m_lbQuickIcons.SetSelectedControl(nSlot, FALSE);
            m_lbQuickNames.SetSelectedControl(nSlot, FALSE);
            SetActiveControl(&m_lbQuickNames, FALSE);
        }
        else
        {
            FadeList(&m_lbQuickMaps, FALSE);
            FadeList(&m_lbQuickIcons, FALSE);
            FadeList(&m_lbQuickNames, FALSE);
            m_btnDone.m_cText.m_cParams.SetStrRef(STRREF_CANCEL);
            m_lbStyleNames.SetSelectedControl(0, FALSE);
            SetActiveControl(&m_lbStyleNames, FALSE);
        }
    }
}

void CPanelPcStyleMap::OnExit(CGuiControl* pControl, long nParam)
{
}

// PC 0x00579C50
void CPanelPcStyleMap::FadeList(CGuiListBox* pList, BOOL bEnable)
{
    float fAlpha = bEnable ? 1.0f : 0.3f;
    for (int nItem = 0; nItem < pList->GetNumItems(); nItem++)
    {
        CGuiButton* pButton = pList->GetControl(nItem)->AsButton();
        if (nItem == pList->GetSelectedItem())
        {
            if (pButton)
            {
                pButton->m_cText.m_cParams.m_bHilightText = !bEnable;
                pButton->m_cHilite.m_cParams.SetPulsingAlpha(!bEnable, !bEnable, !bEnable);
            }
        }
        else if (pButton)
        {
            pButton->m_cText.m_cParams.m_fAlpha = fAlpha;
            pButton->m_cBorder.m_cParams.SetAlpha(fAlpha);
        }
    }
    pList->SetIgnoreMouse(!bEnable);
}

// PC 0x0057A480
void CPanelPcStyleMap::DoStyleRemap()
{
    if (m_nSelectedStyle >= 0 && m_nSelectedSlot >= 0)
    {

        RenderSystem::Log("CPanelPcStyleMap: Style \"%s\" mapped to QuickSlot[%i]\n",
                          g_pExoBase->GetTlkTable()->GetSimpleString(m_lStyles[m_nSelectedStyle]->m_nNameStrRef, TRUE, 0),
                          m_nSelectedSlot + 1);
        EXOASSERT(m_nSelectedSlot < STYLEMAPPING_NUM_SLOTS);
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer)
        {
            pPlayer->m_cStyleMapping.m_anStyle[m_nSelectedSlot] = m_lStyles[m_nSelectedStyle]->m_nStyle;
            FillQuickLists();
        }
    }
    if (m_nSelectedStyle >= 0)
    {
        FadeList(&m_lbStyleIcons, TRUE);
        FadeList(&m_lbStyleNames, TRUE);
        m_nSelectedStyle = STYLEMAP_NO_SELECTION;
    }
    if (m_nSelectedSlot >= 0)
    {
        FadeList(&m_lbQuickMaps, TRUE);
        FadeList(&m_lbQuickIcons, TRUE);
        FadeList(&m_lbQuickNames, TRUE);
        m_nSelectedSlot = STYLEMAP_NO_SELECTION;
    }
    m_btnDone.m_cText.m_cParams.SetStrRef(STRREF_DONE);
}
