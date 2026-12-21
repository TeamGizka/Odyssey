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

// PC 0x004A7E90
BOOL CArtPlaceable::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bFound;
    BOOL bSuccess = CGameObject::Load(pRes, pStruct);
    if (bSuccess)
    {
        m_cReserved1020 = pRes->ReadFieldCResRef(pStruct, "Appearance", bFound, "");
        bSuccess = bFound != 0;
        m_cReserved1036 = pRes->ReadFieldCResRef(pStruct, "Reference", bFound, "");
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
        m_sReserved1152 = pRes->ReadFieldCExoString(pStruct, "SoundCue", bFound, "");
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
//
//
//
//
//
//
//
//
//
//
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
        && pRes->WriteFieldCResRef(pStruct, m_cReserved1020, "Appearance")
        && pRes->WriteFieldCResRef(pStruct, m_cReserved1036, "Reference")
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

    bSuccess = bSuccess
        && (nState == 0 ? TRUE : pRes->WriteFieldINT(pStruct, nState, "State"))
        && pRes->WriteFieldINT(pStruct, m_nPreviousState, "PreviousState")
        && (m_nHealth == 1 ? TRUE : pRes->WriteFieldINT(pStruct, m_nHealth, "HitPoints"))
        && ((nValue = (unsigned char)m_bTransparent) == 1 ? TRUE : pRes->WriteFieldBYTE(pStruct, nValue, "Transparent"))
        && pRes->WriteFieldCExoString(pStruct, m_sReserved1152, "SoundCue")
        && (m_lsAreaTransition.QuickCompare(CExoLocString()) || pRes->WriteFieldCExoLocString(pStruct, m_lsAreaTransition, "TransitionText"));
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
//
// PC 0x004AB000
CResRef* CArtPlaceable::GetScript(int nScript)
{
    EXOASSERTMSG(m_pStaticCResObject, "CArtPlaceable::GetScript(): m_pStaticCResObject == NULL");
    return ((CResArtPlaceable*)m_pStaticCResObject)->m_cScripts.m_apScripts[nScript];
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
    if (m_pPlaceableMesh->Init(GetFSM().m_nNumStates))
        return m_pPlaceableMesh->LoadMesh();
    return FALSE;
}

// PC 0x004A8A50
CWalkToPoint* CArtPlaceable::GetNearestWalkTo(Vector vPosition)
{
    CWalkToPoint* pNearest = NULL;
    CStateMesh* pMesh = m_pPlaceableMesh ? m_pPlaceableMesh->GetMesh(m_nState) : NULL;
    m_pWalkToPoint = NULL;
    float fNearest = FLT_MAX;
    for (int i = 0; pMesh && i < pMesh->m_nWalkTos; i++)
    {
        CWalkToPoint* pWalkTo = pMesh->GetWalkTo(i);
        Vector vWalkTo = pWalkTo->GetWorldPosition(m_cAnimBase.GetPosition(), m_cAnimBase.GetModel(ANIMBASE_SLOT_MODEL)->GetOrientation());
        Vector vDelta = vWalkTo - vPosition;
        float fDistance = vDelta.m_fZ * vDelta.m_fZ + vDelta.m_fY * vDelta.m_fY + vDelta.m_fX * vDelta.m_fX;
        if (fDistance <= fNearest)
        {
            fNearest = fDistance;
            pNearest = pWalkTo;
            m_nNearestWalkTo = i;
            m_pWalkToPoint = pWalkTo;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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
        pEvent->SetObjectID(0, m_oidSelf.m_nId);
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, LOCK_EVENT_DELAY, m_oidSelf, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, CAIVariantData(pEvent));
    }
    else
    {
        pEvent->m_nType = SCRIPTEVENT_TYPE_FAILTOOPEN;
        pEvent->SetObjectID(0, m_oidSelf.m_nId);
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, LOCK_EVENT_DELAY, m_oidSelf, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, CAIVariantData(pEvent));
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
        int nStrRef;
        if (g_pRules->m_p2DArrays->GetPlaceablesTable()->GetINTEntry(((CResArtPlaceable*)m_pStaticCResObject)->m_nAppearance, "StrRef", &nStrRef))
        {
            m_lsFullName.m_dwStringRef = nStrRef;
            m_lsFullName.m_sString = "";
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
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea == NULL)
        return FALSE;
    CExoArrayList<CObjectId> lEntered;
    CExoArrayList<CObjectId> lExited;
    lExited = m_pTriggerList->m_lTriggers;
    BOOL bAllowed = TRUE;
    if (pArea->ResolveSubAreaTransitions(vTo, &lExited, &lEntered))
    {
        int i;
        for (i = 0; i < lExited.num; i++)
        {
            if (!g_pAppBase->GetCampaign()->GetGameObject(lExited[i])->AsCTrigger()->IsExitable(GetId()))
                bAllowed = FALSE;
        }
        for (i = 0; i < lEntered.num; i++)
        {
            if (!g_pAppBase->GetCampaign()->GetGameObject(lEntered[i])->AsCTrigger()->IsEnterable(GetId()))
                bAllowed = FALSE;
        }
        if (bAllowed)
            m_pTriggerList->HandleSubAreaStateChanges(&lEntered, &lExited);
    }
    return bAllowed;
}

// PC 0x004AB450
void CArtPlaceable::CreateStaticFSM()
{
    CResRef cFSM(m_cFSM.GetResRef());
    m_pResArtPlaceable = (CResArtPlaceable*)g_pExoResMan->GetResObject(cFSM, RESTYPE_FSM);
    if (!m_pResArtPlaceable)
    {
        m_pResArtPlaceable = (CResArtPlaceable*)new CResFSM();
        strncpy(m_pResArtPlaceable->m_szFileType, "FSM ", 4);
        CResRef cNewFSM(m_cFSM.GetResRef());
        g_pExoResMan->SetResObject(cNewFSM, RESTYPE_FSM, m_pResArtPlaceable);
    }
    m_pResArtPlaceable->Demand();
}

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
            pThis->Use("auto", CObjectId::INVALID_ID, FALSE);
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
            pProjectile->m_n2DAEffectRow = nEffectParameter;
            pProjectile->m_oidTarget = oidTarget;
            pProjectile->m_nStyle = -1;
            pProjectile->m_nMove = -1;
            pProjectile->m_n2DAEffect = nEffect;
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
    m_fReserved1304 = -1.0f;
    SetAILevel(1);
    m_bInUseRange = FALSE;
    m_nReserved1324 = 1;
    m_vReserved1312.m_fX = 0.0f;
    m_vReserved1312.m_fY = 0.0f;
    m_vReserved1312.m_fZ = 0.0f;
    m_pBackupPatch = NULL;
    m_nReserved1332 = 0;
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
        if (pElement)
        {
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
        Use("open", CObjectId::INVALID_ID, FALSE);
    }
    else if (GetFSM().Feed(PLACEABLE_USE_SECOND) != -1)
    {
        nUse = PLACEABLE_USE_SECOND;
        Use("closed", CObjectId::INVALID_ID, FALSE);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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
    if (nToggle)
    {
        if (m_pBackupPatch && GetPatch(m_nState))
        {
            g_pAppBase->GetCampaign()->GetActiveArea()->m_cGrid.ApplyGridPatch(GetPatch(m_nState));
            delete m_pBackupPatch;
            m_pBackupPatch = NULL;
        }
        return TRUE;
    }
    delete m_pBackupPatch;
    m_pBackupPatch = NULL;
    CGridPatch* pPatch = GetPatch(m_nState);
    if (pPatch)
    {
        m_pBackupPatch = new CGridPatch(pPatch->m_nCells, pPatch->m_nWidth, pPatch->m_nFirstCell);
        if (m_pBackupPatch)
        {
            memset(m_pBackupPatch->m_pCosts, PATH_COST_OPEN, m_pBackupPatch->m_nCells);
            g_pAppBase->GetCampaign()->GetActiveArea()->m_cGrid.ApplyGridPatch(m_pBackupPatch);
            return TRUE;
        }
        EXOWARNING(FALSE, "CArtPlaceable::SetHexGridPatch(): Couldn't allocate memory for backup patch.");
    }
    return FALSE;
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
                if (m_pTriggerList->GetTriggerAtIndex(i) == pPlaceable->m_pTriggerList->GetTriggerAtIndex(j))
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
                if (m_pTriggerList->GetTriggerAtIndex(i) == pCreature->m_pTriggerList->GetTriggerAtIndex(j))
                {
                    CGameObject* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(m_pTriggerList->GetTriggerAtIndex(i));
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
