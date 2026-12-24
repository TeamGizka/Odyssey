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

static inline void TraceTutorialMessage();
#define SWGUIINGAMETUTORIALBOX_TRACE() TraceTutorialMessage()
// PC 0x006AA040  Xbox 0x000DCD60
void CSWGuiTutorialBox::SetMessage(unsigned long nStrRef)
{
    CExoString sMessage = g_pTlkTable->GetSimpleString(nStrRef);
    g_pTlkTable->ParseStr(sMessage);
    CSWGuiMessageBox::SetMessage(sMessage);
}
// PC 0x006AA0D0  Xbox 0x000DCDF0
int CSWGuiTutorialBox::SetTutorialInstigator(OBJECT_ID oidInstigator,
                                             OBJECT_ID oidTarget,
                                             unsigned long nActionParam)
{
    m_oidInstigator = oidInstigator;
    m_oidTarget = oidTarget;
    m_nActionParam = nActionParam;
    return nActionParam;
}
// PC 0x006AA1A0  Xbox 0x000DCE20
BOOL CSWGuiTutorialBox::TutorialReasonIsValid(unsigned char nReason)
{
    SWGUIINGAMETUTORIALBOX_TRACE();
    bool bMissing;
    {
        CExoString sColumn("Message0");
        CTwoDimArrays* p2DArrays = g_pRules->Get2DArrays();
        EXOXBOXASSERT(p2DArrays->m_pTutorial);
        C2DA* pTutorial = p2DArrays->m_pTutorial;
        int nValue;
        bMissing = pTutorial->GetINTEntry(nReason, sColumn, &nValue) == FALSE;
    }
    return !bMissing;
}
// PC 0x006AA230  Xbox 0x000DCEC0
void CSWGuiTutorialBox::MessageBoxUnpause(CSWGuiControl* pControl)
{
    SWGUIINGAMETUTORIALBOX_TRACE();
    if (!m_bWasPausedByCombat)
    {
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, CGuiInGame::PAUSE_REASON_TUTORIAL, FALSE);
    }
    m_bWasPausedByCombat = FALSE;
}
// PC 0x006AA260  Xbox 0x000DCEF0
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
// PC 0x006AA2C0  Xbox 0x000DCF50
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
// PC 0x006AA350  Xbox 0x000DCFE0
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
// PC 0x006AA3D0  Xbox 0x000DD060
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
// PC 0x006AA440  Xbox 0x000DD0D0
void CSWGuiTutorialBox::PerformPlayerFlourishWeapons(CSWGuiControl* pControl)
{
    MessageBoxUnpause(NULL);
    g_pAppManager->GetClientExoApp()->PlayerFlourishWeapons();
}
// PC 0x006AA480  Xbox 0x000DD110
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
// PC 0x006AA520  Xbox 0x000DD1B0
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
    SWGUIINGAMETUTORIALBOX_TRACE();
    BOOL bPaused = g_pAppManager->GetClientExoApp()->GetPausedByCombat();
    m_bWasPausedByCombat = bPaused;
    if (!bPaused)
    {
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(TRUE, CGuiInGame::PAUSE_REASON_TUTORIAL, FALSE);
    }
}
// PC 0x006AA590  Xbox 0x000DD220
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
// PC 0x006AA590  Xbox 0x000DD270
void CSWGuiTutorialBox::PerformCombatXButton(CSWGuiControl* pControl)
{
    MessageBoxUnpause(NULL);
#ifdef _XBOX
    CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
    pInGame->m_pMainInterface->OnCombatXButton(GUIEVENT_X_BUTTON);
#else
    g_pAppManager->GetClientExoApp()->GetInGameGui();
#endif
}
// PC 0x006AA5D0  Xbox 0x000DD2C0
void CSWGuiTutorialBox::PerformCombatYButton(CSWGuiControl* pControl)
{
    MessageBoxUnpause(NULL);
    g_pAppManager->GetClientExoApp()->GetInGameGui()
        ->m_pMainInterface->OnCombatYButton();
}
// PC 0x006AA620  Xbox 0x000DD310
void CSWGuiTutorialBox::PerformReturnToBase(CSWGuiControl* pControl)
{
    MessageBoxUnpause(NULL);
    ((CSWGuiInGameMap*)g_pAppManager->GetClientExoApp()->GetInGameGui()
         ->GetGuiInGameScreenPanel(6))
        ->OnXButton(NULL);
}
// PC 0x006AA670  Xbox 0x000DD360
int CSWGuiTutorialBox::SetNextMessage()
{
    SWGUIINGAMETUTORIALBOX_TRACE();
    CExoString sColumn;
    CExoString sIconResRef;
    unsigned long nStrRef = 0;
    sColumn.Format("Message%i", m_nMessageIndex);
    m_nMessageIndex++;
    CTwoDimArrays* p2DArrays = g_pRules->Get2DArrays();
    EXOXBOXASSERT(p2DArrays->m_pTutorial);
    C2DA* pTutorial = p2DArrays->m_pTutorial;
    if (pTutorial->GetINTEntry(m_nTutorialReason, sColumn, (int*)&nStrRef))
    {
        BOOL bFound;
        sColumn.Format("Message%i", m_nMessageIndex);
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
        if (bFound) { CResRef cIcon(sIconResRef); SetIcon(cIcon); }
#else
        if (bFound) SetIcon(sIconResRef);
#endif
        SetAllowCancel(FALSE);
        SetMessage(nStrRef);
    }
    return nStrRef;
}
// PC 0x006AA100  Xbox 0x000DD7B0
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
// PC 0x006AA860  Xbox 0x000DD540
void CSWGuiTutorialBox::OnPanelAdded()
{
    CSWGuiMessageBox::OnPanelAdded();
    MessageBoxPause(NULL);
}
// PC 0x006AA8A0  Xbox 0x000DD580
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
// PC 0x006AA900  Xbox 0x000DD5E0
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

static inline void TraceTutorialBox();

static inline void TraceTutorialMessage()
{
    TraceTutorialBox();
}

static inline void TraceTutorialBox()
{
}
