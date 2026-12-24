#include "nwcdoor.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "worldtimer.h"
#include "clientaimaster.h"
#include "aurmodel.h"
#include "nwcanimbase.h"
#include "nwmessage.h"
#include "nwsdoor.h"
#include "nwsobject.h"
#include "nwcanimbase.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "exobase.h"
#include "nwcarea.h"
#include "nwsarea.h"
#include "nwccreature.h"
#include "nwccreaturestats.h"
#include "nwskill.h"
#include "swgui.h"
#include "guiingame.h"
#include "aurcamera.h"
#include "aurscene.h"
#include "nwsitem.h"
#include "nwscreature.h"
#include "nwitem.h"
#include "serverexoapp.h"
#include "../../libsource/AURORA/aurpointer.h"
#include "clientexoappinternal.h"

#include <math.h>
#ifdef _XBOX
#include "aurdraw.h"
#endif
// PC 0x0069CF50 GOG 0x0069CD30 Xbox 0x0009F220
void CSWCDoor::UnloadModel(unsigned char nModel)
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel(nModel);
    }
}
// PC 0x006DBDD0 GOG 0x006DBA90
#ifndef _XBOX
void CSWCDoor::GetUseItems(CSWCCreature* pCreature,
                           CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    CSWSCreature* pServerCreature = pCreature->GetServerCreature();
    int nFirstAction = lstActions.num;
    if (m_bLockable && pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_SECURITY))
    {
        if (pServerCreature != NULL)
            pServerCreature->GetSpikeDetails(lstActions, 1);
        for (int i = nFirstAction; i < lstActions.num; i++)
        {
            lstActions[i].m_pfnAction =
                (PFNMENUACTION)&CSWCObject::MenuActionUseSecuritySpike;
            lstActions[i].m_oidTarget = GetId();
        }
    }
}
#endif
// PC 0x006DB510 GOG 0x006DB100 Xbox 0x0009D260
CSWCDoor::CSWCDoor()
    : CSWCObject(CGameObject::OBJECT_TYPE_DOOR)
{
    unsigned long nDay;
    unsigned long nTime;

    m_nCurrentAnimation = DOOR_ANIMATION_CLOSED;
    g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    m_nLastUpdateDay = nDay;
    m_nLastUpdateTime = nTime;
    m_bLockable = FALSE;
    m_bNoVisibleModel = FALSE;
    m_bTrapDetected = FALSE;
    m_bTrap = FALSE;
    m_bLocked = FALSE;
    m_bNotBlastable = FALSE;
    m_bHilighted = FALSE;
    m_bAreaTransition = FALSE;
    m_bUseable = TRUE;
    m_nAppearanceType = INITIAL_APPEARANCE_TYPE;
    m_nGenericType = INITIAL_GENERIC_TYPE;
    m_sModel = "";
    m_nDoorData = 0;
    m_bStatic = FALSE;
}
// PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
void CSWCDoor::HilightDoor(BOOL)
{
}

// Dead code: not in the PC executable
void CSWCDoor::SetMineIcon(unsigned char nIcon)
{
}
// PC 0x006DB630 GOG 0x006DB250 Xbox 0x0009D340
void CSWCDoor::SetIsAreaTransition(BOOL bAreaTransition)
{
    if (!bAreaTransition)
    {
        CAurObject* pModel = GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
        if (pModel != NULL)
        {
            pModel->Amputate("trans");
        }
    }
    m_bAreaTransition = bAreaTransition;
}
// PC 0x006DB670 GOG 0x006DB290 Xbox 0x0009D380
BOOL CSWCDoor::SetAnimationWithoutTrigger(unsigned short nAnimation)
{
    m_nCurrentAnimation = nAnimation;
    if (AnimationLooping(nAnimation))
    {
        SetLoopingAnimation(nAnimation);
    }
    return m_pAnimBase->SetAnimation(nAnimation, 0.0f, 0, 0);
}
// PC 0x006DB6B0 GOG 0x006DB2D0 Xbox 0x0009D3C0
void CSWCDoor::SetState(unsigned char nState)
{
    CAurObject* pModel = GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
    m_nState = nState;
    if (pModel != NULL)
    {
        if (nState != 0)
        {
            if (nState > 0 && nState <= 3)
            {
                pModel->SetIgnoreHitCheck(1);
            }
        }
        else
        {
            pModel->SetIgnoreHitCheck(0);
        }
    }
}
// PC 0x006DB700 GOG 0x006DB320 Xbox 0x0009D410
void CSWCDoor::DoorSaber(OBJECT_ID oidDoor, CSWCCreature* pCreature)
{
    if (pCreature != NULL)
    {
        pCreature->ClearAllActions();
    }
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    pMessage->SendPlayerToServerInput_DoorSaber(m_nId);
}
// PC 0x006DB730 GOG 0x006DB350 Xbox 0x0009D440
void CSWCDoor::ToggleDoorState(OBJECT_ID oidDoor, CSWCCreature* pCreature)
{
    if (pCreature != NULL)
    {
        pCreature->ClearAllActions();
    }
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (m_nCurrentAnimation == DOOR_ANIMATION_CLOSED)
    {
        pMessage->SendPlayerToServerInput_ChangeDoorState(m_nId, 10021);
        g_pAppManager->GetClientExoApp()->DelayNextEnemyAutoPause();
    }
    else if (m_nCurrentAnimation == DOOR_ANIMATION_OPEN1 ||
             m_nCurrentAnimation == DOOR_ANIMATION_OPEN2)
    {
        pMessage->SendPlayerToServerInput_ChangeDoorState(m_nId, DOOR_ANIMATION_CLOSED);
    }
}

// Dead code: not in the PC executable
void CSWCDoor::ToggleLockState()
{
}
// PC 0x006DB7A0 GOG 0x0069CD00 Xbox 0x0009D4B0
void CSWCDoor::UnloadModel()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel();
        delete m_pAnimBase;
        m_pAnimBase = NULL;
    }
}
// PC 0x006DB7D0 GOG 0x006DB3C0 Xbox 0x0009D4E0
void CSWCDoor::AddFireAndForgetAnimation(unsigned short nAnimation,
                                         void* pData, unsigned short nFlags)
{
    unsigned long nLength;
    if (!(m_fAnimationSpeed == 0.0f))
    {
        nLength = (unsigned __int64)(GetAnimationLength(nAnimation) /
                                     fabs(m_fAnimationSpeed));
    }
    else
    {
        nLength = (unsigned __int64)GetAnimationLength(nAnimation);
    }
    InsertFireForgetAnimation(nAnimation, nLength, m_fAnimationSpeed, pData, 0);
}
// PC 0x006DB820 GOG 0x006DB410 Xbox 0x0009D540
void CSWCDoor::MenuActionSecurity(OBJECT_ID oidDoor,
                                  CSWCCreature* pCreature)
{
    if (pCreature != NULL)
    {
        pCreature->ClearAllActions();
    }
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    pMessage->SendPlayerToServerInput_UnlockObject(m_nId, OBJECT_INVALID);
#ifndef _XBOX
    g_pAppManager->GetClientExoApp()->DelayNextEnemyAutoPause();
#endif
}
// PC 0x006DB860 GOG 0x006DB520 Xbox 0x0009D580
void CSWCDoor::MenuActionBash(OBJECT_ID oidDoor, CSWCCreature* pCreature)
{
    if (pCreature != NULL)
    {
        OBJECT_ID oidTarget = m_nId;
        OBJECT_ID oidCreature = pCreature->GetId();
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        if (!pClientExoApp->ShowTutorialWindow(
                CClientExoApp::TUTORIAL_BASH, oidCreature, oidTarget,
                                               1))
        {
            pCreature->ClearAllActions();
            pCreature->PerformAttack(m_nId);
#ifndef _XBOX
            g_pAppManager->GetClientExoApp()->DelayNextEnemyAutoPause();
#endif
        }
    }
}
// PC 0x006DB8B0 GOG 0x006DB570 Xbox 0x0009D5D0
CSWSDoor* CSWCDoor::GetServerDoor()
{
    CSWSObject* pServerObject;
    if (GetServerObject() != NULL)
    {
        pServerObject = GetServerObject();
        return pServerObject->AsSWSDoor();
    }
    return NULL;
}
// PC 0x006DB8D0 GOG 0x006DB590 Xbox 0x0009D5F0
void MoveNextDoorState(CAurObject* pObject, char* sEvent, void* pData)
{
    if (stricmp(sEvent, "door") == 0 ||
        (strnicmp(sEvent, "done", 4) == 0 &&
         (strnicmp(sEvent + 4, "opening", 7) == 0 ||
          strnicmp(sEvent + 4, "closing", 7) == 0)))
    {
        CSWCObject* pDoor = (CSWCObject*)pData;
        if (pDoor->GetServerObject() != NULL)
        {
            CSWSDoor* pServerDoor = pDoor->GetServerObject()->AsSWSDoor();
            if (pServerDoor != NULL)
            {
                pServerDoor->MoveToNextOpenState();
            }
        }
    }
}
// PC 0x006DB960 GOG 0x006DB620 Xbox 0x0009D680
CSWCDoor::~CSWCDoor()
{
    UnloadModel();
}
// PC 0x006DBA00 GOG 0x006DB6C0 Xbox 0x0009D6E0
void CSWCDoor::AnimationUpdate()
{
    unsigned short nAnimation;
    float fSpeed;
    unsigned long nLength;
    void* pData;

    if (AnimationFireAndForget(m_nCurrentAnimation) == TRUE)
    {
        m_nFireForgetTimeLeft -= m_nTimeDelta;
        if (m_nFireForgetTimeLeft < 0)
        {
            SetAnimation(GetLoopingAnimation(), 0, 0);
            m_nFireForgetTimeLeft = 0;
        }
    }
    if (AnimationLooping(m_nCurrentAnimation) == TRUE)
    {
        if (GetTopFireForgetAnimation(&nAnimation, &fSpeed, &nLength,
                                      &pData) == TRUE)
        {
            m_nCurrentAnimation = nAnimation;
            m_pAnimBase->SetAnimation(nAnimation, fSpeed, 1, 0.0f);
            m_nFireForgetTimeLeft = nLength;
            RemoveTopFireForgetAnimation();

            if (nAnimation == 334 || nAnimation == 335 ||
                nAnimation == 336 || nAnimation == 337 || nAnimation == 329)
            {
                CExoString sSound;
                int nSoundAppearance;
                int nAppearanceType = m_nAppearanceType;
                CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
                if (nAppearanceType == 0)
                {
                    nAppearanceType = m_nGenericType;
                    C2DA* pDoorTable = pArrays->m_pGenericDoors;
                    pDoorTable->GetINTEntry(
                        nAppearanceType, CTwoDimArrays::COL2DA_GENERICDOORS_SOUNDAPPTYPE,
                        &nSoundAppearance);
                }
                else
                {
                    C2DA* pDoorTable = pArrays->m_pDoorTypes;
                    pDoorTable->GetINTEntry(
                        nAppearanceType, CTwoDimArrays::COL2DA_DOORTYPES_SOUNDAPPTYPE,
                        &nSoundAppearance);
                }
                if (nAnimation == 334 || nAnimation == 335)
                {
                    CTwoDimArrays* pSoundArrays = g_pRules->m_p2DArrays;
                    C2DA* pSoundTable = pSoundArrays->m_pPlaceableSounds;
                    pSoundTable->GetCExoStringEntry(
                        nSoundAppearance, CTwoDimArrays::COL2DA_PLACEABLESOUNDS_OPENED,
                        &sSound);
                }
                else if (nAnimation == 336 || nAnimation == 337)
                {
                    CTwoDimArrays* pSoundArrays = g_pRules->m_p2DArrays;
                    C2DA* pSoundTable = pSoundArrays->m_pPlaceableSounds;
                    pSoundTable->GetCExoStringEntry(
                        nSoundAppearance, CTwoDimArrays::COL2DA_PLACEABLESOUNDS_CLOSED,
                        &sSound);
                }
                else if (nAnimation == 329)
                {
                    CTwoDimArrays* pSoundArrays = g_pRules->m_p2DArrays;
                    C2DA* pSoundTable = pSoundArrays->m_pPlaceableSounds;
                    pSoundTable->GetCExoStringEntry(
                        nSoundAppearance, CTwoDimArrays::COL2DA_PLACEABLESOUNDS_DESTROYED,
                        &sSound);
                }
                g_pExoSound->Play3DOneShotSound(sSound, m_vPosition, 1.5f,
                    CExoSound::PRIORITY_GROUP_DOOR, 0, 0, 0.0f, 0.0f);
            }
        }
        if (m_nCurrentAnimation == DOOR_ANIMATION_CLOSED)
        {
            SetState(DOOR_STATE_CLOSED);
        }
        else if (m_nCurrentAnimation == DOOR_ANIMATION_OPEN1)
        {
            SetState(DOOR_STATE_OPEN1);
        }
        else if (m_nCurrentAnimation == DOOR_ANIMATION_OPEN2)
        {
            SetState(DOOR_STATE_OPEN2);
        }
        else if (m_nCurrentAnimation == DOOR_ANIMATION_DESTROYED)
        {
            SetState(DOOR_STATE_DESTROYED);
        }
        if (pData != NULL)
        {
            delete pData;
        }
    }
}

// Dead code: not in the PC executable
unsigned char CSWCDoor::GetState()
{
    return m_nState;
}
// PC 0x006DBCB0 GOG 0x006DB970 Xbox 0x0009D9B0
BOOL CSWCDoor::LoadModel(const CResRef& cModel, unsigned char nModel,
                         unsigned char nFlags)
{
    if (m_pAnimBase == NULL)
    {
        m_pAnimBase = new CSWCAnimBaseDoor;
        m_pAnimBase->m_bUseable = m_bUseable;
        if (m_pAnimBase == NULL)
        {
            return FALSE;
        }
    }
    if (!m_pAnimBase->LoadModel(cModel, nModel))
    {
        return FALSE;
    }
    CAurObject* pModel = m_pAnimBase->GetModel(nModel);
    if (pModel != NULL)
    {
        pModel->SetExternalData(this);
        pModel->SetExternalDataType(CGameObject::OBJECT_TYPE_DOOR);
        pModel->RegisterCallBack(MoveNextDoorState, "", this,
                                 MODEL_CALLBACK_DELAY, 0);
        pModel->SetNonForceBlending(1);
    }
    cModel.CopyToString(m_sModel);
    return TRUE;
}
void CSWCDoor::MenuActionSetDoorMine(OBJECT_ID oidItem, CSWCCreature* pCreature)
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSCreature* pPlayer =
        pServerExoApp->GetCreatureByGameObjectID(pServerExoApp->GetPlayerCreatureId());
    if (pPlayer != NULL && pPlayer->GetArea() != NULL &&
        !pPlayer->GetArea()->GetPlayerCanSetMines())
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(STRREF_CANNOT_SET_MINES);
        pMessageBox->SetCallback(NULL, NULL, NULL);
        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(
            pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        return;
    }
    oidItem &= ~OBJECT_LISTTYPE_MASK;
    if (!g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_SET_MINE, GetId(), oidItem, 0))
    {
        pCreature->PerformUseItem(oidItem, 0, GetId(), m_vPosition);
    }
}
// PC 0x006DBE90 GOG 0x006DBB50 Xbox 0x0009DB40
void CSWCDoor::GetDoorInterfaceMines(CSWCCreature* pCreature,
                                     CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    BOOL bNotBlastable = m_bNotBlastable;
    if (bNotBlastable)
    {
        return;
    }
    CSWSCreature* pServerCreature = pCreature->GetServerCreature();
    if (pServerCreature == NULL || pServerCreature->GetArea()->m_nPlayerRestrictMode ||
        !pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_DEMOLITIONS))
    {
        return;
    }
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    int nAction = lstActions.num;
    int nLanguage = pClientExoApp->GetClientLanguage();
    CItemRepository* pRepository = pServerCreature->GetItemRepository(TRUE);
    CExoString sName;
    CExoString sCount;
    CExoString sSetMine;
    sSetMine.Format(" (%s)", pClientExoApp->GetGUIString(STRREF_DOOR));
    for (unsigned long i = 0; i < pRepository->m_lstItems.num; i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem->m_bPlotObject)
        {
            continue;
        }
        CSWBaseItem* pBaseItem = pItem->GetBaseItem();
        if (pBaseItem->m_nItemType != CSWBaseItem::ITEM_TYPE_MINE)
        {
            continue;
        }
        switch (pItem->GetActiveProperty(0)->m_nSubtype)
        {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 14:
        case 15:
        case 16:
        case 19:
        case 20:
        case 21:
        case 22:
        case 25:
        case 26:
            pItem->m_sLocalizedName.GetString(nLanguage, &sName, 0);
            if (pItem->m_nStackSize > 1)
            {
                sCount.Format(" (%d)", pItem->m_nStackSize);
            }
            else
            {
                sCount = "";
            }
            sName = sName + sSetMine + sCount;
            lstActions.SetSize(nAction + 1);
            lstActions[nAction].m_sName = sName;
            lstActions[nAction].m_pfnAction =
                (PFNMENUACTION)&CSWCDoor::MenuActionSetDoorMine;
#ifdef _XBOX
            lstActions[nAction].m_oidTarget = (unsigned long)this;
#else
            lstActions[nAction].m_oidTarget = GetId();
#endif
            lstActions[nAction].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
            lstActions[nAction].m_resIcon = pItem->GetIcon();
            nAction++;
            break;
        }
    }
}
#ifndef _XBOX
void CSWCDoor::GetTargetActions(CSWCCreature* pCreature, int nMenu,  // PC 0x006DC1B0 GOG 0x006DBE70
                              CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    CSWSDoor* pServerDoor = GetServerDoor();
    int nRestrictMode = m_pArea->GetServerArea()->m_nPlayerRestrictMode;
    int nAction = lstActions.num;
    CExoString sAction;
    BOOL bSaber = FALSE;

    switch (nMenu)
    {
    case TARGET_ACTION_MENU_PRIMARY:
        if (GetCurrentAnimation() != DOOR_ANIMATION_OPEN1 &&
            GetCurrentAnimation() != DOOR_ANIMATION_OPEN2 &&
            !m_bStatic)
        {
            if (m_bLockable && !m_bLocked)
            {
                CSWSItem* pWeapon = pCreature->GetServerCreature()->GetInventory()->GetItemInSlot(
                    INVENTORY_SLOT_RIGHTHAND);
                BOOL bSaberWeapon = FALSE;
                if (pWeapon != NULL)
                {
                    if (pWeapon->m_bDoorSabering)
                    {
                        bSaberWeapon = TRUE;
                    }
                    unsigned char nItemType = pWeapon->GetBaseItem()->m_nItemType;
                    if (nItemType == CSWBaseItem::ITEM_TYPE_POWERED_HAND_41 ||
                        nItemType == CSWBaseItem::ITEM_TYPE_POWERED_HAND_40 ||
                        nItemType == CSWBaseItem::ITEM_TYPE_POWERED_HAND_39 || bSaberWeapon)
                    {
                        lstActions.SetSize(nAction + 1);
                        lstActions[nAction].m_sName =
                            g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRING_DOOR_SABER);
                        lstActions[nAction].m_nAction = ACTION_DOOR_SABER;
                        lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCDoor::DoorSaber;
                        lstActions[nAction].m_oidTarget = GetId();
                        lstActions[nAction].m_resIcon = "i_doorsaber";
                        nAction++;
                        bSaber = TRUE;
                    }
                }
            }
            if (m_bLocked || nRestrictMode || !m_bLockable || bSaber)
            {
                return;
            }
            lstActions.SetSize(nAction + 1);
            lstActions[nAction].m_sName =
                g_pAppManager->GetClientExoApp()->GetGUIString(
                    CClientExoApp::GUI_STRING_BASH);
            lstActions[nAction].m_nAction = CSWGuiInterfaceAction::ACTION_BASH;
            lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCDoor::MenuActionBash;
#ifdef _XBOX
            lstActions[nAction].m_oidTarget = (unsigned long)this;
#else
            lstActions[nAction].m_oidTarget = GetId();
#endif
            lstActions[nAction].m_resIcon = "i_attack";
        }
        break;
    case TARGET_ACTION_MENU_SKILLS:
        if (m_bLockable && pServerDoor != NULL && !pServerDoor->m_bKeyRequired &&
            pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_SECURITY))
        {
            lstActions.SetSize(nAction + 1);
            lstActions[nAction].m_sName =
                g_pAppManager->GetClientExoApp()->GetGUIString(
                    CClientExoApp::GUI_STRING_SECURITY);
            lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCDoor::MenuActionSecurity;
#ifdef _XBOX
            lstActions[nAction].m_oidTarget = (unsigned long)this;
#else
            lstActions[nAction].m_oidTarget = GetId();
#endif
            lstActions[nAction].m_nAction = CSWGuiInterfaceAction::ACTION_SECURITY;
            lstActions[nAction].m_resIcon =
                g_pRules->m_lstSkills[CSWRules::SKILL_SECURITY].m_sIcon;
        }
        if (m_bLockable && pServerDoor != NULL && !pServerDoor->m_bKeyRequired &&
            pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_SECURITY))
        {
            GetUseItems(pCreature, lstActions);
        }
        break;
    case TARGET_ACTION_MENU_MINES:
        if (m_bLockable)
        {
            GetDoorInterfaceMines(pCreature, lstActions);
        }
        break;
    }
}
#endif
void CSWCDoor::UpdateAreaTransitionDisplay()  // PC 0x006DC590 GOG 0x006DC250 Xbox 0x0009E320
{
    CGuiInGame* pGui = g_pAppManager->m_pClientExoApp->GetInGameGui();
    CSWCCreature* pPlayer =
        g_pAppManager->m_pClientExoApp->GetPlayerCreature();

    if (pGui == NULL || pPlayer == NULL)
    {
        return;
    }
    if (!m_bAreaTransition)
    {
        return;
    }
    if (m_nState != DOOR_STATE_OPEN1 && m_nState != DOOR_STATE_OPEN2)
    {
        return;
    }

#ifndef _XBOX
    Vector vDirection;
    if (pGui->m_bCameraRelativeAreaTransition)
    {
        CAurCamera* pCamera = g_pAppManager->m_pClientExoApp->GetModuleCamera();
        vDirection = pCamera->GetOrientation().ydir();
        vDirection.m_fZ = 0.0f;
        vDirection = normalize(vDirection);
    }
    else
    {
        vDirection = pPlayer->m_vOrientation;
    }
#endif

#ifdef _XBOX
    float fFacing = pPlayer->m_vOrientation * (m_vPosition - pPlayer->m_vPosition);
#else
    float fFacing = (m_vPosition - pPlayer->m_vPosition) * vDirection;
#endif
    if (fFacing <= 0.0f)
    {
        return;
    }

#ifdef _XBOX
    AurDrawLine(m_vPosition, m_vPosition + m_vOrientation);
#endif
    if (GetModel(MODEL_SLOT_DEFAULT, TRUE) != NULL)
    {
        Quaternion qRotation;
        Vector vMinimum;
        Vector vMaximum;
        GetModel(MODEL_SLOT_DEFAULT, TRUE)->GetBoundingBox(vMinimum, vMaximum);
        Vector vForward(0.0f, 1.0f, 0.0f);
        vMinimum.m_fZ = 0.0f;
        vMinimum.m_fY = 0.0f;
        vMaximum.m_fZ = 0.0f;
        vMaximum.m_fY = 0.0f;
        qRotation = RotationArc(vForward, m_vOrientation);
        vMinimum = qRotation * vMinimum;
        vMaximum = qRotation * vMaximum;
        vMinimum = vMinimum + m_vPosition;
        vMaximum = vMaximum + m_vPosition;

        Vector vIntersection;
#ifdef _XBOX
        Vector vDirection = pPlayer->m_vOrientation;
#endif
        Vector vStart = pPlayer->m_vPosition;
#ifdef _XBOX
        Vector vEnd = pPlayer->m_vPosition + vDirection * 8.0f;
#else
        Vector vEnd = pPlayer->m_vPosition + vDirection * 8.0f;
#endif
        vEnd.m_fZ = 0.0f;
        vStart.m_fZ = 0.0f;
#ifdef _XBOX
        AurDrawLine(vStart, vEnd, 1);
#endif
        if (!IntersectLineSegments2d(vStart, vEnd, vMinimum, vMaximum,
                                     vIntersection))
        {
            return;
        }

#ifdef _XBOX
        AurDrawLine(vStart, vIntersection, 2);
#endif
        CAurObject* pPlayerModel = pPlayer->GetModel(254, TRUE);
        BOOL bVisible = TRUE;
        if (pPlayerModel != NULL)
        {
            vIntersection.m_fZ = vStart.m_fZ =
                pPlayerModel->GetPosition().m_fZ;
        }
        else
        {
            vIntersection.m_fZ = vStart.m_fZ =
                pPlayer->m_vPosition.m_fZ + 1.0f;
        }

#ifdef _XBOX
        AurDrawLine(vStart, vIntersection, 3);
#endif
        CSWCArea* pArea = m_pArea;
        if (pArea != NULL)
        {
            CHitInfo cHitInfo(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
            CAurScene* pScene = pArea->m_pScene;
            CSWSArea* pServerArea = pArea->GetServerArea();
            cHitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
            if (pScene->HitCheck(vStart, vIntersection, NULL, &cHitInfo) ||
                (pServerArea != NULL &&
                 !pServerArea->NoNonWalkPolys(vStart, vIntersection,
                                              vStart.m_fZ, vStart.m_fZ, 0.0f,
                                              OBJECT_INVALID, NULL, TRUE)))
            {
                bVisible = FALSE;
            }
        }
        if (!bVisible)
        {
            return;
        }

        Vector vPrevious =
            pGui->GetAreaTranstionPosition() - pPlayer->m_vPosition;
        Vector vDelta = vStart - vIntersection;
#ifdef _XBOX
        if (pGui->GetAreaTransitionObject() == OBJECT_INVALID ||
            vPrevious * vPrevious < vDelta * vDelta)
        {
            pGui->ShowAreaTransition(m_nId, m_vPosition);
        }
#else
        if (pGui->m_oidAreaTransition == OBJECT_INVALID ||
            vPrevious * vPrevious < vDelta * vDelta)
        {
            pGui->SetAreaTransition(m_nId, m_vPosition);
        }
#endif
    }
    else
    {
        Vector vDistance = m_vPosition - pPlayer->m_vPosition;
        float fDistanceSquared = vDistance * vDistance;
#ifdef _XBOX
        AurDrawLine(m_vPosition, pPlayer->m_vPosition, 4);
#endif
        if (fDistanceSquared <= 64.0f && fFacing >= 0.866)
        {
            Vector vPrevious =
                pGui->GetAreaTranstionPosition() - pPlayer->m_vPosition;
#ifdef _XBOX
            if (pGui->GetAreaTransitionObject() == OBJECT_INVALID ||
                vPrevious * vPrevious > fDistanceSquared)
            {
                pGui->ShowAreaTransition(m_nId, m_vPosition);
            }
#else
            if (pGui->m_oidAreaTransition == OBJECT_INVALID ||
                vPrevious * vPrevious > fDistanceSquared)
            {
                pGui->SetAreaTransition(m_nId, m_vPosition);
            }
#endif
        }
    }
}
// PC 0x006DCEB0 GOG 0x006DCB70 Xbox 0x0009ECF0
void CSWCDoor::AIUpdate()
{
    unsigned long nDay;
    unsigned long nTime;
    unsigned long nDeltaDay;
    unsigned long nDeltaTime;

    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    pClient->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    pClient = g_pAppManager->GetClientExoApp();
    pClient->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastUpdateDay, m_nLastUpdateTime, &nDeltaDay,
        &nDeltaTime);
    m_nTimeDelta = nDeltaTime;

    if (m_nFeedbackTime != 0)
    {
        if (m_nFeedbackTime > m_nTimeDelta)
        {
            m_nFeedbackTime -= m_nTimeDelta;
        }
        else
        {
            m_nFeedbackTime = 0;
        }
    }

    UpdatePopUpBubble();
    AnimationUpdate();
    UpdateVisualEffectsList();
    UpdateFloatyText();
    UpdateAreaTransitionDisplay();

    if (FadeObject())
    {
        CClientAIMaster* pAIMaster =
            g_pAppManager->GetClientExoApp()->GetClientAIMaster();
        pAIMaster->m_lstObjects.RemoveObject(this);
        CGameObject* pGameObject;
        OBJECT_ID nId = m_nId;
        pClient = g_pAppManager->GetClientExoApp();
        if (pClient->GetGameObjectArray()->Delete(nId, &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject != NULL)
        {
            delete this;
            return;
        }
    }

    m_nLastUpdateDay = nDay;
    m_nLastUpdateTime = nTime;
}

#ifdef _XBOX

enum { XBOX_TARGET_ACTION_MENU_USE_ITEMS = 4 };

void CSWCDoor::GetUseItems(CSWCCreature* pCreature,  // Xbox 0x0009DA80
                           CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    CSWSCreature* pServerCreature = pCreature->GetServerCreature();
    int nFirstAction = lstActions.num;
    if (m_bLockable && pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_SECURITY))
    {
        if (pServerCreature != NULL)
            pServerCreature->GetSpikeDetails(lstActions, 1);
        for (int i = nFirstAction; i < lstActions.num; i++)
        {
            lstActions[i].m_pfnAction =
                (PFNMENUACTION)&CSWCObject::MenuActionUseSecuritySpike;
            lstActions[i].m_oidTarget = (unsigned long)this;
        }
    }
}

void CSWCDoor::GetTargetActions(CSWCCreature* pCreature, int nMenu,  // Xbox 0x0009DDF0
                              CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    CSWSDoor* pServerDoor = GetServerDoor();
    int nRestrictMode = m_pArea->GetServerArea()->GetPlayerRestrictMode();
    int nAction = lstActions.num;
    CExoString sAction;
    BOOL bSecurity = FALSE;
    BOOL bBash = FALSE;
    BOOL bSaber = FALSE;

    switch (nMenu)
    {
    case TARGET_ACTION_MENU_PRIMARY:
        if (GetCurrentAnimation() != DOOR_ANIMATION_OPEN1 &&
            GetCurrentAnimation() != DOOR_ANIMATION_OPEN2 &&
            !m_bStatic)
        {
            if (m_bLockable && !m_bLocked)
            {
                CSWSItem* pWeapon = pCreature->GetServerCreature()->GetInventory()->GetItemInSlot(
                    INVENTORY_SLOT_RIGHTHAND);
                BOOL bSaberWeapon = FALSE;
                if (pWeapon != NULL)
                {
                    if (pWeapon->m_bDoorSabering)
                    {
                        bSaberWeapon = TRUE;
                    }
                    unsigned char nItemType = pWeapon->GetBaseItem()->m_nItemType;
                    if (nItemType == CSWBaseItem::ITEM_TYPE_POWERED_HAND_41 ||
                        nItemType == CSWBaseItem::ITEM_TYPE_POWERED_HAND_40 ||
                        nItemType == CSWBaseItem::ITEM_TYPE_POWERED_HAND_39 || bSaberWeapon)
                    {
                        lstActions.SetSize(nAction + 1);
                        lstActions[nAction].m_sName =
                            g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRING_DOOR_SABER);
                        lstActions[nAction].m_nAction = ACTION_DOOR_SABER;
                        lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCDoor::DoorSaber;
                        lstActions[nAction].m_oidTarget = (unsigned long)this;
                        lstActions[nAction].m_resIcon = "i_doorsaber";
                        nAction++;
                        bSaber = TRUE;
                    }
                }
            }
            if (m_bLockable && !pServerDoor->m_bKeyRequired &&
                pCreature->m_pStats->GetCanUseSkill(CSWRules::SKILL_SECURITY))
            {
                lstActions.SetSize(nAction + 1);
                lstActions[nAction].m_sName =
                    g_pAppManager->GetClientExoApp()->GetGUIString(
                        CClientExoApp::GUI_STRING_SECURITY);
                lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCDoor::MenuActionSecurity;
                lstActions[nAction].m_oidTarget = (unsigned long)this;
                lstActions[nAction].m_nAction = CSWGuiInterfaceAction::ACTION_SECURITY;
                lstActions[nAction].m_resIcon =
                    g_pRules->m_lstSkills[CSWRules::SKILL_SECURITY].m_sIcon;
                nAction++;
                bSecurity = TRUE;
            }
            if (!m_bLocked && !nRestrictMode && m_bLockable && !bSaber)
            {
                lstActions.SetSize(nAction + 1);
                lstActions[nAction].m_sName =
                    g_pAppManager->GetClientExoApp()->GetGUIString(
                        CClientExoApp::GUI_STRING_BASH);
                lstActions[nAction].m_nAction = CSWGuiInterfaceAction::ACTION_BASH;
                lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCDoor::MenuActionBash;
                lstActions[nAction].m_oidTarget = (unsigned long)this;
                lstActions[nAction].m_resIcon = "i_attack";
                nAction++;
                bBash = TRUE;
            }
            if (!m_bLockable || (!bSecurity && !bBash && !bSaber))
            {
                lstActions.SetSize(nAction + 1);
                lstActions[nAction].m_sName =
                    g_pAppManager->GetClientExoApp()->GetGUIString(
                        CClientExoApp::GUI_STRING_OPEN);
                lstActions[nAction].m_nAction = CSWGuiInterfaceAction::ACTION_OPEN_DOOR;
                lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCDoor::ToggleDoorState;
                lstActions[nAction].m_oidTarget = (unsigned long)this;
                lstActions[nAction].m_resIcon = "i_opendoor";
            }
        }
        return;
    case TARGET_ACTION_MENU_MINES:
        if (m_bLockable)
        {
            GetDoorInterfaceMines(pCreature, lstActions);
        }
        break;
    case XBOX_TARGET_ACTION_MENU_USE_ITEMS:
        if (m_bLockable && !m_bLocked)
        {
            CSWSItem* pWeapon = pCreature->GetServerCreature()->GetInventory()->GetItemInSlot(
                INVENTORY_SLOT_RIGHTHAND);
            BOOL bSaberWeapon = FALSE;
            if (pWeapon != NULL)
            {
                if (pWeapon->m_bDoorSabering)
                {
                    bSaberWeapon = TRUE;
                }
                unsigned char nItemType = pWeapon->GetBaseItem()->m_nItemType;
                if (nItemType == CSWBaseItem::ITEM_TYPE_POWERED_HAND_41 ||
                    nItemType == CSWBaseItem::ITEM_TYPE_POWERED_HAND_40 ||
                    nItemType == CSWBaseItem::ITEM_TYPE_POWERED_HAND_39 || bSaberWeapon)
                {
                    lstActions.SetSize(nAction + 1);
                    lstActions[nAction].m_sName =
                        g_pAppManager->GetClientExoApp()->GetGUIString(GUI_STRING_DOOR_SABER);
                    lstActions[nAction].m_nAction = ACTION_DOOR_SABER;
                    lstActions[nAction].m_pfnAction = (PFNMENUACTION)&CSWCDoor::DoorSaber;
                    lstActions[nAction].m_oidTarget = (unsigned long)this;
                    lstActions[nAction].m_resIcon = "i_attack";
                }
            }
        }
        GetUseItems(pCreature, lstActions);
        break;
    }
}
#endif
