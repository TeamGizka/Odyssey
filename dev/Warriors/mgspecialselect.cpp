///////////////////////////////////////////////////////////////////////////////
//  mgspecialselect.cpp
///////////////////////////////////////////////////////////////////////////////

#include "cappbase.h"
#include "ccampaign.h"
#include "cgameoptions.h"
#include "cplayercreature.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpanelmgspecialselect.h"

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00592B10
CPanelMGSpecialSelect::CPanelMGSpecialSelect(CGuiManager* pManager)
    : CGuiPanel(pManager)
{
    m_nMissionGroup = 0;
    m_bTwoPlayers = false;
    m_nSecondGamepad = -1;
    m_bFromMenu = false;
    StartLoadFromLayout("lti_mgspsel");
    InitControl(m_lblSelected, "LabelSelected", TRUE);
    InitControl(m_lblAvailable, "LabelAvailable", TRUE);
    InitControl(m_lbAvailable, "ListAvailable", TRUE);
    InitControl(m_lblTitle, "TGuiLabel", TRUE);
    InitControl(m_lblDescription, "LabelDescStr", TRUE);
    InitControl(m_lbDescription, "ListDesc", TRUE);
    char szButton[] = "BtnSpecial0";
    for (int i = 0; i < MG_SPECIAL_SLOTS; i++)
    {
        szButton[10] = '0' + i;
        InitControl(m_btnSpecial[i], szButton, TRUE);
        m_btnSpecial[i].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnEnter);
        m_bSlotUsed[i] = FALSE;
    }
    m_nNextSlot = 0;
    InitControl(m_btnBack, "ButtonBack", TRUE);
    InitControl(m_btnStart, "ButtonStart", TRUE);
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
    AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnMouseMove);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnBackButton);
    StopLoadFromLayout();
    m_lblDescription.m_bVisible = FALSE;
    CGuiManager::m_MouseInfo.ShowMouseCursor();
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
        SetActiveControl(&m_lbAvailable, FALSE);
    else
        SetActiveControl(&m_lbAvailable, FALSE);
    UpdateDescription();
}

// Dead code: not in the PC executable
void CPanelMGSpecialSelect::OnExit(CGuiControl* pControl, long nParam)
{
}

// Dead code: not in the PC executable
void CPanelMGSpecialSelect::OnListUp(CGuiControl* pControl, long nParam)
{
}

// Dead code: not in the PC executable
void CPanelMGSpecialSelect::OnListDown(CGuiControl* pControl, long nParam)
{
}

// PC 0x00591B80
CPanelMGSpecialSelect::~CPanelMGSpecialSelect()
{
    delete m_pWeapons2DA;
    m_pWeapons2DA = NULL;
    m_lbAvailable.SetOwnsItems(TRUE);
}

// PC 0x005916D0
void CPanelMGSpecialSelect::OnGo(CGuiControl* pControl, long nParam)
{
    int anWeapons[MG_SPECIAL_SLOTS];
    for (int i = 0; i < MG_SPECIAL_SLOTS; i++)
        anWeapons[i] = m_bSlotUsed[i] ? m_btnSpecial[i].GetUserData() : -1;
    CGameOptions* pOptions = g_pAppBase->GetGameOptions();
    for (int j = 0; j < MG_SPECIAL_SLOTS; j++)
        pOptions->m_anMGSpecial[j] = anWeapons[j];
    g_pAppBase->GetGameOptions()->SaveToDisk();
    g_pAppBase->GetCampaign()->ActivateMiniGame(m_nMissionGroup, m_sAreaTag, m_sWaypoint, m_bTwoPlayers, m_nSecondGamepad, m_bFromMenu, anWeapons[0], anWeapons[1], anWeapons[2]);
}

// PC 0x00592190
void CPanelMGSpecialSelect::LoadWeapons()
{
    CGuiExtent cExtent;
    CExoString sIcon;
    int nUnlocked[MG_SPECIAL_WEAPONS], *pnWeapons;
    int nStrRef;
    CGuiButton* pProto = (CGuiButton*)m_lbAvailable.GetProtoItem();
    cExtent = pProto->m_cExtent;
    m_nNextSlot = 0;
    m_pWeapons2DA = new C2DA("mgweapons", FALSE);
    if (m_pWeapons2DA && m_pWeapons2DA->Load2DArray())
    {
        if (m_bFromMenu)
            pnWeapons = g_pAppBase->GetGameOptions()->m_anMGUnlocked;
        else
        {
            if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetPlayerCreature())
            {
                CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                pPlayer->GetUnlockedSpecialWeapons(nUnlocked);
            }
            else
            {
                EXOWARNING(FALSE, "CPanelMGSpecialSelect::LoadWeapons(): No campaign, no player creature, no service.");
                for (int k = 0; k < MG_SPECIAL_WEAPONS; k++)
                {
                    nUnlocked[k] = -1;
                }
            }
            pnWeapons = nUnlocked;
        }

        for (int i = 0; i < MG_SPECIAL_WEAPONS; i++)
        {
            if (pnWeapons[i] == -1)
            {
                break;
            }
            int nWeapon = pnWeapons[i];
            BOOL bSelected = FALSE;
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
                pButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, cExtent.m_nWidth, cExtent.m_nHeight, FALSE);
                pButton->m_cText.SetStrRef(nStrRef);
                pButton->SetExtent(cExtent);
                pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnEnter);
                pButton->InitializeIcon(sIcon, sIcon, FALSE);
                pButton->SetUserData(pnWeapons[i]);
                m_lWeapons.Add(pButton);
            }
            else if (m_nNextSlot != -1)
            {
                EnableSelected(m_nNextSlot, nStrRef, sIcon, pnWeapons[i]);
            }
        }
        m_lbAvailable.AddControls(m_lWeapons, FALSE, FALSE, FALSE, TRUE);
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
        CGuiButton* pProto = (CGuiButton*)m_lbAvailable.GetProtoItem();
        CGuiExtent cExtent = pProto->m_cExtent;
        CGuiIconTextButton* pNewButton = new CGuiIconTextButton();
        if (pNewButton)
        {
            pNewButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, cExtent.m_nWidth, cExtent.m_nHeight, FALSE);
            CExoString sIcon(m_btnSpecial[nSlot].m_cIcon.m_cParams.m_cFillImage.GetResRefStr());
            pNewButton->InitializeIcon(sIcon, sIcon, FALSE);
            pNewButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMGSpecialSelect::OnEnter);
            int nStrRef;
            pNewButton->SetUserData(pButton->GetUserData());
            m_pWeapons2DA->GetINTEntry(pButton->GetUserData(), MGWEAPONS_COLUMN_NAME, &nStrRef);
            pNewButton->m_cText.SetStrRef(nStrRef);
            m_lWeapons.Add(pNewButton);
            m_lbAvailable.AddControls(m_lWeapons, FALSE, FALSE, FALSE, TRUE);

            // Empty the slot
            pButton->m_cText.m_cParams.SetText("");
            pButton->m_cText.SetStrRef((unsigned int)-1);
            pButton->InitializeIcon("", "", FALSE);
            pButton->SetUserData(-1);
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
                        m_btnSpecial[nSlot].InitializeIcon(sIcon, sIcon, FALSE);
                        m_btnSpecial[nSlot].SetUserData(m_btnSpecial[i].GetUserData());
                        m_bSlotUsed[nSlot] = TRUE;
                        m_btnSpecial[i].SetActive(FALSE);
                        m_btnSpecial[i].m_cText.m_cParams.SetText("");
                        m_btnSpecial[i].m_cText.SetStrRef((unsigned int)-1);
                        m_btnSpecial[i].InitializeIcon("", "", FALSE);
                        m_btnSpecial[i].SetUserData(-1);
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
                SetActiveControl(&m_lbAvailable, FALSE);
            else
                SetActiveControl(&m_btnSpecial[nActive], FALSE);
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
                    EnableSelected(m_nNextSlot, ((CGuiIconTextButton*)pButton)->m_cText.GetStrRef(), ((CGuiIconTextButton*)pButton)->m_cIcon.m_cParams.m_cFillImage.GetResRefStr(), pButton->GetUserData());
                    m_lbAvailable.ClearItems();
                    delete m_lWeapons[nIndex];
                    m_lWeapons.DelIndex(nIndex);
                    m_lbAvailable.AddControls(m_lWeapons, FALSE, FALSE, FALSE, TRUE);
                    if (m_lbAvailable.GetNumItems() > 0)
                        if (nIndex < m_lbAvailable.GetNumItems())
                            m_lbAvailable.SetActiveControl(m_lWeapons[nIndex], FALSE);
                        else
                            m_lbAvailable.SetActiveControl(m_lWeapons[m_lbAvailable.GetNumItems() - 1], FALSE);
                    else if (m_btnSpecial[0].m_cText.m_cParams.m_sText != "")
                        SetActiveControl(&m_btnSpecial[0], FALSE);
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

// PC 0x00591790
BOOL CPanelMGSpecialSelect::ActiveIsSelected()
{
    BOOL bActive = FALSE;
    for (int i = 0; i < MG_SPECIAL_SLOTS && !bActive; i++)
        bActive = m_pActiveControl == &m_btnSpecial[i];
    return bActive;
}

// PC 0x005917C0
void CPanelMGSpecialSelect::EnableSelected(int nSlot, STRREF nStrRef, CExoString sIcon, int nWeapon)
{
    m_btnSpecial[nSlot].m_cText.SetStrRef(nStrRef);
    m_btnSpecial[nSlot].SetUserData(nWeapon);
    m_btnSpecial[nSlot].InitializeIcon(sIcon, sIcon, FALSE);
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
                if (ActiveIsSelected())
                    OnRemove(pControl, nParam);
            }
            UpdateDescription();
        }
    }
}

// PC 0x00591E60
void CPanelMGSpecialSelect::OnChangeFocus(CGuiControl* pControl, long nParam)
{
    if (nParam != FOCUS_STEP_NEXT && nParam != FOCUS_STEP_PREVIOUS)
        return;
    if (m_btnBack.GetVisible())
    {
        if (m_pActiveControl == &m_btnBack)
            if (nParam == FOCUS_STEP_NEXT)
                SetActiveControl(&m_btnStart, FALSE);
            else
            {
                SetActiveControl(&m_btnSpecial[0], FALSE);
                if (m_btnSpecial[0].m_cText.m_cParams.m_sText == "")
                    SetActiveControl(&m_lbAvailable, FALSE);
            }
        else if (m_pActiveControl == &m_btnStart)
            if (nParam == FOCUS_STEP_NEXT)
                SetActiveControl(&m_lbAvailable, FALSE);
            else
                SetActiveControl(&m_btnBack, FALSE);
        else if (m_pActiveControl == &m_lbAvailable)
            if (nParam == FOCUS_STEP_NEXT)
            {
                SetActiveControl(&m_btnSpecial[0], FALSE);
                if (m_btnSpecial[0].m_cText.m_cParams.m_sText == "")
                    SetActiveControl(&m_btnBack, FALSE);
            }
            else
                SetActiveControl(&m_btnStart, FALSE);
        else if (nParam == FOCUS_STEP_NEXT)
            SetActiveControl(&m_btnBack, FALSE);
        else
            SetActiveControl(&m_lbAvailable, FALSE);
    }
    else if (m_pActiveControl == &m_btnStart)
        if (nParam == FOCUS_STEP_NEXT)
            SetActiveControl(&m_lbAvailable, FALSE);
        else
        {
            SetActiveControl(&m_btnSpecial[0], FALSE);
            if (m_btnSpecial[0].m_cText.m_cParams.m_sText == "")
                SetActiveControl(&m_lbAvailable, FALSE);
        }
    else if (m_pActiveControl == &m_lbAvailable)
        if (nParam == FOCUS_STEP_NEXT)
        {
            SetActiveControl(&m_btnSpecial[0], FALSE);
            if (m_btnSpecial[0].m_cText.m_cParams.m_sText == "")
                SetActiveControl(&m_btnStart, FALSE);
        }
        else
            SetActiveControl(&m_btnStart, FALSE);
    else if (nParam == FOCUS_STEP_NEXT)
        SetActiveControl(&m_btnStart, FALSE);
    else
        SetActiveControl(&m_lbAvailable, FALSE);
    UpdateDescription();
}

// PC 0x00592060
void CPanelMGSpecialSelect::OnChangeFocusSelected(CGuiControl* pControl, long nParam)
{
    if (ActiveIsSelected())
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
            SetActiveControl(&m_btnSpecial[nSlot], TRUE);
            UpdateDescription();
        }
        else
            SetActiveControl(NULL, FALSE);
    }
    else
        UpdateDescription();
}

void CPanelMGSpecialSelect::OnMouseMove(CGuiControl* pControl, long nParam)
{
    CGuiManager::m_MouseInfo.ShowMouseCursor();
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
        int nStrRef = STRREF_INVALID;
        m_pWeapons2DA->GetINTEntry(pButton->GetUserData(), MGWEAPONS_COLUMN_DESCRIPTION, &nStrRef);
        m_lblDescription.m_cText.SetStrRef(nStrRef);
        int nHeight = m_lblDescription.m_cText.GetIdealHeight(-1);
        if (nHeight == 0)
            nHeight = 1;
        cExtent.m_nHeight = nHeight;
        m_lblDescription.SetExtent(cExtent);
        CGuiControl* pLabel = &m_lblDescription;
        m_lbDescription.AddControls(&pLabel, 1, FALSE, FALSE, FALSE, TRUE);
        if (nHeight > m_lbDescription.m_cExtent.m_nHeight)
            m_lbDescription.SetItemsOversized(TRUE);
        else
            m_lbDescription.SetItemsOversized(FALSE);
    }
}

// PC 0x00592A90
void CPanelMGSpecialSelect::SetMGData(int nMissionGroup, CExoString& sAreaTag, CExoString& sWaypoint, bool bTwoPlayers, int nGamepad, bool bFromMenu)
{
    m_nMissionGroup = nMissionGroup;
    m_sAreaTag = sAreaTag;
    m_sWaypoint = sWaypoint;
    m_bTwoPlayers = bTwoPlayers;
    m_nSecondGamepad = nGamepad;
    m_bFromMenu = bFromMenu;
    if (!m_bFromMenu)
        m_btnBack.m_bVisible = FALSE;
    LoadWeapons();
    SetActiveControl(&m_lbAvailable, FALSE);
    UpdateDescription();
}

void CPanelMGSpecialSelect::UpdateNextButton()
{
    if (++m_nNextSlot == MG_SPECIAL_SLOTS)
        m_nNextSlot = -1;
}

void CPanelMGSpecialSelect::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
        m_lbDescription.HandleInputEvent(GUIEVENT_UP, 1);
}

void CPanelMGSpecialSelect::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
        m_lbDescription.HandleInputEvent(GUIEVENT_DOWN, 1);
}
