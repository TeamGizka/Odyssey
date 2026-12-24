#include "exobase.h"
#include "gameobjectarray.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "exotlktable.h"
#include "exoresman.h"
#include "twodimarray.h"
#include "nwclass.h"
#include "twodimarrays.h"
#include "guiingame.h"
#include "nwcdoor.h"
#include "nwcplaceable.h"
#include "nwccreature.h"
#include "swguiingamemap.h"
#include "swguimaininterfacepc2.h"
#include "swguiingametutorialbox.h"
#include "nwrules.h"
#include "swguiingame.h"
#include "swguiingame.inl"
#include "clientexoappinternal.h"
// PC 0x00735300 GOG 0x00734860 Xbox 0x000EB070
CSWGuiTutorialBox::CSWGuiTutorialBox(CSWGuiManager* pManager)
    : CSWGuiMessageBox(pManager)
{
    m_oidInstigator = OBJECT_INVALID;
    m_oidTarget = OBJECT_INVALID;
    m_nActionParam = 0;
    m_bWasPausedByCombat = FALSE;
    m_nTutorialReason = 0xFF;
    m_nMessageIndex = 0;
#ifdef _XBOX
    m_lblMessage.m_cText.m_cParams.SetFont("fnt_d16x16");
#else
    CResRef cFont("fnt_d16x16");
    m_lblMessage.m_cText.m_cParams.SetBaseFont(cFont);
#endif
    m_nOpenSound = 15;
}
// PC 0x007353A0 GOG 0x007350C0 Xbox 0x000EAE00
void CSWGuiTutorialBox::OnPanelAdded()
{
    CSWGuiMessageBox::OnPanelAdded();
    MessageBoxPause(NULL);
}

// PC 0x00734A90 GOG 0x007347A0 Xbox 0x000EA6D0
void CSWGuiTutorialBox::SetMessage(unsigned long nStrRef)
{
    CExoString sMessage = g_pTlkTable->GetSimpleString(nStrRef);
    g_pTlkTable->ParseStr(sMessage);
    CSWGuiMessageBox::SetMessage(sMessage);
}
// PC 0x00734B20 GOG 0x00734900 Xbox 0x000EA760
BOOL CSWGuiTutorialBox::TutorialReasonIsValid(unsigned char nReason)
{
    bool bMissing;
    {
#ifdef _XBOX
        CExoString sColumn("Message_XBox0");
#else
        CExoString sColumn("Message_PC0");
#endif
        CTwoDimArrays* p2DArrays = g_pRules->Get2DArrays();
        EXOXBOXASSERT(p2DArrays->m_pTutorial);
        C2DA* pTutorial = p2DArrays->m_pTutorial;
        int nValue;
        bMissing = pTutorial->GetINTEntry(nReason, sColumn, &nValue) == FALSE;
    }
    return !bMissing;
}
// PC 0x00734BB0 GOG 0x00734990 Xbox 0x000EA7D0
void CSWGuiTutorialBox::MessageBoxUnpause(CSWGuiControl* pControl)
{
    if (!m_bWasPausedByCombat)
    {
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, CGuiInGame::PAUSE_REASON_TUTORIAL, FALSE);
    }
    m_bWasPausedByCombat = FALSE;
}
// PC 0x00734BE0 GOG 0x00734830 Xbox 0x000EA730
int CSWGuiTutorialBox::SetTutorialInstigator(OBJECT_ID oidInstigator,
                                             OBJECT_ID oidTarget,
                                             unsigned long nActionParam)
{
    m_oidInstigator = oidInstigator;
    m_oidTarget = oidTarget;
    m_nActionParam = nActionParam;
    return nActionParam;
}
// PC 0x00734C10 GOG 0x007349C0 Xbox 0x000EA800
void CSWGuiTutorialBox::PerformCombatFeat(CSWGuiControl* pControl)
{
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
            m_oidInstigator);
    MessageBoxUnpause(NULL);
    if (pCreature != NULL)
    {
        pCreature->PerformCombatFeat(m_nActionParam, pCreature);
    }
}
// PC 0x00734C70 GOG 0x00734A20 Xbox 0x000EA860
void CSWGuiTutorialBox::PerformForcePower(CSWGuiControl* pControl)
{
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
            m_oidInstigator);
    MessageBoxUnpause(NULL);
    if (pCreature != NULL)
    {
        Vector vTarget;
        pCreature->PerformCastSpell(m_nActionParam, pCreature->m_nId, vTarget,
                                    (unsigned char)m_oidTarget, 0, 0, FALSE);
    }
}
// PC 0x00734D00 GOG 0x00734AB0 Xbox 0x000EA8F0
void CSWGuiTutorialBox::PerformUseGrenade(CSWGuiControl* pControl)
{
    CSWCCreature* pInstigator =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
            m_oidInstigator);
    CSWCCreature* pTarget =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
            m_oidTarget);
    MessageBoxUnpause(NULL);
    if (pInstigator != NULL)
    {
        pInstigator->PerformUseHostileItem(m_nActionParam, pTarget);
    }
}
// PC 0x00734D80 GOG 0x00734B30 Xbox 0x000EA970
void CSWGuiTutorialBox::PerformSetMine(CSWGuiControl* pControl)
{
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
            m_oidInstigator);
    MessageBoxUnpause(NULL);
    if (pCreature != NULL)
    {
        pCreature->PerformUseItem(m_oidTarget, 0, OBJECT_INVALID,
                                  pCreature->m_vPosition);
    }
}
// PC 0x00734DF0 GOG 0x00734BA0 Xbox 0x000EA9E0
void CSWGuiTutorialBox::PerformPlayerFlourishWeapons(CSWGuiControl* pControl)
{
    MessageBoxUnpause(NULL);
    g_pAppManager->GetClientExoApp()->PlayerFlourishWeapons();
}
// PC 0x00734E30 GOG 0x00734BE0 Xbox 0x000EAA20
void CSWGuiTutorialBox::PerformBash(CSWGuiControl* pControl)
{
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
            m_oidInstigator);
    MessageBoxUnpause(NULL);
    if (pCreature != NULL)
    {
        if (m_nActionParam != 0)
        {
            CSWCDoor* pDoor = g_pAppManager->GetClientExoApp()
                                  ->GetDoorByGameObjectID(m_oidTarget);
            if (pDoor != NULL)
            {
                pDoor->MenuActionBash(0, pCreature);
            }
        }
        else
        {
            CSWCPlaceable* pPlaceable =
                g_pAppManager->GetClientExoApp()->GetPlaceableByGameObjectID(
                    m_oidTarget);
            if (pPlaceable != NULL)
            {
                pPlaceable->BashPlaceable(0, pCreature);
            }
        }
    }
}
// PC 0x00734ED0 GOG 0x00734C80 Xbox 0x000EAAC0
void CSWGuiTutorialBox::PerformAttack(CSWGuiControl* pControl)
{
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
            m_oidInstigator);
    MessageBoxUnpause(NULL);
    if (pCreature != NULL)
    {
        CSWCCreature* pTarget =
            g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
                m_oidTarget);
        if (pTarget != NULL)
        {
            pTarget->ActionMenuAttack(0, pCreature);
        }
    }
}

// Dead code: not in the PC executable
void CSWGuiTutorialBox::MessageBoxPause(CSWGuiControl* pControl)
{
    BOOL bPaused = g_pAppManager->GetClientExoApp()->GetPausedByCombat();
    m_bWasPausedByCombat = bPaused;
    if (!bPaused)
    {
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(TRUE, CGuiInGame::PAUSE_REASON_TUTORIAL, FALSE);
    }
}
// PC 0x00734F40 GOG 0x00734CF0
void CSWGuiTutorialBox::PerformNonCombatXButton(CSWGuiControl* pControl)
{
    MessageBoxUnpause(NULL);
#ifdef _XBOX
    g_pAppManager->GetClientExoApp()->GetInGameGui()
        ->m_pMainInterface->OnNonCombatXButton();
#else
    g_pAppManager->GetClientExoApp()->GetInGameGui();
#endif
}
// PC 0x00734F40 GOG 0x00734CF0
void CSWGuiTutorialBox::PerformCombatXButton(CSWGuiControl* pControl)
{
    MessageBoxUnpause(NULL);
#ifdef _XBOX
    CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
    pInGame->m_pMainInterface->OnCombatXButton(GUIEVENT_X_BUTTON, FALSE);
#else
    g_pAppManager->GetClientExoApp()->GetInGameGui();
#endif
}
// PC 0x00734F80 GOG 0x00734D30
void CSWGuiTutorialBox::PerformCombatYButton(CSWGuiControl* pControl)
{
    MessageBoxUnpause(NULL);
    g_pAppManager->GetClientExoApp()->GetInGameGui()
        ->m_pMainInterface->OnCombatYButton();
}
// PC 0x00734FD0 GOG 0x00734D80 Xbox 0x000EAC20
void CSWGuiTutorialBox::PerformReturnToBase(CSWGuiControl* pControl)
{
    MessageBoxUnpause(NULL);
    ((CSWGuiInGameMap*)g_pAppManager->GetClientExoApp()->GetInGameGui()
         ->GetGuiInGameScreenPanel(6))
        ->OnXButton(NULL);
}
// PC 0x007353E0 GOG 0x00735100 Xbox 0x000EAE40
void CSWGuiTutorialBox::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
#ifndef _XBOX
        case SWGUI_MESSAGEEVENT_OK:
#endif
        {
            int result = SetNextMessage();
            if (result != 0)
            {
                return;
            }
            break;
        }
        }
    }
    return CSWGuiMessageBox::HandleInputEvent(nEvent, nState);
}
// PC 0x00735440 GOG 0x00735160 Xbox 0x000EAEA0
BOOL CSWGuiTutorialBox::SetTutorialReason(unsigned char nReason)
{
    m_nTutorialReason = nReason;
    m_nMessageIndex = 0;
    if (!SetNextMessage())
    {
        return FALSE;
    }
    switch (nReason)
    {
    case TUTORIAL_USE_COMBAT_FEAT:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformCombatFeat, NULL);
        return TRUE;
    case TUTORIAL_USE_GRENADE:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformUseGrenade, NULL);
        return TRUE;
    case TUTORIAL_SET_MINE:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformSetMine, NULL);
        return TRUE;
    case CClientExoApp::TUTORIAL_USE_FRIENDLY_FORCE_POWER:
    case CClientExoApp::TUTORIAL_USE_HOSTILE_FORCE_POWER:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformForcePower, NULL);
        return TRUE;
    case TUTORIAL_OUT_OF_COMBAT_Y_BUTTON:
        CSWGuiMessageBox::SetCallback(
            this,
            (CSWGuiHandler)&CSWGuiTutorialBox::PerformPlayerFlourishWeapons, NULL);
        return TRUE;
    case CClientExoApp::TUTORIAL_BASH:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformBash, NULL);
        return TRUE;
    case CClientExoApp::TUTORIAL_ATTACK:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformAttack, NULL);
        return TRUE;
    case TUTORIAL_OUT_OF_COMBAT_X_BUTTON:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformNonCombatXButton,
            NULL);
        return TRUE;
    case TUTORIAL_IN_COMBAT_X_BUTTON:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformCombatXButton, NULL);
        return TRUE;
    case TUTORIAL_IN_COMBAT_Y_BUTTON:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformCombatYButton, NULL);
        return TRUE;
    case CClientExoApp::TUTORIAL_RETURN_TO_BASE_BUTTON:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::PerformReturnToBase, NULL);
        return TRUE;
    default:
        CSWGuiMessageBox::SetCallback(
            this, (CSWGuiHandler)&CSWGuiTutorialBox::MessageBoxUnpause, NULL);
        return TRUE;
    }
}
// PC 0x00735020 GOG 0x00734DD0 Xbox 0x000EAC70
int CSWGuiTutorialBox::SetNextMessage()
{
    CExoString sColumn;
    CExoString sIconResRef;
    unsigned long nStrRef = 0;
#ifdef _XBOX
    sColumn.Format("Message_XBox%i", m_nMessageIndex);
#else
    sColumn.Format("Message_PC%i", m_nMessageIndex);
#endif
    m_nMessageIndex++;
    CTwoDimArrays* p2DArrays = g_pRules->Get2DArrays();
    EXOXBOXASSERT(p2DArrays->m_pTutorial);
    C2DA* pTutorial = p2DArrays->m_pTutorial;
    if (pTutorial->GetINTEntry(m_nTutorialReason, sColumn, (int*)&nStrRef))
    {
        BOOL bFound;
#ifdef _XBOX
        sColumn.Format("Message_XBox%i", m_nMessageIndex);
#else
        sColumn.Format("Message_PC%i", m_nMessageIndex);
#endif
        int nNextStrRef;
        p2DArrays = g_pRules->Get2DArrays();
        EXOXBOXASSERT(p2DArrays->m_pTutorial);
        pTutorial = p2DArrays->m_pTutorial;
        if (pTutorial->GetINTEntry(
                m_nTutorialReason, sColumn, &nNextStrRef))
        {
            SetOkButtonMessage(38623);
        }
        else
        {
            SetOkButtonMessage(1580);
        }
        {
            CExoString sIconColumn("Icon");
            p2DArrays = g_pRules->Get2DArrays();
            EXOXBOXASSERT(p2DArrays->m_pTutorial);
            pTutorial = p2DArrays->m_pTutorial;
            bFound = pTutorial->GetCExoStringEntry(
                m_nTutorialReason, sIconColumn, &sIconResRef);
        }
#ifndef _XBOX
        if (bFound &&
            !sIconResRef.CompareNoCase("WHITEBUTTON") &&
            !sIconResRef.CompareNoCase("STARTBUTTON") &&
            !sIconResRef.CompareNoCase("XBUTTON") &&
            !sIconResRef.CompareNoCase("YBUTTON") &&
            !sIconResRef.CompareNoCase("Abutton") &&
            !sIconResRef.CompareNoCase("Backbutton") &&
            !sIconResRef.CompareNoCase("Bbutton") &&
            !sIconResRef.CompareNoCase("Blbutton") &&
            !sIconResRef.CompareNoCase("Whbutton") &&
            !sIconResRef.CompareNoCase("Xbutton") &&
            !sIconResRef.CompareNoCase("Ybutton") &&
            !sIconResRef.CompareNoCase("uibut_Start") &&
            !sIconResRef.CompareNoCase("uibut_X") &&
            !sIconResRef.CompareNoCase("uibut_Y"))
        {
            CResRef cIcon(sIconResRef);
            SetIcon(cIcon);
        }
#else
        if (bFound) SetIcon(sIconResRef);
#endif
        SetAllowCancel(FALSE);
        SetMessage(nStrRef);
    }
    return nStrRef;
}

