#include "appmanager.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "math3d.h"
#include "swparty.h"
#include "nwccreature.h"
#include "nwsobject.h"
#include "nwsitem.h"
#include "serverexoapp.h"
#include "gameobjectarray.h"
#include "nwmessage.h"
#include "nwrace.h"
#include "guiingame.h"
#include "swguiingameequip.h"
#include "nwcitem.h"
#include "nwscombatround.h"
#include "nwitem.h"
#include "clientoptions.h"
#include "gameobjectarray.h"
#include "partytables.h"
#include "serverinfo.h"
#include "swguiingamecharacter.h"
#include "nwitem.h"

#include "nwcarea.h"
#include "nwsarea.h"
#include "nwsarea.h"
#include "nwsplaceable.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "nwsmodule.h"
#include "nwtlktable.h"
#include "nwccreaturestats.h"


const CSWGuiInGameEquip::SlotInfo CSWGuiInGameEquip::SLOT_INFO[NUM_EQUIPMENT_SLOTS] =
{
    {INVENTORY_SLOT_LEFTHAND, "INV_WEAP_L", "weap_l", 31378, 31378},
    {INVENTORY_SLOT_RIGHTHAND, "INV_WEAP_R", "weap_r", 31379, 31379},
    {INVENTORY_SLOT_HEAD, "INV_HEAD", "head", 31375, 41810},
    {INVENTORY_SLOT_RIGHTRING, "INV_ARM_L", "forearm_l", 31376, 41814},
    {INVENTORY_SLOT_NECK, "INV_ARM_R", "forearm_r", 31377, 41814},
    {INVENTORY_SLOT_ARMOUR, "INV_BODY", "armor", 31380, 41813},
    {INVENTORY_SLOT_CLOAK, "INV_HANDS", "hands", 31383, 41811},
    {INVENTORY_SLOT_BELT, "INV_IMPLANT", "implant", 31388, 41811},
    {INVENTORY_SLOT_ARMS, "INV_BELT", "belt", 31382, 41812},
    {INVENTORY_SLOT_LEFTHAND2, "INV_WEAP_L2", "weap_l", 31378, 31378},
    {INVENTORY_SLOT_RIGHTHAND2, "INV_WEAP_R2", "weap_r", 31379, 31379}
};
#ifdef _XBOX
#include "exoinput.h"


// Xbox 0x00100970
CSWGuiInGameEquip::CSWGuiInGameEquip(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    m_pCreature = NULL;
    m_bDescriptionShown = 0;
    m_bResetItems = 0;
    CSWGuiButton btnItem;
    StartLoadFromLayout("equip_x");
    CExoString sButtonPrefix("BTN_");
    CExoString sLabelPrefix("LBL_");
    for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
    {
        InitControl(m_aSlotButtons[nSlot],
                    sButtonPrefix + SLOT_INFO[nSlot].sButton, TRUE);
        InitControl(m_aSlotLabels[nSlot],
                    sLabelPrefix + SLOT_INFO[nSlot].sButton, TRUE);
        m_anSlotLocked[nSlot] = 0;
        m_aSlotButtons[nSlot].AddEvent(GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnSelectSlot);
        m_aSlotButtons[nSlot].AddEvent(GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnEnterSlot);
        m_aSlotButtons[nSlot].m_nIndex = nSlot;
        m_aSlotButtons[nSlot].m_cHilite.m_cParams.SetPulsingAlpha(FALSE, 0, 0);
        m_aoidEquippedItems[nSlot] = OBJECT_INVALID;
    }
    sLabelPrefix = "LBL_DESCBORDER";
    for (int nBorder = 0; nBorder < NUM_DESC_BORDERS; nBorder++)
    {
        InitControl(m_aDescBorders[nBorder], sLabelPrefix + CExoString(nBorder + 1), TRUE);
    }
    InitControl(m_lblAtkl, "LBL_ATKL", TRUE);
    InitControl(m_lblTohitl, "LBL_TOHITL", TRUE);
    InitControl(m_lblAtkr, "LBL_ATKR", TRUE);
    InitControl(m_lblTohitr, "LBL_TOHITR", TRUE);
    InitControl(m_lbDesc, "LB_DESC", TRUE);
    m_lbDesc.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblAttackInfo, "LBL_ATTACK_INFO", TRUE);
    InitControl(m_lblDefInfo, "LBL_DEF_INFO", TRUE);
    InitControl(m_lblDefText, "LBL_DEF_TEXT", TRUE);
    InitControl(m_lblTohit, "LBL_TOHIT", TRUE);
    InitControl(m_lblDamage, "LBL_DAMAGE", TRUE);
    InitControl(m_lblSlotname, "LBL_SLOTNAME", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblPortBord, "LBL_PORT_BORD", TRUE);
    InitControl(m_lblDef, "LBL_DEF", TRUE);
    InitControl(m_lblVitality, "LBL_VITALITY", TRUE);
    InitControl(m_lblTxtbar, "LBL_TXTBAR", TRUE);
    InitControl(m_lblSelecttitle, "LBL_SELECTTITLE", TRUE);
    InitControl(m_lblEquip, "LBL_EQUIP", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblStart, "LBL_START", TRUE);
    InitControl(m_lblBlack, "LBL_BLACK", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_lblConfig1, "LBL_CONFIG1", TRUE);
    InitControl(m_lblConfig2, "LBL_CONFIG2", TRUE);
    InitControl(m_lblConfigBack, "LBL_CONFIGBACK", TRUE);
    InitControl(m_lblDam, "LBL_DAM", TRUE);
    InitControl(m_lblAtk, "LBL_ATK", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblXText, "LBL_X_TEXT", TRUE);
    for (int nRow = 0; nRow < NUM_ITEM_ROWS; nRow++)
    {
        InitControl(btnItem, CExoString("BTN_ITEM") + CExoString(nRow + 1), FALSE);
        m_vItemTextColor = btnItem.m_cText.m_cParams.m_vColor;
        m_vItemBorderColor = btnItem.m_cBorder.m_cParams.m_vColor;
        m_vItemHilightColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        m_aItemRows[nRow].Initialize(btnItem.m_cText, btnItem.m_cBorder,
                                     btnItem.m_cHilite,
                                     btnItem.m_cExtent.m_nWidth, TRUE,
                                     CGuiInGame::COLOR_BLUE, CGuiInGame::COLOR_YELLOW);
        m_aItemRows[nRow].SetExtent(btnItem.m_cExtent);
        m_aItemRows[nRow].AddEvent(GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnItemSelected);
        m_aItemRows[nRow].AddEvent(GUIEVENT_MOUSE_EXIT, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnItemExited);
        m_aItemRows[nRow].AddEvent(GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnOKPressed);
        m_aItemRows[nRow].AddEvent(GUIEVENT_START_BUTTON, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnOKPressed);
        m_aItemRows[nRow].m_nClickSound = CSWGuiControl::GUISOUND_NONE;
        AddControl(&m_aItemRows[nRow]);
    }
    StopLoadFromLayout();
    m_vStatTextColor = m_lblAtkl.m_cText.m_cParams.m_vColor;
    m_lblAtkl.m_cText.m_cParams.SetText("");
    m_lblAtkr.m_cText.m_cParams.SetText("");
    m_lblTohitl.m_cText.m_cParams.SetText("");
    m_lblTohitr.m_cText.m_cParams.SetText("");
    m_lblAtkl2.m_cText.m_cParams.SetText("");
    m_lblTohitl2.m_cText.m_cParams.SetText("");
    m_lblAtkr2.m_cText.m_cParams.SetText("");
    m_lblTohitr2.m_cText.m_cParams.SetText("");
    m_lblDef.m_cText.m_cParams.SetText("");
    for (int nItemRow = 0; nItemRow < NUM_ITEM_ROWS; nItemRow++)
    {
        for (int nDirection = 0; nDirection < NUM_ROW_DIRECTIONS; nDirection++)
        {
            m_aItemRows[nItemRow].SetMoveToControl(nDirection, NULL);
        }
    }
    m_cDescriptionText.Initialize(m_lbDesc.m_pProtoItem->m_cExtent,
                                  (CSWGuiLabel*)m_lbDesc.m_pProtoItem);
    ShowDescription(FALSE);
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_aSlotButtons[ARMOUR_ITEM_INDEX], FALSE);
    m_bCanChangeCharacter = FALSE;
    m_nCharacter = CHARACTER_PLAYER;
}

CSWGuiInGameEquip::~CSWGuiInGameEquip()  // Xbox 0x000FD590
{
    m_lbDesc.ClearItems();
    m_lItems.RemoveAll();
}

// Xbox 0x000FFE90
void CSWGuiInGameEquip::Draw(float fElapsed)
{
    if (!m_bCanChangeCharacter)
    {
        SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter());
    }
    if (!m_bDescriptionShown)
    {
        UpdateInventory();
    }
    CSWGuiPanel::Draw(fElapsed);
}

// Xbox 0x000FFEE0
void CSWGuiInGameEquip::OnPanelAdded()
{
    CExoString sModuleName = g_pAppManager->GetServerExoApp()->GetModuleName();
    BOOL bNotPrologue = sModuleName.CompareNoCase("003EBO");
    m_nCharacter = CHARACTER_PLAYER;
    if (bNotPrologue)
    {
        m_bCanChangeCharacter = TRUE;
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetTopMenuOverrideCharacter(CHARACTER_PLAYER);
        m_lblX.SetShown(FALSE);
        m_lblXText.SetShown(FALSE);
        m_lblBlack.SetShown(TRUE);
    }
    else
    {
        m_bCanChangeCharacter = FALSE;
        m_lblX.SetShown(TRUE);
        m_lblXText.SetShown(TRUE);
    }
    SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter());
    m_lblBlack.SetShown(g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1 ||
                        m_bCanChangeCharacter);
    OnEnterSlot(m_pActiveControl);
}

// Xbox 0x000FFFF0
void CSWGuiInGameEquip::OnPanelRemoved()
{
    if (m_bCanChangeCharacter)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetTopMenuOverrideCharacter(CHARACTER_PLAYER);
    }
    if (m_bDescriptionShown)
    {
        CloseDescription();
    }
    m_lItems.RemoveAll();
}

void CSWGuiInGameEquip::SetCharacter(CSWCCreature* pCreature)  // Xbox 0x000FCFC0
{
    if (pCreature != m_pCreature)
    {
        m_bResetItems = 1;
        m_pCreature = pCreature;
        if (pCreature)
        {
            for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
            {
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(
                    GetIcon(nSlot), FALSE);
            }
        }
        UpdateSlotLocks();
    }
}

// Xbox 0x000FB5F0
void CSWGuiInGameEquip::SetDescription(const CExoString& sDescription)
{
    CExoString sText(sDescription);
    int nTokenStart = sText.Find('<');
    int nTokenEnd = sText.Find('>');
    if (nTokenStart != -1 || nTokenEnd != -1)
    {
        g_pSWTlkTable->ParseStr(
            sText,
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
            0, 1);
    }
    m_cDescriptionText.m_cText.m_cParams.SetText(sText);
    m_lbDesc.ClearItems();

    CSWGuiExtent cExtent = m_cDescriptionText.m_cExtent;
    if (sDescription.GetLength() > 0)
    {
        cExtent.m_nHeight = m_cDescriptionText.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_cDescriptionText.m_cText.GetFontHeight();
    }

    m_cDescriptionText.SetExtent(cExtent);

    CSWGuiControl* pControl = &m_cDescriptionText;
    m_lbDesc.AddControls(&pControl, 1, 0, 0, 0);
    m_lbDesc.SetSelectedControl(&m_cDescriptionText, FALSE);
    m_lblRanalog.SetShown(m_lbDesc.IsOversized());
}

// Xbox 0x000FB780
void CSWGuiInGameEquip::ShowDescription(BOOL bShow)
{
    if (bShow)
    {
        m_lbDesc.SetShown(TRUE);
        m_lblB.SetShown(TRUE);
        m_lblStart.SetShown(FALSE);
        m_lblBack.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(219));
        for (int i = 0; i < NUM_EQUIPMENT_SLOTS; i++)
        {
            m_aSlotButtons[i].SetShown(FALSE);
            m_aSlotLabels[i].SetShown(FALSE);
        }
        for (int nBorder = 0; nBorder < NUM_DESC_BORDERS; nBorder++)
        {
            m_aDescBorders[nBorder].SetShown(TRUE);
        }
        m_lblAtkl.SetShown(FALSE);
        m_lblAtkr.SetShown(FALSE);
        m_lblDef.SetShown(FALSE);
        m_lblTohitl.SetShown(FALSE);
        m_lblTohitr.SetShown(FALSE);
        m_lblAtkl2.SetShown(FALSE);
        m_lblAtkr2.SetShown(FALSE);
        m_lblTohitl2.SetShown(FALSE);
        m_lblTohitr2.SetShown(FALSE);
        m_lblVitality.SetShown(FALSE);
        m_lblAttackInfo.SetShown(FALSE);
        m_lblDefInfo.SetShown(FALSE);
        m_lblDefText.SetShown(FALSE);
        m_lblTxtbar.SetShown(FALSE);
        m_lblPortBord.SetShown(FALSE);
        m_lblTohit.SetShown(FALSE);
        m_lblDamage.SetShown(FALSE);
        m_lblSlotname.SetShown(FALSE);
        m_lblBlack.SetShown(FALSE);
        m_lblConfig1.SetShown(FALSE);
        m_lblConfig2.SetShown(FALSE);
        m_lblConfigBack.SetShown(FALSE);
        m_lblDam.SetShown(FALSE);
        m_lblAtk.SetShown(FALSE);
        if (!m_bCanChangeCharacter)
        {
            m_lblX.SetShown(FALSE);
            m_lblXText.SetShown(FALSE);
        }
    }
    else
    {
        m_lbDesc.SetShown(FALSE);
        m_lblB.SetShown(FALSE);
        m_lblRanalog.SetShown(FALSE);
        m_lblStart.SetShown(TRUE);
        m_lblBack.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(36846));
        for (int i = 0; i < NUM_EQUIPMENT_SLOTS; i++)
        {
            m_aSlotButtons[i].SetShown(TRUE);
            m_aSlotLabels[i].SetShown(TRUE);
        }
        for (int nBorder = 0; nBorder < NUM_DESC_BORDERS; nBorder++)
        {
            m_aDescBorders[nBorder].SetShown(FALSE);
        }
        m_lblAtkl.SetShown(TRUE);
        m_lblAtkr.SetShown(TRUE);
        m_lblDef.SetShown(TRUE);
        m_lblTohitl.SetShown(TRUE);
        m_lblTohitr.SetShown(TRUE);
        m_lblAtkl2.SetShown(TRUE);
        m_lblTohitl2.SetShown(TRUE);
        m_lblAtkr2.SetShown(TRUE);
        m_lblTohitr2.SetShown(TRUE);
        m_lblVitality.SetShown(TRUE);
        m_lblAttackInfo.SetShown(TRUE);
        m_lblDefInfo.SetShown(TRUE);
        m_lblDefText.SetShown(TRUE);
        m_lblTxtbar.SetShown(TRUE);
        m_lblPortBord.SetShown(TRUE);
        m_lblTohit.SetShown(TRUE);
        m_lblDamage.SetShown(TRUE);
        m_lblSlotname.SetShown(TRUE);
        m_lblConfig1.SetShown(TRUE);
        m_lblConfig2.SetShown(TRUE);
        m_lblBlack.SetShown(g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1 ||
                            m_bCanChangeCharacter);
        m_lblConfigBack.SetShown(TRUE);
        m_lblDam.SetShown(TRUE);
        m_lblAtk.SetShown(TRUE);
        if (!m_bCanChangeCharacter)
        {
            m_lblX.SetShown(TRUE);
            m_lblXText.SetShown(TRUE);
        }
    }
}

void CSWGuiInGameEquip::OnItemSelected(CSWGuiControl* pControl)  // Xbox 0x000FBA50
{
    if (pControl->m_bSelected)
    {
        OBJECT_ID oidItem = ((CSWGuiInGameItemEntry*)pControl)->m_oidItem;
        if (oidItem != OBJECT_INVALID)
        {
            OBJECT_ID oidServer = g_pAppManager->GetServerExoApp()
                ->ClientToServerObjectId(oidItem);
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()
                ->GetItemByGameObjectID(oidServer);
            if (pItem != NULL)
            {
                CExoString sDescription;
                sDescription = pItem->GetPropertyDescription();
                if (sDescription != "")
                {
                    SetDescription(sDescription);
                }
                else
                {
                    SetDescription(g_pAppManager->GetClientExoApp()->GetGUIString(
                        STRREF_NO_DESCRIPTION));
                }
            }
            else
            {
                SetDescription(g_pAppManager->GetClientExoApp()->GetGUIString(
                    STRREF_NO_DESCRIPTION));
            }
        }
        else
        {
            SetDescription("");
        }
    }
}

void CSWGuiInGameEquip::CloseDescription()  // Xbox 0x000FEF00
{
    ShowDescription(FALSE);
    m_bDescriptionShown = 0;
    SetActiveControl(m_pDescribedControl, FALSE);
    OnEnterSlot(m_pActiveControl);

    m_lblSelecttitle.m_cText.m_cParams.SetText("");
}

// Xbox 0x00100060
void CSWGuiInGameEquip::OnSelectSlot(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_pCreature->m_pArea->GetServerArea()->GetPlayerRestrictMode())
        {
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                ->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetCallback(NULL, 0, NULL);
            pMessage->SetMessage(STRREF_ENVIRO_SUIT_RESTRICTION);
            m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            return;
        }
        if (GetSlotLockedBySLOTID(m_nSelectedSlot))
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                ->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetCallback(NULL, 0, NULL);
            pMessage->SetMessage(STRREF_SLOT_LOCKED);
            m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            return;
        }
        if (m_nSelectedSlot == INVENTORY_SLOT_ARMOUR &&
            m_pCreature->GetServerCreature()->GetCombatState() == TRUE &&
            m_pCreature->GetServerCreature()->GetItemUseState() == 1)
        {
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                ->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetCallback(NULL, 0, NULL);
            int nStrRef = STRREF_ARMOUR_COMBAT_RESTRICTION;
            pMessage->SetMessage(nStrRef);
            CSWGuiManager* pManager = m_pManager;
            if (nStrRef == 0 && pManager == NULL)
                return;
            pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            return;
        }
        if (m_nSelectedSlot == INVENTORY_SLOT_LEFTHAND &&
            m_aoidEquippedItems[RIGHTHAND_ITEM_INDEX] != OBJECT_INVALID)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSItem* pItem = pServer->GetItemByGameObjectID(
                pServer->ClientToServerObjectId(
                    m_aoidEquippedItems[RIGHTHAND_ITEM_INDEX]));
            if (pItem && pItem->GetBaseItem()->m_nWeaponSize ==
                             CSWBaseItem::WEAPON_SIZE_TWO_HANDED)
            {
                CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                    ->GetInGameGui()->m_pMessageBox;
                pMessage->SetAllowCancel(FALSE);
                pMessage->SetCallback(NULL, 0, NULL);
                pMessage->SetMessage(STRREF_TWO_HANDED_RESTRICTION);
                m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
                return;
            }
        }
        if (m_lItems.num == 1)
        {
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                ->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetCallback(NULL, 0, NULL);
            pMessage->SetMessage(STRREF_NO_EQUIPPABLE_ITEMS);
            m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            return;
        }
        m_pDescribedControl = pControl;
        ShowDescription(TRUE);
        m_bDescriptionShown = 1;
        m_bResetItems = 1;
        OnEnterSlot(pControl);
        BOOL bEquipped = FALSE;
        if (m_aoidEquippedItems[(int)pControl->GetUserData()] != OBJECT_INVALID)
        {
            bEquipped = TRUE;
        }
        SetItemRows(0, bEquipped);
        m_lblSelecttitle.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(
                STRREF_SELECT_ITEM_TO_EQUIP));
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
            CClientExoApp::TUTORIAL_PRESS_A_ON_EQUIP_SCREEN, OBJECT_INVALID, OBJECT_INVALID, 0);
    }
}

// Xbox 0x001002E0
void CSWGuiInGameEquip::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            if (m_bDescriptionShown)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                CloseDescription();
            }
            else if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui())
            {
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
            }
            break;

        case GUIEVENT_START_BUTTON:
            if (!m_bDescriptionShown)
            {
                if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui())
                {
                    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
                }
            }
            break;

        case GUIEVENT_BLACK_BUTTON:
            if (!m_bDescriptionShown)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                if (m_bCanChangeCharacter)
                {
                    OnNextNPCClicked(NULL);
                }
                else
                {
                    g_pAppManager->GetClientExoApp()
                        ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE);
                    SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()
                                     ->GetPlayerCharacter());
                    OnEnterSlot(m_pActiveControl);
                }
            }
            break;

        case GUIEVENT_RIGHT_STICK_DOWN:
            if (m_bDescriptionShown)
            {
                m_lbDesc.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            }
            else
            {
                ScrollItemsDown();
            }
            break;

        case GUIEVENT_RIGHT_STICK_UP:
            if (m_bDescriptionShown)
            {
                m_lbDesc.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            }
            else
            {
                ScrollItemsUp();
            }
            break;

        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_DOWN:
            if (m_bDescriptionShown)
            {
                SelectNextItem();
            }
            break;

        case GUIEVENT_DPAD_UP:
        case GUIEVENT_LEFT_STICK_UP:
            if (m_bDescriptionShown)
            {
                SelectPreviousItem();
            }
            break;

        case GUIEVENT_X_BUTTON:
            if (!m_bDescriptionShown && !m_bCanChangeCharacter && m_pCreature != NULL)
            {
                m_pCreature->ActionMenuSwitchWeapons(0xFFFFFFFF, NULL);
            }
            break;
        }
    }
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

// Xbox 0x000FD040
void CSWGuiInGameEquip::SetItemRows(int nTopItem, int nSelectedItem)
{
    int nRows = m_lItems.num > NUM_ITEM_ROWS ? NUM_ITEM_ROWS : m_lItems.num;
    m_nTopItem = nTopItem;
    m_nSelectedItem = nSelectedItem;
    int nRow;
    for (nRow = 0; nRow < nRows; nRow++)
    {
        m_aItemRows[nRow].SetItem(m_lItems[nTopItem + nRow].m_oidItem,
                                  m_lItems[nTopItem + nRow].m_bEquipped, 0,
                                  m_vItemTextColor, m_vItemBorderColor, m_vItemHilightColor);
        m_aItemRows[nRow].SetCanUse(m_lItems[nTopItem + nRow].m_nCanUse,
                                    m_vItemBorderColor, m_vItemHilightColor);
        m_aItemRows[nRow].SetShown(TRUE);
    }
    for (nRow = nRows; nRow < NUM_ITEM_ROWS; nRow++)
    {
        m_aItemRows[nRow].SetShown(FALSE);
    }
    if (m_bDescriptionShown && nSelectedItem != -1)
    {
        SetActiveControl(NULL, FALSE);
        if (m_lItems.num != 0)
        {
            SetActiveControl(&m_aItemRows[nSelectedItem - nTopItem], TRUE);
        }
    }
}

void CSWGuiInGameEquip::SelectNextItem()  // Xbox 0x000FD180
{
    int nSelected = m_nSelectedItem + 1;
    int nTop = m_nTopItem;
    if (nSelected >= m_lItems.num)
    {
        nSelected = 0;
        nTop = 0;
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected - nTop > NUM_ITEM_ROWS - 1)
    {
        nTop = nSelected - (NUM_ITEM_ROWS - 1);
    }
    SetItemRows(nTop, nSelected);
}

void CSWGuiInGameEquip::ScrollItemsDown()  // Xbox 0x000FD1E0
{
    if (m_nTopItem + NUM_ITEM_ROWS < m_lItems.num)
    {
        SetItemRows(m_nTopItem + 1, -1);
    }
}

void CSWGuiInGameEquip::SelectPreviousItem()  // Xbox 0x000FD200
{
    int nSelected = m_nSelectedItem - 1;
    int nTop = m_nTopItem;
    if (nSelected < 0)
    {
        nSelected = m_lItems.num - 1;
        nTop = nSelected - (NUM_ITEM_ROWS - 1) < 0 ? 0 : nSelected - (NUM_ITEM_ROWS - 1);
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected < nTop)
    {
        nTop = nSelected;
    }
    SetItemRows(nTop, nSelected);
}

void CSWGuiInGameEquip::ScrollItemsUp()  // Xbox 0x000FD260
{
    if (m_nTopItem > 0)
    {
        SetItemRows(m_nTopItem - 1, -1);
    }
}

void CSWGuiContainer::SetItemRows(int nTopItem, int nSelectedItem)  // Xbox 0x000FD2E0
{
    int nTop = nTopItem;
    BOOL bTakeMode = m_nGiveModeFlags & GIVE_MODE_ACTIVE;
    int nItems;
    if (m_nGiveModeFlags & GIVE_MODE_ACTIVE)
    {
        nItems = m_lContainerItems.num;
        if (nSelectedItem >= nItems)
        {
            nTop = m_nSelectedItem - NUM_ITEM_ROWS < 0 ? 0 : m_nSelectedItem - NUM_ITEM_ROWS;
            nSelectedItem = nItems - 1;
        }
    }
    else
    {
        nItems = m_lGiveItems.num;
        if (nSelectedItem >= nItems)
        {
            nTop = m_nSelectedItem - NUM_ITEM_ROWS < 0 ? 0 : m_nSelectedItem - NUM_ITEM_ROWS;
            nSelectedItem = nItems - 1;
        }
    }
    if (nTop + (NUM_ITEM_ROWS - 1) >= nItems)
    {
        nTop = nItems - NUM_ITEM_ROWS < 0 ? 0 : nItems - NUM_ITEM_ROWS;
    }
    nItems = bTakeMode ? m_lContainerItems.num : m_lGiveItems.num;
    int nRows = nItems > NUM_ITEM_ROWS ? NUM_ITEM_ROWS : nItems;
    m_nTopItem = nTop;
    m_nPreviousSelectedItem = m_nSelectedItem;
    m_nSelectedItem = nSelectedItem;
    SetActiveControl(NULL, FALSE);
    int nRow;
    for (nRow = 0; nRow < nRows; nRow++)
    {
        CSWGuiInGameItemEntry& cRow = m_aItemRows[nRow];
        if (m_nGiveModeFlags & GIVE_MODE_ACTIVE)
        {
            cRow.SetItem(m_lContainerItems[nTop + nRow], 0, 0, CGuiInGame::COLOR_NEW_TEXT,
                         CGuiInGame::COLOR_NEW_GREEN, CGuiInGame::COLOR_NEW_HIGHLIGHT);
            cRow.AddEvent(GUIEVENT_A_BUTTON, this, NULL);
        }
        else
        {
            cRow.SetItem(m_lGiveItems[nTop + nRow], 0, 0, CGuiInGame::COLOR_NEW_TEXT,
                         CGuiInGame::COLOR_NEW_GREEN, CGuiInGame::COLOR_NEW_HIGHLIGHT);
            cRow.AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiContainer::GiveItem);
        }
        cRow.SetVisible(TRUE);
    }
    for (nRow = nRows; nRow < NUM_ITEM_ROWS; nRow++)
    {
        m_aItemRows[nRow].SetVisible(FALSE);
    }
    if (m_nGiveModeFlags & GIVE_MODE_ACTIVE)
    {
        SetActiveControl(NULL, FALSE);
    }
    else if (m_lGiveItems.num > 0)
    {
        SetActiveControl(&m_aItemRows[nSelectedItem - nTop], TRUE);
    }
}

void CSWGuiContainer::SelectPreviousItem()  // Xbox 0x000FD490
{
    BOOL bTakeMode = m_nGiveModeFlags & GIVE_MODE_ACTIVE;
    if (bTakeMode)
    {
        m_nSelectedItem = m_nTopItem;
    }
    int nSelected = m_nSelectedItem - 1;
    int nTop = m_nTopItem;
    if (nSelected < 0)
    {
        nSelected = bTakeMode ? m_lContainerItems.num - 1 : m_lGiveItems.num - 1;
        nTop = nSelected - (NUM_ITEM_ROWS - 1) < 0 ? 0 : nSelected - (NUM_ITEM_ROWS - 1);
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected < nTop)
    {
        nTop = nSelected;
    }
    SetItemRows(nTop, nSelected);
}

void CSWGuiContainer::SelectNextItem()  // Xbox 0x000FD510
{
    BOOL bTakeMode = m_nGiveModeFlags & GIVE_MODE_ACTIVE;
    if (bTakeMode)
    {
        m_nSelectedItem = m_nTopItem + (NUM_ITEM_ROWS - 1);
    }
    int nSelected = m_nSelectedItem + 1;
    int nTop = m_nTopItem;
    if (bTakeMode)
    {
        if (nSelected >= m_lContainerItems.num)
        {
            nTop = 0;
            nSelected = 0;
            g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
        }
        else if (nSelected - nTop > NUM_ITEM_ROWS - 1)
        {
            nTop = nSelected - (NUM_ITEM_ROWS - 1);
        }
    }
    else
    {
        if (nSelected >= m_lGiveItems.num)
        {
            nTop = 0;
            nSelected = 0;
            g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
        }
        else if (nSelected - nTop > NUM_ITEM_ROWS - 1)
        {
            nTop = nSelected - (NUM_ITEM_ROWS - 1);
        }
    }
    SetItemRows(nTop, nSelected);
}

// Xbox 0x000FE4A0
void CSWGuiInGameEquip::UpdateInventory()  // Xbox 0x000FE4A0
{
    CSWSItem* pItem = NULL;
    CSWCItem* pClientItem = NULL;
    CResRef resIcon;
    BOOL bDoubleWeapon = FALSE;
    BOOL bUnarmed = FALSE;
    OBJECT_ID oidItem;
    Vector vStatTextColor = m_vStatTextColor;

    m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(
        GetIcon(LEFTHAND_ITEM_INDEX), FALSE);
    m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
    m_aSlotLabels[LEFTHAND2_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(
        GetIcon(LEFTHAND2_ITEM_INDEX), FALSE);
    m_aSlotLabels[LEFTHAND2_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
    m_lblAtkl2.m_cText.m_cParams.SetText("");
    m_lblAtkl2.m_cText.m_cParams.SetColor(vStatTextColor);
    m_lblTohitl2.m_cText.m_cParams.SetText("");
    m_lblTohitl2.m_cText.m_cParams.SetColor(vStatTextColor);

    for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
    {
        BOOL bChanged = FALSE;
        if (m_pCreature != NULL)
        {
            oidItem = m_pCreature->GetEquippedItemID(SLOT_INFO[nSlot].nSlot);
            pClientItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
            if (pClientItem != NULL)
                pItem = pClientItem->GetServerItem();
        }

        if (pClientItem != NULL && pItem != NULL)
        {
            m_aoidEquippedItems[nSlot] = oidItem;
            resIcon = pItem->GetIcon();
            BOOL bDouble = FALSE;
            if (pItem->GetBaseItem()->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
                bDouble = TRUE;
            CSWGuiLabel* pDamage = NULL;
            CSWGuiLabel* pToHit = NULL;
            BOOL bOffHand = FALSE;
            BOOL bSecondSet = FALSE;
            switch (nSlot)
            {
            case LEFTHAND2_ITEM_INDEX:
                pDamage = &m_lblAtkl2;
                pToHit = &m_lblTohitl2;
                bOffHand = TRUE;
                bSecondSet = TRUE;
            case RIGHTHAND2_ITEM_INDEX:
                if (bDouble && !bDoubleWeapon)
                {
                    pDamage = &m_lblAtkl2;
                    pToHit = &m_lblTohitl2;
                    bOffHand = TRUE;
                    nSlot--;
                    bDoubleWeapon = TRUE;
                    bSecondSet = TRUE;
                }
                if (pDamage == NULL)
                {
                    pDamage = &m_lblAtkr2;
                    pToHit = &m_lblTohitr2;
                    bOffHand = FALSE;
                    bSecondSet = TRUE;
                }
            case LEFTHAND_ITEM_INDEX:
                if (!bSecondSet)
                {
                    pDamage = &m_lblAtkl;
                    pToHit = &m_lblTohitl;
                    bOffHand = TRUE;
                }
            case RIGHTHAND_ITEM_INDEX:
                if (bDouble && !bDoubleWeapon && !bSecondSet)
                {
                    pDamage = &m_lblAtkl;
                    pToHit = &m_lblTohitl;
                    bOffHand = TRUE;
                    nSlot--;
                    bDoubleWeapon = TRUE;
                }
                if (pDamage == NULL)
                {
                    pDamage = &m_lblAtkr;
                    pToHit = &m_lblTohitr;
                    bOffHand = FALSE;
                }
                {
                    CSWSCreature* pCreature = m_pCreature->GetServerCreature();
                    CExoString sDamage;
                    CExoString sToHit;
                    int nMinimum = 0;
                    int nMaximum = 0;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, pItem, nMinimum, nMaximum, bOffHand, TRUE);
                    if (nMinimum)
                        sDamage.Format("%d-%d", nMinimum, nMaximum);
                    int nBaseMinimum = 0;
                    int nBaseMaximum = 0;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, pItem, nBaseMinimum, nBaseMaximum, bOffHand, FALSE);
                    if (nSlot == RIGHTHAND_ITEM_INDEX)
                    {
                        if (pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED ||
                            pItem->GetBaseItem()->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
                        {
                            m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
                            m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                        }
                    }
                    else if (nSlot == RIGHTHAND2_ITEM_INDEX)
                    {
                        if (pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED ||
                            pItem->GetBaseItem()->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
                        {
                            m_aSlotLabels[LEFTHAND2_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
                            m_aSlotLabels[LEFTHAND2_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                        }
                    }
                    pDamage->m_cText.m_cParams.SetText(sDamage);
                    pDamage->m_cText.m_cParams.SetColor(vStatTextColor);
                    int nAttackBonus;
                    if (pItem->GetBaseItem()->m_nRangedWeapon > 0)
                        nAttackBonus = pCreature->GetStats()->GetRangedAttackBonus(bOffHand, TRUE, FALSE);
                    else
                        nAttackBonus = pCreature->GetStats()->GetMeleeAttackBonus(bOffHand, TRUE, FALSE, bDouble);
                    if (nAttackBonus > 0)
                        sToHit.Format("+%d", nAttackBonus);
                    else
                        sToHit.Format("%d", nAttackBonus);
                    pToHit->m_cText.m_cParams.SetText(sToHit);
                    pToHit->m_cText.m_cParams.SetColor(vStatTextColor);
                }
                break;
            }
            if (!bDouble || nSlot == RIGHTHAND_ITEM_INDEX)
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
            if (!bDouble || nSlot == RIGHTHAND2_ITEM_INDEX)
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
            bChanged = TRUE;
        }
        else
        {
            CSWGuiLabel* pDamage = NULL;
            CSWGuiLabel* pToHit = NULL;
            switch (nSlot)
            {
            case RIGHTHAND2_ITEM_INDEX:
                pDamage = &m_lblAtkr2;
                pToHit = &m_lblTohitr2;
            case RIGHTHAND_ITEM_INDEX:
            {
                bUnarmed = TRUE;
                bChanged = TRUE;
                if (pDamage == NULL)
                {
                    pDamage = &m_lblAtkr;
                    pToHit = &m_lblTohitr;
                }
                CSWSCreature* pCreature = m_pCreature->GetServerCreature();
                if (pCreature != NULL)
                {
                    int nMinimum = 0;
                    int nMaximum = 0;
                    CExoString sDamage;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, NULL, nMinimum, nMaximum, FALSE, TRUE);
                    if (nMinimum)
                        sDamage.Format("%d-%d", nMinimum, nMaximum);
                    pDamage->m_cText.m_cParams.SetText(sDamage);
                    CExoString sToHit;
                    int nAttackBonus = pCreature->GetStats()->GetMeleeAttackBonus(FALSE, TRUE, FALSE, FALSE);
                    if (nAttackBonus > 0)
                        sToHit.Format("+%d", nAttackBonus);
                    else
                        sToHit.Format("%d", nAttackBonus);
                    pToHit->m_cText.m_cParams.SetText(sToHit);
                }
                break;
            }
            }
            if (m_aoidEquippedItems[nSlot] != OBJECT_INVALID || (!bDoubleWeapon && !bUnarmed))
            {
                m_aoidEquippedItems[nSlot] = OBJECT_INVALID;
                switch (nSlot)
                {
                case LEFTHAND_ITEM_INDEX:
                    m_lblAtkl.m_cText.m_cParams.SetText("");
                    m_lblAtkl.m_cText.m_cParams.SetColor(vStatTextColor);
                    m_lblTohitl.m_cText.m_cParams.SetText("");
                    m_lblTohitl.m_cText.m_cParams.SetColor(vStatTextColor);
                    break;
                case RIGHTHAND_ITEM_INDEX:
                    m_lblAtkr.m_cText.m_cParams.SetText("");
                    m_lblAtkr.m_cText.m_cParams.SetColor(vStatTextColor);
                    m_lblTohitr.m_cText.m_cParams.SetText("");
                    m_lblTohitr.m_cText.m_cParams.SetColor(vStatTextColor);
                    break;
                case LEFTHAND2_ITEM_INDEX:
                    m_lblAtkl2.m_cText.m_cParams.SetText("");
                    m_lblAtkl2.m_cText.m_cParams.SetColor(vStatTextColor);
                    m_lblTohitl2.m_cText.m_cParams.SetText("");
                    m_lblTohitl2.m_cText.m_cParams.SetColor(vStatTextColor);
                    break;
                case RIGHTHAND2_ITEM_INDEX:
                    m_lblAtkr2.m_cText.m_cParams.SetText("");
                    m_lblAtkr2.m_cText.m_cParams.SetColor(vStatTextColor);
                    m_lblTohitr2.m_cText.m_cParams.SetText("");
                    m_lblTohitr2.m_cText.m_cParams.SetColor(vStatTextColor);
                    break;
                }
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(GetIcon(nSlot), FALSE);
                bChanged = TRUE;
            }
        }
        if (bChanged && m_pActiveControl == &m_aSlotButtons[nSlot])
            OnEnterSlot(m_pActiveControl);
    }

    if (m_bCanChangeCharacter)
    {
        CExoString sDefense(m_pCreature->GetServerCreature()->GetArmorClass());
        m_lblDef.m_cText.m_cParams.SetText(sDefense);
    }
    else
    {
        CExoString sDefense(m_pCreature->GetStats()->GetArmorClass(1));
        m_lblDef.m_cText.m_cParams.SetText(sDefense);
    }
    CExoString sVitality;
    sVitality.Format("%d/%d", m_pCreature->GetStats()->GetCurrentHitPoints(),
                     m_pCreature->GetStats()->GetMaxHitPoints());
    m_lblVitality.m_cText.m_cParams.SetText(sVitality);
    if (m_lblVitality.m_cText.GetIdealHeight() > m_lblVitality.m_cText.GetFontHeight())
    {
        sVitality.Format("%d/ %d", m_pCreature->GetStats()->GetCurrentHitPoints(),
                         m_pCreature->GetStats()->GetMaxHitPoints());
        m_lblVitality.m_cText.m_cParams.SetText(sVitality);
    }
}

// Xbox 0x000FDE70
void CSWGuiInGameEquip::OnEnterSlot(CSWGuiControl* pControl)  // Xbox 0x000FDE70
{
    if (m_pCreature != NULL)
    {
        int nSlotIndex = pControl->m_nIndex;
        m_nSelectedSlot = SLOT_INFO[nSlotIndex].nSlot;
        if (m_nSelectedSlot != -1)
        {
            CSWSCreature* pCreature = m_pCreature->GetServerCreature();
            CItemRepository* pRepository = pCreature->GetItemRepository(TRUE);
            CExoArrayList<ItemListEntry> lItems;
            ItemListEntry cEntry;
            cEntry.m_bEquipped = 0;
            cEntry.m_oidItem = OBJECT_INVALID;
            cEntry.m_nCanUse = CSWGuiInGameItemEntry::CAN_USE;
            lItems.Add(cEntry);
            if (m_aoidEquippedItems[nSlotIndex] != OBJECT_INVALID)
            {
                cEntry.m_oidItem = m_aoidEquippedItems[nSlotIndex];
                cEntry.m_nCanUse = CSWGuiInGameItemEntry::CAN_USE_EQUIPPED;
                cEntry.m_bEquipped = 1;
                lItems.Add(cEntry);
            }
            BOOL bShowItems = TRUE;
            if (m_nSelectedSlot == INVENTORY_SLOT_LEFTHAND &&
                m_aoidEquippedItems[RIGHTHAND_ITEM_INDEX] != OBJECT_INVALID)
            {
                CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                CSWSItem* pItem = pServer->GetItemByGameObjectID(
                    pServer->ClientToServerObjectId(m_aoidEquippedItems[RIGHTHAND_ITEM_INDEX]));
                if (pItem != NULL)
                {
                    bShowItems = pItem->GetBaseItem()->GetWeaponSize() !=
                                 CSWBaseItem::WEAPON_SIZE_TWO_HANDED;
                }
            }
            if (m_nSelectedSlot == INVENTORY_SLOT_LEFTHAND2 &&
                m_aoidEquippedItems[RIGHTHAND2_ITEM_INDEX] != OBJECT_INVALID)
            {
                CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                CSWSItem* pItem = pServer->GetItemByGameObjectID(
                    pServer->ClientToServerObjectId(m_aoidEquippedItems[RIGHTHAND2_ITEM_INDEX]));
                if (pItem != NULL)
                {
                    bShowItems = pItem->GetBaseItem()->GetWeaponSize() !=
                                 CSWBaseItem::WEAPON_SIZE_TWO_HANDED;
                }
            }
            int nEnteredSlot = m_nSelectedSlot;
            if (nEnteredSlot == INVENTORY_SLOT_LEFTHAND2)
            {
                m_nSelectedSlot = INVENTORY_SLOT_LEFTHAND2 | INVENTORY_SLOT_LEFTHAND;
            }
            if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND2)
            {
                m_nSelectedSlot = INVENTORY_SLOT_RIGHTHAND2 | INVENTORY_SLOT_RIGHTHAND;
            }
            if (bShowItems)
            {
                for (unsigned long nItem = 0;
                     nItem < (unsigned long)pRepository->GetNumItems(); nItem++)
                {
                    CSWSItem* pItem = pRepository->ItemListGetItem(nItem);
                    if (pItem == NULL)
                        continue;
                    int nSelectedSlot = m_nSelectedSlot;
                    if (!(nSelectedSlot & pItem->GetBaseItem()->GetEquipableSlots()))
                        continue;
                    unsigned char nDroidOrHuman = pItem->GetBaseItem()->m_nDroidOrHuman;
                    if (nDroidOrHuman != CSWBaseItem::DROID_OR_HUMAN_ANY)
                    switch (nDroidOrHuman)
                    {
                    case CSWBaseItem::DROID_OR_HUMAN_HUMAN:
                    {
                        unsigned short nRace = pCreature->GetStats()->m_nRace;
                        if (nRace != CSWRace::CRACE_HUMAN)
                            continue;
                        break;
                    }
                    case CSWBaseItem::DROID_OR_HUMAN_DROID:
                    {
                        unsigned short nRace = pCreature->GetStats()->m_nRace;
                        if (nRace == CSWRace::CRACE_DROID)
                            break;
                        continue;
                    }
                    }
                    unsigned char nCanUse = CSWGuiInGameItemEntry::CAN_USE;
                    unsigned long nSlot = m_nSelectedSlot;
                    if (!pCreature->CanEquipItem(pItem, &nSlot, FALSE, FALSE, FALSE))
                    {
                        nCanUse = CSWGuiInGameItemEntry::CANNOT_USE;
                    }
                    BOOL bProficient = TRUE;
                    CClientOptions* pOptions =
                        g_pAppManager->GetClientExoApp()->GetClientOptions();
                    if (pOptions != NULL && pOptions->m_bHideUnequippable)
                    {
                        if (!pCreature->CheckProficiencies(pItem, m_nSelectedSlot))
                            bProficient = FALSE;
                        nSlot = m_nSelectedSlot;
                        if (!pCreature->CanEquipItem(pItem, &nSlot, FALSE, FALSE, FALSE) ||
                            !bProficient)
                            continue;
                    }
                    CSWCItem* pClientItem = pItem->GetClientItem();
                    if (pClientItem == NULL)
                        continue;
                    int nHandSlot = this > NULL ? m_nSelectedSlot : m_nSelectedSlot;
                    if (nHandSlot == INVENTORY_SLOT_RIGHTHAND ||
                        nHandSlot == INVENTORY_SLOT_LEFTHAND)
                    {
                        CSWCItem* pRight;
                        CSWCItem* pLeft;
                        if (nHandSlot == INVENTORY_SLOT_RIGHTHAND)
                        {
                            pRight = pClientItem;
                            pLeft = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                m_pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
                        }
                        else
                        {
                            pRight = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                m_pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
                            pLeft = pClientItem;
                        }
                        if (pRight != NULL && pLeft != NULL &&
                            (pRight != pClientItem || pItem->GetBaseItem()->m_nWeaponSize !=
                                                       CSWBaseItem::WEAPON_SIZE_TWO_HANDED))
                        {
                            CSWBaseItem* pRightBase = pRight->GetBaseItem();
                            int nWield = pRightBase->m_nWeaponWield;
                            int nLeftW = pLeft->GetBaseItem()->m_nWeaponWield;
                            if (nWield != nLeftW ||
                                (nWield != CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2 &&
                                 nWield != CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4))
                            {
                                nCanUse = CSWGuiInGameItemEntry::CANNOT_USE_WITH_OTHER_HAND;
                            }
                        }
                    }
                    int nSetSlot = m_nSelectedSlot;
                    if ((nSetSlot & INVENTORY_SLOT_RIGHTHAND2) ||
                        (nSetSlot & INVENTORY_SLOT_LEFTHAND2))
                    {
                        CSWCItem* pRight;
                        CSWCItem* pLeft;
                        if (nSetSlot & INVENTORY_SLOT_RIGHTHAND2)
                        {
                            pRight = pClientItem;
                            pLeft = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                m_pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND2));
                        }
                        else
                        {
                            pRight = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                m_pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND2));
                            pLeft = pClientItem;
                        }
                        if (pRight != NULL && pLeft != NULL &&
                            (pRight != pClientItem || pItem->GetBaseItem()->m_nWeaponSize !=
                                                       CSWBaseItem::WEAPON_SIZE_TWO_HANDED))
                        {
                            CSWBaseItem* pRightBase = pRight->GetBaseItem();
                            int nWield = pRightBase->m_nWeaponWield;
                            int nLeftW = pLeft->GetBaseItem()->m_nWeaponWield;
                            if (nWield != nLeftW ||
                                (nWield != CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2 &&
                                 nWield != CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4))
                            {
                                nCanUse = CSWGuiInGameItemEntry::CANNOT_USE_WITH_OTHER_HAND;
                            }
                        }
                    }
                    cEntry.m_oidItem = pClientItem->GetId();
                    cEntry.m_bEquipped = 0;
                    cEntry.m_nCanUse = nCanUse;
                    lItems.Add(cEntry);
                }
            }
            m_nSelectedSlot = nEnteredSlot;
            BOOL bChanged = FALSE;
            if (lItems.num != m_lItems.num)
            {
                bChanged = TRUE;
                m_lItems.num = 0;
                for (unsigned long nEntry = 0; nEntry < (unsigned long)lItems.num; nEntry++)
                {
                    m_lItems.Add(lItems[nEntry]);
                }
            }
            else
            {
                for (unsigned long nEntry = 0; nEntry < (unsigned long)lItems.num; nEntry++)
                {
                    if (lItems[nEntry].m_oidItem != m_lItems[nEntry].m_oidItem)
                    {
                        bChanged = TRUE;
                    }
                    if (lItems[nEntry].m_nCanUse != m_lItems[nEntry].m_nCanUse)
                    {
                        bChanged = TRUE;
                    }
                    m_lItems[nEntry] = lItems[nEntry];
                }
            }
            if (bChanged || m_bResetItems)
            {
                SetItemRows(0, -1);
            }
            m_bResetItems = 0;
            BOOL bItems = m_lItems.num > 1;
            m_lblEquip.m_cText.m_cParams.SetColor(
                bItems ? m_vItemHilightColor : CGuiInGame::DISABLED_TEXT);
            unsigned long nStrRef;
            if (m_pCreature->GetStats()->m_nRace == CSWRace::CRACE_DROID)
                nStrRef = SLOT_INFO[nSlotIndex].nDescriptionStrRef;
            else
                nStrRef = SLOT_INFO[nSlotIndex].nNameStrRef;
            m_lblSlotname.m_cText.m_cParams.SetText(
                g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
        }
        else
        {
            SetItemRows(0, 0);
            CExoString sEmpty("");
            m_lblSlotname.m_cText.m_cParams.SetText(sEmpty);
        }
    }
}
#endif
void CSWGuiContainer::HandleInputEvent(int nEvent, int nState)  // PC 0x0071A050 GOG 0x00719D40 Xbox 0x001007A0
{
    if (nState != 0)
    {
        switch (nEvent)
        {
#ifdef _XBOX
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_LEFT_STICK_UP:
            SelectPreviousItem();
            return;
        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_DOWN:
            SelectNextItem();
            return;
#endif
        case GUIEVENT_START_BUTTON:
            if (!(m_nGiveModeFlags & GIVE_MODE_ACTIVE))
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            }

        case GUIEVENT_A_BUTTON:
            if (m_nGiveModeFlags & GIVE_MODE_ACTIVE)
            {
                BOOL bTakeAll = FALSE;
                if (m_nContainerType == CONTAINER_TAKE_ALL)
                {
                    bTakeAll = TRUE;
                }
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                    SendPlayerToServerGuiContainer_Close(m_oidContainer, bTakeAll);
                g_pAppManager->GetClientExoApp()->GetInGameGui()->HideContainerGui();
            }
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                SendPlayerToServerGuiContainer_Close(m_oidContainer, FALSE);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->HideContainerGui();
            break;
        case GUIEVENT_X_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            if (m_nGiveModeFlags & GIVE_MODE_ACTIVE)
            {
#ifdef _XBOX
                m_nTopItem = 0;
                m_nSelectedItem = 0;
#endif
                SetupGiveMode(FALSE);
            }
            else
            {
                SetContainer(m_oidContainer, m_nContainerType);
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#ifndef _XBOX
// PC 0x00715F80 GOG 0x00715C70
void CSWGuiInGameEquip::ShowDescription(BOOL bShow)
{
    ShowCantEquipMessage(FALSE, -1);
    UpdatePortraits(!bShow);
    if (bShow)
    {
        m_lbDesc.SetShown(TRUE);
        m_btnBack.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CANCEL));
        for (int i = 0; i < NUM_EQUIPMENT_SLOTS; i++)
        {
            m_aSlotButtons[i].SetShown(FALSE);
            m_aSlotLabels[i].SetShown(FALSE);
        }
        m_lblSlotname.SetShown(FALSE);
        m_lblAtkl.SetShown(FALSE);
        m_lblAtkr.SetShown(FALSE);
        m_lblAtkl2.SetShown(FALSE);
        m_lblAtkr2.SetShown(FALSE);
        m_lblTohitl.SetShown(FALSE);
        m_lblTohitr.SetShown(FALSE);
        m_lblTohitl2.SetShown(FALSE);
        m_lblTohitr2.SetShown(FALSE);
        m_lblTohit.SetShown(FALSE);
        m_lblDamage.SetShown(FALSE);
        m_lblBack1.SetShown(FALSE);
        m_lblAttackMod.SetShown(FALSE);
        m_lblDamText.SetShown(FALSE);
        m_lblDef.SetShown(FALSE);
        m_lblDefText.SetShown(FALSE);
        m_lblDefBack.SetShown(FALSE);
        if (!m_bCanChangeCharacter)
        {
            m_btnSwapWeapons.SetShown(FALSE);
        }
        if (m_bCanChangeCharacter)
        {
            m_btnPrevNpc.SetShown(FALSE);
            m_btnNextNpc.SetShown(FALSE);
        }
        m_btnEquip.SetShown(TRUE);
        for (int i = 0; i < m_lbItems.m_lItems.num; i++)
        {
            m_lbItems.GetControl(i)->AsButton()->m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        }
    }
    else
    {
        m_lbDesc.SetShown(FALSE);
        m_btnBack.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CLOSE));
        for (int i = 0; i < NUM_EQUIPMENT_SLOTS; i++)
        {
            m_aSlotButtons[i].SetShown(TRUE);
            m_aSlotLabels[i].SetShown(TRUE);
        }
        m_lblSlotname.SetShown(TRUE);
        m_lblAtkl.SetShown(TRUE);
        m_lblAtkr.SetShown(TRUE);
        m_lblAtkl2.SetShown(TRUE);
        m_lblAtkr2.SetShown(TRUE);
        m_lblTohitl.SetShown(TRUE);
        m_lblTohitr.SetShown(TRUE);
        m_lblTohitl2.SetShown(TRUE);
        m_lblTohitr2.SetShown(TRUE);
        m_lblTohit.SetShown(TRUE);
        m_lblDamage.SetShown(TRUE);
        m_lblBack1.SetShown(TRUE);
        m_lblAttackMod.SetShown(TRUE);
        m_lblDamText.SetShown(TRUE);
        m_lblDef.SetShown(TRUE);
        m_lblDefText.SetShown(TRUE);
        m_lblDefBack.SetShown(TRUE);
        if (!m_bCanChangeCharacter)
        {
            m_btnSwapWeapons.SetShown(TRUE);
        }
        if (m_bCanChangeCharacter)
        {
            m_btnPrevNpc.SetShown(TRUE);
            m_btnNextNpc.SetShown(TRUE);
        }
        m_btnEquip.SetShown(FALSE);
        for (int i = 0; i < m_lbItems.m_lItems.num; i++)
        {
            m_lbItems.GetControl(i)->AsButton()->m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
        }
    }
}
#endif
// PC 0x007162B0 GOG 0x00715FA0 Xbox 0x000FD280
void CSWGuiInGameEquip::OnItemExited(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CSWGuiInGameItemEntry* pEntry = (CSWGuiInGameItemEntry*)pControl;
        CSWSItem* pItem =
            g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(pEntry->m_oidItem);
        if (pItem != NULL && pItem->m_bNewItem)
        {
            pItem->m_bNewItem = 0;
            pEntry->m_bUnavailable = 0;
#ifdef _XBOX
            pEntry->UpdateItem();
#else
            pEntry->SetItem(pEntry->m_oidItem, pEntry->m_bEquipped, pEntry->m_bUnavailable);
#endif
        }
    }
}
#ifndef _XBOX

// Dead code: not in the PC executable
void CSWGuiInGameEquip::OnChangeCharacter(CSWGuiControl* pControl)
{
}
#endif

#ifndef _XBOX
int CSWGuiInGameEquip::MapGlobalSlotToGuiSlot(int nSlot)  // PC 0x00713C80 GOG 0x00713970
{
    switch (nSlot)
    {
    case INVENTORY_SLOT_LEFTHAND: return 0;
    case INVENTORY_SLOT_RIGHTHAND: return 1;
    case INVENTORY_SLOT_HEAD: return 2;
    case INVENTORY_SLOT_RIGHTRING: return 3;
    case INVENTORY_SLOT_NECK: return 4;
    case INVENTORY_SLOT_ARMOUR: return 5;
    case INVENTORY_SLOT_HANDS: return 6;
    case INVENTORY_SLOT_BELT: return 7;
    case INVENTORY_SLOT_ARMS: return 8;
    case INVENTORY_SLOT_LEFTHAND2: return 9;
    case INVENTORY_SLOT_RIGHTHAND2: return 10;
    default: return INVALID_SLOT_ITEM_INDEX;
    }
}

// PC 0x00713D60 GOG 0x00713A50
void CSWGuiInGameEquip::ShutdownCleanup()
{
    m_pDescribedCopy = NULL;
    m_pComparedCopy = NULL;
}
#endif
// PC 0x00713D70 GOG 0x00713A60 Xbox 0x000FB400
void CSWGuiInGameEquip::UpdateSlotLocks()
{
    if (m_pCreature != NULL)
    {
        unsigned short nAppearance = m_pCreature->GetAppearance()->m_nAppearance;
        int nSlotsLocked = 0;
        if (!g_pRules->Get2DArrays()->GetAppearance()->GetINTEntry(
                nAppearance, "EquipSlotsLocked", &nSlotsLocked))
        {
            nSlotsLocked = 0;
        }
        m_anSlotLocked[LEFTHAND_ITEM_INDEX] = nSlotsLocked & INVENTORY_SLOT_LEFTHAND;
        m_anSlotLocked[RIGHTHAND_ITEM_INDEX] = nSlotsLocked & INVENTORY_SLOT_RIGHTHAND;
        m_anSlotLocked[2] = nSlotsLocked & INVENTORY_SLOT_HEAD;
        m_anSlotLocked[3] = nSlotsLocked & INVENTORY_SLOT_RIGHTRING;
        m_anSlotLocked[4] = nSlotsLocked & INVENTORY_SLOT_NECK;
        m_anSlotLocked[5] = nSlotsLocked & INVENTORY_SLOT_ARMOUR;
        m_anSlotLocked[6] = nSlotsLocked & INVENTORY_SLOT_HANDS;
        m_anSlotLocked[7] = nSlotsLocked & INVENTORY_SLOT_BELT;
        m_anSlotLocked[8] = nSlotsLocked & INVENTORY_SLOT_ARMS;
        m_anSlotLocked[LEFTHAND2_ITEM_INDEX] = nSlotsLocked & INVENTORY_SLOT_LEFTHAND2;
        m_anSlotLocked[RIGHTHAND2_ITEM_INDEX] = nSlotsLocked & INVENTORY_SLOT_RIGHTHAND2;
        if (m_anSlotLocked[LEFTHAND_ITEM_INDEX])
        {
            m_anSlotLocked[LEFTHAND2_ITEM_INDEX] = 1;
        }
        if (m_anSlotLocked[RIGHTHAND_ITEM_INDEX])
        {
            m_anSlotLocked[RIGHTHAND2_ITEM_INDEX] = 1;
        }
        for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
        {
            if (m_anSlotLocked[nSlot])
            {
                m_aSlotButtons[nSlot].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_RED;
            }
            else
            {
                m_aSlotButtons[nSlot].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
            }
        }
    }
}
#ifndef _XBOX
#endif
// PC 0x00713F10 GOG 0x00713C00 Xbox 0x000FB2A0
int CSWGuiInGameEquip::GetSlotLockedBySLOTID(int nSlot)
{
    switch (nSlot)
    {
    case INVENTORY_SLOT_LEFTHAND: return m_anSlotLocked[LEFTHAND_ITEM_INDEX];
    case INVENTORY_SLOT_RIGHTHAND: return m_anSlotLocked[RIGHTHAND_ITEM_INDEX];
    case INVENTORY_SLOT_HEAD: return m_anSlotLocked[2];
    case INVENTORY_SLOT_RIGHTRING: return m_anSlotLocked[3];
    case INVENTORY_SLOT_NECK: return m_anSlotLocked[4];
    case INVENTORY_SLOT_ARMOUR: return m_anSlotLocked[ARMOUR_ITEM_INDEX];
    case INVENTORY_SLOT_HANDS: return m_anSlotLocked[6];
    case INVENTORY_SLOT_BELT: return m_anSlotLocked[7];
    case INVENTORY_SLOT_ARMS: return m_anSlotLocked[8];
    case INVENTORY_SLOT_LEFTHAND2: return m_anSlotLocked[LEFTHAND2_ITEM_INDEX];
    case INVENTORY_SLOT_RIGHTHAND2: return m_anSlotLocked[RIGHTHAND2_ITEM_INDEX];
    default: return 0;
    }
}
// PC 0x00714000 GOG 0x00713CF0 Xbox 0x000FB570
CExoString CSWGuiInGameEquip::GetIcon(int nSlot)
{
    CExoString sIcon;
    unsigned short nRace = m_pCreature->GetStats()->m_nRace;
    sIcon.Format("i%s%s", nRace == CSWRace::CRACE_DROID ? "d" : "",
                 SLOT_INFO[nSlot].sLabel);
    return sIcon;
}
#ifndef _XBOX
void CSWGuiInGameEquip::SetDescription(const CExoString& sDescription)  // PC 0x007140B0 GOG 0x00713DA0
{
    CExoString sText(sDescription);
    int nTokenStart = sText.Find('<');
    int nTokenEnd = sText.Find('>');
    if (nTokenStart != -1 || nTokenEnd != -1)
    {
        g_pSWTlkTable->ParseStr(
            sText,
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
            0, 1);
    }
    m_cDescriptionText.m_cText.m_cParams.SetText(sText);
    m_lbDesc.ClearItems();

    CSWGuiExtent cExtent = m_cDescriptionText.m_cExtent;
    if (sDescription.GetLength() > 0)
    {
        cExtent.m_nHeight = m_cDescriptionText.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_cDescriptionText.m_cText.GetFontHeight();
    }

    m_cDescriptionText.SetExtent(cExtent);

    CSWGuiControl* pControl = &m_cDescriptionText;
    m_lbDesc.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbDesc.SetSelectedControl(&m_cDescriptionText, FALSE);
}
// PC 0x00716320 GOG 0x00716010
BOOL CSWGuiInGameEquip::EquipItem(CSWSItem* pItem, int nSlot, BOOL bClearActions)
{
    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    CSWSCreature* pCreature = pPlayer != NULL ? pPlayer->GetServerCreature() : 0;
    if (pCreature != NULL)
    {
        CItemRepository* pRepository = pCreature->GetItemRepository(TRUE);
        for (unsigned int i = 0; i < pRepository->m_lstItems.num; i++)
        {
            CSWSItem* pOther = pRepository->ItemListGetItem(i);
            if (pItem->CompareItem(pOther))
            {
                OBJECT_ID oidItem = pOther->m_nId;
                return EquipItem(oidItem, nSlot, bClearActions);
            }
        }
    }

    return FALSE;
}
#endif
// PC 0x007184A0 GOG 0x00718190 Xbox 0x000FF200
CSWGuiInGameItemEntry::CSWGuiInGameItemEntry()
{
    m_bPulsing = 0;
    m_bEquipped = 0;
    m_bUnavailable = 0;
    m_oidItem = OBJECT_INVALID;
    m_nCanUse = 0;
}
// PC 0x007163B0 GOG 0x007160A0 Xbox 0x000FF280
CSWGuiContainer::CSWGuiContainer(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    m_nTopItem = 0;
    m_nSelectedItem = 0;
    StartLoadFromLayout("container_x", FALSE);
#else
    StartLoadFromLayout("container_p", FALSE);
    m_bPositioned = 1;
#endif
    InitControl(m_lblMessage, "LBL_MESSAGE", TRUE);
    InitControl(m_lblButton, "LBL_BUTTON", TRUE);
    InitControl(m_lblOk, "LBL_OK", TRUE);
#ifndef _XBOX
    InitControl(m_lbItems, "LB_ITEMS", TRUE);
#endif
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
#ifdef _XBOX
    InitControl(m_lblGiveitems, "LBL_GIVEITEMS", TRUE);
    InitControl(m_lblCancel, "LBL_CANCEL", TRUE);
    for (int nRow = 0; nRow < NUM_ITEM_ROWS; nRow++)
    {
        InitControl(m_aItemRows[nRow],
                    CExoString("BTN_ITEM") + CExoString(nRow + 1), TRUE, FALSE);
        m_aItemRows[nRow].m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_aItemRows[nRow].m_cText.m_cParams.SetAlignment(ITEM_ROW_TEXT_ALIGNMENT);
    }
#else
    InitControl(m_lblCancel, "LBL_CANCEL", TRUE);
    InitControl(m_btnOk, "BTN_OK", TRUE);
    InitControl(m_btnGiveitems, "BTN_GIVEITEMS", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
#endif
    StopLoadFromLayout();

    m_nGiveModeFlags = (m_nGiveModeFlags & ~(GIVE_MODE_SETUP | GIVE_MODE_CLEAR)) |
                       GIVE_MODE_ACTIVE;
#ifndef _XBOX
    m_lbItems.SetScrollOnly(TRUE);
    m_lbItems.SetEnabled(FALSE);
    m_lbItems.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;

    m_btnOk.SetFocusable(FALSE);
    m_btnOk.AddEvent(GUIEVENT_A_BUTTON, this,
                    (CSWGuiHandler)&CSWGuiPanel::OnAButtonPressed);
    m_btnGiveitems.SetFocusable(FALSE);
    m_btnGiveitems.AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiPanel::OnXButtonPressed);
    m_btnCancel.SetFocusable(FALSE);
    m_btnCancel.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
#endif
    m_cExtent.m_nTop = 0;
    m_cExtent.m_nLeft = 0;
    CenterPanel();
}
// PC 0x007186F0 GOG 0x007183E0 Xbox 0x000FF630
void CSWGuiContainer::SetContainer(OBJECT_ID oidContainer, int nType)
{
#ifdef _XBOX
    m_lGiveItems.RemoveAll();
    m_lContainerItems.RemoveAll();
    m_nTopItem = 0;
    m_nSelectedItem = 0;
#endif
    m_oidContainer = oidContainer;
    m_nContainerType = nType;
#ifndef _XBOX

    CExoArrayList<CSWGuiInGameItemEntry*> lItems;
    CSWGuiLabelHilight* pProto = (CSWGuiLabelHilight*)m_lbItems.m_pProtoItem;
    CSWGuiText* pText = &pProto->m_cText;
    CSWGuiBorder* pBorder = &pProto->m_cBorder;
    CSWGuiBorder* pHilite = &pProto->m_cHilite;
#endif
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CSWSPlaceable* pPlaceable = pServer->GetPlaceableByGameObjectID(
        pServer->ClientToServerObjectId(oidContainer));
    CItemRepository* pRepository = pPlaceable->m_pcItemRepository;
#ifndef _XBOX
    lItems.SetSize(pRepository->GetNumItems());
    int nWidth = m_lbItems.GetItemWidth();
#endif

    for (unsigned long nItem = 0; nItem < pRepository->GetNumItems(); nItem++)
    {
        OBJECT_ID oidItem = pClient->ServerToClientObjectId(
            pRepository->ItemListGetItemObjectID(nItem));
#ifdef _XBOX
        m_lContainerItems.Add(oidItem);
#else
        lItems[nItem] = new CSWGuiInGameItemEntry;
        lItems[nItem]->Initialize(*pText, *pBorder, *pHilite, nWidth, FALSE);
        lItems[nItem]->SetItem(oidItem, FALSE, FALSE);
#endif
    }
#ifndef _XBOX
    m_lbItems.AddControls(*(CExoArrayList<CSWGuiControl*>*)&lItems, TRUE, FALSE, FALSE);
#endif

    BOOL bUseSearch = FALSE;
    bUseSearch = pPlaceable->m_bIsBodyBag;
    if (!bUseSearch)
    {
        CExoString sColumn("UseSearch");
        unsigned long nAppearance = pPlaceable->m_nAppearance;
        g_pRules->Get2DArrays()->m_pPlaceables->GetINTEntry(nAppearance, sColumn, &bUseSearch);
    }
    unsigned long nStrRef;
    if (!m_nContainerType && !bUseSearch)
    {
        nStrRef = STRREF_CONTAINER_EMPTY;
    }
    else if (!m_nContainerType && bUseSearch)
    {
        nStrRef = STRREF_TARGET_INVENTORY_EMPTY;
    }
    else
    {
        nStrRef = STRREF_CONTAINER_INVENTORY;
    }
    CExoString sGive = g_pAppManager->GetClientExoApp()->GetGUIString(
        STRREF_GIVE_BUTTON_PREFIX) + " " +
        g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_GIVE_ITEM);
#ifdef _XBOX
    m_lblMessage.m_cText.m_cParams.SetText(
        g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
    m_lblOk.m_cText.m_cParams.SetText(
        g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_GET_ITEMS));
    m_lblGiveitems.m_cText.m_cParams.SetText(sGive);
    m_nGiveModeFlags |= GIVE_MODE_ACTIVE;
    SetActiveControl(NULL, FALSE);
    SetItemRows(m_nTopItem, m_nSelectedItem);
#else
    m_lblMessage.m_cText.m_cParams.SetStrRef(nStrRef);
    m_lblOk.m_cText.m_cParams.SetStrRef(STRREF_GET_ITEMS);
    m_btnOk.m_cText.m_cParams.SetStrRef(STRREF_GET_ITEMS);
    m_btnGiveitems.m_cText.m_cParams.SetText(sGive);
    m_nGiveModeFlags |= GIVE_MODE_ACTIVE;
    m_lbItems.SetScrollOnly(TRUE);
    m_lbItems.SetEnabled(FALSE);
    SetActiveControl(NULL, FALSE);
    SetActiveControl(&m_lbItems, FALSE);
#endif
}
#ifdef _XBOX
#define STRREF_XBOX_GIVE_ITEM_LABEL 47885
#endif
// PC 0x00718A50 GOG 0x00718740 Xbox 0x000FF950
void CSWGuiContainer::SetupGiveMode(BOOL bRestoreSelection)
{
#ifdef _XBOX
    m_lContainerItems.RemoveAll();
    m_lGiveItems.RemoveAll();
#else
    CExoArrayList<CSWGuiInGameItemEntry*> lItems;
    CSWGuiLabelHilight* pProto = (CSWGuiLabelHilight*)m_lbItems.m_pProtoItem;
    CSWGuiText* pText = &pProto->m_cText;
    CSWGuiBorder* pBorder = &pProto->m_cBorder;
    CSWGuiBorder* pHilite = &pProto->m_cHilite;
#endif
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CItemRepository* pRepository =
        g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems();
#ifndef _XBOX
    int nWidth = m_lbItems.GetItemWidth();
    int nEntry = 0;
#endif

    for (unsigned long nItem = 0; nItem < pRepository->GetNumItems(); nItem++)
    {
        OBJECT_ID oidItem = pClient->ServerToClientObjectId(
            pRepository->ItemListGetItemObjectID(nItem));
        CSWSItem* pItem = pRepository->ItemListGetItem(nItem);
        if (pItem != NULL && !pItem->m_bPlotObject)
        {
#ifdef _XBOX
            m_lGiveItems.Add(oidItem);
#else
            lItems.Add(new CSWGuiInGameItemEntry);
            lItems[nEntry]->Initialize(*pText, *pBorder, *pHilite, nWidth, TRUE);
            lItems[nEntry]->SetItem(oidItem, FALSE, FALSE);
            lItems[nEntry]->AddEvent(GUIEVENT_A_BUTTON, this,
                                    (CSWGuiHandler)&CSWGuiContainer::GiveItem);
            lItems[nEntry]->AddEvent(GUIEVENT_START_BUTTON, this,
                                    (CSWGuiHandler)&CSWGuiContainer::GiveItem);
            nEntry++;
#endif
        }
    }

    CExoString sGive = g_pAppManager->GetClientExoApp()->GetGUIString(
        STRREF_GIVE_BUTTON_PREFIX) + " " +
        g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_GET_ITEMS);
#ifdef _XBOX
    m_lblMessage.m_cText.m_cParams.SetText(
        g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_ITEMS_TO_GIVE));
    m_lblOk.m_cText.m_cParams.SetText(
        g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_XBOX_GIVE_ITEM_LABEL));
    m_lblGiveitems.m_cText.m_cParams.SetText(sGive);
    m_nGiveModeFlags &= ~GIVE_MODE_ACTIVE;
    SetItemRows(m_nTopItem, m_nSelectedItem);
#else
    m_lblMessage.m_cText.m_cParams.SetStrRef(STRREF_ITEMS_TO_GIVE);
    m_lblOk.m_cText.m_cParams.SetStrRef(STRREF_GIVE_ITEM);
    m_btnOk.m_cText.m_cParams.SetStrRef(STRREF_GIVE_ITEM);
    m_btnGiveitems.m_cText.m_cParams.SetText(sGive);
    m_nGiveModeFlags &= ~GIVE_MODE_ACTIVE;
    m_lbItems.SetScrollOnly(FALSE);
    m_lbItems.SetEnabled(TRUE);

    int nSelected = 0;
    if (bRestoreSelection && lItems.num > 0)
    {
        nSelected = min(m_lbItems.m_nSelectedItem, lItems.num - 1);
    }
    m_lbItems.AddControls(*(CExoArrayList<CSWGuiControl*>*)&lItems, TRUE, FALSE, FALSE);
    SetActiveControl(NULL, FALSE);
    SetActiveControl(&m_lbItems, FALSE);
    if (lItems.num > 0)
    {
        m_lbItems.SetSelectedControl(nSelected, FALSE);
    }
#endif
}
void CSWGuiContainer::Update(float fElapsed)  // PC 0x00718DB0 GOG 0x00718AA0 Xbox 0x000FFB50
{
    int nResult = m_nGiveModeFlags;

    if (nResult & GIVE_MODE_CLEAR)
    {
        nResult &= ~GIVE_MODE_CLEAR;
        m_nGiveModeFlags = nResult;
    }
    else if ((nResult & GIVE_MODE_SETUP) &&
             !(nResult & GIVE_MODE_ACTIVE))
    {
        SetupGiveMode(TRUE);
        m_nGiveModeFlags &= ~GIVE_MODE_SETUP;
    }
}
#ifndef _XBOX
#ifndef _XBOX
// PC 0x00714220 GOG 0x00713F10
BOOL CSWGuiInGameEquip::EquipItem(OBJECT_ID oidItem, int nSlot,
                                  BOOL bClearActions)
{
    CGameObject* pObject = NULL;
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    OBJECT_ID oidServer =
        pServer->ClientToServerObjectId(oidItem);
    pServer = g_pAppManager->m_pServerExoApp;
    if (pServer->GetObjectArray()->GetGameObject(
            oidServer, &pObject) == CGameObjectArray::SUCCESS &&
        pObject->AsSWSItem() != NULL && m_pCreature != NULL)
    {
        CSWSCreature* pCreature = m_pCreature->GetServerCreature();
        if (pCreature != NULL)
        {
            int nEquipSlot = nSlot;
            if (nSlot & INVENTORY_SLOT_LEFTHAND2)
            {
                nSlot = INVENTORY_SLOT_LEFTHAND;
            }
            if (nSlot & INVENTORY_SLOT_RIGHTHAND2)
            {
                nSlot = INVENTORY_SLOT_RIGHTHAND;
            }
            if (g_pRules->m_pBaseItemArray
                     ->GetBaseItem(pObject->AsSWSItem()->GetBaseItemType())
                     ->GetEquipableSlots() &
                 nSlot)
            {
                if (bClearActions)
                {
                    pCreature->ClearAllActions(TRUE);
                    pCreature->m_pcCombatRound->RemoveAllActions();
                }

                pCreature->AddEquipItemActions(pObject->AsSWSItem(), nEquipSlot, TRUE,
                                               TRUE, 0, 0, bClearActions == FALSE);
                if (pCreature->m_bCombatState)
                {
                    OBJECT_ID oidTarget =
                        pCreature->m_pcCombatRound->m_oidRoundTarget;
                    if (oidTarget != OBJECT_INVALID)
                    {
                        pCreature->AddAttackActions(oidTarget, 0, 0, FALSE, FALSE, FALSE,
                                                    TRUE, 1, 10009, 1500, 1, FALSE,
                                                    0, 4, 0);
                    }
                }
                return TRUE;
            }
        }
    }

    return FALSE;
}
#endif
// PC 0x00714380 GOG 0x00714070
void CSWGuiInGameEquip::UnequipItem(OBJECT_ID oidItem, BOOL bClearActions)
{
    CSWSItem* pItem = g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(
        g_pAppManager->m_pServerExoApp->ClientToServerObjectId(oidItem));
    if (pItem != NULL && m_pCreature != NULL)
    {
        CSWSCreature* pCreature = m_pCreature->GetServerCreature();
        if (pCreature != NULL)
        {
            if (bClearActions)
            {
                pCreature->ClearAllActions(TRUE);
                pCreature->m_pcCombatRound->RemoveAllActions();
            }

            pCreature->AddUnequipActions(pItem, OBJECT_INVALID, TRUE, TRUE, 0);
            CSWCItem* pClientItem =
                g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
            if (pClientItem != NULL)
            {
                pClientItem->PowerItem(FALSE, FALSE, FALSE, FALSE);
            }
            if (pCreature->m_bCombatState)
            {
                OBJECT_ID oidTarget =
                    pCreature->m_pcCombatRound->m_oidRoundTarget;
                if (oidTarget != OBJECT_INVALID)
                {
                    pCreature->AddAttackActions(oidTarget, 0, 0, FALSE, FALSE, FALSE, TRUE, 1,
                                                10009, 1500, 1, FALSE, 0, 4, 0);
                }
            }
        }
    }
}
// PC 0x00714470 GOG 0x00714160
void CSWGuiInGameEquip::ShowCantEquipMessage(BOOL bShow, unsigned long nStrRef)
{
    if (bShow)
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        m_lblCantequip.m_cText.m_cParams.SetText(pClient->GetGUIString(nStrRef));
    }
    m_lblCantequip.SetShown(bShow);
    m_btnEquip.SetEnabled(bShow == FALSE);
    m_btnEquip.m_cText.m_cParams.SetColor(
        bShow ? CGuiInGame::COLOR_NEW_GREEN : CGuiInGame::COLOR_NEW_TEXT);
    m_btnEquip.m_cBorder.m_cParams.m_vColor =
        bShow ? CGuiInGame::DISABLED_TEXT : CGuiInGame::COLOR_NEW_GREEN;
}
#endif
// PC 0x00716780 GOG 0x00716470 Xbox 0x000FFB80
CSWGuiStoreItemEntry::CSWGuiStoreItemEntry()
{
    m_oidItem = OBJECT_INVALID;
    m_nUpgradeRow = -1;
    m_bSkillRequirementMet = FALSE;
}
#ifndef _XBOX

// PC 0x00714560 GOG 0x00714250
CSWSItem* CSWGuiInGameEquip::CopyItem(OBJECT_ID oidItem)
{
    CSWSItem* pCopy = NULL;
    CGameObject* pObject = NULL;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    OBJECT_ID oidServer =
        pServer->ClientToServerObjectId(oidItem);

    pServer = g_pAppManager->GetServerExoApp();
    if (pServer->GetObjectArray()->GetGameObject(
            oidServer, &pObject) == CGameObjectArray::SUCCESS &&
        pObject->AsSWSItem() != NULL)
    {
        pCopy = new CSWSItem(OBJECT_INVALID);
        pCopy->CopyItem(pObject->AsSWSItem());
    }
    return pCopy;
}


// Dead code: not in the PC executable
void CSWGuiInGameEquip::UpdatePortraits(BOOL bShow)
{
    if (!bShow)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->ShowGameMenuChangeButtons(FALSE);
        return;
    }
    g_pAppManager->GetClientExoApp()->GetInGameGui()->ShowGameMenuChangeButtons(TRUE);
}

// PC 0x00714620 GOG 0x00714310
BOOL CSWGuiInGameEquip::ItemExists(OBJECT_ID oidItem)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    OBJECT_ID oidServer = pServer->ClientToServerObjectId(oidItem);
    CGameObject* pObject;

    pServer = g_pAppManager->GetServerExoApp();
    if (pServer->GetObjectArray()->GetGameObject(oidServer, &pObject) ==
        CGameObjectArray::SUCCESS)
    {
        return pObject->AsSWSItem() != NULL;
    }

    return FALSE;
}
#endif
// PC 0x00714670 GOG 0x00714360 Xbox 0x000FBB90
void CSWGuiInGameItemEntry::SetExtent(const CSWGuiExtent& cExtent)
{
    if (cExtent.m_nWidth > SWGUI_ITEM_ICON_SIZE)
    {
        m_cExtent = cExtent;
        CSWGuiExtent cItemExtent(m_cExtent.m_nLeft, m_cExtent.m_nTop,
                                SWGUI_ITEM_ICON_SIZE, SWGUI_ITEM_ICON_SIZE);
        m_cIconBorder.SetExtent(cItemExtent);
        m_cIconHilite.SetExtent(cItemExtent);
        m_cCountBorder.SetExtent(cItemExtent);

        CSWGuiExtent cQuantityExtent(cItemExtent);
        if (m_cCountText.m_cParams.m_sText.GetLength() > SWGUI_ITEM_COUNT_SHORT_DIGITS)
        {
            cQuantityExtent.m_nWidth = SWGUI_ITEM_COUNT_LONG_WIDTH;
            m_cCountText.m_cParams.SetAlignment(SWGUI_ITEM_COUNT_LONG_ALIGNMENT);
        }
        else
        {
            cQuantityExtent.m_nWidth = SWGUI_ITEM_COUNT_SHORT_WIDTH;
            m_cCountText.m_cParams.SetAlignment(CSWGuiTextParams::ALIGNMENT_ITEM_COUNT);
        }
        cQuantityExtent.m_nHeight = SWGUI_ITEM_COUNT_HEIGHT;
        cQuantityExtent.m_nLeft += SWGUI_ITEM_ICON_SIZE - cQuantityExtent.m_nWidth;
        cQuantityExtent.m_nTop += SWGUI_ITEM_ICON_SIZE - SWGUI_ITEM_COUNT_HEIGHT;
        m_cCountText.SetExtent(cQuantityExtent);

        cItemExtent.m_nLeft += SWGUI_ITEM_ICON_SIZE;
        cItemExtent.m_nWidth = m_cExtent.m_nWidth - SWGUI_ITEM_ICON_SIZE;
        m_cBorder.SetExtent(cItemExtent);
        m_cHilite.SetExtent(cItemExtent);
        m_cText.SetExtent(CSWGuiExtent::Intersection(
            m_cBorder.GetInnerExtent(), m_cHilite.GetInnerExtent()));
    }
}
#ifndef _XBOX
#ifndef _XBOX
CSWGuiInGameEquip::CSWGuiInGameEquip(CSWGuiManager* pManager)  // PC 0x0071A1B0 GOG 0x00719EA0
    : CSWGuiPanel(pManager)
{
    m_pCreature = NULL;
    m_bDescriptionShown = 0;
    StartLoadFromLayout("equip_p");
    m_bPositioned = 1;
    CExoString sButtonPrefix("BTN_");
    CExoString sLabelPrefix("LBL_");
    for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
    {
        InitControl(m_aSlotButtons[nSlot],
                    sButtonPrefix + SLOT_INFO[nSlot].sButton, TRUE);
        InitControl(m_aSlotLabels[nSlot],
                    sLabelPrefix + SLOT_INFO[nSlot].sButton, TRUE);
        m_anSlotLocked[nSlot] = 0;
        m_aSlotButtons[nSlot].AddEvent(GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnSelectSlot);
        m_aSlotButtons[nSlot].AddEvent(GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnEnterSlot);
        m_aSlotButtons[nSlot].m_nIndex = nSlot;
        m_aSlotButtons[nSlot].m_cHilite.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
        m_aoidEquippedItems[nSlot] = OBJECT_INVALID;
    }
    InitControl(m_lblAtkl2, "LBL_ATKL2", TRUE);
    InitControl(m_lblTohitl2, "LBL_TOHITL2", TRUE);
    InitControl(m_lblAtkr2, "LBL_ATKR2", TRUE);
    InitControl(m_lblTohitr2, "LBL_TOHITR2", TRUE);
    InitControl(m_lblAtkl, "LBL_ATKL", TRUE);
    InitControl(m_lblTohitl, "LBL_TOHITL", TRUE);
    InitControl(m_lblAtkr, "LBL_ATKR", TRUE);
    InitControl(m_lblTohitr, "LBL_TOHITR", TRUE);
    InitControl(m_lbDesc, "LB_DESC", TRUE);
    m_lbDesc.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblAttackInfo, "LBL_ATTACK_INFO", TRUE);
    InitControl(m_lblDefInfo, "LBL_DEF_INFO", TRUE);
    InitControl(m_lblDefText, "LBL_DEF_TEXT", TRUE);
    InitControl(m_lblTohit, "LBL_TOHIT", TRUE);
    InitControl(m_lblDamage, "LBL_DAMAGE", TRUE);
    InitControl(m_lblSlotname, "LBL_SLOTNAME", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_btnEquip, "BTN_EQUIP", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_lblCantequip, "LBL_CANTEQUIP", TRUE);
    InitControl(m_lbItems, "LB_ITEMS", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_lblBack1, "LBL_BACK1", TRUE);
    InitControl(m_lblAttackMod, "LBL_ATTACKMOD", TRUE);
    InitControl(m_lblDamText, "LBL_DAMTEXT", TRUE);
    InitControl(m_lblDef, "LBL_DEF", TRUE);
    InitControl(m_lblDefBack, "LBL_DEF_BACK", TRUE);
    InitControl(m_btnSwapWeapons, "BTN_SWAPWEAPONS", TRUE);
    InitControl(m_btnPrevNpc, "BTN_PREVNPC", TRUE);
    InitControl(m_btnNextNpc, "BTN_NEXTNPC", TRUE);
    StopLoadFromLayout();
    m_lblAtkl.m_cText.m_cParams.SetText("");
    m_lblAtkr.m_cText.m_cParams.SetText("");
    m_lblTohitl.m_cText.m_cParams.SetText("");
    m_lblTohitr.m_cText.m_cParams.SetText("");
    m_lblAtkl2.m_cText.m_cParams.SetText("");
    m_lblTohitl2.m_cText.m_cParams.SetText("");
    m_lblAtkr2.m_cText.m_cParams.SetText("");
    m_lblTohitr2.m_cText.m_cParams.SetText("");
    m_lblDef.m_cText.m_cParams.SetText("");
    m_cDescriptionText.Initialize(m_lbDesc.m_pProtoItem->m_cExtent,
                                  (CSWGuiLabel*)m_lbDesc.m_pProtoItem, 1.0f);
    ShowDescription(FALSE);
    m_btnEquip.SetFocusable(FALSE);
    m_btnEquip.AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiInGameEquip::OnOKPressed);
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    m_btnEquip.SetShown(FALSE);
    m_lbItems.SetEnabled(FALSE);
    m_lblCantequip.SetShown(FALSE);
    m_nPendingSlot = 0;
    m_oidPendingItem = OBJECT_INVALID;
    m_oidDescribed = 0;
    m_pDescribedCopy = NULL;
    m_oidCompared = 0;
    m_pComparedCopy = NULL;
    m_btnSwapWeapons.SetFocusable(FALSE);
    m_btnSwapWeapons.AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiPanel::OnXButtonPressed);
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_aSlotButtons[ARMOUR_ITEM_INDEX], FALSE);
    m_fSwapWeaponsDelay = 0;
    m_bCanChangeCharacter = FALSE;
    m_nCharacter = CHARACTER_PLAYER;
    m_btnPrevNpc.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiInGameEquip::OnPrevNPCClicked);
    m_btnPrevNpc.SetFocusable(FALSE);
    m_btnNextNpc.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiInGameEquip::OnNextNPCClicked);
    m_btnNextNpc.SetFocusable(FALSE);
}
#endif
// PC 0x00718E80 GOG 0x00718B70
CSWGuiInGameEquip::~CSWGuiInGameEquip()
{
    m_lbDesc.ClearItems();
    m_lbItems.ClearItems();
    for (int i = 0; i < m_lItemEntries.num; i++)
    {
        if (m_lItemEntries[i] != 0)
        {
            delete m_lItemEntries[i];
        }
        m_lItemEntries[i] = 0;
    }
    m_lItemEntries.RemoveAll();
    if (m_pDescribedCopy != 0)
    {
        delete m_pDescribedCopy;
        m_pDescribedCopy = 0;
    }
    if (m_pComparedCopy != 0)
    {
        delete m_pComparedCopy;
        m_pComparedCopy = 0;
    }
}
#endif
// PC 0x00719540 GOG 0x00719230 Xbox 0x000FFC40
void CSWGuiInGameEquip::OnNextNPCClicked(CSWGuiControl* pControl)
{
    if (pControl != NULL && !pControl->m_bSelected)
    {
        return;
    }
    if (!m_bCanChangeCharacter)
    {
        return;
    }
    CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
    if (pPartyTable == NULL)
    {
        return;
    }
    CSWCCreature* pCreature = NULL;
    CExoString sTag;
    BOOL bFound = FALSE;
    for (int i = 0; i < CSWPartyTable::MAX_NPCS; i++)
    {
        if (++m_nCharacter == CSWPartyTable::MAX_NPCS)
        {
            m_nCharacter = CHARACTER_PLAYER;
            bFound = TRUE;
            break;
        }
        if (pPartyTable->GetIsNPCAvailable(m_nCharacter))
        {
            switch (m_nCharacter)
            {
            case NPC_ATTON:
                sTag = "atton";
                break;
            case NPC_BAO_DUR:
                sTag = "baodur";
                break;
            case NPC_CANDEROUS:
                sTag = "mand";
                break;
            case NPC_DISCIPLE:
                sTag = "disciple";
                break;
            case NPC_G0T0:
                sTag = "g0t0";
                break;
            case NPC_HANDMAIDEN:
                sTag = "handmaiden";
                break;
            case NPC_HANHARR:
                sTag = "hanharr";
                break;
            case NPC_HK_47:
                sTag = "hk47";
                break;
            case NPC_KREIA:
                sTag = "kreia";
                break;
            case NPC_MIRA:
                sTag = "mira";
                break;
            case NPC_T3_M4:
                sTag = "t3m4";
                break;
            case NPC_VISAS:
                sTag = "visasmarr";
                break;
            }
            OBJECT_ID oidNPC =
                g_pAppManager->GetServerExoApp()->GetModule()->FindObjectByTagOrdinal(sTag.LowerCase());
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
            pCreature = pClient->GetCreatureByGameObjectID(pClient->ServerToClientObjectId(oidNPC));
            if (pCreature != NULL)
            {
                g_pAppManager->GetServerExoApp()->GetPartyTable()->SetNPCObject(m_nCharacter, oidNPC);
                bFound = TRUE;
                break;
            }
        }
    }
    if (bFound)
    {
        if (m_nCharacter == CHARACTER_PLAYER)
        {
            SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter());
            g_pAppManager->GetClientExoApp()->GetInGameGui()->SetTopMenuOverrideCharacter(CHARACTER_PLAYER);
            OnEnterSlot(m_pActiveControl);
        }
        else
        {
            SetCharacter(pCreature);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->SetTopMenuOverrideCharacter(m_nCharacter);
            OnEnterSlot(m_pActiveControl);
        }
    }
}
#ifndef _XBOX
// PC 0x007197B0 GOG 0x007194A0
void CSWGuiInGameEquip::Draw(float fElapsed)
{
    if (!m_bCanChangeCharacter)
    {
        SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter());
    }
    UpdateInventory();
    if (m_fSwapWeaponsDelay > 0.0f)
    {
        m_fSwapWeaponsDelay -= fElapsed;
    }
    if (m_fSwapWeaponsDelay > 0.0f)
    {
        m_btnSwapWeapons.SetEnabled(FALSE);
    }
    else
    {
        m_btnSwapWeapons.SetEnabled(TRUE);
    }
    CSWGuiPanel::Draw(fElapsed);
}
#endif


#ifndef _XBOX
#endif
void CSWGuiInGameItemEntry::Draw(float fElapsed)  // PC 0x00714810 GOG 0x00714500 Xbox 0x000FB390
{
    if (m_bActive)
    {
        CSWGuiButton::m_cHilite.Draw(fElapsed);
        m_cIconHilite.Draw(fElapsed);
    }
    else
    {
        CSWGuiButton::m_cBorder.Draw(fElapsed);
        m_cIconBorder.Draw(fElapsed);
    }
    m_cCountBorder.Draw(fElapsed);
    m_cText.Draw(fElapsed);
    m_cCountText.Draw(fElapsed);
}
// PC 0x00714810 GOG 0x00714500 Xbox 0x000FB390
void CSWGuiStoreItemEntry::Draw(float fElapsed)
{
    if (m_bActive)
    {
        CSWGuiButton::m_cHilite.Draw(fElapsed);
        m_cIconHilite.Draw(fElapsed);
    }
    else
    {
        CSWGuiButton::m_cBorder.Draw(fElapsed);
        m_cIconBorder.Draw(fElapsed);
    }
    m_cCountBorder.Draw(fElapsed);
    m_cText.Draw(fElapsed);
    m_cCountText.Draw(fElapsed);
}
// PC 0x00714880 GOG 0x00714570
#ifndef _XBOX
void CSWGuiInGameItemEntry::Initialize(CSWGuiText& cText, CSWGuiBorder& cBorder,
                                       CSWGuiBorder& cHilite, int nWidth,
                                       BOOL bPulsing)
#else
// Xbox 0x000FBD30
void CSWGuiInGameItemEntry::Initialize(CSWGuiText& cText, CSWGuiBorder& cBorder,
                                       CSWGuiBorder& cHilite, int nWidth,
                                       BOOL bPulsing, const Vector& vBorderColor,
                                       const Vector& vHilightColor)
#endif
{
    m_cText.m_cParams = cText.m_cParams;
    CSWGuiBorderParams* pParams = &CSWGuiButton::m_cBorder.m_cParams;
    *pParams = cBorder.m_cParams;
#ifndef _XBOX
    pParams->m_vColor = CGuiInGame::COLOR_NEW_GREEN;
#else
    pParams->m_vColor = vBorderColor;
#endif
    pParams = &CSWGuiButton::m_cHilite.m_cParams;
    *pParams = cHilite.m_cParams;
#ifndef _XBOX
    pParams->m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
#else
    pParams->m_vColor = vHilightColor;
#endif
    pParams->SetPulsingAlpha(bPulsing, TRUE, FALSE);
    pParams = &m_cIconBorder.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("UIBIT_EQP_ITM1"); CResRef cEdge(""); CResRef cCorner("");
        *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "UIBIT_EQP_ITM1", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
#ifndef _XBOX
        pParams->m_vColor = CGuiInGame::COLOR_NEW_GREEN;
#else
        pParams->m_vColor = vBorderColor;
#endif
    }
    pParams = &m_cIconHilite.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("UIBIT_EQP_ITM1"); CResRef cEdge(""); CResRef cCorner("");
        *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "UIBIT_EQP_ITM1", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
#ifndef _XBOX
        pParams->m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
#else
        pParams->m_vColor = vHilightColor;
#endif
        pParams->SetPulsingAlpha(bPulsing, FALSE, TRUE);
    }

    {
        CSWGuiExtent cExtent;
        cExtent.m_nLeft = 0;
        cExtent.m_nTop = 0;
        cExtent.m_nWidth = nWidth;
        cExtent.m_nHeight = SWGUI_ITEM_ICON_SIZE;
        SetExtent(cExtent);
    }
    m_bPulsing = bPulsing;
}
#ifndef _XBOX
// PC 0x00719850 GOG 0x00719540
void CSWGuiInGameEquip::OnPanelAdded()
{
    CExoString sModuleName = g_pAppManager->GetServerExoApp()->GetModuleName();
    BOOL bNotPrologue = sModuleName.CompareNoCase("003EBO");
    m_nCharacter = CHARACTER_PLAYER;
    if (bNotPrologue)
    {
        m_bCanChangeCharacter = TRUE;
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetTopMenuOverrideCharacter(CHARACTER_PLAYER);
        m_btnNextNpc.SetShown(TRUE);
        m_btnPrevNpc.SetShown(TRUE);
        m_btnSwapWeapons.SetShown(FALSE);
    }
    else
    {
        m_bCanChangeCharacter = FALSE;
        m_btnNextNpc.SetShown(FALSE);
        m_btnPrevNpc.SetShown(FALSE);
        m_btnSwapWeapons.SetShown(TRUE);
    }
    SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter());
    UpdatePortraits(TRUE);
    OnEnterSlot(m_pActiveControl);
    CSWGuiPanel::OnPanelAdded();
}
#endif
#ifndef _XBOX
#endif
// PC 0x00714AB0 GOG 0x007147A0
#ifndef _XBOX
void CSWGuiInGameItemEntry::SetItem(OBJECT_ID oidItem, BOOL bEquipped,
                                   BOOL bUnavailable)
#else
// Xbox 0x000FBF50
void CSWGuiInGameItemEntry::SetItem(OBJECT_ID oidItem, BOOL bEquipped,
                                   BOOL bUnavailable, const Vector& vTextColor,
                                   const Vector& vBorderColor, const Vector& vHilightColor)
#endif
{

    CResRef cIcon;
    m_oidItem = oidItem;
    m_bEquipped = bEquipped;
    m_bUnavailable = bUnavailable;
    if (oidItem != OBJECT_INVALID)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        CSWSItem* pItem = pServer->GetItemByGameObjectID(
            pServer->ClientToServerObjectId(oidItem));
        if (pItem != NULL)
        {
            CExoString sName;
            pItem->m_sLocalizedName.GetString(pClient->GetClientLanguage(), &sName, 0);
            if (sName.Find('<') != -1 || sName.Find('{') != -1)
            {
                g_pSWTlkTable->ParseStr(
                    sName,
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
                    0, 1);
            }
            if (bEquipped)
                sName = sName + " (" +
                    g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_EQUIPPED) + ")";
            if (bUnavailable)
            {
                m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_BONUS;
                m_cIconBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_BONUS;
                m_cBorder.m_cParams.m_fHilightAlpha = 0.5f;
                m_cIconBorder.m_cParams.m_fHilightAlpha = 0.5f;
                m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_BONUS;
                m_cIconHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_BONUS;
            }
            else
            {
                m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
                m_cIconBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
                m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
                m_cIconHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
                m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
                m_cIconBorder.m_cParams.m_fHilightAlpha = 1.0f;
            }
            m_cText.m_cParams.SetText(sName);
            CExoString sCount;
            int nCount = pItem->m_nStackSize;
            if (nCount > 1)
            {
                if (nCount >= 100)
                {
                    m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM3", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM3", FALSE);
                    sCount.Format("%d", nCount);
                }
                else
                {
                    m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM2", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM2", FALSE);
                    sCount.Format("%d", nCount);
                }
            }
            else
            {
                m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
                m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
            }
            m_cCountText.m_cParams = CSWGuiTextParams(
                sCount, "fnt_d16x16", CGuiInGame::COLOR_NEW_TEXT,
                CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
            cIcon = pItem->GetIcon();
        }
        else
        {
            m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
            m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
            m_cText.m_cParams.SetText(g_pAppManager->GetClientExoApp()->GetGUIString(
                CClientExoApp::GUI_STRREF_NONE));
#ifndef _XBOX
            m_cCountText.m_cParams = CSWGuiTextParams(
                CExoString(), "fnt_d16x16", CGuiInGame::COLOR_NEW_TEXT,
                CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
#else
            m_cCountText.m_cParams = CSWGuiTextParams(
                CExoString(), "fnt_d16x16", vTextColor,
                CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
#endif
            cIcon = "inone";
        }
    }
    else
    {
        m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
        m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
        m_cText.m_cParams.SetText(g_pAppManager->GetClientExoApp()->GetGUIString(
            CClientExoApp::GUI_STRREF_NONE));
#ifndef _XBOX
        m_cCountText.m_cParams = CSWGuiTextParams(
            CExoString(), "fnt_d16x16", CGuiInGame::COLOR_NEW_TEXT,
            CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
#else
        m_cCountText.m_cParams = CSWGuiTextParams(
            CExoString(), "fnt_d16x16", vTextColor,
            CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
#endif
        cIcon = "inone";
    }
    SetExtent(m_cExtent);
    CSWGuiBorderParams* pParams = &m_cCountBorder.m_cParams;
    pParams->m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
    pParams->SetFillImage(cIcon, FALSE);
}
#ifndef _XBOX
// PC 0x00716820 GOG 0x00716510
void CSWGuiInGameEquip::OnSelectSlot(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_pCreature->m_pArea->GetServerArea()->GetPlayerRestrictMode())
        {
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                ->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetCallback(NULL, 0, NULL);
            pMessage->SetMessage(STRREF_ENVIRO_SUIT_RESTRICTION);
            m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            return;
        }
        if (GetSlotLockedBySLOTID(m_nSelectedSlot))
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                ->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetCallback(NULL, 0, NULL);
            pMessage->SetMessage(STRREF_SLOT_LOCKED);
            m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            return;
        }
        if (m_nSelectedSlot == INVENTORY_SLOT_ARMOUR &&
            m_pCreature->GetServerCreature()->GetCombatState() == TRUE &&
            m_pCreature->GetServerCreature()->GetItemUseState() == 1)
        {
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                ->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetCallback(NULL, 0, NULL);
            int nStrRef = STRREF_ARMOUR_COMBAT_RESTRICTION;
            pMessage->SetMessage(nStrRef);
            CSWGuiManager* pManager = m_pManager;
            if (nStrRef == 0 && pManager == NULL)
                return;
            pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            return;
        }
        if (m_nSelectedSlot == INVENTORY_SLOT_LEFTHAND &&
            m_aoidEquippedItems[RIGHTHAND_ITEM_INDEX] != OBJECT_INVALID)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSItem* pItem = pServer->GetItemByGameObjectID(
                pServer->ClientToServerObjectId(
                    m_aoidEquippedItems[RIGHTHAND_ITEM_INDEX]));
            if (pItem && pItem->GetBaseItem()->m_nWeaponSize ==
                             CSWBaseItem::WEAPON_SIZE_TWO_HANDED)
            {
                CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                    ->GetInGameGui()->m_pMessageBox;
                pMessage->SetAllowCancel(FALSE);
                pMessage->SetCallback(NULL, 0, NULL);
                pMessage->SetMessage(STRREF_TWO_HANDED_RESTRICTION);
                m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
                return;
            }
        }
        if (m_lbItems.m_lItems.num == 1)
        {
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()
                ->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetCallback(NULL, 0, NULL);
            pMessage->SetMessage(STRREF_NO_EQUIPPABLE_ITEMS);
            m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            return;
        }
        m_pDescribedControl = pControl;
        ShowDescription(TRUE);
        SetActiveControl(&m_lbItems, FALSE);
        if (m_aoidEquippedItems[(int)pControl->GetUserData()] != OBJECT_INVALID)
        {
            m_lbItems.SetSelectedControl(1, FALSE);
        }
        m_bDescriptionShown = 1;
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
            CClientExoApp::TUTORIAL_PRESS_A_ON_EQUIP_SCREEN, OBJECT_INVALID, OBJECT_INVALID, 0);
        m_lbItems.SetEnabled(TRUE);
    }
}
#endif
// PC 0x007151E0 GOG 0x00714ED0
int CSWGuiInGameItemEntry::GetNumItems()
{
    int nItems = 1;
    CExoString sNumItems(m_cText.m_cParams.m_sText);

    if (!sNumItems.IsEmpty())
    {
        nItems = sNumItems.AsINT();
    }

    return nItems;
}
#ifndef _XBOX
// PC 0x00716A80 GOG 0x00716770
void CSWGuiInGameEquip::OnEnterSlot(CSWGuiControl* pControl)
{

    if (m_pCreature != NULL)
    {
        int nSlotIndex = pControl->m_nIndex;
        BOOL bChanged = FALSE;
        m_nSelectedSlot = SLOT_INFO[nSlotIndex].nSlot;
        if (m_nSelectedSlot != -1)
        {
            CSWSCreature* pCreature = m_pCreature->GetServerCreature();
            CItemRepository* pRepository = pCreature->GetItemRepository(TRUE);
            CExoArrayList<CSWGuiControl*> lItems;
            CSWGuiInGameItemEntry* pEntry = AddItemEntryToList(0);
            pEntry->SetItem(OBJECT_INVALID, FALSE, FALSE);
            pEntry->SetCanUse(CSWGuiInGameItemEntry::CAN_USE);
            pEntry->m_nClickSound = CSWGuiControl::GUISOUND_NONE;
            lItems.Add(pEntry);
            int nEntry = 1;
            if (m_aoidEquippedItems[nSlotIndex] != OBJECT_INVALID)
            {
                pEntry = AddItemEntryToList(nEntry);
                if (pEntry->GetItem() != m_aoidEquippedItems[nSlotIndex] || !pEntry->IsEquipped() ||
                    pEntry->GetCanUse() != CSWGuiInGameItemEntry::CAN_USE_EQUIPPED)
                {
                    bChanged = TRUE;
                }
                pEntry->SetItem(m_aoidEquippedItems[nSlotIndex], TRUE, FALSE);
                pEntry->SetCanUse(CSWGuiInGameItemEntry::CAN_USE_EQUIPPED);
                pEntry->m_nClickSound = CSWGuiControl::GUISOUND_NONE;
                lItems.Add(pEntry);
                nEntry++;
            }
            BOOL bShowItems = TRUE;
            if (m_nSelectedSlot == INVENTORY_SLOT_LEFTHAND &&
                m_aoidEquippedItems[RIGHTHAND_ITEM_INDEX] != OBJECT_INVALID)
            {
                CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                CSWSItem* pItem = pServer->GetItemByGameObjectID(
                    pServer->ClientToServerObjectId(m_aoidEquippedItems[RIGHTHAND_ITEM_INDEX]));
                if (pItem != NULL)
                {
                    bShowItems = pItem->GetBaseItem()->GetWeaponSize() !=
                                 CSWBaseItem::WEAPON_SIZE_TWO_HANDED;
                }
            }
            int nSelectedSlotSaved = m_nSelectedSlot;
            if (m_nSelectedSlot == INVENTORY_SLOT_LEFTHAND2)
            {
                m_nSelectedSlot = INVENTORY_SLOT_LEFTHAND2 | INVENTORY_SLOT_LEFTHAND;
            }
            if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND2)
            {
                m_nSelectedSlot = INVENTORY_SLOT_RIGHTHAND2 | INVENTORY_SLOT_RIGHTHAND;
            }
            if (bShowItems)
            {
                for (unsigned long nItem = 0;
                     nItem < (unsigned long)pRepository->GetNumItems(); nItem++)
                {
                    CSWSItem* pItem = pRepository->ItemListGetItem(nItem);
                    if (pItem == NULL)
                        continue;
                    int nSelectedSlot = m_nSelectedSlot;
                    if (!(nSelectedSlot & pItem->GetBaseItem()->GetEquipableSlots()))
                        continue;
                    unsigned char nDroidOrHuman = pItem->GetBaseItem()->m_nDroidOrHuman;
                    if (nDroidOrHuman != CSWBaseItem::DROID_OR_HUMAN_ANY)
                    switch (nDroidOrHuman)
                    {
                    case CSWBaseItem::DROID_OR_HUMAN_HUMAN:
                    {
                        unsigned short nRace = pCreature->GetStats()->m_nRace;
                        if (nRace != CSWRace::CRACE_HUMAN)
                            continue;
                        break;
                    }
                    case CSWBaseItem::DROID_OR_HUMAN_DROID:
                    {
                        unsigned short nRace = pCreature->GetStats()->m_nRace;
                        if (nRace == CSWRace::CRACE_DROID)
                            break;
                        continue;
                    }
                    }
                    unsigned char nCanUse = CSWGuiInGameItemEntry::CAN_USE;
                    unsigned long nSlot = m_nSelectedSlot;
                    if (!pCreature->CanEquipItem(pItem, &nSlot, FALSE, FALSE, FALSE))
                    {
                        nCanUse = CSWGuiInGameItemEntry::CANNOT_USE;
                    }
                    BOOL bProficient = TRUE;
                    CClientOptions* pOptions =
                        g_pAppManager->GetClientExoApp()->GetClientOptions();
                    if (pOptions != NULL && pOptions->m_bHideUnequippable)
                    {
                        if (!pCreature->CheckProficiencies(pItem, m_nSelectedSlot))
                            bProficient = FALSE;
                        nSlot = m_nSelectedSlot;
                        if (!pCreature->CanEquipItem(pItem, &nSlot, FALSE, FALSE, FALSE) ||
                            !bProficient)
                            continue;
                    }
                    CSWCItem* pClientItem = pItem->GetClientItem();
                    if (pClientItem == NULL)
                        continue;
                    if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND ||
                        m_nSelectedSlot == INVENTORY_SLOT_LEFTHAND)
                    {
                        CSWCItem* pRight;
                        CSWCItem* pLeft;
                        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND)
                        {
                            pRight = pClientItem;
                            pLeft = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                m_pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
                        }
                        else
                        {
                            pRight = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                m_pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
                            pLeft = pClientItem;
                        }
                        if (pRight != NULL && pLeft != NULL &&
                            (pRight != pClientItem || pItem->GetBaseItem()->GetWeaponSize() !=
                                                       CSWBaseItem::WEAPON_SIZE_TWO_HANDED))
                        {
                            int nWield = pRight->GetBaseItem()->GetWeaponWield();
                            int nLeftW = pLeft->GetBaseItem()->GetWeaponWield();
                            if (nWield != nLeftW ||
                                (nWield != CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2 &&
                                 nWield != CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4))
                            {
                                nCanUse = CSWGuiInGameItemEntry::CANNOT_USE_WITH_OTHER_HAND;
                            }
                        }
                    }
                    if ((m_nSelectedSlot & INVENTORY_SLOT_RIGHTHAND2) ||
                        (m_nSelectedSlot & INVENTORY_SLOT_LEFTHAND2))
                    {
                        CSWCItem* pRight;
                        CSWCItem* pLeft;
                        if (m_nSelectedSlot & INVENTORY_SLOT_RIGHTHAND2)
                        {
                            pRight = pClientItem;
                            pLeft = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                m_pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND2));
                        }
                        else
                        {
                            pRight = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                m_pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND2));
                            pLeft = pClientItem;
                        }
                        if (pRight != NULL && pLeft != NULL &&
                            (pRight != pClientItem || pItem->GetBaseItem()->GetWeaponSize() !=
                                                       CSWBaseItem::WEAPON_SIZE_TWO_HANDED))
                        {
                            int nWield = pRight->GetBaseItem()->GetWeaponWield();
                            int nLeftW = pLeft->GetBaseItem()->GetWeaponWield();
                            if (nWield != nLeftW ||
                                (nWield != CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2 &&
                                 nWield != CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4))
                            {
                                nCanUse = CSWGuiInGameItemEntry::CANNOT_USE_WITH_OTHER_HAND;
                            }
                        }
                    }
                    pEntry = AddItemEntryToList(nEntry);
                    if (pEntry->GetItem() != pClientItem->GetId() || pEntry->IsEquipped() ||
                        pEntry->GetCanUse() != nCanUse)
                    {
                        bChanged = TRUE;
                    }
                    pEntry->SetItem(pClientItem->GetId(), FALSE, FALSE);
                    pEntry->SetCanUse(nCanUse);
                    pEntry->m_nClickSound = CSWGuiControl::GUISOUND_NONE;
                    lItems.Add(pEntry);
                    nEntry++;
                }
            }
            m_nSelectedSlot = nSelectedSlotSaved;
            if (bChanged || lItems.num != m_lbItems.m_lItems.num)
            {
                m_lbItems.AddControls(lItems, FALSE, TRUE, FALSE);
                m_lbItems.m_cScrollBar.SetCurValue(0);
            }
            unsigned long nStrRef;
            unsigned short nRace = m_pCreature->GetStats()->m_nRace;
            if (nRace == CSWRace::CRACE_DROID)
                nStrRef = SLOT_INFO[nSlotIndex].nDescriptionStrRef;
            else
                nStrRef = SLOT_INFO[nSlotIndex].nNameStrRef;
            m_lblSlotname.m_cText.m_cParams.SetText(
                g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
        }
        else
        {
            m_lbItems.ClearItems();
            CExoString sEmpty("");
            m_lblSlotname.m_cText.m_cParams.SetText(sEmpty);
        }
    }
}
#endif
// PC 0x00715230 GOG 0x00714F20 Xbox 0x000FC5B0
void CSWGuiInGameItemEntry::UpdateItem()
{
#ifdef _XBOX
    SetItem(m_oidItem, m_bEquipped, m_bUnavailable, CGuiInGame::COLOR_BLUE,
            CGuiInGame::COLOR_BLUE, CGuiInGame::COLOR_YELLOW);
#else
    SetItem(m_oidItem, m_bEquipped, m_bUnavailable);
#endif
}

// PC 0x00715260 GOG 0x00714F50
#ifndef _XBOX
void CSWGuiInGameItemEntry::SetCanUse(unsigned char nCanUse)
#else
// Xbox 0x000FC5F0
void CSWGuiInGameItemEntry::SetCanUse(unsigned char nCanUse, const Vector& vBorderColor,
                                      const Vector& vHilightColor)
#endif
{
    switch (nCanUse)
    {
    case CAN_USE:
    case CAN_USE_EQUIPPED:
#ifndef _XBOX
        m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        m_cIconBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        m_cIconHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
#else
        m_cBorder.m_cParams.m_vColor = vBorderColor;
        m_cIconBorder.m_cParams.m_vColor = vBorderColor;
        m_cHilite.m_cParams.m_vColor = vHilightColor;
        m_cIconHilite.m_cParams.m_vColor = vHilightColor;
#endif
        break;
    case CANNOT_USE:
    case CANNOT_USE_WITH_OTHER_HAND:
        m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_RED;
        m_cIconBorder.m_cParams.m_vColor = CGuiInGame::COLOR_RED;
        m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_RED;
        m_cIconHilite.m_cParams.m_vColor = CGuiInGame::COLOR_RED;
        break;
    }

    m_cHilite.m_cParams.SetPulsingAlpha(m_bPulsing, TRUE, FALSE);
    m_cIconHilite.m_cParams.SetPulsingAlpha(m_bPulsing, FALSE, TRUE);
    m_nCanUse = nCanUse;
}
// PC 0x007153D0 GOG 0x007150C0 Xbox 0x000FC740
void CSWGuiContainer::GiveItem(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent != GUIEVENT_MOUSE_ENTER)
        {
            m_pManager->PlayGuiSound(pControl->m_nClickSound);
        }

#ifdef _XBOX
        int nItems = static_cast<CSWGuiInGameItemEntry*>(pControl)->GetNumItems();
#else
        int nItems = 1;
        if (g_bShiftActionState)
        {
            nItems =
                static_cast<CSWGuiInGameItemEntry*>(pControl)->GetNumItems();
        }
#endif

        OBJECT_ID oidContainer = m_oidContainer;
        OBJECT_ID oidItem =
            static_cast<CSWGuiInGameItemEntry*>(pControl)->m_oidItem;
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        pClient->GetSWParty()->GetPlayerCharacter()->PerformGiveItem(
            oidItem, oidContainer, nItems);
        m_nGiveModeFlags |= GIVE_MODE_SETUP | GIVE_MODE_CLEAR;
    }
}
#ifndef _XBOX
void CSWGuiInGameEquip::UpdateInventory()  // PC 0x00717070 GOG 0x00716D60
{

    CSWSItem* pItem = NULL;
    CSWCItem* pClientItem = NULL;
    CResRef resIcon;
    BOOL bDoubleWeapon = FALSE;
    BOOL bUnarmed = FALSE;
    Vector vColor = CGuiInGame::COLOR_NEW_TEXT;
    OBJECT_ID oidItem;

    m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(
        GetIcon(LEFTHAND_ITEM_INDEX), FALSE);
    m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
    m_aSlotLabels[LEFTHAND2_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(
        GetIcon(LEFTHAND2_ITEM_INDEX), FALSE);
    m_aSlotLabels[LEFTHAND2_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
    m_lblAtkl2.m_cText.m_cParams.SetText("");
    m_lblAtkl2.m_cText.m_cParams.SetColor(vColor);
    m_lblTohitl2.m_cText.m_cParams.SetText("");
    m_lblTohitl2.m_cText.m_cParams.SetColor(vColor);

    for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
    {
        BOOL bChanged = FALSE;
        if (m_pCreature != NULL)
        {
            oidItem = m_pCreature->GetEquippedItemID(SLOT_INFO[nSlot].nSlot);
            pClientItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
            if (pClientItem != NULL)
                pItem = pClientItem->GetServerItem();
        }

        if (pClientItem != NULL && pItem != NULL)
        {
            m_aoidEquippedItems[nSlot] = oidItem;
            resIcon = pItem->GetIcon();
            BOOL bDouble = FALSE;
            if (pItem->GetBaseItem()->GetWeaponWield() == CSWBaseItem::WIELD_DOUBLE_WEAPON)
                bDouble = TRUE;
            CSWGuiLabel* pDamage = NULL;
            CSWGuiLabel* pToHit = NULL;
            BOOL bOffHand = FALSE;
            BOOL bSecondSet = FALSE;
            switch (nSlot)
            {
            case LEFTHAND2_ITEM_INDEX:
                pDamage = &m_lblAtkl2;
                pToHit = &m_lblTohitl2;
                bOffHand = TRUE;
                bSecondSet = TRUE;
            case RIGHTHAND2_ITEM_INDEX:
                if (bDouble && !bDoubleWeapon)
                {
                    pDamage = &m_lblAtkl2;
                    pToHit = &m_lblTohitl2;
                    bOffHand = TRUE;
                    nSlot--;
                    bDoubleWeapon = TRUE;
                    bSecondSet = TRUE;
                }
                if (pDamage == NULL)
                {
                    pDamage = &m_lblAtkr2;
                    pToHit = &m_lblTohitr2;
                    bOffHand = FALSE;
                    bSecondSet = TRUE;
                }
            case LEFTHAND_ITEM_INDEX:
                if (!bSecondSet)
                {
                    pDamage = &m_lblAtkl;
                    pToHit = &m_lblTohitl;
                    bOffHand = TRUE;
                }
            case RIGHTHAND_ITEM_INDEX:
                if (bDouble && !bDoubleWeapon && !bSecondSet)
                {
                    pDamage = &m_lblAtkl;
                    pToHit = &m_lblTohitl;
                    bOffHand = TRUE;
                    nSlot--;
                    bDoubleWeapon = TRUE;
                }
                if (pDamage == NULL)
                {
                    pDamage = &m_lblAtkr;
                    pToHit = &m_lblTohitr;
                    bOffHand = FALSE;
                }
                {
                    CSWSCreature* pCreature = m_pCreature->GetServerCreature();
                    CExoString sDamage;
                    CExoString sToHit;
                    int nMinimum = 0;
                    int nMaximum = 0;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, pItem, nMinimum, nMaximum, bOffHand, TRUE);
                    if (nMinimum)
                        sDamage.Format("%d-%d", nMinimum, nMaximum);
                    int nBaseMinimum = 0;
                    int nBaseMaximum = 0;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, pItem, nBaseMinimum, nBaseMaximum, bOffHand, FALSE);
                    if (nSlot == RIGHTHAND_ITEM_INDEX)
                    {
                        if (pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED ||
                            pItem->GetBaseItem()->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
                        {
                            m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
                            m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                        }
                    }
                    else if (nSlot == RIGHTHAND2_ITEM_INDEX)
                    {
                        if (pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED ||
                            pItem->GetBaseItem()->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
                        {
                            m_aSlotLabels[LEFTHAND2_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
                            m_aSlotLabels[LEFTHAND2_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                        }
                    }
                    pDamage->m_cText.m_cParams.SetText(sDamage);
                    pDamage->m_cText.m_cParams.SetColor(vColor);
                    int nAttackBonus;
                    if (pItem->GetBaseItem()->m_nRangedWeapon > 0)
                        nAttackBonus = pCreature->GetStats()->GetRangedAttackBonus(bOffHand, TRUE, FALSE);
                    else
                        nAttackBonus = pCreature->GetStats()->GetMeleeAttackBonus(bOffHand, TRUE, FALSE, bDouble);
                    if (nAttackBonus > 0)
                        sToHit.Format("+%d", nAttackBonus);
                    else
                        sToHit.Format("%d", nAttackBonus);
                    pToHit->m_cText.m_cParams.SetText(sToHit);
                    pToHit->m_cText.m_cParams.SetColor(vColor);
                }
                break;
            }
            if (!bDouble || nSlot == RIGHTHAND_ITEM_INDEX)
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
            if (!bDouble || nSlot == RIGHTHAND2_ITEM_INDEX)
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
            bChanged = TRUE;
        }
        else
        {
            CSWGuiLabel* pDamage = NULL;
            CSWGuiLabel* pToHit = NULL;
            switch (nSlot)
            {
            case RIGHTHAND2_ITEM_INDEX:
                pDamage = &m_lblAtkr2;
                pToHit = &m_lblTohitr2;
            case RIGHTHAND_ITEM_INDEX:
            {
                bUnarmed = TRUE;
                bChanged = TRUE;
                if (pDamage == NULL)
                {
                    pDamage = &m_lblAtkr;
                    pToHit = &m_lblTohitr;
                }
                CSWSCreature* pCreature = m_pCreature->GetServerCreature();
                if (pCreature != NULL)
                {
                    int nMinimum = 0;
                    int nMaximum = 0;
                    CExoString sDamage;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, NULL, nMinimum, nMaximum, FALSE, TRUE);
                    if (nMinimum)
                        sDamage.Format("%d-%d", nMinimum, nMaximum);
                    pDamage->m_cText.m_cParams.SetText(sDamage);
                    CExoString sToHit;
                    int nAttackBonus = pCreature->GetStats()->GetMeleeAttackBonus(FALSE, TRUE, FALSE, FALSE);
                    if (nAttackBonus > 0)
                        sToHit.Format("+%d", nAttackBonus);
                    else
                        sToHit.Format("%d", nAttackBonus);
                    pToHit->m_cText.m_cParams.SetText(sToHit);
                }
                break;
            }
            }
            if (m_aoidEquippedItems[nSlot] != OBJECT_INVALID || (!bDoubleWeapon && !bUnarmed))
            {
                m_aoidEquippedItems[nSlot] = OBJECT_INVALID;
                switch (nSlot)
                {
                case LEFTHAND_ITEM_INDEX:
                    m_lblAtkl.m_cText.m_cParams.SetText("");
                    m_lblAtkl.m_cText.m_cParams.SetColor(vColor);
                    m_lblTohitl.m_cText.m_cParams.SetText("");
                    m_lblTohitl.m_cText.m_cParams.SetColor(vColor);
                    break;
                case RIGHTHAND_ITEM_INDEX:
                    m_lblAtkr.m_cText.m_cParams.SetText("");
                    m_lblAtkr.m_cText.m_cParams.SetColor(vColor);
                    m_lblTohitr.m_cText.m_cParams.SetText("");
                    m_lblTohitr.m_cText.m_cParams.SetColor(vColor);
                    break;
                case LEFTHAND2_ITEM_INDEX:
                    m_lblAtkl2.m_cText.m_cParams.SetText("");
                    m_lblAtkl2.m_cText.m_cParams.SetColor(vColor);
                    m_lblTohitl2.m_cText.m_cParams.SetText("");
                    m_lblTohitl2.m_cText.m_cParams.SetColor(vColor);
                    break;
                case RIGHTHAND2_ITEM_INDEX:
                    m_lblAtkr2.m_cText.m_cParams.SetText("");
                    m_lblAtkr2.m_cText.m_cParams.SetColor(vColor);
                    m_lblTohitr2.m_cText.m_cParams.SetText("");
                    m_lblTohitr2.m_cText.m_cParams.SetColor(vColor);
                    break;
                }
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(GetIcon(nSlot), FALSE);
                bChanged = TRUE;
            }
        }
        if (bChanged && m_pActiveControl == &m_aSlotButtons[nSlot])
            OnEnterSlot(m_pActiveControl);
    }

    if (m_bCanChangeCharacter)
    {
        CExoString sDefense(m_pCreature->GetStats()->GetArmorClass(1));
        m_lblDef.m_cText.m_cParams.SetText(sDefense);
    }
    else
    {
        CExoString sDefense(m_pCreature->GetStats()->GetArmorClass(1));
        m_lblDef.m_cText.m_cParams.SetText(sDefense);
    }

    CExoString sVitality;
    CSWSCreature* pMaxCreature = m_pCreature->GetServerCreature();
    CSWSCreature* pCurrentCreature = m_pCreature->GetServerCreature();
    sVitality.Format("%d/%d", pCurrentCreature->GetCurrentHitPoints(),
                     pMaxCreature->GetMaxHitPoints());

    if (m_nPendingSlot)
    {
        OBJECT_ID oidPending = m_oidPendingItem;
        BOOL bPending = oidPending != m_pCreature->GetEquippedItemID(m_nPendingSlot);
        if (bPending)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSItem* pPending = pServer->GetItemByGameObjectID(pServer->ClientToServerObjectId(oidPending));
            pServer = g_pAppManager->GetServerExoApp();
            CSWSItem* pEquipped = pServer->GetItemByGameObjectID(pServer->ClientToServerObjectId(
                m_pCreature->GetEquippedItemID(m_nPendingSlot)));
            if (pEquipped != NULL)
            {
                if (pPending != NULL)
                    bPending = !pEquipped->CompareItem(pPending);
                else
                    bPending = FALSE;
            }
            else if (pPending == NULL)
                bPending = FALSE;
        }
        if (bPending)
        {
            CExoString sPending("--");
            switch (m_nPendingSlot)
            {
            case INVENTORY_SLOT_HEAD:
            case INVENTORY_SLOT_HANDS:
            case INVENTORY_SLOT_RIGHTRING:
            case INVENTORY_SLOT_NECK:
            case INVENTORY_SLOT_BELT:
            case INVENTORY_SLOT_ARMS:
                m_lblAtkr.m_cText.m_cParams.SetText(sPending);
                m_lblTohitr.m_cText.m_cParams.SetText(sPending);
                if (m_lblAtkl.m_cText.m_cParams.m_sText != "")
                {
                    m_lblAtkl.m_cText.m_cParams.SetText(sPending);
                    m_lblTohitl.m_cText.m_cParams.SetText(sPending);
                }
                break;
            }
        }
        else
            m_nPendingSlot = 0;
    }
}
#endif
// PC 0x00715440 GOG 0x00715130
void CSWGuiContainer::OnPanelAdded()
{
#ifndef _XBOX
    CSWGuiExtent cPanel = m_cExtent;
    CSWGuiExtent cButton = m_btnOk.m_cExtent;

    g_pGuiMan->StoreCurrentMousePosition();
    g_pGuiMan->MoveMouseToPosition(
        cButton.m_nLeft + cPanel.m_nLeft + cButton.m_nWidth / 2,
        cPanel.m_nTop + cButton.m_nTop + cButton.m_nHeight / 2);
#endif
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}
// PC 0x007154C0 GOG 0x007151B0
void CSWGuiContainer::OnPanelRemoved()
{
#ifndef _XBOX
    g_pGuiMan->RestoreOldMousePosition();
#endif
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x007154E0 GOG 0x007151D0 Xbox 0x000FC7E0
void CSWGuiStoreItemEntry::SetExtent(const CSWGuiExtent& cExtent)
{
    if (cExtent.m_nWidth > SWGUI_ITEM_ICON_SIZE)
    {
        m_cExtent = cExtent;
        CSWGuiExtent cItemExtent(m_cExtent.m_nLeft, m_cExtent.m_nTop,
                                SWGUI_ITEM_ICON_SIZE, SWGUI_ITEM_ICON_SIZE);
        m_cIconBorder.SetExtent(cItemExtent);
        m_cIconHilite.SetExtent(cItemExtent);
        m_cCountBorder.SetExtent(cItemExtent);

        CSWGuiExtent cQuantityExtent(cItemExtent);
        if (m_cCountText.m_cParams.m_sText.GetLength() > SWGUI_ITEM_COUNT_SHORT_DIGITS)
        {
            cQuantityExtent.m_nWidth = SWGUI_ITEM_COUNT_LONG_WIDTH;
        }
        else
        {
            cQuantityExtent.m_nWidth = SWGUI_ITEM_COUNT_SHORT_WIDTH;
        }
        cQuantityExtent.m_nHeight = SWGUI_ITEM_COUNT_HEIGHT;
        cQuantityExtent.m_nLeft += SWGUI_ITEM_ICON_SIZE - cQuantityExtent.m_nWidth;
        cQuantityExtent.m_nTop += SWGUI_ITEM_ICON_SIZE - SWGUI_ITEM_COUNT_HEIGHT;
        m_cCountText.SetExtent(cQuantityExtent);

        cItemExtent.m_nLeft += SWGUI_ITEM_ICON_SIZE;
        cItemExtent.m_nWidth = m_cExtent.m_nWidth - SWGUI_ITEM_ICON_SIZE;
        m_cBorder.SetExtent(cItemExtent);
        m_cHilite.SetExtent(cItemExtent);
        m_cText.SetExtent(CSWGuiExtent::Intersection(
            m_cBorder.GetInnerExtent(), m_cHilite.GetInnerExtent()));
    }
}
#ifndef _XBOX
// PC 0x00719980 GOG 0x00719670
void CSWGuiInGameEquip::OnPanelRemoved()
{
    int i;

    if (m_bCanChangeCharacter)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetTopMenuOverrideCharacter(CHARACTER_PLAYER);
    }
    if (m_bDescriptionShown)
    {
        CloseDescription();
    }
    m_lbItems.ClearItems();
    for (i = 0; i < m_lItemEntries.num; i++)
    {
        if (m_lItemEntries[i] != NULL)
        {
            delete m_lItemEntries[i];
        }
        m_lItemEntries[i] = NULL;
    }
    m_lItemEntries.RemoveAll();
    m_nPendingSlot = 0;
    m_oidPendingItem = OBJECT_INVALID;
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
#endif
// PC 0x00715660 GOG 0x00715350 Xbox 0x000FC960
void CSWGuiStoreItemEntry::Initialize(CSWGuiText& cText, CSWGuiBorder& cBorder,
                                    CSWGuiBorder& cHilite, int nWidth)
{
    m_cText.m_cParams = cText.m_cParams;
    CSWGuiBorderParams* pParams = &CSWGuiButton::m_cBorder.m_cParams;
    *pParams = cBorder.m_cParams;
    pParams->m_vColor = CGuiInGame::COLOR_DARK_GOLD;
    pParams = &CSWGuiButton::m_cHilite.m_cParams;
    *pParams = cHilite.m_cParams;
    pParams->m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    pParams->SetPulsingAlpha(TRUE, TRUE, FALSE);
    pParams = &m_cIconBorder.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("UIBIT_EQP_ITM1"); CResRef cEdge(""); CResRef cCorner(""); *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "UIBIT_EQP_ITM1", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        pParams->m_vColor = CGuiInGame::COLOR_DARK_GOLD;
    }
    pParams = &m_cIconHilite.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("UIBIT_EQP_ITM1"); CResRef cEdge(""); CResRef cCorner(""); *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "UIBIT_EQP_ITM1", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        pParams->m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        pParams->SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    {
        CSWGuiExtent cExtent;
        cExtent.m_nLeft = 0;
        cExtent.m_nTop = 0;
        cExtent.m_nWidth = nWidth;
        cExtent.m_nHeight = SWGUI_ITEM_ICON_SIZE;
        SetExtent(cExtent);
    }
}
#ifndef _XBOX
// PC 0x00719A40 GOG 0x00719730
void CSWGuiInGameEquip::OnOKPressed(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected && m_bDescriptionShown)
    {
        m_oidDescribed = 0;
        m_oidCompared = 0;
        if (m_pDescribedCopy != NULL)
        {
            delete m_pDescribedCopy;
            m_pDescribedCopy = NULL;
        }
        if (m_pComparedCopy != NULL)
        {
            delete m_pComparedCopy;
            m_pComparedCopy = NULL;
        }
        CloseDescription();
    }
}

// Dead code: not in the PC executable
void CSWGuiInGameEquip::SetActiveSlot(int nSlot)
{
    if (nSlot > 0 && nSlot < NUM_EQUIPMENT_SLOTS)
    {
        SetActiveControl(&m_aSlotButtons[nSlot], FALSE);
    }
}
#endif
// PC 0x00715870 GOG 0x00715560 Xbox 0x000FCB70
void CSWGuiStoreItemEntry::SetColors(Vector vBorderColor, Vector vTextColor,
                                     Vector vHiliteColor, Vector vUnused)
{
    m_cBorder.m_cParams.m_vColor = vBorderColor;
    m_cIconBorder.m_cParams.m_vColor = vBorderColor;
    m_cText.m_cParams.SetDefaultColor(vTextColor);
    m_cCountText.m_cParams.SetDefaultColor(vTextColor);
    m_cCountText.m_cParams.SetColor(vTextColor);
    m_cHilite.m_cParams.m_vColor = vHiliteColor;
    m_cIconHilite.m_cParams.m_vColor = vHiliteColor;
}
void CSWGuiStoreItemEntry::SetItem(OBJECT_ID oidItem, BOOL bUpdate, int nCharacter)  // PC 0x00715900 GOG 0x007155F0 Xbox 0x000FCC00
{
    CResRef cIcon;
    CExoString sName;
    CExoString sCount;

    CExoString sCost;
    CExoString sPrice;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSItem* pItem = pServer->GetItemByGameObjectID(oidItem);
    m_nCharacter = nCharacter;
    m_oidItem = oidItem;
    if (oidItem != OBJECT_INVALID)
    {
        pItem = pServer->GetItemByGameObjectID(oidItem);
        if (pItem != NULL)
        {
            cIcon = pItem->GetIcon();
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
            pItem->m_sLocalizedName.GetString(pClient->GetClientLanguage(), &sName, 0);
            if (sName.Find('<') != -1 || sName.Find('{') != -1)
            {
                g_pSWTlkTable->ParseStr(
                    sName,
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
                    0, 1);
            }
            if (m_nCharacter != CHARACTER_NONE)
                sName = sName + " (" +
                    g_pAppManager->GetClientExoApp()->GetGUIString(
                        CSWGuiInGameItemEntry::STRREF_EQUIPPED) + ")";
            m_cText.m_cParams.SetText(sName);
            int nCount = pItem->m_nStackSize;
            if (nCount > 1)
            {
                if (nCount >= 100)
                {
                    m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM3", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM3", FALSE);
                }
                else
                {
                    m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM2", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM2", FALSE);
                }
                sCount.Format("%d", nCount);
            }
            else
            {
                m_cIconBorder.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
                m_cIconHilite.m_cParams.SetFillImage("UIBIT_EQP_ITM1", FALSE);
            }
            m_cCountText.m_cParams = CSWGuiTextParams(
                sCount, "fnt_d16x16", m_cText.m_cParams.m_vColor,
                CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
        }
        else
        {
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
            m_cText.m_cParams.SetText(pClient->GetGUIString(
                CClientExoApp::GUI_STRREF_NONE));
            cIcon = "inone";
        }
    }
    else
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        m_cText.m_cParams.SetText(pClient->GetGUIString(
            CClientExoApp::GUI_STRREF_NONE));
        cIcon = "inone";
    }
    CSWGuiBorderParams* pParams = &m_cCountBorder.m_cParams;
    pParams->m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
    pParams->SetFillImage(cIcon, FALSE);
}
#ifndef _XBOX
void CSWGuiInGameEquip::SetCharacter(CSWCCreature* pCreature)  // PC 0x00715DA0 GOG 0x00715A90
{
    if (pCreature != m_pCreature)
    {
        m_pCreature = pCreature;
        if (pCreature)
        {
            for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
            {
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(
                    GetIcon(nSlot), FALSE);
            }
        }
        UpdateSlotLocks();
    }
}
#endif
#ifndef _XBOX
#endif
// PC 0x00715E50 GOG 0x00715B40
void CSWGuiInGameEquip::OnPrevNPCClicked(CSWGuiControl* pControl)
{
    if (pControl != NULL && !pControl->m_bSelected)
    {
        return;
    }
    if (!m_bCanChangeCharacter)
    {
        return;
    }
    CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
    if (pPartyTable == NULL)
    {
        return;
    }
    CSWCCreature* pCreature = NULL;
    BOOL bFound = FALSE;
    for (int i = 0; i < CSWPartyTable::MAX_NPCS; i++)
    {
        if (--m_nCharacter == CHARACTER_PLAYER)
        {
            bFound = TRUE;
            break;
        }
        if (m_nCharacter == CHARACTER_UNSET)
        {
            m_nCharacter = CSWPartyTable::MAX_NPCS - 1;
        }
        if (pPartyTable->GetIsNPCAvailable(m_nCharacter))
        {
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
            pCreature = pClient->GetCreatureByGameObjectID(pClient->ServerToClientObjectId(
                pPartyTable->GetNPCObject(m_nCharacter, FALSE, TRUE)));
            if (pCreature != NULL)
            {
                bFound = TRUE;
                break;
            }
        }
    }
    if (!bFound)
    {
        return;
    }
    if (m_nCharacter == CHARACTER_PLAYER)
    {
        SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter());
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetTopMenuOverrideCharacter(CHARACTER_PLAYER);
    }
    else
    {
        SetCharacter(pCreature);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetTopMenuOverrideCharacter(m_nCharacter);
    }
}
#ifndef _XBOX
#endif

#ifndef _XBOX
#endif
#ifndef _XBOX
// PC 0x00717D30 GOG 0x00717A20
void CSWGuiInGameEquip::OnItemSelected(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (!m_lbDesc.m_bVisible)
        {
            pControl->SetActive(FALSE);
            return;
        }

        CSWGuiInGameItemEntry* pEntry = (CSWGuiInGameItemEntry*)pControl;
        OBJECT_ID oidItem = pEntry->m_oidItem;
        OBJECT_ID oidEquipped = m_pCreature->GetEquippedItemID(m_nSelectedSlot);
        if (oidItem != OBJECT_INVALID)
        {
            OBJECT_ID oidServer = g_pAppManager->GetServerExoApp()
                ->ClientToServerObjectId(oidItem);
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()
                ->GetItemByGameObjectID(oidServer);
            if (pItem != NULL)
            {
                CExoString sDescription;
                sDescription = pItem->GetPropertyDescription();
                if (sDescription != "")
                {
                    SetDescription(sDescription);
                }
                else
                {
                    SetDescription(g_pAppManager->GetClientExoApp()->GetGUIString(
                        STRREF_NO_DESCRIPTION));
                }
            }
            else if (oidItem == m_oidDescribed && m_pDescribedCopy != NULL &&
                     m_pDescribedCopy->GetPropertyDescription() != "")
            {
                SetDescription(m_pDescribedCopy->GetPropertyDescription());
            }
            else
            {
                SetDescription(g_pAppManager->GetClientExoApp()->GetGUIString(
                    STRREF_NO_DESCRIPTION));
            }
        }
        else
        {
            SetDescription("");
        }

#ifndef _XBOX
        if (m_lbItems.m_bEnabled && m_pCreature != NULL &&
            m_pCreature->GetServerCreature() != NULL)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            unsigned char nCanUse = pEntry->m_nCanUse;
            if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND)
            {
                if (GetSlotLockedBySLOTID(INVENTORY_SLOT_LEFTHAND))
                {
                    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                    CSWSItem* pItem = pServer->GetItemByGameObjectID(
                        pServer->ClientToServerObjectId(oidItem));
                    if (pItem != NULL &&
                        pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED)
                    {
                        nCanUse = CSWGuiInGameItemEntry::CANNOT_USE_LEFT_HAND_LOCKED;
                    }
                }
            }
            else if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND2 &&
                     m_anSlotLocked[LEFTHAND2_ITEM_INDEX])
            {
                CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                CSWSItem* pItem = pServer->GetItemByGameObjectID(
                    pServer->ClientToServerObjectId(oidItem));
                if (pItem != NULL &&
                    pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED)
                {
                    nCanUse = CSWGuiInGameItemEntry::CANNOT_USE_LEFT_HAND_LOCKED;
                }
            }
            switch (nCanUse)
            {
            case CSWGuiInGameItemEntry::CAN_USE:
            case CSWGuiInGameItemEntry::CAN_USE_EQUIPPED:
                ShowCantEquipMessage(FALSE, -1);
                if (oidItem != oidEquipped)
                {
                    if (m_oidDescribed == 0)
                    {
                        m_oidDescribed = m_aoidEquippedItems[MapGlobalSlotToGuiSlot(m_nSelectedSlot)];
                        if (m_pDescribedCopy != NULL)
                        {
                            delete m_pDescribedCopy;
                        }
                        m_pDescribedCopy = CopyItem(m_oidDescribed);
                    }
                    if (oidItem != OBJECT_INVALID)
                    {
                        CSWSItem* pItem;
                        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND)
                        {
                            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                            pItem = pServer->GetItemByGameObjectID(
                                pServer->ClientToServerObjectId(oidItem));
                            if (pItem != NULL &&
                                pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED &&
                                m_aoidEquippedItems[LEFTHAND_ITEM_INDEX] != OBJECT_INVALID)
                            {
                                m_oidCompared = m_aoidEquippedItems[LEFTHAND_ITEM_INDEX];
                                if (m_pComparedCopy != NULL)
                                {
                                    delete m_pComparedCopy;
                                }
                                m_pComparedCopy = CopyItem(m_oidCompared);
                            }
                        }
                        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND2)
                        {
                            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                            pItem = pServer->GetItemByGameObjectID(
                                pServer->ClientToServerObjectId(oidItem));
                            if (pItem != NULL &&
                                pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED &&
                                m_aoidEquippedItems[LEFTHAND2_ITEM_INDEX] != OBJECT_INVALID)
                            {
                                m_oidCompared = m_aoidEquippedItems[LEFTHAND2_ITEM_INDEX];
                                if (m_pComparedCopy != NULL)
                                {
                                    delete m_pComparedCopy;
                                }
                                m_pComparedCopy = CopyItem(m_oidCompared);
                                m_pCreature->SetEquippedItemID(INVENTORY_SLOT_LEFTHAND2, OBJECT_INVALID);
                            }
                        }
                        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_SELECT);
                        CSWCItem* pClientItem = g_pAppManager->GetClientExoApp()
                            ->GetItemByGameObjectID(oidEquipped);
                        if (pClientItem != NULL)
                        {
                            pClientItem->PowerItem(FALSE, FALSE, FALSE, FALSE);
                        }
                        if (ItemExists(oidItem))
                        {
                            EquipItem(oidItem, m_nSelectedSlot, TRUE);
                        }
                        else if (oidItem == m_oidDescribed && m_pDescribedCopy != NULL)
                        {
                            EquipItem(m_pDescribedCopy, m_nSelectedSlot, TRUE);
                        }
                        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND && pItem != NULL &&
                            pItem->GetBaseItem()->m_nWeaponSize < CSWBaseItem::WEAPON_SIZE_TWO_HANDED &&
                            m_oidCompared != 0)
                        {
                            if (ItemExists(m_oidCompared))
                            {
                                EquipItem(m_oidCompared, INVENTORY_SLOT_LEFTHAND, FALSE);
                            }
                            else if (m_pComparedCopy != NULL)
                            {
                                EquipItem(m_pComparedCopy, INVENTORY_SLOT_LEFTHAND, FALSE);
                            }
                            m_oidCompared = 0;
                            if (m_pComparedCopy != NULL)
                            {
                                delete m_pComparedCopy;
                                m_pComparedCopy = NULL;
                            }
                        }
                        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND2 && pItem != NULL &&
                            pItem->GetBaseItem()->m_nWeaponSize < CSWBaseItem::WEAPON_SIZE_TWO_HANDED &&
                            m_oidCompared != 0)
                        {
                            if (ItemExists(m_oidCompared))
                            {
                                EquipItem(m_oidCompared, INVENTORY_SLOT_LEFTHAND2, FALSE);
                            }
                            else if (m_pComparedCopy != NULL)
                            {
                                EquipItem(m_pComparedCopy, INVENTORY_SLOT_LEFTHAND2, FALSE);
                            }
                            m_oidCompared = 0;
                            if (m_pComparedCopy != NULL)
                            {
                                delete m_pComparedCopy;
                                m_pComparedCopy = NULL;
                            }
                        }
                    }
                    else
                    {
                        BOOL bUnequip = TRUE;
                        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_DROP);
                        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND &&
                            m_aoidEquippedItems[LEFTHAND_ITEM_INDEX] != OBJECT_INVALID)
                        {
                            m_oidCompared = m_aoidEquippedItems[LEFTHAND_ITEM_INDEX];
                            if (m_pComparedCopy != NULL)
                            {
                                delete m_pComparedCopy;
                            }
                            m_pComparedCopy = CopyItem(m_oidCompared);
                            UnequipItem(m_aoidEquippedItems[LEFTHAND_ITEM_INDEX], TRUE);
                            bUnequip = FALSE;
                        }
                        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND2 &&
                            m_aoidEquippedItems[LEFTHAND2_ITEM_INDEX] != OBJECT_INVALID)
                        {
                            m_oidCompared = m_aoidEquippedItems[LEFTHAND2_ITEM_INDEX];
                            if (m_pComparedCopy != NULL)
                            {
                                delete m_pComparedCopy;
                            }
                            m_pComparedCopy = CopyItem(m_oidCompared);
                            UnequipItem(m_aoidEquippedItems[LEFTHAND2_ITEM_INDEX], TRUE);
                            bUnequip = FALSE;
                        }
                        UnequipItem(oidEquipped, bUnequip);
                    }
                    m_nPendingSlot = m_nSelectedSlot;
                    m_oidPendingItem = oidItem;
                }
                break;

            case CSWGuiInGameItemEntry::CANNOT_USE:
            case CSWGuiInGameItemEntry::CANNOT_USE_WITH_OTHER_HAND:
                ShowCantEquipMessage(TRUE, nCanUse == CSWGuiInGameItemEntry::CANNOT_USE
                    ? STRREF_ITEM_PREREQUISITES : STRREF_INCOMPATIBLE_WEAPON);
                break;

            case CSWGuiInGameItemEntry::CANNOT_USE_LEFT_HAND_LOCKED:
                ShowCantEquipMessage(TRUE, STRREF_LEFT_HAND_LOCKED);
                break;
            }
        }
#endif
    }
}
#endif
#ifndef _XBOX
#endif
#ifndef _XBOX
#endif
#ifndef _XBOX


// PC 0x00718450 GOG 0x00718140
void CSWGuiInGameEquip::CloseDescription()
{
    ShowDescription(FALSE);
    m_bDescriptionShown = 0;
    SetActiveControl(m_pDescribedControl, FALSE);
    OnEnterSlot(m_pActiveControl);

    m_lbItems.SetEnabled(FALSE);
}
#endif

#ifndef _XBOX

#endif
#ifndef _XBOX
// PC 0x00719AA0 GOG 0x00719790
void CSWGuiInGameEquip::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        case GUIEVENT_EXIT:
            if (m_bDescriptionShown)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                if (m_oidDescribed != 0)
                {
                    OBJECT_ID oidEquipped =
                        m_aoidEquippedItems[MapGlobalSlotToGuiSlot(m_nSelectedSlot)];
                    if (m_oidDescribed != oidEquipped)
                    {
                        if (m_oidDescribed != OBJECT_INVALID)
                        {
                            if (ItemExists(m_oidDescribed))
                            {
                                EquipItem(m_oidDescribed, m_nSelectedSlot, TRUE);
                            }
                            else if (m_pDescribedCopy != NULL)
                            {
                                EquipItem(m_pDescribedCopy, m_nSelectedSlot, TRUE);
                            }
                        }
                        else
                        {
                            UnequipItem(oidEquipped, TRUE);
                        }
                        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND &&
                            m_oidCompared != 0)
                        {
                            if (ItemExists(m_oidCompared))
                            {
                                EquipItem(m_oidCompared, INVENTORY_SLOT_LEFTHAND, FALSE);
                            }
                            else if (m_pComparedCopy != NULL)
                            {
                                EquipItem(m_pComparedCopy, INVENTORY_SLOT_LEFTHAND, FALSE);
                            }
                        }
                        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND2 &&
                            m_oidCompared != 0)
                        {
                            if (ItemExists(m_oidCompared))
                            {
                                EquipItem(m_oidCompared, INVENTORY_SLOT_LEFTHAND2, FALSE);
                            }
                            else if (m_pComparedCopy != NULL)
                            {
                                EquipItem(m_pComparedCopy, INVENTORY_SLOT_LEFTHAND2, FALSE);
                            }
                        }
                    }
                }
                m_oidDescribed = 0;
                if (m_pDescribedCopy != NULL)
                {
                    delete m_pDescribedCopy;
                    m_pDescribedCopy = NULL;
                }
                m_oidCompared = 0;
                if (m_pComparedCopy != NULL)
                {
                    delete m_pComparedCopy;
                    m_pComparedCopy = NULL;
                }
                CloseDescription();
            }
            else
            {
#ifdef _XBOX
                if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui())
#else
                if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui(FALSE))
#endif
                {
#ifdef _XBOX
                    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
                    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
                }
            }
            break;

        case GUIEVENT_START_BUTTON:
            if (!m_bDescriptionShown)
            {
#ifdef _XBOX
                if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui())
#else
                if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui(FALSE))
#endif
                {
#ifdef _XBOX
                    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
                    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
                }
            }
            break;

        case GUIEVENT_NEXT_CHARACTER:
            if (!m_bDescriptionShown)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                if (m_bCanChangeCharacter)
                {
                    OnNextNPCClicked(NULL);
                }
                else
                {
                    g_pAppManager->GetClientExoApp()
                        ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, 1);
                    SetCharacter(g_pAppManager->GetClientExoApp()->GetSWParty()
                                     ->GetPlayerCharacter());
                    for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
                    {
                        if (SLOT_INFO[nSlot].nSlot == m_nSelectedSlot)
                        {
                            SetActiveControl(&m_aSlotButtons[nSlot], FALSE);
                            break;
                        }
                    }
                    OnEnterSlot(m_pActiveControl);
                    UpdatePortraits(TRUE);
                }
            }
            break;


        case GUIEVENT_RIGHT_STICK_DOWN:
            if (m_bDescriptionShown)
            {
                m_lbDesc.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            }
            break;

        case GUIEVENT_RIGHT_STICK_UP:
            if (m_bDescriptionShown)
            {
                m_lbDesc.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            }
            break;

        case GUIEVENT_X_BUTTON:
            if (!m_bDescriptionShown && !m_bCanChangeCharacter)
            {
                if (m_pCreature != NULL)
                {
                    m_pCreature->ActionMenuSwitchWeapons(0xFFFFFFFF, NULL);
                }
                m_fSwapWeaponsDelay = 1.0f;
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#ifndef _XBOX
// PC 0x00719F10 GOG 0x00719C00
CSWGuiInGameItemEntry* CSWGuiInGameEquip::AddItemEntryToList(int nItem)
{
    CSWGuiInGameItemEntry* pItemEntry;
    if (nItem == m_lItemEntries.num)
    {
        pItemEntry = new CSWGuiInGameItemEntry;
        m_lItemEntries.Add(pItemEntry);
        CSWGuiButton* pProto = (CSWGuiButton*)m_lbItems.m_pProtoItem;
        pItemEntry->Initialize(pProto->m_cText, pProto->m_cBorder,
                               pProto->m_cHilite,
                               m_lbItems.m_cItemExtent.m_nWidth -
                                   2 * m_lbItems.m_nPadding,
                               TRUE);
        pItemEntry->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                            (CSWGuiHandler)&CSWGuiInGameEquip::OnItemSelected);
        pItemEntry->AddEvent(GUIEVENT_MOUSE_EXIT, this,
                            (CSWGuiHandler)&CSWGuiInGameEquip::OnItemExited);
        pItemEntry->AddEvent(GUIEVENT_A_BUTTON, this,
                            (CSWGuiHandler)&CSWGuiInGameEquip::OnOKPressed);
        pItemEntry->m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
        return pItemEntry;
    }

    pItemEntry = m_lItemEntries[nItem];
    pItemEntry->m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
    return pItemEntry;
}
#endif

#endif

#ifdef _XBOX

// Xbox 0x000FEF70
void CSWGuiInGameEquip::OnOKPressed(CSWGuiControl* pControl)
{
    CSWGuiInGameItemEntry* pEntry = (CSWGuiInGameItemEntry*)pControl;
    if (pEntry->m_bSelected)
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        OBJECT_ID oidItem = pEntry->GetItem();
        OBJECT_ID oidEquipped = m_pCreature->GetEquippedItemID(m_nSelectedSlot);
        unsigned char nCanUse = pEntry->GetCanUse();
        if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND)
        {
            if (m_anSlotLocked[LEFTHAND_ITEM_INDEX])
            {
                CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                CSWSItem* pItem = pServer->GetItemByGameObjectID(
                    pServer->ClientToServerObjectId(oidItem));
                if (pItem != NULL &&
                    pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED)
                {
                    nCanUse = CSWGuiInGameItemEntry::CANNOT_USE_LEFT_HAND_LOCKED;
                }
            }
        }
        else if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND2 &&
                 m_anSlotLocked[LEFTHAND2_ITEM_INDEX])
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSItem* pItem = pServer->GetItemByGameObjectID(
                pServer->ClientToServerObjectId(oidItem));
            if (pItem != NULL &&
                pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED)
            {
                nCanUse = CSWGuiInGameItemEntry::CANNOT_USE_LEFT_HAND_LOCKED;
            }
        }
        switch (nCanUse)
        {
        case CSWGuiInGameItemEntry::CAN_USE:
        case CSWGuiInGameItemEntry::CAN_USE_EQUIPPED:
            if (oidItem != oidEquipped)
            {
                if (oidItem != OBJECT_INVALID)
                {
                    if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND)
                    {
                        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                        CSWSItem* pItem = pServer->GetItemByGameObjectID(pServer->ClientToServerObjectId(oidItem));
                        if (pItem != NULL &&
                            pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED &&
                            m_aoidEquippedItems[LEFTHAND_ITEM_INDEX] != OBJECT_INVALID)
                        {
                            g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInventory_Unequip(
                                m_aoidEquippedItems[LEFTHAND_ITEM_INDEX], OBJECT_INVALID);
                        }
                    }
                    if (m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND2)
                    {
                        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                        CSWSItem* pItem = pServer->GetItemByGameObjectID(pServer->ClientToServerObjectId(oidItem));
                        if (pItem != NULL &&
                            pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED &&
                            m_aoidEquippedItems[LEFTHAND2_ITEM_INDEX] != OBJECT_INVALID)
                        {
                            g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInventory_Unequip(
                                m_aoidEquippedItems[LEFTHAND2_ITEM_INDEX], OBJECT_INVALID);
                            m_pCreature->SetEquippedItemID(INVENTORY_SLOT_LEFTHAND2, OBJECT_INVALID);
                        }
                    }
                    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_SELECT);
                    g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInventory_Equip(
                        oidItem, m_nSelectedSlot);
                }
                else
                {
                    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_DROP);
                    g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInventory_Unequip(
                        oidEquipped, OBJECT_INVALID);
                }
            }
            CloseDescription();
            break;
        case CSWGuiInGameItemEntry::CANNOT_USE:
        case CSWGuiInGameItemEntry::CANNOT_USE_WITH_OTHER_HAND:
        {
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetMessage(nCanUse == CSWGuiInGameItemEntry::CANNOT_USE ? STRREF_ITEM_PREREQUISITES
                                                                                : STRREF_INCOMPATIBLE_WEAPON);
            pMessage->SetCallback(NULL, 0, NULL);
            m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            break;
        }
        case CSWGuiInGameItemEntry::CANNOT_USE_LEFT_HAND_LOCKED:
        {
            CSWGuiMessageBox* pMessage = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessage->SetAllowCancel(FALSE);
            pMessage->SetMessage(STRREF_LEFT_HAND_LOCKED);
            pMessage->SetCallback(NULL, 0, NULL);
            m_pManager->AddPanel(pMessage, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            break;
        }
        }
    }
}
#endif
