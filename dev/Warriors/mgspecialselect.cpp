///////////////////////////////////////////////////////////////////////////////
//  mgspecialselect.cpp
///////////////////////////////////////////////////////////////////////////////

#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameoptions.h"
#include "cplayercreature.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpanelmgspecialselect.h"

// PC 0x005916D0
void CPanelMGSpecialSelect::OnGo(CGuiControl* pControl, long nParam)
{
    int nWeapon1 = m_bSlotUsed[0] ? m_btnSpecial[0].GetUserData() : -1;
    int nWeapon2 = m_bSlotUsed[1] ? m_btnSpecial[1].GetUserData() : -1;
    int nWeapon3 = m_bSlotUsed[2] ? m_btnSpecial[2].GetUserData() : -1;
    CGameOptions* pOptions = g_pAppBase->m_pGameOptions;
    pOptions->m_anMGSpecial[0] = nWeapon1;
    pOptions->m_anMGSpecial[1] = nWeapon2;
    pOptions->m_anMGSpecial[2] = nWeapon3;
    g_pAppBase->GetGameOptions()->SaveToDisk();
    g_pAppBase->GetCampaign()->ActivateMiniGame(m_nMissionGroup, m_sAreaTag, m_sWaypoint, m_bReserved10992, m_nReserved10996, m_bFromMenu, nWeapon1, nWeapon2, nWeapon3);
}

// PC 0x00591790
int CPanelMGSpecialSelect::IsSpecialActive()
{
    int bActive = FALSE;
    for (int i = 0; i < MG_SPECIAL_SLOTS && !bActive; i++)
    {
        bActive = m_pActiveControl == &m_btnSpecial[i];
    }
    return bActive;
}

// PC 0x005917C0
void CPanelMGSpecialSelect::EnableSelected(int nSlot, unsigned int nStrRef, CExoString sIcon, int nWeapon)
{
    m_btnSpecial[nSlot].m_cText.SetStrRef(nStrRef);
    m_btnSpecial[nSlot].m_nUserData = nWeapon;
    m_btnSpecial[nSlot].InitializeIcon(sIcon, sIcon, 0);
    m_bSlotUsed[nSlot] = TRUE;
    if (++m_nNextSlot == MG_SPECIAL_SLOTS)
        m_nNextSlot = -1;
}

// PC 0x005918A0
void CPanelMGSpecialSelect::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (m_bFromMenu && nParam > 0)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_MG_SPECIAL_SELECT);
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_MINIGAME, 0);
    }
}

// PC 0x005918F0
void CPanelMGSpecialSelect::UpdateDescription()
{
    CGuiControl* pActive = m_pActiveControl;
    if (!pActive)
        return;
    CGuiButton* pButton;
    if (pActive->AsButton())
        pButton = pActive->AsButton();
    else if (pActive == &m_lbAvailable && m_lbAvailable.GetSelectedControl())
        pButton = m_lbAvailable.GetSelectedControl()->AsButton();
    else
        return;
    if (pButton)
    {
        m_lbDescription.ClearItems();
        CGuiExtent cExtent = m_lbDescription.m_cExtent;
        cExtent.m_nWidth -= m_lbDescription.m_cScrollBar.m_cExtent.m_nWidth;
        m_lblDescription.SetExtent(cExtent);
        int nStrRef = -1;
        m_pWeapons2DA->GetINTEntry(pButton->GetUserData(), MGWEAPONS_COLUMN_DESCRIPTION, &nStrRef);
        m_lblDescription.m_cText.SetStrRef(nStrRef);
        int nHeight = m_lblDescription.m_cText.GetIdealHeight(-1);
        if (nHeight == 0)
            nHeight = 1;
        cExtent.m_nHeight = nHeight;
        m_lblDescription.SetExtent(cExtent);
        CGuiControl* pLabel = &m_lblDescription;
        m_lbDescription.AddControls(&pLabel, 1, 0, 0, 0, 1);
        if (nHeight > m_lbDescription.m_cExtent.m_nHeight)
            m_lbDescription.SetItemsOversized(TRUE);
        else
            m_lbDescription.SetItemsOversized(FALSE);
    }
}

// PC 0x00591A30
void CPanelMGSpecialSelect::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnBack)
    {
        for (int i = 0; i < m_lbAvailable.GetNumItems(); i++)
            if (m_lbAvailable.GetControl(i))
                m_lbAvailable.GetControl(i)->SetActive(FALSE);
    }
    else if (pControl == &m_btnStart)
    {
        for (int i = 0; i < m_lbAvailable.GetNumItems(); i++)
            if (m_lbAvailable.GetControl(i))
                m_lbAvailable.GetControl(i)->SetActive(FALSE);
    }
    else if (pControl == &m_btnSpecial[0] || pControl == &m_btnSpecial[1] || pControl == &m_btnSpecial[2])
    {
        for (int i = 0; i < m_lbAvailable.GetNumItems(); i++)
            if (m_lbAvailable.GetControl(i))
                m_lbAvailable.GetControl(i)->SetActive(FALSE);
    }
    else if (pControl == &m_lbAvailable)
        SetActiveControl(&m_lbAvailable, 0);
    else
        SetActiveControl(&m_lbAvailable, 0);
    UpdateDescription();
}

// PC 0x00591B80
CPanelMGSpecialSelect::~CPanelMGSpecialSelect()
{
    delete m_pWeapons2DA;
    m_pWeapons2DA = NULL;
    m_lbAvailable.SetOwnsItems(TRUE);
}

// PC 0x00591CE0
void CPanelMGSpecialSelect::OnAdd(CGuiControl* pControl, long nParam)
{
    if (m_nNextSlot != -1)
    {
        if (pControl->AsCGuiListBox()->GetSelectedControl())
        {
            CGuiButton* pButton = pControl->AsCGuiListBox()->GetSelectedControl()->AsButton();
            if (pButton)
            {
                int nIndex = m_lWeapons.IndexOf(pButton);
                if (nIndex != -1)
                {
                    EnableSelected(m_nNextSlot, ((CGuiIconTextButton*)pButton)->m_cText.m_cParams.m_nStrRef, ((CGuiIconTextButton*)pButton)->m_cIcon.m_cParams.m_cFillImage.GetResRefStr(), pButton->GetUserData());
                    m_lbAvailable.ClearItems();
                    delete m_lWeapons[nIndex];
                    m_lWeapons.DelIndex(nIndex);
                    m_lbAvailable.AddControls(m_lWeapons, 0, 0, 0, 1);
                    if (m_lbAvailable.GetNumItems() > 0)
                    {
                        if (nIndex < m_lbAvailable.GetNumItems())
                            m_lbAvailable.SetActiveControl(m_lWeapons[nIndex], 0);
                        else
                            m_lbAvailable.SetActiveControl(m_lWeapons[m_lbAvailable.GetNumItems() - 1], 0);
                    }
                    else if (m_btnSpecial[0].m_cText.m_cParams.m_sText != "")
                        SetActiveControl(&m_btnSpecial[0], 0);
                }
            }
        }
    }
    else
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        if (pPanel)
        {
            pPanel->HideCancelButton(TRUE);
            pPanel->SetTextLabel(TLK_STRREF_MG_SPECIALS_FULL);
        }
    }
}

// PC 0x00591E60
void CPanelMGSpecialSelect::OnChangeFocus(CGuiControl* pControl, long nParam)
{
    if (nParam != FOCUS_STEP_NEXT && nParam != FOCUS_STEP_PREVIOUS)
        return;
    if (m_btnBack.m_bEnabled)
    {
        if (m_pActiveControl == &m_btnBack)
        {
            if (nParam == FOCUS_STEP_NEXT)
                SetActiveControl(&m_btnStart, 0);
            else
            {
                SetActiveControl(&m_btnSpecial[0], 0);
                if (m_btnSpecial[0].m_cText.m_cParams.m_sText == "")
                    SetActiveControl(&m_lbAvailable, 0);
            }
        }
        else if (m_pActiveControl == &m_btnStart)
            if (nParam == FOCUS_STEP_NEXT)
                SetActiveControl(&m_lbAvailable, 0);
            else
                SetActiveControl(&m_btnBack, 0);
        else if (m_pActiveControl == &m_lbAvailable)
        {
            if (nParam == FOCUS_STEP_NEXT)
            {
                SetActiveControl(&m_btnSpecial[0], 0);
                if (m_btnSpecial[0].m_cText.m_cParams.m_sText == "")
                    SetActiveControl(&m_btnBack, 0);
            }
            else
                SetActiveControl(&m_btnStart, 0);
        }
        else if (nParam == FOCUS_STEP_NEXT)
            SetActiveControl(&m_btnBack, 0);
        else
            SetActiveControl(&m_lbAvailable, 0);
    }
    else if (m_pActiveControl == &m_btnStart)
    {
        if (nParam == FOCUS_STEP_NEXT)
            SetActiveControl(&m_lbAvailable, 0);
        else
        {
            SetActiveControl(&m_btnSpecial[0], 0);
            if (m_btnSpecial[0].m_cText.m_cParams.m_sText == "")
                SetActiveControl(&m_lbAvailable, 0);
        }
    }
    else if (m_pActiveControl == &m_lbAvailable)
    {
        if (nParam == FOCUS_STEP_NEXT)
        {
            SetActiveControl(&m_btnSpecial[0], 0);
            if (m_btnSpecial[0].m_cText.m_cParams.m_sText == "")
                SetActiveControl(&m_btnStart, 0);
        }
        else
            SetActiveControl(&m_btnStart, 0);
    }
    else if (nParam == FOCUS_STEP_NEXT)
        SetActiveControl(&m_btnStart, 0);
    else
        SetActiveControl(&m_lbAvailable, 0);
    UpdateDescription();
}

// PC 0x00592060
void CPanelMGSpecialSelect::OnChangeFocusSelected(CGuiControl* pControl, long nParam)
{
    if (IsSpecialActive())
    {
        int nSlot = (CGuiIconTextButton*)m_pActiveControl->AsButton() - m_btnSpecial;
        if (nParam == FOCUS_STEP_PREVIOUS)
        {
            if (++nSlot == MG_SPECIAL_SLOTS)
                nSlot = 0;
            while (!m_bSlotUsed[nSlot])
                if (++nSlot == MG_SPECIAL_SLOTS)
                    nSlot = 0;
        }
        else if (nParam == FOCUS_STEP_NEXT)
        {
            if (--nSlot < 0)
                nSlot = MG_SPECIAL_SLOTS - 1;
            while (!m_bSlotUsed[nSlot])
                if (--nSlot < 0)
                    nSlot = MG_SPECIAL_SLOTS - 1;
        }
        if (m_btnSpecial[nSlot].m_cText.m_cParams.m_sText != "")
        {
            SetActiveControl(&m_btnSpecial[nSlot], 1);
            UpdateDescription();
        }
        else
            SetActiveControl(NULL, 0);
    }
    else
        UpdateDescription();
}

// PC 0x00592190
void CPanelMGSpecialSelect::LoadWeapons()
{
    CGuiExtent cExtent;
    CExoString sIcon;
    int nUnlocked[MG_SPECIAL_WEAPONS], *pnWeapons;
    CGuiButton* pProto = (CGuiButton*)m_lbAvailable.m_pProtoItem;
    cExtent = pProto->m_cExtent;
    m_nNextSlot = 0;
    m_pWeapons2DA = new C2DA("mgweapons", FALSE);
    if (m_pWeapons2DA && m_pWeapons2DA->Load2DArray())
    {
        if (m_bFromMenu)
            pnWeapons = g_pAppBase->GetGameOptions()->m_anMGUnlocked;
        else if (g_pAppBase->m_pCampaign && g_pAppBase->GetCampaign()->GetPlayerCreature())
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            pPlayer->GetUnlockedSpecialWeapons(nUnlocked);
            pnWeapons = nUnlocked;
        }
        else
        {
            EXOWARNING(FALSE, "CPanelMGSpecialSelect::LoadWeapons(): No campaign, no player creature, no service.");
            memset(nUnlocked, -1, sizeof(nUnlocked));
            pnWeapons = nUnlocked;
        }

        for (int i = 0; i < MG_SPECIAL_WEAPONS; i++)
        {
            if (pnWeapons[i] == -1)
                break;
            int nWeapon = pnWeapons[i];
            int nStrRef;
            int bSelected = FALSE;
            for (int j = 0; j < MG_SPECIAL_SLOTS && !bSelected; j++)
            {
                bSelected = nWeapon == g_pAppBase->GetGameOptions()->m_anMGSpecial[j];
                if (!m_bFromMenu && bSelected)
                {
                    // The weapon must be one the player still has
                    bSelected = FALSE;
                    for (int k = 0; !bSelected && k < MG_SPECIAL_SLOTS; k++)
                    {
                        if (nUnlocked[k] == nWeapon)
                            bSelected = TRUE;
                    }
                }
            }

            m_pWeapons2DA->GetINTEntry(nWeapon, MGWEAPONS_COLUMN_NAME, &nStrRef);
            m_pWeapons2DA->GetCExoStringEntry(pnWeapons[i], MGWEAPONS_COLUMN_ICON, &sIcon);
            if (!bSelected)
            {
                CGuiIconTextButton* pButton = new CGuiIconTextButton();
                pButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, cExtent.m_nWidth, cExtent.m_nHeight, 0);
                pButton->m_cText.SetStrRef(nStrRef);
                pButton->SetExtent(cExtent);
                pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnEnter);
                pButton->InitializeIcon(sIcon, sIcon, 0);
                pButton->m_nUserData = pnWeapons[i];
                m_lWeapons.Add(pButton);
            }
            else if (m_nNextSlot != -1)
            {
                EnableSelected(m_nNextSlot, nStrRef, sIcon, pnWeapons[i]);
            }
        }
        m_lbAvailable.AddControls(m_lWeapons, 0, 0, 0, 1);
    }
    else
    {
//
//
//
//
//
//
        EXOWARNING(FALSE, "CPanelMGSpecialSelect::LoadWeapons(): Couldn't open and load mgweapons.2da");
    }
}

// PC 0x00592590
void CPanelMGSpecialSelect::OnRemove(CGuiControl* pControl, long nParam)
{
    CGuiIconTextButton* pButton = (CGuiIconTextButton*)pControl->AsButton();
    if (!(pButton->m_cText.m_cParams.m_sText == "") && pButton)
    {
        int nSlot = pButton - m_btnSpecial;
        CGuiButton* pProto = (CGuiButton*)m_lbAvailable.m_pProtoItem;
        CGuiExtent cExtent = pProto->m_cExtent;
        CGuiIconTextButton* pNewButton = new CGuiIconTextButton();
        if (pNewButton)
        {
            pNewButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, cExtent.m_nWidth, cExtent.m_nHeight, 0);
            CExoString sIcon(m_btnSpecial[nSlot].m_cIcon.m_cParams.m_cFillImage.GetResRefStr());
            pNewButton->InitializeIcon(sIcon, sIcon, 0);
            pNewButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnEnter);
            int nStrRef;
            pNewButton->m_nUserData = pButton->GetUserData();
            m_pWeapons2DA->GetINTEntry(pButton->GetUserData(), MGWEAPONS_COLUMN_NAME, &nStrRef);
            pNewButton->m_cText.SetStrRef(nStrRef);
            m_lWeapons.Add(pNewButton);
            m_lbAvailable.AddControls(m_lWeapons, 0, 0, 0, 1);

            // Empty the slot
            pButton->m_cText.m_cParams.SetText("");
            pButton->m_cText.SetStrRef((unsigned int)-1);
            pButton->InitializeIcon("", "", 0);
            pButton->m_nUserData = -1;
            int nActive = pButton - m_btnSpecial;
            m_bSlotUsed[nSlot] = FALSE;
            m_nNextSlot = nSlot;

            // The slots after it move up
            if (nSlot < MG_SPECIAL_SLOTS - 1)
            {
                for (int i = nSlot + 1; i < MG_SPECIAL_SLOTS; i++)
                {
                    if (m_bSlotUsed[i])
                    {
                        m_btnSpecial[nSlot].m_cText.SetStrRef(m_btnSpecial[i].m_cText.m_cParams.m_nStrRef);
                        sIcon = m_btnSpecial[i].m_cIcon.m_cParams.m_cFillImage.GetResRefStr();
                        m_btnSpecial[nSlot].InitializeIcon(sIcon, sIcon, 0);
                        m_btnSpecial[nSlot].m_nUserData = m_btnSpecial[i].m_nUserData;
                        m_bSlotUsed[nSlot] = TRUE;
                        m_btnSpecial[i].SetActive(FALSE);
                        m_btnSpecial[i].m_cText.m_cParams.SetText("");
                        m_btnSpecial[i].m_cText.SetStrRef((unsigned int)-1);
                        m_btnSpecial[i].InitializeIcon("", "", 0);
                        m_btnSpecial[i].m_nUserData = -1;
                        m_bSlotUsed[i] = FALSE;
                        nSlot++;
                    }
                }
                m_nNextSlot = nSlot;
            }

            while (nActive >= 0 && !m_bSlotUsed[nActive])
            {
                nActive--;
            }
            if (nActive < 0 || !m_bSlotUsed[nActive])
                SetActiveControl(&m_lbAvailable, 0);
            else
                SetActiveControl(&m_btnSpecial[nActive], 0);
        }
        else
        {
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
            EXOWARNING(FALSE, "CPanelMGSpecialSelect::OnRemove(): Couldn't allocate memory for new button");
        }
    }
}

// PC 0x00592A20
void CPanelMGSpecialSelect::OnMoveItem(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_bPassInputToControl = FALSE;
        if (m_pActiveControl == pControl)
        {
            if (m_pActiveControl == &m_lbAvailable)
            {
                OnAdd(pControl, nParam);
            }
            else
            {
                if (IsSpecialActive())
                    OnRemove(pControl, nParam);
            }
            UpdateDescription();
        }
    }
}

// PC 0x00592A90
void CPanelMGSpecialSelect::SetMGData(int nMissionGroup, CExoString& sAreaTag, CExoString& sWaypoint, bool bUnused1, int nUnused2, bool bFromMenu)
{
    m_nMissionGroup = nMissionGroup;
    m_sAreaTag = sAreaTag;
    m_sWaypoint = sWaypoint;
    m_bReserved10992 = bUnused1;
    m_nReserved10996 = nUnused2;
    m_bFromMenu = bFromMenu;
    if (!m_bFromMenu)
        m_btnBack.m_bEnabled = FALSE;
    LoadWeapons();
    SetActiveControl(&m_lbAvailable, 0);
    UpdateDescription();
}

// PC 0x00592B10
CPanelMGSpecialSelect::CPanelMGSpecialSelect(CGuiManager* pManager)
    : CGuiPanel(pManager)
{
    m_nMissionGroup = 0;
    m_bReserved10992 = false;
    m_nReserved10996 = -1;
    m_bFromMenu = false;
    StartLoadFromLayout("lti_mgspsel");
    InitControl(m_lblSelected, "LabelSelected", 1);
    InitControl(m_lblAvailable, "LabelAvailable", 1);
    InitControl(m_lbAvailable, "ListAvailable", 1);
    InitControl(m_lblTitle, "TGuiLabel", 1);
    InitControl(m_lblDescription, "LabelDescStr", 1);
    InitControl(m_lbDescription, "ListDesc", 1);
    char szButton[] = "BtnSpecial0";
    for (int i = 0; i < MG_SPECIAL_SLOTS; i++)
    {
        szButton[10] = '0' + i;
        InitControl(m_btnSpecial[i], szButton, 1);
        m_btnSpecial[i].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnEnter);
        m_bSlotUsed[i] = FALSE;
    }
    m_nNextSlot = 0;
    InitControl(m_btnBack, "ButtonBack", 1);
    InitControl(m_btnStart, "ButtonStart", 1);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnMoveItem);
    AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnMoveItem);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnEnter);
    m_btnStart.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnGo);
    m_btnStart.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnGo);
    m_btnStart.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnEnter);
    m_lbAvailable.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnEnter);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnChangeFocusSelected);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnChangeFocusSelected);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnChangeFocus);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnChangeFocus);
    AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnMouseEnter);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnBackButton);
    StopLoadFromLayout();
    m_lblDescription.m_bEnabled = FALSE;
    CGuiManager::m_MouseInfo.ShowMouseCursor();
}
