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

#define SWGUIINGAMEEQUIP_DEBUG 0

static inline CServerExoApp* GetServerExoApp();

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
    {INVENTORY_SLOT_ARMS, "INV_BELT", "belt", 31382, 41812}
};

#ifndef _XBOX
int CSWGuiInGameEquip::GetSlotItemIdIndex(int nSlot)  // PC 0x006B4C90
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
    default: return INVALID_SLOT_ITEM_INDEX;
    }
}
// PC 0x006B60F0
void CSWGuiInGameEquip::OnSwitchRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        char nFirst = m_btnChange1.m_nIndex;
        BOOL bFound = FALSE;
        if (nFirst != CHARACTER_UNSET)
        {
            m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                m_btnChange1.m_cBorder.m_cParams.m_cFillImage, FALSE);
            m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                m_btnChange1.m_cHilite.m_cParams.m_cFillImage, FALSE);
            m_btnChange2.m_nIndex = m_btnChange1.m_nIndex;
            int nNPC = nFirst - 1;
            while (nNPC >= 0 && !bFound)
            {
                if (nNPC != m_nCharacter)
                {
                    if (GetServerExoApp()->GetPartyTable()
                            ->GetIsNPCAvailable(nNPC))
                    {
                        CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
                        OBJECT_ID oidNPC =
                            g_pAppManager->m_pServerExoApp->GetPartyTable()
                                ->GetNPCObject(nNPC, FALSE, TRUE);
                        CSWCCreature* pCreature =
                            pClient->GetCreatureByGameObjectID(
                                pClient->ServerToClientObjectId(oidNPC));
                        if (pCreature != NULL)
                        {
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            m_btnChange1.m_nIndex = nNPC;
                            bFound = TRUE;
                        }
                    }
                }
                nNPC--;
            }
            if (!bFound)
            {
                if (m_nCharacter == CHARACTER_PLAYER ||
                    (char)m_btnChange2.m_nIndex == CHARACTER_PLAYER)
                {
                    for (int nHigh = CSWPartyTable::MAX_NPCS - 1; nHigh > nFirst && !bFound; nHigh--)
                    {
                        if (nHigh != m_nCharacter)
                        {
                            if (GetServerExoApp()->GetPartyTable()
                                    ->GetIsNPCAvailable(nHigh))
                            {
                                CClientExoApp* pClient =
                                    g_pAppManager->GetClientExoApp();
                                OBJECT_ID oidNPC =
                                    g_pAppManager->m_pServerExoApp
                                        ->GetPartyTable()
                                        ->GetNPCObject(nHigh, FALSE, TRUE);
                                CSWCCreature* pCreature =
                                    pClient->GetCreatureByGameObjectID(
                                        pClient->ServerToClientObjectId(
                                            oidNPC));
                                if (pCreature != NULL)
                                {
                                    {
                                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                        m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                                            *pPortrait, FALSE);
                                    }
                                    {
                                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                        m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                                            *pPortrait, FALSE);
                                    }
                                    m_btnChange1.m_nIndex = nHigh;
                                    bFound = TRUE;
                                }
                            }
                        }
                    }
                }
                else
                {
                    {
                        CResRef* pPortrait = &g_pAppManager->m_pClientExoApp->GetPlayerCreature()->GetPortrait(TRUE);
                        m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                            *pPortrait, FALSE);
                    }
                    {
                        CResRef* pPortrait = &g_pAppManager->m_pClientExoApp->GetPlayerCreature()->GetPortrait(TRUE);
                        m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                            *pPortrait, FALSE);
                    }
                    m_btnChange1.m_nIndex = CHARACTER_PLAYER;
                }
            }
        }
    }
}
// PC 0x006B6370
void CSWGuiInGameEquip::OnSwitchLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        char nSecond = m_btnChange2.m_nIndex;
        BOOL bFound = FALSE;
        if (nSecond != CHARACTER_UNSET)
        {
            m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                m_btnChange2.m_cBorder.m_cParams.m_cFillImage, FALSE);
            m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                m_btnChange2.m_cHilite.m_cParams.m_cFillImage, FALSE);
            m_btnChange1.m_nIndex = m_btnChange2.m_nIndex;
            int nNPC = nSecond + 1;
            while (nNPC < CSWPartyTable::MAX_NPCS && !bFound)
            {
                if (nNPC != m_nCharacter)
                {
                    if (GetServerExoApp()->GetPartyTable()
                            ->GetIsNPCAvailable(nNPC))
                    {
                        CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
                        OBJECT_ID oidNPC =
                            g_pAppManager->m_pServerExoApp->GetPartyTable()
                                ->GetNPCObject(nNPC, FALSE, TRUE);
                        CSWCCreature* pCreature =
                            pClient->GetCreatureByGameObjectID(
                                pClient->ServerToClientObjectId(oidNPC));
                        if (pCreature != NULL)
                        {
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            m_btnChange2.m_nIndex = nNPC;
                            bFound = TRUE;
                        }
                    }
                }
                nNPC++;
            }
            if (!bFound)
            {
                if (m_nCharacter != CHARACTER_PLAYER)
                {
                    {
                        CResRef* pPortrait = &g_pAppManager->m_pClientExoApp->GetPlayerCreature() ->GetPortrait(TRUE);
                        m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                            *pPortrait, FALSE);
                    }
                    {
                        CResRef* pPortrait = &g_pAppManager->m_pClientExoApp->GetPlayerCreature() ->GetPortrait(TRUE);
                        m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                            *pPortrait, FALSE);
                    }
                    m_btnChange2.m_nIndex = CHARACTER_PLAYER;
                }
                else
                {
                    for (int nLow = 0; nLow < nSecond && !bFound; nLow++)
                    {
                        if (nLow != m_nCharacter)
                        {
                            if (GetServerExoApp()->GetPartyTable()
                                    ->GetIsNPCAvailable(nLow))
                            {
                                CClientExoApp* pClient =
                                    g_pAppManager->m_pClientExoApp;
                                OBJECT_ID oidNPC =
                                    g_pAppManager->m_pServerExoApp
                                        ->GetPartyTable()
                                        ->GetNPCObject(nLow, FALSE, TRUE);
                                CSWCCreature* pCreature =
                                    pClient->GetCreatureByGameObjectID(
                                        pClient->ServerToClientObjectId(
                                            oidNPC));
                                if (pCreature != NULL)
                                {
                                    {
                                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                        m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                                            *pPortrait, FALSE);
                                    }
                                    {
                                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                        m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                                            *pPortrait, FALSE);
                                    }
                                    m_btnChange2.m_nIndex = nLow;
                                    bFound = TRUE;
                                }
                            }
                        }
                    }
                }

            }
        }
    }
}
// PC 0x006B65E0
CSWSItem* CSWGuiInGameEquip::CopyItem(OBJECT_ID oidItem)
{
    CSWSItem* pCopy = NULL;
    CGameObject* pObject = NULL;
    CServerExoApp* pServer = GetServerExoApp();
    OBJECT_ID oidServer =
        pServer->ClientToServerObjectId(oidItem);

    pServer = GetServerExoApp();
    if (pServer->GetObjectArray()->GetGameObject(
            oidServer, &pObject) == CGameObjectArray::SUCCESS &&
        pObject->AsSWSItem() != NULL)
    {
        pCopy = new CSWSItem(OBJECT_INVALID);
        pCopy->CopyItem(pObject->AsSWSItem());
    }
    return pCopy;
}
// PC 0x006B66A0
BOOL CSWGuiInGameEquip::ItemExists(OBJECT_ID oidItem)
{
    CServerExoApp* pServer = GetServerExoApp();
    OBJECT_ID oidServer = pServer->ClientToServerObjectId(oidItem);
    CGameObject* pObject;

    pServer = GetServerExoApp();
    if (pServer->GetObjectArray()->GetGameObject(oidServer, &pObject) ==
        CGameObjectArray::SUCCESS)
    {
        return pObject->AsSWSItem() != NULL;
    }

    return FALSE;
}
#endif
void CSWGuiInGameItemEntry::Draw(float fElapsed)  // PC 0x006B4D40  Xbox 0x000EA020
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
// PC 0x006B4D40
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
// PC 0x006B4DB0  Xbox 0x000EA6C0
void CSWGuiInGameItemEntry::Initialize(CSWGuiText& cText, CSWGuiBorder& cBorder,
                                       CSWGuiBorder& cHilite, int nWidth,
                                       BOOL bPulsing)
{
    m_cText.m_cParams = cText.m_cParams;
    CSWGuiBorderParams* pParams = &CSWGuiButton::m_cBorder.m_cParams;
    *pParams = cBorder.m_cParams;
    pParams->m_vColor = CGuiInGame::COLOR_BLUE;
    pParams = &CSWGuiButton::m_cHilite.m_cParams;
    *pParams = cHilite.m_cParams;
    pParams->m_vColor = CGuiInGame::COLOR_YELLOW;
    pParams->SetPulsingAlpha(bPulsing, TRUE, FALSE);
    pParams = &m_cIconBorder.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("lbl_hex_3"); CResRef cEdge(""); CResRef cCorner("");
        *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "lbl_hex_3", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        pParams->m_vColor = CGuiInGame::COLOR_BLUE;
    }
    pParams = &m_cIconHilite.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("lbl_hex_3"); CResRef cEdge(""); CResRef cCorner("");
        *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "lbl_hex_3", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        pParams->m_vColor = CGuiInGame::COLOR_YELLOW;
        pParams->SetPulsingAlpha(bPulsing, FALSE, TRUE);
    }

    {
        CSWGuiExtent cExtent;
        cExtent.m_nLeft = 0;
        cExtent.m_nTop = 0;
        cExtent.m_nWidth = nWidth;
        cExtent.m_nHeight = 56;
        SetExtent(cExtent);
    }
    m_bPulsing = bPulsing;
}
// PC 0x006B7EE0  Xbox 0x000ED010
CSWGuiInGameItemEntry::CSWGuiInGameItemEntry()
{
    if (SWGUIINGAMEEQUIP_DEBUG)
    {
        EXOLOG("CSWGuiInGameItemEntry::CSWGuiInGameItemEntry() server exo app %p\n", GetServerExoApp());
    }
    m_bPulsing = 0;
    m_bEquipped = 0;
    m_bUnavailable = 0;
    m_oidItem = OBJECT_INVALID;
    m_nCanUse = 0;
}
// PC 0x006B6710  Xbox 0x000EA8F0
void CSWGuiInGameItemEntry::SetItem(OBJECT_ID oidItem, BOOL bEquipped,
                                   BOOL bUnavailable)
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
            if (bEquipped)
                sName = sName + " (" +
                    g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_EQUIPPED) + ")";
            if (bUnavailable)
            {
                m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_PURPLE;
                m_cIconBorder.m_cParams.m_vColor = CGuiInGame::COLOR_PURPLE;
                m_cBorder.m_cParams.m_fHilightAlpha = 0.5f;
                m_cIconBorder.m_cParams.m_fHilightAlpha = 0.5f;
                m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_PURPLE;
                m_cIconHilite.m_cParams.m_vColor = CGuiInGame::COLOR_PURPLE;
            }
            else
            {
                m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
                m_cIconBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
                m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
                m_cIconHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
            }
            m_cText.m_cParams.SetText(sName);
            CExoString sCount;
            int nCount = pItem->m_nStackSize;
            if (nCount > 1)
            {
                if (nCount >= 100)
                {
                    m_cIconBorder.m_cParams.SetFillImage("lbl_hex_7", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("lbl_hex_7", FALSE);
                    sCount.Format("%d", nCount);
                }
                else
                {
                    m_cIconBorder.m_cParams.SetFillImage("lbl_hex_6", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("lbl_hex_6", FALSE);
                    sCount.Format("%d", nCount);
                }
            }
            else
            {
                m_cIconBorder.m_cParams.SetFillImage("lbl_hex_3", FALSE);
                m_cIconHilite.m_cParams.SetFillImage("lbl_hex_3", FALSE);
            }
            m_cCountText.m_cParams = CSWGuiTextParams(
                sCount, "fnt_d16x16", CGuiInGame::COLOR_BLUE,
                CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
            cIcon = pItem->GetIcon();
        }
        else
        {
            m_cIconBorder.m_cParams.SetFillImage("lbl_hex_3", FALSE);
            m_cIconHilite.m_cParams.SetFillImage("lbl_hex_3", FALSE);
            m_cText.m_cParams.SetText(g_pAppManager->GetClientExoApp()->GetGUIString(
                CClientExoApp::GUI_STRREF_NONE));
            m_cCountText.m_cParams = CSWGuiTextParams(
                CExoString(), "fnt_d16x16", CGuiInGame::COLOR_BLUE,
                CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
            cIcon = "inone";
        }
    }
    else
    {
        m_cIconBorder.m_cParams.SetFillImage("lbl_hex_3", FALSE);
        m_cIconHilite.m_cParams.SetFillImage("lbl_hex_3", FALSE);
        m_cText.m_cParams.SetText(g_pAppManager->GetClientExoApp()->GetGUIString(
            CClientExoApp::GUI_STRREF_NONE));
        m_cCountText.m_cParams = CSWGuiTextParams(
            CExoString(), "fnt_d16x16", CGuiInGame::COLOR_BLUE,
            CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
        cIcon = "inone";
    }
    CSWGuiBorderParams* pParams = &m_cCountBorder.m_cParams;
    pParams->m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
    pParams->SetFillImage(cIcon, FALSE);
}
// PC 0x006B6DC0  Xbox 0x000EBC80
CSWGuiContainer::CSWGuiContainer(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("container");
    InitControl(m_lblMessage, "LBL_MESSAGE", TRUE);
    InitControl(m_lblButton, "LBL_BUTTON", TRUE);
    InitControl(m_lblOk, "LBL_OK", TRUE);
    InitControl(m_lbItems, "LB_ITEMS", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
#ifdef _XBOX
    InitControl(m_lblGiveitems, "LBL_GIVEITEMS", TRUE);
    InitControl(m_lblCancel, "LBL_CANCEL", TRUE);
    StopLoadFromLayout();

    m_nGiveModeFlags |= GIVE_MODE_ACTIVE;
    m_lbItems.SetScrollOnly(TRUE);
    m_lbItems.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
#else
    InitControl(m_lblCancel, "LBL_CANCEL", TRUE);
    InitControl(m_btnOk, "BTN_OK", TRUE);
    InitControl(m_btnGiveitems, "BTN_GIVEITEMS", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
    StopLoadFromLayout();

    m_nGiveModeFlags = (m_nGiveModeFlags & ~(GIVE_MODE_SETUP | GIVE_MODE_CLEAR)) |
                       GIVE_MODE_ACTIVE;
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
    CenterPanel();
}
// PC 0x006B7170  Xbox 0x000EB180
void CSWGuiContainer::GiveItem(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nEvent != GUIEVENT_MOUSE_ENTER)
        {
            m_pManager->PlayGuiSound(pControl->m_nClickSound);
        }

#ifdef _XBOX

        g_pAppManager->m_pClientExoApp->GetSWParty()->GetPlayerCharacter()->PerformGiveItem(
            static_cast<CSWGuiInGameItemEntry*>(pControl)->m_oidItem, m_oidContainer, 1);
        g_pAppManager->m_pClientExoApp->GetSWCMessage()->
            SendPlayerToServerGuiContainer_Close(m_oidContainer, FALSE);
        g_pAppManager->m_pClientExoApp->GetInGameGui()->HideContainerGui();
#else
        int nItems = 1;
        if (g_bShiftActionState)
        {
            nItems =
                static_cast<CSWGuiInGameItemEntry*>(pControl)->GetNumItems();
        }

        OBJECT_ID oidContainer = m_oidContainer;
        OBJECT_ID oidItem =
            static_cast<CSWGuiInGameItemEntry*>(pControl)->m_oidItem;
        CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
        pClient->GetSWParty()->GetPlayerCharacter()->PerformGiveItem(
            oidItem, oidContainer, nItems);
        m_nGiveModeFlags |= GIVE_MODE_SETUP | GIVE_MODE_CLEAR;
#endif
    }
}
// PC 0x006B4FE0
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

// Dead code: not in the PC executable
void CSWGuiInGameItemEntry::UpdateItem()
{
    SetItem(m_oidItem, m_bEquipped, m_bUnavailable);
}
// PC 0x006B5060  Xbox 0x000EB020
void CSWGuiInGameItemEntry::SetCanUse(unsigned char nCanUse)
{
    switch (nCanUse)
    {
    case CAN_USE:
    case CAN_USE_EQUIPPED:
        m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
        m_cIconBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
        m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        m_cIconHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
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
// PC 0x006B51D0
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
// PC 0x006B5250
void CSWGuiContainer::OnPanelRemoved()
{
#ifndef _XBOX
    g_pGuiMan->RestoreOldMousePosition();
#endif
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x006B5270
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
        cQuantityExtent.m_nWidth =
            m_cCountText.m_cParams.m_sText.GetLength() > SWGUI_ITEM_COUNT_SHORT_DIGITS ? SWGUI_ITEM_COUNT_LONG_WIDTH : SWGUI_ITEM_COUNT_SHORT_WIDTH;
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
// PC 0x006B5270  Xbox 0x000EB200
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
        cQuantityExtent.m_nWidth =
            m_cCountText.m_cParams.m_sText.GetLength() > SWGUI_ITEM_COUNT_SHORT_DIGITS ? SWGUI_ITEM_COUNT_LONG_WIDTH : SWGUI_ITEM_COUNT_SHORT_WIDTH;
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
// PC 0x006B53F0  Xbox 0x000EB380
void CSWGuiStoreItemEntry::Initialize(CSWGuiText& cText, CSWGuiBorder& cBorder,
                                    CSWGuiBorder& cHilite, int nWidth)
{
    m_cText.m_cParams = cText.m_cParams;
    CSWGuiBorderParams* pParams = &CSWGuiButton::m_cBorder.m_cParams;
    *pParams = cBorder.m_cParams;
    pParams->m_vColor = CGuiInGame::COLOR_BLUE;
    pParams = &CSWGuiButton::m_cHilite.m_cParams;
    *pParams = cHilite.m_cParams;
    pParams->m_vColor = CGuiInGame::COLOR_YELLOW;
    pParams->SetPulsingAlpha(TRUE, TRUE, FALSE);
    pParams = &m_cIconBorder.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("lbl_hex_3"); CResRef cEdge(""); CResRef cCorner(""); *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "lbl_hex_3", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        pParams->m_vColor = CGuiInGame::COLOR_BLUE;
    }
    pParams = &m_cIconHilite.m_cParams;
    {
#ifndef _XBOX
        CResRef cFill("lbl_hex_3"); CResRef cEdge(""); CResRef cCorner(""); *pParams = CSWGuiBorderParams(cCorner, cEdge, cFill, 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#else
        *pParams = CSWGuiBorderParams("", "", "lbl_hex_3", 0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
#endif
        pParams->m_vColor = CGuiInGame::COLOR_YELLOW;
        pParams->SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    {
        CSWGuiExtent cExtent;
        cExtent.m_nLeft = 0;
        cExtent.m_nTop = 0;
        cExtent.m_nWidth = nWidth;
        cExtent.m_nHeight = 56;
        SetExtent(cExtent);
    }
}
// PC 0x006B8130  Xbox 0x000ED1B0
void CSWGuiContainer::SetContainer(OBJECT_ID oidContainer, int nType)
{
    m_oidContainer = oidContainer;
    m_nContainerType = nType;

    CExoArrayList<CSWGuiInGameItemEntry*> lItems;
    CSWGuiLabelHilight* pProto = (CSWGuiLabelHilight*)m_lbItems.m_pProtoItem;
    CSWGuiText* pText = &pProto->m_cText;
    CSWGuiBorder* pBorder = &pProto->m_cBorder;
    CSWGuiBorder* pHilite = &pProto->m_cHilite;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CItemRepository* pRepository = pServer->GetPlaceableByGameObjectID(
        pServer->ClientToServerObjectId(oidContainer))->m_pcItemRepository;
    lItems.SetSize(pRepository->GetNumItems());
    int nWidth = m_lbItems.GetItemWidth();

    for (unsigned long nItem = 0; nItem < pRepository->GetNumItems(); nItem++)
    {
        OBJECT_ID oidItem = pClient->ServerToClientObjectId(
            pRepository->ItemListGetItemObjectID(nItem));
        lItems[nItem] = new CSWGuiInGameItemEntry;
        lItems[nItem]->Initialize(*pText, *pBorder, *pHilite, nWidth, FALSE);
        lItems[nItem]->SetItem(oidItem, FALSE, FALSE);
    }
    m_lbItems.AddControls(*(CExoArrayList<CSWGuiControl*>*)&lItems, TRUE, FALSE, FALSE);

    unsigned long nStrRef = m_nContainerType ?
        STRREF_CONTAINER_INVENTORY : STRREF_CONTAINER_EMPTY;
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
    m_lbItems.SetScrollOnly(TRUE);
#else
    m_lblMessage.m_cText.m_cParams.SetStrRef(nStrRef);
    m_lblOk.m_cText.m_cParams.SetStrRef(STRREF_GET_ITEMS);
    m_btnOk.m_cText.m_cParams.SetStrRef(STRREF_GET_ITEMS);
    m_btnGiveitems.m_cText.m_cParams.SetText(sGive);
    m_nGiveModeFlags |= GIVE_MODE_ACTIVE;
    m_lbItems.SetScrollOnly(TRUE);
    m_lbItems.SetEnabled(FALSE);
#endif
    SetActiveControl(NULL, FALSE);
    SetActiveControl(&m_lbItems, FALSE);
}

#ifdef _XBOX

#define STRREF_XBOX_GIVE_ITEM_LABEL 47885
void CSWGuiContainer::SetupGiveMode()  // Xbox 0x000ED4D0
#else
void CSWGuiContainer::SetupGiveMode(BOOL bRestoreSelection)  // PC 0x006B8410
#endif
{
    CExoArrayList<CSWGuiInGameItemEntry*> lItems;
    CSWGuiLabelHilight* pProto = (CSWGuiLabelHilight*)m_lbItems.m_pProtoItem;
    CSWGuiText* pText = &pProto->m_cText;
    CSWGuiBorder* pBorder = &pProto->m_cBorder;
    CSWGuiBorder* pHilite = &pProto->m_cHilite;
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CItemRepository* pRepository =
        g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems();
    int nWidth = m_lbItems.GetItemWidth();
    int nEntry = 0;

    for (unsigned long nItem = 0; nItem < pRepository->GetNumItems(); nItem++)
    {
        OBJECT_ID oidItem = pClient->ServerToClientObjectId(
            pRepository->ItemListGetItemObjectID(nItem));
        CSWSItem* pItem = pRepository->ItemListGetItem(nItem);
        if (pItem != NULL && !pItem->m_bPlotObject)
        {
            lItems.Add(new CSWGuiInGameItemEntry);
            lItems[nEntry]->Initialize(*pText, *pBorder, *pHilite, nWidth, TRUE);
            lItems[nEntry]->SetItem(oidItem, FALSE, FALSE);
            lItems[nEntry]->AddEvent(GUIEVENT_A_BUTTON, this,
                                    (CSWGuiHandler)&CSWGuiContainer::GiveItem);
            lItems[nEntry]->AddEvent(GUIEVENT_START_BUTTON, this,
                                    (CSWGuiHandler)&CSWGuiContainer::GiveItem);
            nEntry++;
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
    m_lbItems.SetScrollOnly(FALSE);
    m_lbItems.AddControls(*(CExoArrayList<CSWGuiControl*>*)&lItems, 1, 0, 0);
    SetActiveControl(NULL, FALSE);
    SetActiveControl(&m_lbItems, FALSE);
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

#ifndef _XBOX
void CSWGuiContainer::Update(float fElapsed)  // PC 0x006B8770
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
#endif
// PC 0x006B71E0  Xbox 0x000ED830
CSWGuiStoreItemEntry::CSWGuiStoreItemEntry()
{
    m_oidItem = OBJECT_INVALID;
}
#ifndef _XBOX
CSWGuiInGameEquip::CSWGuiInGameEquip(CSWGuiManager* pManager)  // PC 0x006BA980  Xbox 0x000EE230
    : CSWGuiPanel(pManager)
{
    m_pCreature = NULL;
    m_bDescriptionShown = 0;
    m_nCharacter = -1;
    StartLoadFromLayout("equip");
    CExoString sButtonPrefix("BTN_");
    CExoString sLabelPrefix("LBL_");
    for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
    {
        InitControl(m_aSlotButtons[nSlot],
                    sButtonPrefix + SLOT_INFO[nSlot].sButton, TRUE);
        InitControl(m_aSlotLabels[nSlot],
                    sLabelPrefix + SLOT_INFO[nSlot].sButton, TRUE);
        m_aSlotButtons[nSlot].AddEvent(GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnSelectSlot);
        m_aSlotButtons[nSlot].AddEvent(GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnEnterSlot);
        m_aSlotButtons[nSlot].m_nIndex = nSlot;
        m_aSlotButtons[nSlot].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
        m_aoidEquippedItems[nSlot] = OBJECT_INVALID;
    }
    InitControl(m_lblAtkl, "LBL_ATKL", TRUE);
    InitControl(m_lblTohitl, "LBL_TOHITL", TRUE);
    InitControl(m_lblAtkr, "LBL_ATKR", TRUE);
    InitControl(m_lblTohitr, "LBL_TOHITR", TRUE);
    InitControl(m_lblDef, "LBL_DEF", TRUE);
    InitControl(m_lblVitality, "LBL_VITALITY", TRUE);
    InitControl(m_lbItems, "LB_ITEMS", TRUE);
    InitControl(m_lbDesc, "LB_DESC", TRUE);
    InitControl(m_lblPortrait, "LBL_PORTRAIT", TRUE);
    InitControl(m_lblAttackInfo, "LBL_ATTACK_INFO", TRUE);
    InitControl(m_lblDefInfo, "LBL_DEF_INFO", TRUE);
    InitControl(m_lblTxtbar, "LBL_TXTBAR", TRUE);
    InitControl(m_lblPortBord, "LBL_PORT_BORD", TRUE);
    InitControl(m_lblTohit, "LBL_TOHIT", TRUE);
    InitControl(m_lblDamage, "LBL_DAMAGE", TRUE);
    InitControl(m_lblSlotname, "LBL_SLOTNAME", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblSelecttitle, "LBL_SELECTTITLE", TRUE);
    InitControl(m_btnEquip, "BTN_EQUIP", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnChange1, "BTN_CHANGE1", TRUE);
    InitControl(m_btnChange2, "BTN_CHANGE2", TRUE);
    InitControl(m_btnCharleft, "BTN_CHARLEFT", TRUE);
    InitControl(m_btnCharright, "BTN_CHARRIGHT", TRUE);
    InitControl(m_lblCantequip, "LBL_CANTEQUIP", TRUE);
    StopLoadFromLayout();
    m_lblAtkl.m_cText.m_cParams.SetText("");
    m_lblAtkr.m_cText.m_cParams.SetText("");
    m_lblTohitl.m_cText.m_cParams.SetText("");
    m_lblTohitr.m_cText.m_cParams.SetText("");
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
    m_btnChange1.SetFocusable(FALSE);
    m_btnChange1.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiInGameEquip::OnChangeCharacter);
    m_btnChange2.SetFocusable(FALSE);
    m_btnChange2.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiInGameEquip::OnChangeCharacter);
    m_btnEquip.SetShown(FALSE);
    m_btnChange1.SetToolTip(CSWGuiInGameCharacter::STRREF_CHANGE_CHARACTER,
                          GUIEVENT_NEXT_CHARACTER);
#ifndef _XBOX
    m_btnChange2.m_nToolTipStrRef = CSWGuiInGameCharacter::STRREF_CHANGE_CHARACTER;
#endif
    m_btnCharleft.SetFocusable(FALSE);
    m_btnCharleft.AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiInGameEquip::OnSwitchRight);
    m_btnCharright.SetFocusable(FALSE);
    m_btnCharright.AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameEquip::OnSwitchLeft);
    m_btnCharright.m_cBorder.m_cParams.m_fRotation = 180.0f;
    m_btnCharright.m_cHilite.m_cParams.m_fRotation = 180.0f;
    m_lbItems.SetEnabled(FALSE);
    m_lblCantequip.SetShown(FALSE);
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_aSlotButtons[ARMOUR_ITEM_INDEX], FALSE);
    m_nPendingSlot = 0;
    m_oidPendingItem = OBJECT_INVALID;
    m_oidDescribed = 0;
    m_pDescribedCopy = NULL;
    m_oidCompared = 0;
    m_pComparedCopy = NULL;
}
// PC 0x006B8840  Xbox 0x000EBF30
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
// PC 0x006BB510  Xbox 0x000ED8E0
void CSWGuiInGameEquip::Draw(float fElapsed)
{
    UpdateInventory();
    return CSWGuiPanel::Draw(fElapsed);
}
// PC 0x006BB530  Xbox 0x000ED920
void CSWGuiInGameEquip::OnPanelAdded()
{
    CSWParty* pParty;
    CSWCCreature* pCreature;

    m_nCharacter = -1;
    m_btnChange1.m_nIndex = -2;
    m_btnChange2.m_nIndex = -2;
    pParty = g_pAppManager->m_pClientExoApp->GetSWParty();
    pCreature = pParty->GetPlayerCharacter();
    SetCharacter(pCreature);
    UpdatePortraits(TRUE);
    OnEnterSlot(m_pActiveControl);
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}
#endif
void CSWGuiStoreItemEntry::SetItem(OBJECT_ID oidItem, BOOL bUpdate)  // PC 0x006B7270  Xbox 0x000EB590
{
    CResRef cIcon;
    CExoString sName;
    CExoString sCount;

    CExoString sCost;
    CExoString sPrice;
    CServerExoApp* pServer = GetServerExoApp();
    CSWSItem* pItem = pServer->GetItemByGameObjectID(oidItem);
    m_oidItem = oidItem;
    if (oidItem != OBJECT_INVALID)
    {
        pItem = pServer->GetItemByGameObjectID(oidItem);
        if (pItem != NULL)
        {
            cIcon = pItem->GetIcon();
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
            pItem->m_sLocalizedName.GetString(pClient->GetClientLanguage(), &sName, 0);
            m_cText.m_cParams.SetText(sName);
            int nCount = pItem->m_nStackSize;
            if (nCount > 1)
            {
                if (nCount >= 100)
                {
                    m_cIconBorder.m_cParams.SetFillImage("lbl_hex_7", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("lbl_hex_7", FALSE);
                }
                else
                {
                    m_cIconBorder.m_cParams.SetFillImage("lbl_hex_6", FALSE);
                    m_cIconHilite.m_cParams.SetFillImage("lbl_hex_6", FALSE);
                }
                sCount.Format("%d", nCount);
            }
            else
            {
                m_cIconBorder.m_cParams.SetFillImage("lbl_hex_3", FALSE);
                m_cIconHilite.m_cParams.SetFillImage("lbl_hex_3", FALSE);
            }
            m_cCountText.m_cParams = CSWGuiTextParams(
                sCount, "fnt_d16x16", CGuiInGame::COLOR_BLUE,
                CSWGuiTextParams::ALIGNMENT_ITEM_COUNT, 1.0f);
        }
        else
        {
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
            m_cText.m_cParams.SetText(pClient->GetGUIString(
                CClientExoApp::GUI_STRREF_NONE));
            cIcon = "inone";
        }
    }
    else
    {
        CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
        m_cText.m_cParams.SetText(pClient->GetGUIString(
            CClientExoApp::GUI_STRREF_NONE));
        cIcon = "inone";
    }
    CSWGuiBorderParams* pParams = &m_cCountBorder.m_cParams;
    pParams->m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
    pParams->SetFillImage(cIcon, FALSE);
}
#ifndef _XBOX
void CSWGuiInGameEquip::SetCharacter(CSWCCreature* pCreature)  // PC 0x006B7590  Xbox 0x000EB920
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
        else
        {
            CResRef cPortrait("");
            m_lblPortrait.m_cBorder.m_cParams.SetFillImage(cPortrait, FALSE);
        }
    }

    if (m_pCreature)
    {
        CResRef* pPortrait = &m_pCreature->GetPortrait(TRUE);
        m_lblPortrait.m_cBorder.m_cParams.SetFillImage(
            *pPortrait, FALSE);
    }
}
#endif
#include "nwccreaturestats.h"
// PC 0x006B5600  Xbox 0x000EA090
CExoString CSWGuiInGameEquip::GetIcon(int nSlot)
{
    CExoString sIcon;
    unsigned short nRace = m_pCreature->GetStats()->m_nRace;
    sIcon.Format("i%s%s", nRace == CSWRace::CRACE_DROID ? "d" : "",
                 SLOT_INFO[nSlot].sLabel);
    return sIcon;
}
#ifndef _XBOX
void CSWGuiInGameEquip::SetDescription(const CExoString& sDescription)  // PC 0x006B56B0  Xbox 0x000EA140
{
    m_cDescriptionText.m_cText.m_cParams.SetText(sDescription);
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
#endif
// PC 0x006B5760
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
        pObject->AsSWSItem() != NULL)
    {
        CSWSCreature* pCreature = m_pCreature->GetServerCreature();
        if (pCreature != NULL &&
            (g_pRules->m_pBaseItemArray
                 ->GetBaseItem(pObject->AsSWSItem()->GetBaseItemType())
                 ->GetEquipableSlots() &
             nSlot))
        {
            if (bClearActions)
            {
                pCreature->ClearAllActions(TRUE);
                pCreature->m_pcCombatRound->RemoveAllActions();
            }

            pCreature->AddEquipItemActions(pObject->AsSWSItem(), nSlot, FALSE, TRUE,
                                           1, 0, bClearActions == FALSE);
            if (pCreature->m_bCombatState)
            {
                OBJECT_ID oidTarget =
                    pCreature->m_pcCombatRound->m_oidRoundTarget;
                if (oidTarget != OBJECT_INVALID)
                {
                    pCreature->AddAttackActions(oidTarget, 0, 0, FALSE, FALSE, FALSE, FALSE, 1,
                                                10009, 1500, 1, FALSE, 0, 4, 0);
                }
            }
            return TRUE;
        }
    }

    return FALSE;
}
#ifndef _XBOX
// PC 0x006B5890
BOOL CSWGuiInGameEquip::EquipItem(CSWSItem* pItem, int nSlot, BOOL bClearActions)
{
    CSWSCreature* pCreature = m_pCreature->GetServerCreature();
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
// PC 0x006B5910
void CSWGuiInGameEquip::UnequipItem(OBJECT_ID oidItem, BOOL bClearActions)
{
    CSWSItem* pItem = g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(
        g_pAppManager->m_pServerExoApp->ClientToServerObjectId(oidItem));
    if (pItem != NULL)
    {
        CSWSCreature* pCreature = m_pCreature->GetServerCreature();
        if (pCreature != NULL)
        {
            if (bClearActions)
            {
                pCreature->ClearAllActions(TRUE);
                pCreature->m_pcCombatRound->RemoveAllActions();
            }

            pCreature->AddUnequipActions(pItem, OBJECT_INVALID, FALSE, TRUE, 1);
            CSWCItem* pClientItem =
                g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(oidItem);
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
                    pCreature->AddAttackActions(oidTarget, 0, 0, FALSE, FALSE, FALSE, FALSE, 1,
                                                10009, 1500, 1, FALSE, 0, 4, 0);
                }
            }
        }
    }
}
#ifndef _XBOX
// PC 0x006B59F0
void CSWGuiInGameEquip::ShowCantEquipMessage(BOOL bShow, unsigned long nStrRef)
{
    BOOL bEnabled = bShow == FALSE;
    m_lblAtkl.SetShown(bEnabled);
    m_lblAtkr.SetShown(bEnabled);
    m_lblDef.SetShown(bEnabled);
    m_lblTohitl.SetShown(bEnabled);
    m_lblTohitr.SetShown(bEnabled);
    m_lblVitality.SetShown(bEnabled);
    m_lblAttackInfo.SetShown(bEnabled);
    m_lblDefInfo.SetShown(bEnabled);
    m_lblTohit.SetShown(bEnabled);
    m_lblDamage.SetShown(bEnabled);
    if (bShow)
    {
        CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
        m_lblCantequip.m_cText.m_cParams.SetText(pClient->GetGUIString(nStrRef));
    }
    m_lblCantequip.m_bVisible = bShow;
    m_btnEquip.SetEnabled(bEnabled);
    m_btnEquip.m_cText.m_cParams.SetColor(
        bShow ? CGuiInGame::DISABLED_TEXT : CGuiInGame::COLOR_BLUE);
}
// PC 0x006B8E10  Xbox 0x000ED980
void CSWGuiInGameEquip::OnPanelRemoved()
{
    int i;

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
// PC 0x006B8EB0  Xbox 0x000ED9D0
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
        m_lblSelecttitle.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(
                STRREF_SELECT_ITEM_TO_EQUIP));
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
            TUTORIAL_PRESS_A_ON_EQUIP_SCREEN, OBJECT_INVALID, OBJECT_INVALID, 0);
        m_lbItems.SetEnabled(TRUE);
    }
}
// PC 0x006B7680  Xbox 0x000EA240
void CSWGuiInGameEquip::ShowDescription(BOOL bShow)
{
    ShowCantEquipMessage(FALSE, -1);
    UpdatePortraits(!bShow);
    if (bShow)
    {
        m_lbDesc.SetShown(TRUE);
        m_btnBack.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(1581));
        for (int i = 0; i < NUM_EQUIPMENT_SLOTS; i++)
        {
            m_aSlotButtons[i].SetShown(FALSE);
            m_aSlotLabels[i].SetShown(FALSE);
        }
        m_lblTxtbar.SetShown(FALSE);
        m_lblPortBord.SetShown(FALSE);
        m_lblPortrait.SetShown(FALSE);
        m_lblSlotname.SetShown(FALSE);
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
            g_pAppManager->GetClientExoApp()->GetGUIString(1582));
        for (int i = 0; i < NUM_EQUIPMENT_SLOTS; i++)
        {
            m_aSlotButtons[i].SetShown(TRUE);
            m_aSlotLabels[i].SetShown(TRUE);
        }
        m_lblTxtbar.SetShown(TRUE);
        m_lblPortBord.SetShown(TRUE);
        m_lblPortrait.SetShown(TRUE);
        m_lblSlotname.SetShown(TRUE);
        m_btnEquip.SetShown(FALSE);
        for (int i = 0; i < m_lbItems.m_lItems.num; i++)
        {
            m_lbItems.GetControl(i)->AsButton()->m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
        }
    }
}
// PC 0x006B5B60
void CSWGuiInGameEquip::UpdatePortraits(BOOL bShow)
{
    if (!bShow)
    {
        m_btnChange1.SetShown(FALSE);
        m_btnChange2.SetShown(FALSE);
        m_btnCharleft.SetShown(FALSE);
        m_btnCharright.SetShown(FALSE);
        return;
    }

    if (g_pAppManager->GetServerExoApp()->GetServerInfo()->m_bPartyPicking)
    {
        BOOL bFound1 = FALSE;
        BOOL bFound2 = FALSE;
        char nStart = (char)((char)(int)m_btnChange1.GetUserData() == CHARACTER_UNSET
            ? m_nCharacter + 1 : (int)m_btnChange1.GetUserData());
        int nCharacter;
        for (nCharacter = nStart;
             nCharacter < CSWPartyTable::MAX_NPCS && !bFound2;
             nCharacter++)
        {
            if (nCharacter != m_nCharacter &&
                g_pAppManager->GetServerExoApp()->GetPartyTable()
                    ->GetIsNPCAvailable(nCharacter))
            {
                CSWCCreature* pCreature =
                    g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
                        g_pAppManager->GetClientExoApp()->ServerToClientObjectId(
                            g_pAppManager->GetServerExoApp()->GetPartyTable()
                                ->GetNPCObject(nCharacter, FALSE, TRUE)));
                if (pCreature)
                {
                    if (bFound1)
                    {
                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                        m_btnChange2.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
                        pPortrait = &pCreature->GetPortrait(TRUE);
                        m_btnChange2.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
                        m_btnChange2.m_nIndex = nCharacter;
                        bFound2 = TRUE;
                    }
                    else
                    {
                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                        m_btnChange1.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
                        pPortrait = &pCreature->GetPortrait(TRUE);
                        m_btnChange1.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
                        m_btnChange1.m_nIndex = nCharacter;
                        bFound1 = TRUE;
                    }
                }
            }
        }
        if (m_nCharacter != CHARACTER_PLAYER && !bFound2)
        {
            if (!bFound1)
            {
                CResRef* pPortrait = &g_pAppManager->GetClientExoApp()->GetPlayerCreature()->GetPortrait(TRUE);
                m_btnChange1.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
                pPortrait = &g_pAppManager->GetClientExoApp()->GetPlayerCreature()->GetPortrait(TRUE);
                m_btnChange1.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
                m_btnChange1.m_nIndex = CHARACTER_PLAYER;
                bFound1 = TRUE;
            }
            else
            {
                CResRef* pPortrait = &g_pAppManager->GetClientExoApp()->GetPlayerCreature()->GetPortrait(TRUE);
                m_btnChange2.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
                pPortrait = &g_pAppManager->GetClientExoApp()->GetPlayerCreature()->GetPortrait(TRUE);
                m_btnChange2.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
                m_btnChange2.m_nIndex = CHARACTER_PLAYER;
                bFound2 = TRUE;
            }
        }
        if (!bFound2)
        {
            for (nCharacter = 0; nCharacter < nStart && !bFound2; nCharacter++)
            {
                if (nCharacter != m_nCharacter &&
                    g_pAppManager->GetServerExoApp()->GetPartyTable()
                        ->GetIsNPCAvailable(nCharacter))
                {
                    CSWCCreature* pCreature =
                        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
                            g_pAppManager->GetClientExoApp()->ServerToClientObjectId(
                                g_pAppManager->GetServerExoApp()->GetPartyTable()
                                    ->GetNPCObject(nCharacter, FALSE, TRUE)));
                    if (pCreature)
                    {
                        if (bFound1)
                        {
                            CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                            m_btnChange2.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
                            pPortrait = &pCreature->GetPortrait(TRUE);
                            m_btnChange2.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
                            m_btnChange2.m_nIndex = nCharacter;
                            bFound2 = TRUE;
                        }
                        else
                        {
                            CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                            m_btnChange1.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
                            pPortrait = &pCreature->GetPortrait(TRUE);
                            m_btnChange1.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
                            m_btnChange1.m_nIndex = nCharacter;
                            bFound1 = TRUE;
                        }
                    }
                }
            }
        }
        m_btnChange1.SetShown(bFound1);
        m_btnChange2.SetShown(bFound2);
        m_btnCharleft.SetShown(g_pAppManager->GetServerExoApp()->GetPartyTable()->GetNumNPCAvailable() > 2);
        m_btnCharright.SetShown(g_pAppManager->GetServerExoApp()->GetPartyTable()->GetNumNPCAvailable() > 2);
    }
    else
    {
        CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
        if (pParty->GetNumCharacters() > 1)
        {
            m_btnChange1.SetShown(TRUE);
            CResRef* pPortrait = &pParty->GetCharacter(1)->GetPortrait(TRUE);
            m_btnChange1.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
            pPortrait = &pParty->GetCharacter(1)->GetPortrait(TRUE);
            m_btnChange1.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
        }
        else
        {
            m_btnChange1.SetShown(FALSE);
        }
        if (pParty->GetNumCharacters() > 2)
        {
            m_btnChange2.SetShown(TRUE);
            CResRef* pPortrait = &pParty->GetCharacter(2)->GetPortrait(TRUE);
            m_btnChange2.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
            pPortrait = &pParty->GetCharacter(2)->GetPortrait(TRUE);
            m_btnChange2.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
        }
        else
        {
            m_btnChange2.SetShown(FALSE);
        }
    }
}
// PC 0x006B7920  Xbox 0x000EA530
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
        if (m_lbItems.m_bEnabled && m_pCreature->GetServerCreature() != NULL)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            switch (pEntry->m_nCanUse)
            {
            case CSWGuiInGameItemEntry::CAN_USE:
            case CSWGuiInGameItemEntry::CAN_USE_EQUIPPED:
                ShowCantEquipMessage(FALSE, -1);
                if (oidItem != oidEquipped)
                {
                    if (m_oidDescribed == 0)
                    {
                        m_oidDescribed = m_aoidEquippedItems[GetSlotItemIdIndex(m_nSelectedSlot)];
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
                        UnequipItem(oidEquipped, bUnequip);
                    }
                    m_nPendingSlot = m_nSelectedSlot;
                    m_oidPendingItem = oidItem;
                }
                break;

            case CSWGuiInGameItemEntry::CANNOT_USE:
            case CSWGuiInGameItemEntry::CANNOT_USE_WITH_OTHER_HAND:
                ShowCantEquipMessage(TRUE, pEntry->m_nCanUse == CSWGuiInGameItemEntry::CANNOT_USE
                    ? STRREF_ITEM_PREREQUISITES : STRREF_INCOMPATIBLE_WEAPON);
                break;
            }
        }
#endif
    }
}
// PC 0x006B9160  Xbox 0x000EDEA0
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
// PC 0x006B7E30  Xbox 0x000ECF70
void CSWGuiInGameEquip::CloseDescription()
{
    ShowDescription(FALSE);
    m_bDescriptionShown = 0;
    SetActiveControl(m_pDescribedControl, FALSE);
    OnEnterSlot(m_pActiveControl);

    m_lblSelecttitle.m_cText.m_cParams.SetText("");
    m_lbItems.SetEnabled(FALSE);
}
// PC 0x006B9470  Xbox 0x000EC1F0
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
            if (bChanged || lItems.num != m_lbItems.m_lItems.num)
            {
                m_lbItems.AddControls(lItems, FALSE, TRUE, FALSE);
                m_lbItems.m_cScrollBar.SetCurValue(0);
            }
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
            m_lbItems.ClearItems();
            CExoString sEmpty("");
            m_lblSlotname.m_cText.m_cParams.SetText(sEmpty);
        }
    }
}
// PC 0x006B91C0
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
void CSWGuiContainer::HandleInputEvent(int nEvent, int nState)  // PC 0x006B92F0  Xbox 0x000EE040
{
    if (nState != 0)
    {
        switch (nEvent)
        {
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
                g_pAppManager->m_pClientExoApp->GetInGameGui()->HideContainerGui();
            }
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            g_pAppManager->GetClientExoApp()->GetSWCMessage()->
                SendPlayerToServerGuiContainer_Close(m_oidContainer, FALSE);
            g_pAppManager->m_pClientExoApp->GetInGameGui()->HideContainerGui();
            break;
        case GUIEVENT_X_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            if (m_nGiveModeFlags & GIVE_MODE_ACTIVE)
            {
#ifdef _XBOX
                SetupGiveMode();
#else
                SetupGiveMode(FALSE);
#endif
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
void CSWGuiInGameEquip::UpdateInventory()  // PC 0x006B9970  Xbox 0x000EC730
{

    CSWSItem* pItem = NULL;
    CSWCItem* pClientItem = NULL;
    CResRef resIcon;
    BOOL bDoubleWeapon = FALSE;
    BOOL bUnarmed = FALSE;
    OBJECT_ID oidItem;

    m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(
        GetIcon(LEFTHAND_ITEM_INDEX), FALSE);
    m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;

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
            switch (nSlot)
            {
            case LEFTHAND_ITEM_INDEX:
                pDamage = &m_lblAtkl;
                pToHit = &m_lblTohitl;
                bOffHand = TRUE;
            case RIGHTHAND_ITEM_INDEX:
                if (bDouble && !bDoubleWeapon)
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
                    BOOL bDamageBonus = FALSE;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, pItem, nMinimum, nMaximum, bOffHand, TRUE);
                    if (nMinimum)
                        sDamage.Format("%d-%d", nMinimum, nMaximum);
                    int nBaseMinimum = 0;
                    int nBaseMaximum = 0;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, pItem, nBaseMinimum, nBaseMaximum, bOffHand, FALSE);
                    if (nMinimum > nBaseMinimum || nMaximum > nBaseMaximum)
                        bDamageBonus = TRUE;
                    if (nSlot == RIGHTHAND_ITEM_INDEX &&
                        (pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED ||
                         pItem->GetBaseItem()->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON))
                    {
                        m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
                        m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                    }
                    pDamage->m_cText.m_cParams.SetText(sDamage);
                    if (bDamageBonus)
                        pDamage->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_GREEN);
                    else
                        pDamage->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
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
                    if (nAttackBonus > pCreature->GetStats()->GetBaseAttackBonus())
                        pToHit->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_GREEN);
                    else
                        pToHit->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                }
                break;
            }
            if (!bDouble || nSlot == RIGHTHAND_ITEM_INDEX)
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
            bChanged = TRUE;
        }
        else
        {
            switch (nSlot)
            {
            case RIGHTHAND_ITEM_INDEX:
            {
                bChanged = TRUE;
                bUnarmed = TRUE;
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
                    m_lblAtkr.m_cText.m_cParams.SetText(sDamage);
                    CExoString sToHit;
                    int nAttackBonus = pCreature->GetStats()->GetMeleeAttackBonus(FALSE, TRUE, FALSE, FALSE);
                    if (nAttackBonus > 0)
                        sToHit.Format("+%d", nAttackBonus);
                    else
                        sToHit.Format("%d", nAttackBonus);
                    m_lblTohitr.m_cText.m_cParams.SetText(sToHit);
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
                    m_lblAtkl.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                    m_lblTohitl.m_cText.m_cParams.SetText("");
                    m_lblTohitl.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                    break;
                case RIGHTHAND_ITEM_INDEX:
                    m_lblAtkr.m_cText.m_cParams.SetText("");
                    m_lblAtkr.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                    m_lblTohitr.m_cText.m_cParams.SetText("");
                    m_lblTohitr.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                    break;
                }
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(GetIcon(nSlot), FALSE);
                bChanged = TRUE;
            }
        }
        if (bChanged && m_pActiveControl == &m_aSlotButtons[nSlot])
            OnEnterSlot(m_pActiveControl);
    }

    CExoString sDefense(m_pCreature->GetServerCreature()->GetArmorClass());
    m_lblDef.m_cText.m_cParams.SetText(sDefense);
    CExoString sVitality;
    sVitality.Format("%d/%d", m_pCreature->GetServerCreature()->GetCurrentHitPoints(),
                     m_pCreature->GetServerCreature()->GetMaxHitPoints());
    m_lblVitality.m_cText.m_cParams.SetText(sVitality);
    if (m_lblVitality.m_cText.GetIdealHeight() > m_lblVitality.m_cText.GetFontHeight())
    {
        sVitality.Format("%d/ %d", m_pCreature->GetStats()->GetCurrentHitPoints(),
                         m_pCreature->GetStats()->GetMaxHitPoints());
        m_lblVitality.m_cText.m_cParams.SetText(sVitality);
    }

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
            case INVENTORY_SLOT_RIGHTHAND:
                m_lblAtkr.m_cText.m_cParams.SetText(sPending);
                m_lblTohitr.m_cText.m_cParams.SetText(sPending);
                if (m_lblAtkl.m_cText.m_cParams.m_sText != "")
                {
                    m_lblAtkl.m_cText.m_cParams.SetText(sPending);
                    m_lblTohitl.m_cText.m_cParams.SetText(sPending);
                }
                break;
            case INVENTORY_SLOT_ARMOUR:
                m_lblDef.m_cText.m_cParams.SetText(sPending);
                break;
            case INVENTORY_SLOT_LEFTHAND:
                m_lblTohitr.m_cText.m_cParams.SetText(sPending);
                m_lblAtkl.m_cText.m_cParams.SetText(sPending);
                m_lblTohitl.m_cText.m_cParams.SetText(sPending);
                break;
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
                m_lblDef.m_cText.m_cParams.SetText(sPending);
                m_lblVitality.m_cText.m_cParams.SetText(sPending);
                break;
            }
        }
        else
            m_nPendingSlot = 0;
    }
}
// PC 0x006BA3F0  Xbox 0x000EDC80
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
                        m_aoidEquippedItems[GetSlotItemIdIndex(m_nSelectedSlot)];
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
                if (g_pAppManager->m_pClientExoApp->GetInGameGui()->HideSWInGameGui())
#else
                if (g_pAppManager->m_pClientExoApp->GetInGameGui()->HideSWInGameGui(FALSE))
#endif
                {
#ifdef _XBOX
                    g_pAppManager->m_pClientExoApp->SetInputClass(INPUT_CLASS_GAME);
#else
                    g_pAppManager->m_pClientExoApp->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
                }
            }
            break;

        case GUIEVENT_START_BUTTON:
            if (!m_bDescriptionShown)
            {
#ifdef _XBOX
                if (g_pAppManager->m_pClientExoApp->GetInGameGui()->HideSWInGameGui())
#else
                if (g_pAppManager->m_pClientExoApp->GetInGameGui()->HideSWInGameGui(FALSE))
#endif
                {
#ifdef _XBOX
                    g_pAppManager->m_pClientExoApp->SetInputClass(INPUT_CLASS_GAME);
#else
                    g_pAppManager->m_pClientExoApp->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
                }
            }
            break;

        case GUIEVENT_NEXT_CHARACTER:
            if (!m_bDescriptionShown)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                CSWServerInfo* pInfo =
                    (CSWServerInfo*)g_pAppManager->m_pServerExoApp->GetServerInfo();
                if (pInfo->m_bPartyPicking)
                {
                    BOOL bFound = FALSE;
                    for (int nCharacter = m_nCharacter + 1;
                         nCharacter < CSWPartyTable::MAX_NPCS && !bFound;
                         nCharacter++)
                    {
                        if (g_pAppManager->m_pServerExoApp->GetPartyTable()
                                ->GetIsNPCAvailable(nCharacter))
                        {
                            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
                            OBJECT_ID oidNPC =
                                g_pAppManager->m_pServerExoApp->GetPartyTable()
                                    ->GetNPCObject(nCharacter, FALSE, TRUE);
                            CSWCCreature* pCreature = pClient->GetCreatureByGameObjectID(
                                pClient->ServerToClientObjectId(oidNPC));
                            if (pCreature != NULL)
                            {
                                SetCharacter(pCreature);
                                m_nCharacter = nCharacter;
                                bFound = TRUE;
                            }
                        }
                    }
                    if (!bFound)
                    {
                        m_nCharacter = -1;
                        SetCharacter(g_pAppManager->m_pClientExoApp->GetSWParty()
                                         ->GetPlayerCharacter());
                    }
                }
                else
                {
                    g_pAppManager->m_pClientExoApp
                        ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, 1);
                    SetCharacter(g_pAppManager->m_pClientExoApp->GetSWParty()
                                     ->GetPlayerCharacter());
                }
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
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006BA820
void CSWGuiInGameEquip::OnChangeCharacter(CSWGuiControl* pControl)
{
    int nChange = 1;
    if (pControl->m_bSelected)
    {
        CSWServerInfo* pInfo =
            (CSWServerInfo*)g_pAppManager->m_pServerExoApp->GetServerInfo();
        if (pInfo->m_bPartyPicking)
        {
            char nCharacter = pControl->m_nIndex;
            CSWCCreature* pCreature;
            if (nCharacter == -1)
            {
                pCreature = g_pAppManager->m_pClientExoApp->GetPlayerCreature();
            }
            else
            {
                CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
                OBJECT_ID oidNPC =
                    g_pAppManager->m_pServerExoApp->GetPartyTable()
                        ->GetNPCObject(nCharacter, FALSE, TRUE);
                pCreature = pClient->GetCreatureByGameObjectID(
                    pClient->ServerToClientObjectId(oidNPC));
            }
            if (pCreature)
            {
                if (m_btnCharright.m_bVisible)
                {
                    if (pControl == &m_btnChange1)
                    {
                        m_btnChange1.m_nIndex = m_btnChange2.m_nIndex;
                    }
                }
                else
                {
                    m_btnChange1.m_nIndex = -2;
                }
                m_nCharacter = nCharacter;
                SetCharacter(pCreature);
            }
        }
        else
        {
            if (pControl == &m_btnChange2)
            {
                nChange = 2;
            }
            if (!g_pAppManager->m_pClientExoApp
                    ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, nChange))
            {
                return;
            }
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            CSWParty* pParty = g_pAppManager->m_pClientExoApp->GetSWParty();
            CSWCCreature* pCreature = pParty->GetPlayerCharacter();
            SetCharacter(pCreature);
        }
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
// Dead code: not in the PC executable
int CSWGuiInGameEquip::MapGlobalSlotToGuiSlot(int nSlot)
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
    default: return INVALID_SLOT_ITEM_INDEX;
    }
}
#endif
static inline CServerExoApp* GetServerExoApp()
{
    return g_pAppManager->m_pServerExoApp;
}

#ifdef _XBOX
#include "exoinput.h"
// PC 0x0041A290  Xbox 0x0004CEC0
inline BOOL CSWGuiListBox::IsOversized()
{
    return m_nContentHeight + m_nPadding > m_cItemExtent.m_nHeight &&
           m_lItems.num > 0 && !m_bHideScrollIcon;
}
// PC 0x006BA980  Xbox 0x000EE230
CSWGuiInGameEquip::CSWGuiInGameEquip(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    m_pCreature = NULL;
    m_bDescriptionShown = 0;
    m_bResetItems = 0;
    m_nCharacter = CHARACTER_PLAYER;
    CSWGuiButton btnItem;
    StartLoadFromLayout("equip");
    CExoString sButtonPrefix("BTN_");
    CExoString sLabelPrefix("LBL_");
    for (int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
    {
        InitControl(m_aSlotButtons[nSlot],
                    sButtonPrefix + SLOT_INFO[nSlot].sButton, TRUE);
        InitControl(m_aSlotLabels[nSlot],
                    sLabelPrefix + SLOT_INFO[nSlot].sButton, TRUE);
        m_aSlotButtons[nSlot].AddEvent(GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnSelectSlot);
        m_aSlotButtons[nSlot].AddEvent(GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnEnterSlot);
        m_aSlotButtons[nSlot].m_nIndex = nSlot;
        m_aSlotButtons[nSlot].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 0, 1);
        m_aoidEquippedItems[nSlot] = OBJECT_INVALID;
    }
    sLabelPrefix = "LBL_DESCBORDER";
    for (int nBorder = 0; nBorder < NUM_DESC_BORDERS; nBorder++)
    {
        InitControl(m_aDescBorders[nBorder], sLabelPrefix + CExoString(nBorder + 1), TRUE);
    }
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_lblAtkl, "LBL_ATKL", TRUE);
    InitControl(m_lblTohitl, "LBL_TOHITL", TRUE);
    InitControl(m_lblAtkr, "LBL_ATKR", TRUE);
    InitControl(m_lblTohitr, "LBL_TOHITR", TRUE);
    InitControl(m_lblDef, "LBL_DEF", TRUE);
    InitControl(m_lblVitality, "LBL_VITALITY", TRUE);
    InitControl(m_lbDesc, "LB_DESC", TRUE);
    m_lbDesc.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_lblPortrait, "LBL_PORTRAIT", TRUE);
    InitControl(m_lblAttackInfo, "LBL_ATTACK_INFO", TRUE);
    InitControl(m_lblDefInfo, "LBL_DEF_INFO", TRUE);
    InitControl(m_lblTxtbar, "LBL_TXTBAR", TRUE);
    InitControl(m_lblPortBord, "LBL_PORT_BORD", TRUE);
    InitControl(m_lblTohit, "LBL_TOHIT", TRUE);
    InitControl(m_lblDamage, "LBL_DAMAGE", TRUE);
    InitControl(m_lblSlotname, "LBL_SLOTNAME", TRUE);
    InitControl(m_lblEquip, "LBL_EQUIP", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblStart, "LBL_START", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblSelecttitle, "LBL_SELECTTITLE", TRUE);
    InitControl(m_lblBlack, "LBL_BLACK", TRUE);
    InitControl(m_lblDownarrow, "LBL_DOWNARROW", TRUE);
    InitControl(m_lblUparrow, "LBL_UPARROW", TRUE);
    for (int nRow = 0; nRow < NUM_ITEM_ROWS; nRow++)
    {
        InitControl(btnItem, CExoString("BTN_ITEM") + CExoString(nRow + 1), FALSE);
        m_aItemRows[nRow].Initialize(btnItem.m_cText, btnItem.m_cBorder,
                                     btnItem.m_cHilite,
                                     btnItem.m_cExtent.m_nWidth, TRUE);
        m_aItemRows[nRow].SetExtent(btnItem.m_cExtent);
        m_aItemRows[nRow].AddEvent(GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnItemSelected);
        m_aItemRows[nRow].AddEvent(GUIEVENT_A_BUTTON, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnOKPressed);
        m_aItemRows[nRow].AddEvent(GUIEVENT_START_BUTTON, this,
            (CSWGuiHandler)&CSWGuiInGameEquip::OnOKPressed);
        m_aItemRows[nRow].m_nClickSound = CSWGuiControl::GUISOUND_NONE;
        AddControl(&m_aItemRows[nRow]);
    }
    StopLoadFromLayout();
    m_lblAtkl.m_cText.m_cParams.SetText("");
    m_lblAtkr.m_cText.m_cParams.SetText("");
    m_lblTohitl.m_cText.m_cParams.SetText("");
    m_lblTohitr.m_cText.m_cParams.SetText("");
    m_lblDef.m_cText.m_cParams.SetText("");
    for (int nItemRow = 0; nItemRow < NUM_ITEM_ROWS; nItemRow++)
    {
        for (int nDirection = 0; nDirection < 4; nDirection++)
        {
            m_aItemRows[nItemRow].SetMoveToControl(nDirection, NULL);
        }
    }
    m_lblDownarrow.m_cBorder.m_cParams.m_fRotation = 180.0f;
    m_cDescriptionText.Initialize(m_lbDesc.m_pProtoItem->m_cExtent,
                                  (CSWGuiLabel*)m_lbDesc.m_pProtoItem);
    ShowDescription(FALSE);
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_aSlotButtons[ARMOUR_ITEM_INDEX], FALSE);
}
// PC 0x006B8840  Xbox 0x000EBF30
CSWGuiInGameEquip::~CSWGuiInGameEquip()
{
    m_lbDesc.ClearItems();
    m_lItems.RemoveAll();
}
// PC 0x006BB510  Xbox 0x000ED8E0
void CSWGuiInGameEquip::Draw(float fElapsed)
{
    if (m_nCharacter == CHARACTER_PLAYER)
    {
        SetCharacter(g_pAppManager->m_pClientExoApp->GetSWParty()->GetPlayerCharacter());
    }
    if (!m_bDescriptionShown)
    {
        UpdateInventory();
    }
    CSWGuiPanel::Draw(fElapsed);
}
// PC 0x006BB530  Xbox 0x000ED920
void CSWGuiInGameEquip::OnPanelAdded()
{
    m_nCharacter = CHARACTER_PLAYER;
    SetCharacter(g_pAppManager->m_pClientExoApp->GetSWParty()->GetPlayerCharacter());
    m_lblBlack.SetShown(g_pAppManager->m_pClientExoApp->GetSWParty()->GetNumCharacters() > 1 ||
                        g_pAppManager->m_pServerExoApp->GetServerInfo()->m_bPartyPicking);
    OnEnterSlot(m_pActiveControl);
}
// PC 0x006B8E10  Xbox 0x000ED980
void CSWGuiInGameEquip::OnPanelRemoved()
{
    if (m_bDescriptionShown)
    {
        CloseDescription();
    }
    m_lItems.RemoveAll();
}
// PC 0x006B7590  Xbox 0x000EB920
void CSWGuiInGameEquip::SetCharacter(CSWCCreature* pCreature)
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
        else
        {
            m_lblPortrait.m_cBorder.m_cParams.SetFillImage("", FALSE);
        }
    }

    if (m_pCreature)
    {
        CResRef* pPortrait = &m_pCreature->GetPortrait(1);
        m_lblPortrait.m_cBorder.m_cParams.SetFillImage(
            *pPortrait, FALSE);
    }
}
// PC 0x006B56B0  Xbox 0x000EA140
void CSWGuiInGameEquip::SetDescription(const CExoString& sDescription)
{
    m_cDescriptionText.m_cText.m_cParams.SetText(sDescription);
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
// PC 0x006B7680  Xbox 0x000EA240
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
        m_lblVitality.SetShown(FALSE);
        m_lblAttackInfo.SetShown(FALSE);
        m_lblDefInfo.SetShown(FALSE);
        m_lblTxtbar.SetShown(FALSE);
        m_lblPortBord.SetShown(FALSE);
        m_lblPortrait.SetShown(FALSE);
        m_lblTohit.SetShown(FALSE);
        m_lblDamage.SetShown(FALSE);
        m_lblSlotname.SetShown(FALSE);
        m_lblBlack.SetShown(FALSE);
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
        m_lblVitality.SetShown(TRUE);
        m_lblAttackInfo.SetShown(TRUE);
        m_lblDefInfo.SetShown(TRUE);
        m_lblTxtbar.SetShown(TRUE);
        m_lblPortBord.SetShown(TRUE);
        m_lblPortrait.SetShown(TRUE);
        m_lblTohit.SetShown(TRUE);
        m_lblDamage.SetShown(TRUE);
        m_lblSlotname.SetShown(TRUE);
        m_lblBlack.SetShown(g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1);
    }
}
// PC 0x006B7920  Xbox 0x000EA530
void CSWGuiInGameEquip::OnItemSelected(CSWGuiControl* pControl)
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
// PC 0x006B7E30  Xbox 0x000ECF70
void CSWGuiInGameEquip::CloseDescription()
{
    ShowDescription(FALSE);
    m_bDescriptionShown = 0;
    SetActiveControl(m_pDescribedControl, FALSE);
    OnEnterSlot(m_pActiveControl);

    m_lblSelecttitle.m_cText.m_cParams.SetText("");
}
// PC 0x006B8EB0  Xbox 0x000ED9D0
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
            TUTORIAL_PRESS_A_ON_EQUIP_SCREEN, OBJECT_INVALID, OBJECT_INVALID, 0);
    }
}
// PC 0x006BA3F0  Xbox 0x000EDC80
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
            else if (g_pAppManager->m_pClientExoApp->GetInGameGui()->HideSWInGameGui())
            {
                g_pAppManager->m_pClientExoApp->SetInputClass(INPUT_CLASS_GAME);
            }
            break;

        case GUIEVENT_START_BUTTON:
            if (!m_bDescriptionShown)
            {
                if (g_pAppManager->m_pClientExoApp->GetInGameGui()->HideSWInGameGui())
                {
                    g_pAppManager->m_pClientExoApp->SetInputClass(INPUT_CLASS_GAME);
                }
            }
            break;

        case GUIEVENT_BLACK_BUTTON:
            if (!m_bDescriptionShown)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                CServerInfo* pInfo = g_pAppManager->m_pServerExoApp->GetServerInfo();
                if (pInfo->m_bPartyPicking)
                {
                    BOOL bFound = FALSE;
                    for (int nCharacter = m_nCharacter + 1;
                         nCharacter < CSWPartyTable::MAX_NPCS && !bFound;
                         nCharacter++)
                    {
                        if (g_pAppManager->m_pServerExoApp->GetPartyTable()
                                ->GetIsNPCAvailable(nCharacter))
                        {
                            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
                            OBJECT_ID oidNPC =
                                g_pAppManager->m_pServerExoApp->GetPartyTable()
                                    ->GetNPCObject(nCharacter, FALSE, TRUE);
                            CSWCCreature* pCreature = pClient->GetCreatureByGameObjectID(
                                pClient->ServerToClientObjectId(oidNPC));
                            if (pCreature != NULL)
                            {
                                SetCharacter(pCreature);
                                m_nCharacter = nCharacter;
                                bFound = TRUE;
                            }
                        }
                    }
                    if (!bFound)
                    {
                        m_nCharacter = CHARACTER_PLAYER;
                        SetCharacter(g_pAppManager->m_pClientExoApp->GetSWParty()
                                         ->GetPlayerCharacter());
                    }
                }
                else
                {
                    g_pAppManager->m_pClientExoApp
                        ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE);
                    SetCharacter(g_pAppManager->m_pClientExoApp->GetSWParty()
                                     ->GetPlayerCharacter());
                }
                OnEnterSlot(m_pActiveControl);
            }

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
        }
    }
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// Xbox 0x000EBA20
void CSWGuiInGameEquip::SetItemRows(int nTopItem, int nSelectedItem)
{
    int nRows = m_lItems.num > NUM_ITEM_ROWS ? NUM_ITEM_ROWS : m_lItems.num;
    m_nTopItem = nTopItem;
    m_nSelectedItem = nSelectedItem;
    int nRow;
    for (nRow = 0; nRow < nRows; nRow++)
    {
        m_aItemRows[nRow].SetItem(m_lItems[nTopItem + nRow].m_oidItem,
                                  m_lItems[nTopItem + nRow].m_bEquipped, 0);
        m_aItemRows[nRow].SetCanUse(m_lItems[nTopItem + nRow].m_nCanUse);
        m_aItemRows[nRow].SetShown(TRUE);
    }
    for (nRow = nRows; nRow < NUM_ITEM_ROWS; nRow++)
    {
        m_aItemRows[nRow].SetShown(FALSE);
    }
    m_lblUparrow.SetShown(m_nTopItem != 0);
    m_lblDownarrow.SetShown(m_nTopItem + nRows < m_lItems.num);
    if (m_bDescriptionShown && nSelectedItem != -1)
    {
        SetActiveControl(NULL, FALSE);
        if (m_lItems.num != 0)
        {
            SetActiveControl(&m_aItemRows[nSelectedItem - nTopItem], TRUE);
        }
    }
}
// Xbox 0x000EBB80
void CSWGuiInGameEquip::SelectNextItem()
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
// Xbox 0x000EBBE0
void CSWGuiInGameEquip::ScrollItemsDown()
{
    if (m_nTopItem + NUM_ITEM_ROWS < m_lItems.num)
    {
        SetItemRows(m_nTopItem + 1, -1);
    }
}
// Xbox 0x000EBC00
void CSWGuiInGameEquip::SelectPreviousItem()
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
// Xbox 0x000EBC60
void CSWGuiInGameEquip::ScrollItemsUp()
{
    if (m_nTopItem > 0)
    {
        SetItemRows(m_nTopItem - 1, -1);
    }
}
// PC 0x006B9970  Xbox 0x000EC730
void CSWGuiInGameEquip::UpdateInventory()
{

    CSWSItem* pItem = NULL;
    CSWCItem* pClientItem = NULL;
    CResRef resIcon;
    BOOL bDoubleWeapon = FALSE;
    BOOL bUnarmed = FALSE;
    OBJECT_ID oidItem;

    m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(
        GetIcon(LEFTHAND_ITEM_INDEX), FALSE);
    m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;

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
            switch (nSlot)
            {
            case LEFTHAND_ITEM_INDEX:
                pDamage = &m_lblAtkl;
                pToHit = &m_lblTohitl;
                bOffHand = TRUE;
            case RIGHTHAND_ITEM_INDEX:
                if (bDouble && !bDoubleWeapon)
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
                    BOOL bDamageBonus = FALSE;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, pItem, nMinimum, nMaximum, bOffHand, TRUE);
                    if (nMinimum)
                        sDamage.Format("%d-%d", nMinimum, nMaximum);
                    int nBaseMinimum = 0;
                    int nBaseMaximum = 0;
                    pCreature->GetStats()->GetTotalDamageRange(
                        pCreature, pItem, nBaseMinimum, nBaseMaximum, bOffHand, FALSE);
                    if (nMinimum > nBaseMinimum || nMaximum > nBaseMaximum)
                        bDamageBonus = TRUE;
                    if (nSlot == RIGHTHAND_ITEM_INDEX &&
                        (pItem->GetBaseItem()->m_nWeaponSize == CSWBaseItem::WEAPON_SIZE_TWO_HANDED ||
                         pItem->GetBaseItem()->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON))
                    {
                        m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
                        m_aSlotLabels[LEFTHAND_ITEM_INDEX].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                    }
                    pDamage->m_cText.m_cParams.SetText(sDamage);
                    if (bDamageBonus)
                        pDamage->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_GREEN);
                    else
                        pDamage->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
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
                    if (nAttackBonus > pCreature->GetStats()->GetBaseAttackBonus())
                        pToHit->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_GREEN);
                    else
                        pToHit->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                }
                break;
            }
            if (!bDouble || nSlot == RIGHTHAND_ITEM_INDEX)
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(resIcon, FALSE);
            bChanged = TRUE;
        }
        else
        {
            switch (nSlot)
            {
            case RIGHTHAND_ITEM_INDEX:
            {
                bUnarmed = TRUE;
                bChanged = TRUE;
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
                    m_lblAtkr.m_cText.m_cParams.SetText(sDamage);
                    CExoString sToHit;
                    int nAttackBonus = pCreature->GetStats()->GetMeleeAttackBonus(FALSE, TRUE, FALSE, FALSE);
                    if (nAttackBonus > 0)
                        sToHit.Format("+%d", nAttackBonus);
                    else
                        sToHit.Format("%d", nAttackBonus);
                    m_lblTohitr.m_cText.m_cParams.SetText(sToHit);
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
                    m_lblAtkl.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                    m_lblTohitl.m_cText.m_cParams.SetText("");
                    m_lblTohitl.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                    break;
                case RIGHTHAND_ITEM_INDEX:
                    m_lblAtkr.m_cText.m_cParams.SetText("");
                    m_lblAtkr.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                    m_lblTohitr.m_cText.m_cParams.SetText("");
                    m_lblTohitr.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
                    break;
                }
                m_aSlotLabels[nSlot].m_cBorder.m_cParams.SetFillImage(GetIcon(nSlot), FALSE);
                bChanged = TRUE;
            }
        }
        if (bChanged && m_pActiveControl == &m_aSlotButtons[nSlot])
            OnEnterSlot(m_pActiveControl);
    }

    CExoString sDefense(m_pCreature->GetStats()->GetArmorClass(0));
    m_lblDef.m_cText.m_cParams.SetText(sDefense);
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
// PC 0x006B9470  Xbox 0x000EC1F0
void CSWGuiInGameEquip::OnEnterSlot(CSWGuiControl* pControl)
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
                    cEntry.m_oidItem = pClientItem->GetId();
                    cEntry.m_nCanUse = nCanUse;
                    cEntry.m_bEquipped = 0;
                    lItems.Add(cEntry);
                }
            }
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
                bItems ? CGuiInGame::COLOR_BLUE : CGuiInGame::DISABLED_TEXT);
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
// Xbox 0x000EAFF0
void CSWGuiInGameItemEntry::RefreshItem()
{
    SetItem(m_oidItem, m_bEquipped, m_bUnavailable);
}
#endif

#ifdef _XBOX
// PC 0x006B9160  Xbox 0x000EDEA0
void CSWGuiInGameEquip::OnOKPressed(CSWGuiControl* pControl)
{
    CSWGuiInGameItemEntry* pEntry = (CSWGuiInGameItemEntry*)pControl;
    if (pEntry->m_bSelected)
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        OBJECT_ID oidItem = pEntry->GetItem();
        OBJECT_ID oidEquipped = m_pCreature->GetEquippedItemID(m_nSelectedSlot);
        unsigned char nCanUse = pEntry->GetCanUse();
        switch (nCanUse)
        {
        case CSWGuiInGameItemEntry::CAN_USE:
        case CSWGuiInGameItemEntry::CAN_USE_EQUIPPED:
            if (oidItem != oidEquipped)
            {
                if (oidItem != OBJECT_INVALID)
                {
                    if (m_nCharacter == CHARACTER_PLAYER &&
                        m_nSelectedSlot == INVENTORY_SLOT_RIGHTHAND)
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
                    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_SELECT);
                    if (m_nCharacter != CHARACTER_PLAYER)
                    {
                        EquipItem(oidItem, m_nSelectedSlot, TRUE);
                    }
                    else
                    {
                        g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInventory_Equip(
                            oidItem, m_nSelectedSlot);
                    }
                }
                else
                {
                    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_INVENTORY_DROP);
                    if (m_nCharacter != CHARACTER_PLAYER)
                    {
                        UnequipItem(oidEquipped, TRUE);
                    }
                    else
                    {
                        g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInventory_Unequip(
                            oidEquipped, OBJECT_INVALID);
                    }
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
        }
    }
}
#endif
