///////////////////////////////////////////////////////////////////////////////
//  artplaceable.cpp
//
//  A placeable object: its states, its walk meshes and its use.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include <float.h>
#include "exobase.h"
#include "exoresman.h"
#include "artplaceable.h"
#include "artplaceablemesh.h"
#include "resartplaceable.h"
#include "cresfsm.h"
#include "exoresman.h"
#include "pathfind.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccreature.h"
#include "ctrigger.h"
#include "carea.h"
#include "ccrusteffect.h"
#include "cdtree.h"
#include "cgroundpile.h"
#include "cplayercreature.h"
#include "../script/script.h"
#include "Lti/RenderSystem.h"
#include "cprojectile.h"
#include "cscriptevent.h"
#include "aimaster.h"
#include "../exosound/exosound.h"
#include "crules.h"
#include "cfloatymanager.h"
#include "cguimanager.h"
#include "cinputtypemanager.h"
#include "cguiareatransition.h"
#include "cfloatystorageelement.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"

//
//

// The slot that means the whole model
#define ANIMBASE_SLOT_MODEL         255

// The kinds of state machine, and what the user does with each
#define FSM_CLASS_DOOR              1
#define FSM_CLASS_CONTAINER         2
#define FSM_CLASS_LEVER             3

#define PLACEABLE_USE_FIRST         0
#define PLACEABLE_USE_SECOND        1
#define PLACEABLE_USE_THIRD         2

#define ANIMATION_USE_CONTAINER     51
#define ANIMATION_USE_LEVER         215
#define ANIMATION_USE_DOOR          216
#define ANIMATION_USE_DEFAULT       218

#define MAX_GRID_PATCHES            1000000

#define EFFECT_PLACEABLE_HILITE     8016

#define AI_ACTION_USE_PLACEABLE     23
#define AI_ACTION_NO_GROUP          0xFFFF
#define AI_ACTION_PARAM_OBJECT      3

#define GEM_DETECT_TRAPS            16
#define PLACEABLE_USE_NO_MODEL      -2

// The states every state machine has
#define PLACEABLE_STATE_CLOSED      1
#define PLACEABLE_STATE_DESTROYED   2

#define STATE_TAG_LENGTH            32

// How long the script waits for the lock to turn, in milliseconds
// The images over a hilited placeable
#define FLOATY_ID_NONE              -1
#define PLACEABLE_FLOATY_HEIGHT     1.8f
#define PLACEABLE_FLOATY_SIZE       32
#define CAN_ACTIVATE_NOT_SET        50

#define LOCK_EVENT_DELAY            500
#define STATE_TAG_OFFSET            4

CArtPlaceable* CArtPlaceable::m_pInputPlaceable = NULL;
CInputTypeManager* CArtPlaceable::m_pInputType = NULL;
static CExoString s_sTag;

// How a placeable in use range pulses
static float s_fGlowStep = 0.015f;
static float s_fGlowMin = 0.2f;
static float s_fGlowMax = 0.5f;

// PC 0x004A7E90
BOOL CArtPlaceable::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bFound;
    BOOL bSuccess = CGameObject::Load(pRes, pStruct);
    if (bSuccess)
    {
        m_cAppearance = pRes->ReadFieldCResRef(pStruct, "Appearance", bFound, "");
        bSuccess = bFound != 0;
        m_cReference = pRes->ReadFieldCResRef(pStruct, "Reference", bFound, "");
        bSuccess = bSuccess && bFound;
        m_lsFullName = pRes->ReadFieldCExoLocString(pStruct, "Name", bFound, CExoLocString());
        bSuccess = bSuccess && bFound;
        m_oidLastDamager = pRes->ReadFieldDWORD(pStruct, "LastDamager", bFound, CObjectId::INVALID_OID.m_nId);
        m_oidLastHostile = pRes->ReadFieldDWORD(pStruct, "LastHostile", bFound, CObjectId::INVALID_OID.m_nId);
        m_oidLastDisarmed = pRes->ReadFieldDWORD(pStruct, "LastDisarmer", bFound, CObjectId::INVALID_OID.m_nId);
        m_oidKiller = pRes->ReadFieldDWORD(pStruct, "Killer", bFound, CObjectId::INVALID_OID.m_nId);
        m_bTrapped = pRes->ReadFieldBYTE(pStruct, "IsTrapped", bFound, 0);
        m_bHasPowerUps = pRes->ReadFieldBYTE(pStruct, "DeleteOnKill", bFound, 0);
        m_oidLastUsedBy = pRes->ReadFieldDWORD(pStruct, "LastTriggered", bFound, CObjectId::INVALID_OID.m_nId);
        m_nGold = pRes->ReadFieldDWORD(pStruct, "Gold", bFound, 0);
        m_nUniqueId = pRes->ReadFieldDWORD(pStruct, "UniqueId", bFound, 0);
        bSuccess = bSuccess && bFound;
        m_cFSM = pRes->ReadFieldCResRef(pStruct, "FSM", bFound, "");
        bSuccess = bSuccess && bFound;
        m_bLocked = pRes->ReadFieldBYTE(pStruct, "Locked", bFound, 0);
        m_nKeyItemId = pRes->ReadFieldINT(pStruct, "KeyName", bFound, 0);
        if (m_bLocked)
            bSuccess = bSuccess && bFound;
        m_nHealth = pRes->ReadFieldINT(pStruct, "HitPoints", bFound, 1);
        m_bTransparent = pRes->ReadFieldBYTE(pStruct, "Transparent", bFound, 1);
        m_cInventory.Load(pRes, pStruct);
        m_nState = pRes->ReadFieldINT(pStruct, "State", bFound, 0);
        m_nPreviousState = pRes->ReadFieldINT(pStruct, "PreviousState", bFound, m_nState);
        m_sSoundCue = pRes->ReadFieldCExoString(pStruct, "SoundCue", bFound, "");
        m_lsAreaTransition = pRes->ReadFieldCExoLocString(pStruct, "TransitionText", bFound, CExoLocString());
        m_bFlashOnSelected = pRes->ReadFieldBYTE(pStruct, "FlashOnSelected", bFound, 1);
        m_bStatueEye = stricmp(m_sTag.CStr(), "j08p_righteye") == 0 || stricmp(m_sTag.CStr(), "j08p_lefteye") == 0;
    }
    return bSuccess;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004A8410
BOOL CArtPlaceable::Save(CResGFF* pRes, CResStruct* pStruct)
{
    unsigned char nValue;
    BOOL bSuccess = CGameObject::Save(pRes, pStruct)
        && pRes->WriteFieldCResRef(pStruct, m_cAppearance, "Appearance")
        && pRes->WriteFieldCResRef(pStruct, m_cReference, "Reference")
        && pRes->WriteFieldCExoLocString(pStruct, m_lsFullName, "Name")
        && (m_oidLastDamager.m_nId == CObjectId::INVALID_OID.m_nId ? TRUE : pRes->WriteFieldDWORD(pStruct, m_oidLastDamager.m_nId, "LastDamager"))
        && (m_oidLastHostile.m_nId == CObjectId::INVALID_OID.m_nId ? TRUE : pRes->WriteFieldDWORD(pStruct, m_oidLastHostile.m_nId, "LastHostile"))
        && (m_oidLastDisarmed.m_nId == CObjectId::INVALID_OID.m_nId ? TRUE : pRes->WriteFieldDWORD(pStruct, m_oidLastDisarmed.m_nId, "LastDisarmer"))
        && (m_oidKiller.m_nId == CObjectId::INVALID_OID.m_nId ? TRUE : pRes->WriteFieldDWORD(pStruct, m_oidKiller.m_nId, "Killer"))
        && ((nValue = (unsigned char)m_bTrapped) == 0 ? TRUE : pRes->WriteFieldBYTE(pStruct, nValue, "IsTrapped"))
        && ((nValue = (unsigned char)m_bHasPowerUps) == 0 ? TRUE : pRes->WriteFieldBYTE(pStruct, nValue, "DeleteOnKill"))
        && (m_oidLastUsedBy.m_nId == CObjectId::INVALID_OID.m_nId ? TRUE : pRes->WriteFieldDWORD(pStruct, m_oidLastUsedBy.m_nId, "LastTriggered"))
        && (m_nGold == 0 ? TRUE : pRes->WriteFieldDWORD(pStruct, m_nGold, "Gold"))
        && pRes->WriteFieldDWORD(pStruct, m_nUniqueId, "UniqueId")
        && pRes->WriteFieldCResRef(pStruct, m_cFSM, "FSM")
        && ((nValue = (unsigned char)m_bLocked) == 0 ? TRUE : pRes->WriteFieldBYTE(pStruct, nValue, "Locked"))
        && pRes->WriteFieldINT(pStruct, m_nKeyItemId, "KeyName")
        && ((nValue = (unsigned char)m_bFlashOnSelected) == 1 ? TRUE : pRes->WriteFieldBYTE(pStruct, nValue, "FlashOnSelected"));

    // The state a chain of automatic transitions ends in
    int nState = m_nState;
    if (IsActive())
    {
        int nInputAuto = GetFSM().m_nInputAuto;
        if (nInputAuto != -1)
        {
            int i = 0;
            GetFSM().SetState(nState);
            while (GetFSM().IsTransitional(nState) && i < GetFSM().m_nNumStates)
            {
                nState = GetFSM().Feed(nInputAuto);
                i++;
            }
            EXOWARNING(i < GetFSM().m_nNumStates, "CArtPlaceable::Save(): Placeable with infinite auto transitions");
        }
    }

    unsigned char nTransparent;
    bSuccess = bSuccess
        && (nState == 0 ? TRUE : pRes->WriteFieldINT(pStruct, nState, "State"))
        && pRes->WriteFieldINT(pStruct, m_nPreviousState, "PreviousState")
        && (m_nHealth == 1 ? TRUE : pRes->WriteFieldINT(pStruct, m_nHealth, "HitPoints"))
        && ((nTransparent = (unsigned char)m_bTransparent) == 1 ? TRUE : pRes->WriteFieldBYTE(pStruct, nTransparent, "Transparent"))
        && pRes->WriteFieldCExoString(pStruct, m_sSoundCue, "SoundCue");
    bSuccess = bSuccess && (m_lsAreaTransition.QuickCompare(CExoLocString()) || pRes->WriteFieldCExoLocString(pStruct, m_lsAreaTransition, "TransitionText"));
    return bSuccess && m_cInventory.Save(pRes, pStruct);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004AB000
CResRef* CArtPlaceable::GetScript(int nScript)
{
    EXOASSERTMSG(m_pStaticCResObject, "CArtPlaceable::GetScript(): m_pStaticCResObject == NULL");
    return ((CResArtPlaceable*)m_pStaticCResObject)->m_cScripts.m_apScripts[nScript];
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004ABA50
void CArtPlaceable::EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    CExoString sScript;
    if (nEventId == CAIMaster::EVENT_TIMED_EVENT)
    {
        CVirtualMachineScript* pTimedScript = cData.GetAsCVirtualMachineScript();
        if (pTimedScript)
        {
            g_pAppBase->GetVirtualMachine()->RunScriptSituation(pTimedScript, m_oidSelf.GetId(), TRUE);
            cData.SetNull();
        }
    }
    if (nEventId == CAIMaster::EVENT_DESTROY_OBJECT)
    {
        Deactivate(FALSE);
    }
    if (nEventId == CAIMaster::EVENT_SIGNAL_EVENT)
    {
        CScriptEvent* pEvent = cData.ReleaseAsCScriptEvent();
        EXOASSERTMSG(pEvent, "CArtPlaceable::EventHandler processing an event without a CScriptEvent when one was expected.");
        CResRef* pScript = NULL;
        CWaveBank* pWaveBank;
        unsigned short nType = pEvent->m_nType;
        switch (nType)
        {
        case SCRIPTEVENT_TYPE_SPAWN:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_SPAWN);
            if (pScript)
            {
                pScript->CopyToString(sScript);
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
            }
            GetCGameObject_AI()->m_nPriorActivation = TRUE;
            break;
        case SCRIPTEVENT_TYPE_CLICKED:
            m_oidLastUsedBy = oidCaller;
            pScript = GetScript(SCRIPT_PLACEABLE_ON_CLICKED);
            if (!pScript)
            {
                HandleOnClick();
            }
            break;
        case SCRIPTEVENT_TYPE_USED:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_USE);
            if (!m_bLocked && !GetDisableAutoUse())
            {
                HandleOnUse();
            }
            break;
        case SCRIPTEVENT_TYPE_DAMAGED:
            m_oidLastTarget = oidCaller;
            pScript = GetScript(SCRIPT_PLACEABLE_ON_DAMAGED);
            if (!(m_aBitArray[0] & (1 << GAMEOBJECT_BIT_PLOT)) && !((CResArtPlaceable*)m_pStaticCResObject)->m_bIndestructible)
            {
                m_nHealth--;
                if (m_nHealth <= 0 && m_nState != PLACEABLE_STATE_DESTROYED)
                {
                    Use("destroyed", CObjectId::INVALID_ID, false);
                    CScriptEvent* pDestroy = new CScriptEvent();
                    pDestroy->m_nType = SCRIPTEVENT_TYPE_DESTROY;
                    pDestroy->SetObjectID(0, oidCaller.GetId());
                    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pDestroy);
                }
            }
            break;
        case SCRIPTEVENT_TYPE_DESTROY:
            m_oidLastAttacker = oidCaller;
            pScript = GetScript(SCRIPT_PLACEABLE_ON_DEATH);
            break;
        case SCRIPTEVENT_TYPE_DISARM:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_DISARM);
            break;
        case SCRIPTEVENT_TYPE_HEARTBEAT:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_HEARTBEAT);
            break;
        case SCRIPTEVENT_TYPE_USERDEFINED:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_USER_DEFINED);
            break;
        case SCRIPTEVENT_TYPE_ACTIVATE:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_ACTIVATE);
            break;
        case SCRIPTEVENT_TYPE_OPENSTORE:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_OPEN);
            break;
        case SCRIPTEVENT_TYPE_CLOSESTORE:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_CLOSE);
            break;
        case SCRIPTEVENT_TYPE_CONVERSATION:
            {
                // Wait for the voice of whoever speaks first
                CGameObject* pCaller = g_pAppBase->m_pCampaign->GetGameObject(oidCaller);
                if (!pEvent->GetInteger(0))
                {
                    if (GetCGameObject_AI()->m_pVOSoundBank && (!(pWaveBank = GetCGameObject_AI()->m_pVOSoundBank->m_pWaveBank) || !pWaveBank->m_bPrepared))
                    {
                        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 1, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        return;
                    }
                }
                else if (pCaller && pCaller->GetCGameObject_AI()->m_pVOSoundBank && (!(pWaveBank = pCaller->GetCGameObject_AI()->m_pVOSoundBank->m_pWaveBank) || !pWaveBank->m_bPrepared))
                {
                    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 1, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    return;
                }
                SetLockOrientation(FALSE);
                if (pCaller)
                {
                    pCaller->SetLockOrientation(FALSE);
                }
                GetCGameObject_AI()->m_oidDelayedConversation = oidCaller.GetId();
                GetCGameObject_AI()->SetConversation(pEvent->GetString(0));
                GetCGameObject_AI()->m_bConversationOneLiner = pEvent->GetInteger(1);
                pScript = GetScript(SCRIPT_PLACEABLE_ON_DIALOGUE);
                CExoString sDialogueScript;
                if (pScript)
                {
                    sDialogueScript = pScript->GetResRefStr();
                }
                if (sDialogueScript.IsEmpty())
                {
                    sDialogueScript = "W_G0_Conversat";
                }
                g_pExoBase->GetExoDebug()->m_sLogDirectory.DummyFormat("%x: Conversation Event Received, running script %s\n", m_oidSelf.GetId(), sDialogueScript.CStr());
                g_pAppBase->GetVirtualMachine()->RunScript(&sDialogueScript, m_oidSelf.GetId(), TRUE);
                delete pEvent;
                return;
            }
        case SCRIPTEVENT_TYPE_ONELINER:
            if (GetCGameObject_AI()->m_pVOSoundBank &&
                (!(pWaveBank = GetCGameObject_AI()->m_pVOSoundBank->m_pWaveBank) || !pWaveBank->m_bPrepared))
            {
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 1, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                return;
            }
            SetLockOrientation(FALSE);
            RunConversationOneLiner(pEvent->GetString(0), g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().GetId(), pEvent->GetInteger(0));
            break;
        case SCRIPTEVENT_TYPE_TRAPTRIGGERED:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_TRAP_TRIGGERED);
            break;
        case SCRIPTEVENT_TYPE_UNLOCKED:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_UNLOCK);
            break;
        case SCRIPTEVENT_TYPE_FAILTOOPEN:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_FAIL_TO_OPEN);
            break;
        case SCRIPTEVENT_TYPE_STATECHANGE:
            pScript = GetScript(SCRIPT_PLACEABLE_ON_STATE_CHANGE);
            break;
        }
        if (pScript)
        {
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCaller);
            if ((pObject && pObject->AsCPlayerCreature() && pObject->AsCPlayerCreature()->GetIsInUseRange(m_oidSelf.GetId(), 0.0f, FALSE, FALSE))
                || nType != SCRIPTEVENT_TYPE_CLICKED)
            {
                pScript->CopyToString(sScript);
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
            }
            else if (pObject)
            {
                RenderSystem::Log("ArtPlaceable(%s): OnClicked - Not in range or User not CPlayerCreature (%08x).\n", m_sTag.CStr(), pObject->AsCPlayerCreature());
            }
            else
            {
                RenderSystem::Log("ArtPlaceable(%s): OnClicked - Caller Object ID not found.\n", m_sTag.CStr());
            }
        }
        delete pEvent;
    }
    cData.Free();
}

// PC 0x004AAFA0
CGameObject_VisualEffects* CArtPlaceable::GetCGameObject_VisualEffects()
{
    return &m_cVisualEffects;
}

// PC 0x004AAFB0
CGameObject_Effects* CArtPlaceable::GetCGameObject_Effects()
{
    return &m_cEffects;
}

// PC 0x004AAFC0
const CExoLocString& CArtPlaceable::GetFullName()
{
    return m_lsFullName;
}

// PC 0x004AAFD0
CGameObject_AI* CArtPlaceable::GetCGameObject_AI()
{
    return &m_cAI;
}

// PC 0x004AAFE0
BOOL CArtPlaceable::HasCollisionVolume()
{
    return m_pCdTree != NULL;
}

// PC 0x004AAFF0
CAnimBase* CArtPlaceable::GetAnimBase()
{
    return &m_cAnimBase;
}

// PC 0x004A92D0
BOOL CArtPlaceable::GetDisableAutoUse()
{
    return m_pStaticCResObject ? ((CResArtPlaceable*)m_pStaticCResObject)->m_bDisableAutoUse : FALSE;
}

// PC 0x004A8880
void CArtPlaceable::Deactivate(int bKeepActive)
{
    CGameObject::Deactivate(bKeepActive);
    if (m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL))
        m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->DeregisterStringCallback(m_pTransitionCallBack);
    m_pTriggerList->RemoveFromCombatAreas(FALSE);
    m_cAnimBase.UnloadModel(ANIMBASE_SLOT_MODEL);
    if (m_pPlaceableMesh)
    {
        delete m_pPlaceableMesh;
        m_pPlaceableMesh = NULL;
    }
    if (m_pCdTree)
    {
        delete m_pCdTree;
        m_pCdTree = NULL;
    }
    if (m_pCrustEffect)
        CCrustEffect::Finish(m_pCrustEffect, FALSE);
    if (m_pResArtPlaceable)
    {
        m_pResArtPlaceable->Release();
        if (!g_pExoResMan->ReleaseResObject(m_pResArtPlaceable))
        {
            if (m_pResArtPlaceable)
                delete m_pResArtPlaceable;
        }
        m_pResArtPlaceable = NULL;
    }
}

// PC 0x004A8980
BOOL CArtPlaceable::LoadSurfaceMesh(const CResRef& cResRef)
{
    if (m_pPlaceableMesh)
        delete m_pPlaceableMesh;
    m_pPlaceableMesh = new CArtPlaceableMesh;
    m_pPlaceableMesh->m_cResRef = cResRef;
    int nNumStates = GetFSM().m_nNumStates;
    if (m_pPlaceableMesh->Init(nNumStates))
        return m_pPlaceableMesh->LoadMesh();
    return FALSE;
}
// PC 0x004A8A50
CWalkToPoint* CArtPlaceable::GetNearestWalkTo(Vector vPosition)
{
    CWalkToPoint* pNearest = NULL;
    CStateMesh* pMesh = m_pPlaceableMesh ? m_pPlaceableMesh->GetMesh(m_nState) : NULL;
    m_pWalkToPoint = NULL;
    if (pMesh)
    {
        float fNearest = FLT_MAX;
        for (int i = 0; i < pMesh->m_nWalkTos; i++)
        {
            CWalkToPoint* pWalkTo = pMesh->GetWalkTo(i);
        Quaternion qOrientation = m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->GetOrientation();
        Vector vWalkTo = pWalkTo->GetWorldPosition(m_cAnimBase.GetPosition(), qOrientation);
        Vector vDelta;
        vDelta = vWalkTo - vPosition;
        float fDistance = vDelta * vDelta;
        if (fDistance <= fNearest)
        {
            fNearest = fDistance;
            pNearest = pWalkTo;
            m_nNearestWalkTo = i;
            m_pWalkToPoint = pWalkTo;
        }
    }
}
    return pNearest;
}

// PC 0x004A8BE0
void CArtPlaceable::HandleOnClick()
{
    CGameObject* pUser = g_pAppBase->GetCampaign()->GetGameObject(m_oidLastUsedBy);
    if (pUser && pUser->AsCCreature())
    {
        CCreature* pCreature = pUser->AsCCreature();
        if (pCreature)
            pCreature->GetCGameObject_AI()->AddAction(AI_ACTION_USE_PLACEABLE, AI_ACTION_NO_GROUP, AI_ACTION_PARAM_OBJECT, &m_oidSelf);
    }
}

// PC 0x004A8C70
void CArtPlaceable::AnimateCreature(CCreature* pCreature, int nUse)
{
    switch (GetFSM().m_nClass)
    {
        case FSM_CLASS_LEVER:
            switch (nUse)
            {
                case PLACEABLE_USE_FIRST:
                    pCreature->SetAnimation(ANIMATION_USE_LEVER, 1.0f, TRUE, 0.0f, NULL);
                    break;
                case PLACEABLE_USE_SECOND:
                    pCreature->SetAnimation(ANIMATION_USE_DOOR, 1.0f, TRUE, 0.0f, NULL);
                    break;
                case PLACEABLE_USE_THIRD:
                    pCreature->SetAnimation(ANIMATION_USE_DEFAULT, 1.0f, TRUE, 0.0f, NULL);
                    break;
            }
            break;
        case FSM_CLASS_CONTAINER:
            pCreature->SetAnimation(ANIMATION_USE_CONTAINER, 1.0f, TRUE, 0.0f, NULL);
            break;
        case FSM_CLASS_DOOR:
            switch (nUse)
            {
                case PLACEABLE_USE_FIRST:
                    pCreature->SetAnimation(ANIMATION_USE_DOOR, 1.0f, TRUE, 0.0f, NULL);
                    break;
                case PLACEABLE_USE_THIRD:
                    pCreature->SetAnimation(ANIMATION_USE_DEFAULT, 1.0f, TRUE, 0.0f, NULL);
                    break;
            }
            break;
    }
}
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

//
//
// PC 0x004A8D20
BOOL CArtPlaceable::AllocPatches(int nPatches)
{
    EXOASSERT(nPatches >= 0 && nPatches <= MAX_GRID_PATCHES);
    delete[] m_pPatches;
    m_pPatches = new CGridPatch[nPatches];
    m_nPatches = m_pPatches ? nPatches : 0;
    return (BOOL)m_pPatches;
}

// PC 0x004A8E00
CGridPatch* CArtPlaceable::GetPatch(int nPatch)
{
    if (nPatch < 0 || nPatch >= m_nPatches)
        return NULL;
    return &m_pPatches[nPatch];
}

// PC 0x004A8E30
void CArtPlaceable::SpawnPowerUps(CAurObject* pObject, char* sEvent, void* pPlaceable, void* pUnused)
{
    CArtPlaceable* pThis = (CArtPlaceable*)pPlaceable;
    if (pThis && pThis->m_pPowerUpCallBack)
    {
        if (pThis->m_bHasPowerUps)
            pThis->m_bPowerUpsSpawned = TRUE;
        pThis->GetAnimBase()->GetModel(ANIMBASE_SLOT_MODEL)->DeregisterStringCallback(pThis->m_pPowerUpCallBack);
        pThis->m_pPowerUpCallBack = NULL;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004A95F0
int CArtPlaceable::Use(char* sUse, unsigned long oidUser, bool bForce)
{
    if (!m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL))
    {
        EXOWARNING(FALSE, "CArtPlaceable::Use(): You've been warned. You're trying to use a placeable with no model");
        return PLACEABLE_USE_NO_MODEL;
    }
    if (m_pResArtPlaceable)
    {
        int nInput = GetFSM().GetInputId(sUse);
        if (nInput != -1)
        {
            if (GetFSM().GetClass() == FSM_CLASS_DOOR && (nInput == PLACEABLE_USE_FIRST || nInput == PLACEABLE_USE_SECOND))
            {
                CGameObject* pUser = g_pAppBase->GetCampaign()->GetGameObject(oidUser);
                if (pUser && pUser->AsCCreature())
                    GetNearestWalkTo(pUser->AsCCreature()->m_cPositional.m_vPosition);
            }

            // A door that closes by itself waits until nobody stands in it
            GetFSM().SetState(m_nState);
            if (nInput == GetFSM().m_nInputAuto && GetFSM().m_nClass == FSM_CLASS_DOOR && GetFSM().Feed(nInput) != -1
                && strstr(GetFSM().GetStateTag(GetFSM().GetState()), "2CLOSED"))
            {
                CStateMesh* pMesh = m_pPlaceableMesh->GetMesh(PLACEABLE_STATE_CLOSED);
                if (pMesh)
                {
                    CWalkHitInfo cHitInfo;
                    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                    Vector vStart = pPlayer->m_cPositional.m_vPosition;
                    Vector vEnd = vStart;
                    vEnd.m_fZ += 0.01f;
                    cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_NOT_WALKABLE;
                    cHitInfo.m_bIgnoreHeight = TRUE;
                    if (!pMesh->NoNonWalkPolys(vStart, vEnd, -1000.0f, 1000.0f, pPlayer->GetPersonalSpace() * 2.0f, &cHitInfo))
                    {
                        m_bAutoUsePending = TRUE;
                        m_fAutoUseTime = 0.0f;
                        return 0;
                    }
                }
            }

            GetFSM().SetState(m_nState);
            if (!GetFSM().IsTransitional(m_nState))
                m_nPreviousState = m_nState;
            if (nInput == PLACEABLE_USE_FIRST && m_nNearestWalkTo > 0)
            {
                char szInput[STATE_TAG_LENGTH];
                _snprintf(szInput, STATE_TAG_LENGTH, "open%c", 'a' + m_nNearestWalkTo);
                int nSideInput = GetFSM().GetInputId(szInput);
                if (nSideInput != -1 && GetFSM().Feed(nSideInput) != -1)
                    nInput = nSideInput;
                GetFSM().SetState(m_nState);
            }
            if (GetFSM().Feed(nInput) != -1)
            {
                m_nState = GetFSM().m_nState;
                if (nInput == PLACEABLE_USE_THIRD)
                {
                    m_pPowerUpCallBack = m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->RegisterStringCallBack(SpawnPowerUps, "donedestroyed", this, 10.0f, true);
                    m_fPowerUpTime = 1.0f;
                    if (m_bHasPowerUps)
                    {
                        float fTime;
                        float fLength;
                        m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->GetAnimation(GetFSM().GetStateTag(m_nState), &fTime, &fLength);
                        m_cAnimBase.FadeAlpha(0.0f, fLength + 1.0f);
                    }
                    if (m_pCrustEffect)
                    {
                        CCrustEffect::Finish(m_pCrustEffect, FALSE);
                        m_pCrustEffect = NULL;
                    }
                }
                if (GetFSM().IsTransitional(m_nState))
                {
                    m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->PlayAnimation(GetFSM().GetStateTag(m_nState), 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_RESTART | Gob::ANIMATION_FLAG_FORCE_ANIMATE, 0.0f, -1.0f, NULL);
                }
                else
                {
                    if (m_bSignalStateChange)
                    {
                        CScriptEvent* pEvent = new CScriptEvent();
                        pEvent->m_nType = SCRIPTEVENT_TYPE_STATECHANGE;
                        pEvent->SetObjectID(0, CObjectId::INVALID_OID.m_nId);
                        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, CObjectId::INVALID_OID, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        m_bSignalStateChange = false;
                    }
                    if (m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->PlayAnimation(GetFSM().GetStateTag(m_nState), 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_RESTART, 0.0f, -1.0f, NULL) != 1)
                    {
                        CExoString sLoop;
                        sLoop.Format("%sloop", GetFSM().GetStateTag(m_nState));
                        m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->PlayAnimation(sLoop.CStr(), 1.0f, Gob::ANIMATION_FLAG_RESTART, 0.0f, -1.0f, NULL);
                    }
                }
                m_cSoundSource.PlayOneShotCue(m_sSoundCue, m_nState);
                if (m_nState == PLACEABLE_STATE_DESTROYED)
                    m_cStateSound.Stop(TRUE);
                if (m_pPlaceableMesh)
                    m_pPlaceableMesh->SetActiveMesh(m_nState);
                CGridPatch* pPatch = (m_nState >= 0 && m_nState < m_nPatches) ? &m_pPatches[m_nState] : NULL;
                if (pPatch)
                    g_pAppBase->GetCampaign()->GetActiveArea()->ApplyGridPatch(GetPatch(m_nState));
                if (bForce)
                    m_bSignalStateChange = true;
                if (m_nState == PLACEABLE_STATE_DESTROYED)
                {
                    delete m_pCdTree;
                    m_pCdTree = NULL;
                }
                return 1;
            }
            return -1;
        }
    }
    return 0;
}

// PC 0x004A8E90
void CArtPlaceable::Unhilite()
{
    if (m_bHilited)
    {
        m_bHilited = false;
        GetCGameObject_VisualEffects()->Destroy(EFFECT_PLACEABLE_HILITE);
        BOOL bAreaTransition = m_lsAreaTransition.GetString(0) != "";
        if (bAreaTransition && g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION))
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AREA_TRANSITION);
        if (m_nNameFloaty != -1)
        {
            CFloatyManager().KillElementManaged(m_nNameFloaty, CObjectId::INVALID_OID);
            m_nNameFloaty = -1;
        }
        if (m_nHiliteFloaty != -1)
        {
            CFloatyManager().KillElementManaged(m_nHiliteFloaty, CObjectId::INVALID_OID);
            m_nHiliteFloaty = -1;
        }
    }
}

// PC 0x004A8FE0
BOOL CArtPlaceable::CanUse(int nDoorAction)
{
    return GetFSM().Feed(nDoorAction) != -1;
}

// PC 0x004A9010
const CExoString& CArtPlaceable::GetUse(int bFirst)
{
    if (bFirst)
        m_nNextUse = 0;
    int nInput = GetFSM().GetUse(m_nState, m_nNextUse);
    if (nInput != -1)
    {
        s_sTag = GetFSM().GetInputTag(nInput);
        m_nNextUse++;
    }
    else
    {
        s_sTag = "DUMBASS";
    }
    return s_sTag;
}

// PC 0x004A9090
const CExoString& CArtPlaceable::GetState()
{
    s_sTag = GetFSM().GetStateTag(m_nState);
    return s_sTag;
}

// PC 0x004A90C0
const CExoString& CArtPlaceable::GetPreviousState()
{
    s_sTag = GetFSM().GetStateTag(m_nPreviousState);
    return s_sTag;
}

// PC 0x004A90F0
BOOL CArtPlaceable::EvaluateLock(CObjectId oidOpener)
{
    CGameObject* pOpener = g_pAppBase->GetCampaign()->GetGameObject(oidOpener);
    if (!m_bLocked || !pOpener->GetInventory())
        return FALSE;
    CScriptEvent* pEvent = new CScriptEvent();
    if (pOpener->GetCGameObject_Inventory()->FindItem(GetKeyItemId(), NULL))
    {
        pOpener->GetCGameObject_Inventory()->RemoveItem(GetKeyItemId(), 1);
        m_bLocked = FALSE;
        pEvent->m_nType = SCRIPTEVENT_TYPE_UNLOCKED;
        pEvent->SetObjectID(0, m_oidSelf.GetId());
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, LOCK_EVENT_DELAY, m_oidSelf, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    }
    else
    {
        pEvent->m_nType = SCRIPTEVENT_TYPE_FAILTOOPEN;
        pEvent->SetObjectID(0, m_oidSelf.GetId());
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, LOCK_EVENT_DELAY, m_oidSelf, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        if (pOpener->AsCCreature())
        {
            m_cLockedSound.Stop(TRUE);
            g_pExoSound->Play2DCue(&m_cLockedSound, "pl_locked", -1, FALSE, FALSE);
        }
    }
    return TRUE;
}

// PC 0x004A93C0
void CArtPlaceable::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject(m_cResRef, RESTYPE_PLA);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResArtPlaceable();
        strncpy(((CResArtPlaceable*)m_pStaticCResObject)->m_szFileType, "PLA ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_PLA, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
    if (m_lsFullName.GetString(0).IsEmpty())
    {
        CExoLocString& lsFullName = m_lsFullName;
        int nAppearance = ((CResArtPlaceable*)m_pStaticCResObject)->m_nAppearance;
        int nStrRef;
        if (g_pRules->m_p2DArrays->GetPlaceablesTable()->GetINTEntry(nAppearance, "StrRef", &nStrRef))
        {
            lsFullName.m_dwStringRef = nStrRef;
            lsFullName.m_sString = "";
        }
    }
}

// PC 0x004AB050
CArtPlaceable::~CArtPlaceable()
{
    m_cStateSound.Stop(TRUE);
    delete m_pPlaceableMesh;
    delete[] m_pPatches;
    if (m_pCdTree)
    {
        delete m_pCdTree;
        m_pCdTree = NULL;
    }
    delete m_pTriggerList;
    m_pTriggerList = NULL;
}

// PC 0x004AB840
BOOL CArtPlaceable::UpdateSubareasOnMoveTo(Vector vFrom, Vector vTo, int bNoIntersect)
{
    BOOL bResult = FALSE;
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea != NULL)
    {
        CExoArrayList<CObjectId> lEntered;
        CExoArrayList<CObjectId> lExited;
        lExited = m_pTriggerList->m_lTriggers;
        BOOL bAllowed = TRUE;
        BOOL bTransition = pArea->ResolveSubAreaTransitions(vTo, &lExited, &lEntered);
        if (bTransition)
        {
            int i;
            for (i = 0; i < lExited.num; i++)
            {
                CTrigger* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(lExited[i])->AsCTrigger();
                if (!pTrigger->IsExitable(GetId()))
                    bAllowed = FALSE;
            }
            for (i = 0; i < lEntered.num; i++)
            {
                CTrigger* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(lEntered[i])->AsCTrigger();
                if (!pTrigger->IsEnterable(GetId()))
                    bAllowed = FALSE;
            }
            if (bAllowed)
                m_pTriggerList->HandleSubAreaStateChanges(&lEntered, &lExited);
        }
        bResult = bAllowed;
    }
    return bResult;
}

// PC 0x004AB450
void CArtPlaceable::CreateStaticFSM()
{
    m_pResArtPlaceable = (CResArtPlaceable*)g_pExoResMan->GetResObject(m_cFSM.GetResRef(), RESTYPE_FSM);
    if (!m_pResArtPlaceable)
    {
        m_pResArtPlaceable = (CResArtPlaceable*)new CResFSM();
        strncpy(m_pResArtPlaceable->m_szFileType, "FSM ", 4);
        g_pExoResMan->SetResObject(m_cFSM.GetResRef(), RESTYPE_FSM, m_pResArtPlaceable);
    }
    m_pResArtPlaceable->Demand();
}

//
// PC 0x004A9C80
void CArtPlaceable::AutoTransition(CAurObject* pObject, char* sEvent, void* pPlaceable, void* pUnused)
{
    CArtPlaceable* pThis = (CArtPlaceable*)pPlaceable;
    char szState[STATE_TAG_LENGTH];
    _snprintf(szState, STATE_TAG_LENGTH, "%s", sEvent + STATE_TAG_OFFSET);
    szState[STATE_TAG_LENGTH - 1] = 0;
    strupr(szState);
    if (pThis && strncmp(sEvent, "done", STATE_TAG_OFFSET) == 0)
    {
        int nState = pThis->GetFSM().GetStateId(szState);
        if (nState != -1 && pThis->GetFSM().IsTransitional(nState) && nState == pThis->m_nState)
            pThis->Use("auto", CObjectId::INVALID_ID, false);
    }
}

// PC 0x004AA540
int CArtPlaceable::CanUse(char* sUse)
{
    int nInput = GetFSM().GetInputId(sUse);
    return CanUse(nInput);
}

// PC 0x004AA580
void CArtPlaceable::CastSpell(int nSpellId, Vector vSourcePosition, CObjectId oidTarget, int nEffect, int nEffectParameter)
{
    int nBehavior = 0;
    g_pRules->Get2DArrays()->GetSpellsTable()->GetINTEntry(nSpellId, "Projectile", &nBehavior);
    if (nBehavior != 0)
    {
        CProjectile* pProjectile = g_pAppBase->GetCampaign()->CreateDynamicProjectile();
        if (pProjectile)
        {
            pProjectile->m_oidCreator = m_oidSelf;
            pProjectile->m_oidTarget = oidTarget;
            pProjectile->m_nStyle = -1;
            pProjectile->m_nMove = -1;
            pProjectile->m_n2DAEffect = nEffect;
            pProjectile->m_n2DAEffectRow = nEffectParameter;
            pProjectile->m_nSpellId = nSpellId;
            float fSpeed = 0.0f;
            float fRange = 0.0f;
            g_pRules->Get2DArrays()->Get2DA(TWODA_SPELLS)->GetFLOATEntry(nSpellId, "Speed", &fSpeed);
            g_pRules->Get2DArrays()->Get2DA(TWODA_SPELLS)->GetFLOATEntry(nSpellId, "Range", &fRange);
            pProjectile->ResolveBehaviorsNonCreatureOwner(nBehavior, m_oidSelf, vSourcePosition, oidTarget, fSpeed, fRange);
            pProjectile->Activate();
        }
    }
}

// PC 0x004AA760
void CArtPlaceable::RelinquishInput()
{
    delete m_pInputType;
    m_pInputType = NULL;
    m_pInputPlaceable = NULL;
}

// PC 0x004AAB60
CArtPlaceable::CArtPlaceable()
{
    SetParents();
    m_pPlaceableMesh = NULL;
    m_pPatches = NULL;
    m_nPatches = 0;
    m_pCdTree = NULL;
    m_pResArtPlaceable = NULL;
    m_nState = 0;
    m_oidLastDamager = CObjectId::INVALID_ID;
    m_oidLastHostile = CObjectId::INVALID_ID;
    m_oidLastDisarmed = CObjectId::INVALID_ID;
    m_oidKiller = CObjectId::INVALID_ID;
    m_bTrapped = FALSE;
    m_bHasPowerUps = TRUE;
    m_oidLastUsedBy = CObjectId::INVALID_ID;
    m_nGold = 0;
    m_nUniqueId = -1;
    m_nKeyItemId = 0;
    m_bLocked = FALSE;
    m_oidLastLockedBy = CObjectId::INVALID_ID;
    m_oidLastUnlockedBy = CObjectId::INVALID_ID;
    m_oidOwner = CObjectId::INVALID_ID;
    m_bPowerUpsSpawned = FALSE;
    m_nHealth = 1;
    m_pPowerUpCallBack = NULL;
    m_pTransitionCallBack = NULL;
    m_nNameFloaty = FLOATY_ID_NONE;
    m_bTransparent = FALSE;
    m_bBlocksLine = FALSE;
    m_pTriggerList = new CTriggerList();
    m_pWalkToPoint = NULL;
    m_bHilited = false;
    m_fPowerUpTime = -1.0f;
    SetAILevel(1);
    m_bInUseRange = FALSE;
    m_nGlowDirection = 1;
    Vector& vGlowColor = m_vGlowColor;
    vGlowColor.m_fX = 0.0f;
    vGlowColor.m_fY = 0.0f;
    vGlowColor.m_fZ = 0.0f;
    m_pBackupPatch = NULL;
    m_bAutoUsePending = 0;
    m_lsAreaTransition.SetString("");
    m_bStatueEye = 0;
    m_fDefaultAlpha = 1.0f;
    m_pCrustEffect = NULL;
    m_nHiliteFloaty = FLOATY_ID_NONE;
    m_nCanActivate = FALSE;
}

// PC 0x004AA280
BOOL CArtPlaceable::LabelCanActivate(int bCanActivate)
{
    BOOL bChanged = m_nCanActivate != bCanActivate;
    if (bChanged)
    {
        CFloatyStorageElement* pElement = CFloatyManager().GetElementManaged(m_nHiliteFloaty, m_oidSelf);
        if (!pElement)
        {
            return FALSE;
        }
        pElement->m_bPreventOverlaps = FALSE;
        CGuiExtent cExtent;
        if (bCanActivate)
        {
            for (int i = 0; i < pElement->m_lObjects.num; i++)
            {
                if (pElement->m_lObjects[i]->m_nID == m_nHiliteFloaty)
                {
                    pElement->m_lObjects[i]->SetVisible(TRUE);
                    pElement->m_lObjects[i]->SetExtent(cExtent);
                }
                else if (pElement->m_lObjects[i]->m_nID == m_nNameFloaty)
                {
                    pElement->m_lObjects[i]->SetVisible(FALSE);
                    cExtent = pElement->m_lObjects[i]->GetExtent();
                }
            }
        }
        else
        {
            for (int i = 0; i < pElement->m_lObjects.num; i++)
            {
                if (pElement->m_lObjects[i]->m_nID == m_nHiliteFloaty)
                    pElement->m_lObjects[i]->SetVisible(FALSE);
                else if (pElement->m_lObjects[i]->m_nID == m_nNameFloaty)
                    pElement->m_lObjects[i]->SetVisible(TRUE);
            }
        }
        m_nCanActivate = bCanActivate;
        return TRUE;
    }
    return FALSE;
}

// PC 0x004AB200
void CArtPlaceable::HandleOnUse()
{
    if (GetFSM().GetInputLeft() != -1 || GetFSM().GetInputRight() != -1
        || GetFSM().GetInputUp() != -1 || GetFSM().GetInputDown() != -1)
    {
        GetFSM().SetState(m_nState);
        if (GetFSM().Feed(GetFSM().GetInputLeft()) != -1
            || GetFSM().Feed(GetFSM().GetInputRight()) != -1
            || GetFSM().Feed(GetFSM().GetInputUp()) != -1
            || GetFSM().Feed(GetFSM().GetInputDown()) != -1)
        {
            m_pInputType = new CInputTypeManager(INPUT_TYPE_RESERVED5);
            m_pInputPlaceable = this;
            return;
        }
    }

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidLastUsedBy);
    CCreature* pCreature = pObject ? pObject->AsCCreature() : NULL;
    if (pCreature)
        GetNearestWalkTo(pCreature->m_cPositional.m_vPosition);

    int nUse;
    GetFSM().SetState(m_nState);
    if (GetFSM().Feed(PLACEABLE_USE_FIRST) != -1)
    {
        nUse = PLACEABLE_USE_FIRST;
        Use("open", CObjectId::INVALID_ID, false);
    }
    else if (GetFSM().Feed(PLACEABLE_USE_SECOND) != -1)
    {
        nUse = PLACEABLE_USE_SECOND;
        Use("closed", CObjectId::INVALID_ID, false);
    }
    else if (GetFSM().Feed(PLACEABLE_USE_THIRD) != -1 && !(m_aBitArray[0] & (1 << GAMEOBJECT_BIT_PLOT))
             && !((CResArtPlaceable*)m_pStaticCResObject)->m_bIndestructible)
    {
        nUse = PLACEABLE_USE_THIRD;
    }
    else
    {
        nUse = -1;
    }
    if (pCreature && nUse != -1)
        AnimateCreature(pCreature, nUse);
}

// PC 0x004AB540
void CArtPlaceable::Hilite()
{
    if (!m_bHilited)
    {
        if (m_lsAreaTransition.GetString(0) != "" && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
        {
            if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION))
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_TRANSITION, 0);
                ((CGuiAreaTransition*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION))->SetAreaTransitionText(m_lsAreaTransition);
                CManagerWarriors* pGuiManager = g_pAppBase->GetGuiManager();
                pGuiManager->SendPanelToBack(pGuiManager->GetPanel(PANEL_AREA_TRANSITION));
            }
        }

        {
            CFloatyImage cImage;
            CResRef cResRef("ui_select_a");
            cImage.m_cImage = cResRef;
            cImage.m_fScale = PLACEABLE_FLOATY_HEIGHT;
            cImage.m_fHeight = PLACEABLE_FLOATY_HEIGHT;
            cImage.m_pObject = this;
            cImage.m_nHeight = PLACEABLE_FLOATY_SIZE;
            cImage.m_nWidth = PLACEABLE_FLOATY_SIZE;
            if (m_nNameFloaty != FLOATY_ID_NONE)
            {
                CFloatyManager().KillElementManaged(m_nNameFloaty, CObjectId::INVALID_OID);
                m_nNameFloaty = FLOATY_ID_NONE;
            }
            m_nNameFloaty = CFloatyManager().AddElementManaged(cImage);

            CFloatyImage cActivateImage;
            CResRef cActivateResRef("ui_select_ad");
            cActivateImage.m_cImage = cActivateResRef;
            cActivateImage.m_fScale = PLACEABLE_FLOATY_HEIGHT;
            cActivateImage.m_fHeight = PLACEABLE_FLOATY_HEIGHT;
            cActivateImage.m_pObject = this;
            cActivateImage.m_nHeight = PLACEABLE_FLOATY_SIZE;
            cActivateImage.m_nWidth = PLACEABLE_FLOATY_SIZE;
            if (m_nHiliteFloaty != FLOATY_ID_NONE)
            {
                CFloatyManager().KillElementManaged(m_nHiliteFloaty, CObjectId::INVALID_OID);
                m_nHiliteFloaty = FLOATY_ID_NONE;
            }
            m_nHiliteFloaty = CFloatyManager().AddElementManaged(cActivateImage);
            m_nCanActivate = CAN_ACTIVATE_NOT_SET;
        }
        m_bHilited = true;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004AA790
int CArtPlaceable::ToggleHexGridPatch(int nToggle)
{
    int bToggled = FALSE;
    if (nToggle)
    {
        if (m_pBackupPatch && GetPatch(m_nState))
        {
            g_pAppBase->GetCampaign()->GetActiveArea()->ApplyGridPatch(GetPatch(m_nState));
            delete m_pBackupPatch;
            m_pBackupPatch = NULL;
        }
        bToggled = TRUE;
    }
    else
    {
        delete m_pBackupPatch;
        m_pBackupPatch = NULL;
        CGridPatch* pPatch = GetPatch(m_nState);
        if (pPatch)
        {
            m_pBackupPatch = new CGridPatch(pPatch->m_nCells, pPatch->m_nWidth, pPatch->m_nFirstCell);
            if (m_pBackupPatch)
            {
                memset(m_pBackupPatch->m_pCosts, PATH_COST_OPEN, m_pBackupPatch->m_nCells);
                g_pAppBase->GetCampaign()->GetActiveArea()->ApplyGridPatch(m_pBackupPatch);
                bToggled = TRUE;
            }
            else
            {
                EXOWARNING(FALSE, "CArtPlaceable::SetHexGridPatch(): Couldn't allocate memory for backup patch.");
            }
        }
    }
    return bToggled;
}

// PC 0x004AA970
BOOL CArtPlaceable::SameCombatArea(CArtPlaceable* pPlaceable)
{
    if (pPlaceable)
    {
        for (int i = 0; i < m_pTriggerList->m_lTriggers.num; i++)
        {
            for (int j = 0; j < pPlaceable->m_pTriggerList->m_lTriggers.num; j++)
            {
                CTriggerList* pTriggerList = m_pTriggerList;
                if (pTriggerList->GetTriggerAtIndex(i) == pPlaceable->m_pTriggerList->GetTriggerAtIndex(j))
                    return TRUE;
            }
        }
    }
    return FALSE;
}

// PC 0x004AAA10
BOOL CArtPlaceable::SameCombatArea(CObjectId oidObject)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject == NULL)
        return FALSE;
    if (pObject->AsCArtPlaceable())
        return SameCombatArea(pObject->AsCArtPlaceable());
    if (pObject->AsCCreature())
    {
        CCreature* pCreature = (CCreature*)pObject;
        for (int i = 0; i < m_pTriggerList->m_lTriggers.num; i++)
        {
            for (int j = 0; j < pCreature->m_pTriggerList->m_lTriggers.num; j++)
            {
                CTriggerList* pTriggerList = m_pTriggerList;
                if (pTriggerList->GetTriggerAtIndex(i) == pCreature->m_pTriggerList->GetTriggerAtIndex(j))
                {
                    CTriggerList* pTriggers = m_pTriggerList;
                    CGameObject* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(pTriggers->GetTriggerAtIndex(i));
                    if (pTrigger && pTrigger->AsCTrigger() && pTrigger->AsCTrigger()->m_pCombatAreaInfo && pTrigger->AsCTrigger()->m_pCombatAreaInfo->m_bActive)
                        return TRUE;
                }
            }
        }
    }
    return FALSE;
}
// PC 0x004AC120
void CArtPlaceable::SetPosition(const Vector& vPosition)
{
    m_cPositional.SetPositionWithHeightCheck(vPosition, g_pAppBase->GetCampaign()->GetActiveArea());
    m_cAnimBase.SetPosition(m_cPositional.m_vPosition, TRUE);
    UpdateSubareasOnMoveTo(m_cPositional.m_vPosition, m_cPositional.m_vPosition, FALSE);
}

// PC 0x004A9D40
void CArtPlaceable::Update()
{
    CGameObject::DefaultUpdate();
    if (m_bAutoUsePending)
    {
        if (m_fAutoUseTime > 1.0f)
        {
            if (Use("auto", CObjectId::INVALID_ID, false) == 1)
                m_bAutoUsePending = FALSE;
            m_fAutoUseTime = 0.0f;
        }
        else
        {
            m_fAutoUseTime += g_pAppBase->GetFrameTime();
        }
    }

    // The placeable pulses while the player can use it
    if (m_bInUseRange && m_bFlashOnSelected && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0
        && !(m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNSELECTABLE)) && !g_pAppBase->GetCampaign()->GetPlayerCreature()->m_nCombatState)
    {
        m_vGlowColor.m_fY = m_vGlowColor.m_fZ = m_vGlowColor.m_fX += m_nGlowDirection * s_fGlowStep;
        m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->SetColorShifting(m_vGlowColor, m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->GetModAlpha(), TRUE);
        if (m_vGlowColor.m_fX >= s_fGlowMax)
            m_nGlowDirection = -1;
        else if (m_vGlowColor.m_fX <= s_fGlowMin)
            m_nGlowDirection = 1;
    }
    else if (m_vGlowColor.m_fX > 0.0f)
    {
        Vector& vGlowColor = m_vGlowColor;
        vGlowColor.m_fY = vGlowColor.m_fZ = vGlowColor.m_fX -= s_fGlowStep;
        if (m_vGlowColor.m_fX >= 0.0f)
        {
            m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->SetColorShifting(m_vGlowColor, m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->GetModAlpha(), TRUE);
        }
        else
        {
            vGlowColor.m_fX = 0.0f;
            vGlowColor.m_fY = 0.0f;
            vGlowColor.m_fZ = 0.0f;
            m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->SetColorShifting(m_vGlowColor, m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->GetModAlpha(), TRUE);
            m_nGlowDirection = 1;
        }
    }

    // A player who has the gem sees the traps
    if (m_bTrapped && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 && !(m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNSELECTABLE))
        && !g_pAppBase->GetCampaign()->GetPlayerCreature()->m_nCombatState && m_nState != PLACEABLE_STATE_DESTROYED
        && g_pAppBase->GetCampaign()->GetPlayerCreature()->GetAmulet().GetGemCount(GEM_DETECT_TRAPS) > 0)
    {
        if (!m_pCrustEffect)
        {
            Vector vPosition = m_cPositional.m_vPosition;
            m_pCrustEffect = CCrustEffect::CreateFireAndForget("v_trap_glow", vPosition, EFFECT_LOD_NEVER, -2, Vector(0.0f, 0.0f, 0.0f));
        }
    }
    else if (m_pCrustEffect)
    {
        CCrustEffect::Finish(m_pCrustEffect, FALSE);
        m_pCrustEffect = NULL;
    }

    if (m_fPowerUpTime != -1.0f)
    {
        m_fPowerUpTime -= g_pAppBase->GetFrameTime();
        if (m_fPowerUpTime <= 0.0f && m_cInventory.GetNumSlots() > 0)
        {
            CGroundPile* pGroundPile = new CGroundPile();
            pGroundPile->Init(&m_cInventory, m_cPositional.m_vPosition, m_cPositional.m_vOrientation);
            pGroundPile->Activate();
            m_fPowerUpTime = -1.0f;
        }
    }

    // The eye of the statue follows the player
    if (m_bStatueEye)
    {
        m_cPositional.SetOrientation(g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition - m_cPositional.m_vPosition);
        m_cAnimBase.SetOrientation(m_cPositional.m_vOrientation);
    }
    if (m_bPowerUpsSpawned && m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->GetModAlpha() == 0.0f)
    {
        m_pTriggerList->RemoveFromCombatAreas(FALSE);
        g_pAppBase->GetCampaign()->DeleteGameObject(m_oidSelf);
        m_bPowerUpsSpawned = FALSE;
    }
    if (m_bHilited && (m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNSELECTABLE)))
        Unhilite();
}

// PC 0x004AC1B0
void CArtPlaceable::Activate()
{
    CExoString sModel;
    CExoString sSound;
    CGameObject::Activate();
    if (m_sSoundCue == "")
        m_sSoundCue = ((CResArtPlaceable*)m_pStaticCResObject)->GetSoundCue();
    CreateStaticFSM();
    m_pTriggerList->SetOwner(m_oidSelf);
    int nAppearance = ((CResArtPlaceable*)m_pStaticCResObject)->m_nAppearance;
    BOOL bLoaded;
    if (m_cAppearance == "")
    {
        BOOL bFound = g_pRules->m_p2DArrays->GetPlaceablesTable()->GetCExoStringEntry(nAppearance, "ModelName", &sModel);
        bLoaded = bFound && m_cAnimBase.LoadModel(sModel, ANIMBASE_SLOT_MODEL);
        m_cReference = sModel;
    }
    else
    {
        bLoaded = m_cAnimBase.LoadModel(m_cAppearance, ANIMBASE_SLOT_MODEL);
        m_cReference = m_cAppearance;
    }
    if (bLoaded && LoadSurfaceMesh(m_cReference))
    {
        if (m_nState >= 0 && m_nState < GetFSM().m_nNumStates)
        {
            // Play the way to the state from the one before it
            int nInput;
            int nState = GetFSM().GetPrevState(m_nState, nInput);
            if (nState != -1)
            {
                GetFSM().SetState(nState);
                for (nState = GetFSM().Feed(nInput); nState != -1; nState = GetFSM().Feed(GetFSM().GetInputAuto()), nInput = GetFSM().GetInputAuto())
                {
                    float fTime = 0.0f;
                    float fLength;
                    m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->GetAnimation(GetFSM().GetStateTag(nState), &fTime, &fLength);
                    if (fLength == -1.0f)
                    {
                        CExoString sLoop;
                        sLoop.Format("%sloop", GetFSM().GetStateTag(nState));
                        m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->GetAnimation(sLoop.CStr(), &fTime, &fLength);
                    }
                    if (fLength == -1.0f)
                        continue;
                    if (GetFSM().IsTransitional(nState))
                    {
                        m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->PlayAnimation(GetFSM().GetStateTag(nState), 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_OUT_OF_PLACE | Gob::ANIMATION_FLAG_QUEUE | Gob::ANIMATION_FLAG_FORCE_ANIMATE, fLength, -1.0f, NULL);
                    }
                    else if (m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->PlayAnimation(GetFSM().GetStateTag(nState), 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_QUEUE, fLength, -1.0f, NULL) != 1)
                    {
                        CExoString sLoop;
                        sLoop.Format("%sloop", GetFSM().GetStateTag(m_nState));
                        m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->PlayAnimation(sLoop.CStr(), 1.0f, Gob::ANIMATION_FLAG_QUEUE, fLength, -1.0f, NULL);
                    }
                    m_bPowerUpsSpawned = m_nState == PLACEABLE_STATE_DESTROYED && m_bHasPowerUps;
                }
            }
        }
        if (m_pPlaceableMesh)
            m_pPlaceableMesh->SetActiveMesh(m_nState);
        if (GetPatch(m_nState))
            g_pAppBase->GetCampaign()->GetActiveArea()->ApplyGridPatch(GetPatch(m_nState));
        m_cAnimBase.AttachToScene(g_pAppBase->GetCampaign()->GetActiveArea()->GetScene());
        m_pCdTree = new CCdTree();
        m_pCdTree->BuildUnknown(GetAnimBase(), FALSE);
        m_nNearestWalkTo = 1;
        SetPosition(m_cPositional.m_vPosition);
        m_cPositional.SetOrientation(m_cPositional.m_vOrientation);
        m_cAnimBase.SetOrientation(m_cPositional.m_vOrientation);
        m_pTransitionCallBack = m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->RegisterStringCallBack(AutoTransition, "*", this, 10.0f, true);
        m_bSignalStateChange = false;
    }
    int nState = m_nState;
    m_cSoundSource.PlayCue(&m_cStateSound, m_sSoundCue, nState, -1.0f, TRUE);
}
