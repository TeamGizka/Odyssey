///////////////////////////////////////////////////////////////////////////////
//  ctrigger.cpp
//
//  The triggers of an area: area transitions, traps and combat areas.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include "exoresman.h"
#include "ctrigger.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "aimaster.h"
#include "../script/script.h"
#include "scriptevent.h"
#include "crules.h"
#include "cguimanager.h"
#include "cguiareatransition.h"
#include "cpanelingameloop.h"
#include "ccombat.h"
#include "ccutscenemoves.h"
#include "../Aurora/cdgeometry.h"
#include "ctransformationlist.h"
#include "cgameeffect.h"
#include "../Aurora/aurscene.h"
#include "../CommonInclude/exo2da.h"

// The in game loop page that ends the demo
#define ISFLAT_COLUMN_FLAT              0
#define MGRANDOM_COLUMN_FROM            0
#define MGRANDOM_COLUMN_TO              1
#define MGRANDOM_COLUMN_MISSIONGROUP    3
#define INGAMELOOP_PAGE_DEMO_END 49
#define EFFECT_2DA_TIME_STOP 108

// The area that ends the demo, and the waypoint an area transition uses when it names none
const CExoString CTrigger::WORLDMAP_TRANSITION("worldmap");
const CExoString CTrigger::DEFAULT_DESTINATION_WAYPOINT("start");

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004FBF10
inline CCombatAreaInfo::CCombatAreaInfo(CObjectId oidTrigger)
    : m_bActive(FALSE),
      m_bSubCombatActive(FALSE),
      m_bEnterable(TRUE),
      m_bExitable(TRUE),
      m_bInvulnerable(FALSE),
      m_bCutsceneMode(TRUE),
      m_oidTrigger(oidTrigger),
      m_bCombatOverride(FALSE),
      m_bStartActive(FALSE),
      m_bSubCombat(FALSE),
      m_fInitialCameraAngle(0.0f),
      m_nCombatMusicState(0),
      m_bFlatCombat(FALSE)
{
}

// PC 0x004FA9D0
CTrigger::CTrigger()
{
    SetParents();
    m_bHilited = FALSE;
    m_pCombatAreaInfo = NULL;
    CGameObject* pObject = this;
    if (pObject->GetCGameObject_AI())
    {
        pObject->GetCGameObject_AI()->m_nAILevel = AI_LEVEL_NORMAL;
    }
}
// PC 0x004FCD10
CTrigger::~CTrigger()
{
    Clean();
}

// PC 0x004FC9C0
void CTrigger::Clean()
{
    CGameObject::Clean();
    m_cGeometry.Clean();
    if (m_pCombatAreaInfo)
    {
        delete m_pCombatAreaInfo;
    }
    m_pCombatAreaInfo = NULL;
}

// PC 0x004FE950
void CTrigger::Init()
{
    CGameObject::Init();
}

// PC 0x004FBFB0
BOOL CTrigger::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;
    if (!CGameObject::Load(pRes, pStruct))
    {
        return FALSE;
    }
    m_nRandomEncounter = pRes->ReadFieldINT(pStruct, "RandomEncounter", bSuccess, 0);
    if (!m_cGeometry.Load(pRes, pStruct))
    {
        return FALSE;
    }
    BOOL bCombatArea = pRes->ReadFieldBYTE(pStruct, "CombatArea", bSuccess, 0);
    if (bCombatArea)
    {
        m_pCombatAreaInfo = new CCombatAreaInfo(m_oidSelf);
        m_pCombatAreaInfo->SetStartActive(pRes->ReadFieldBYTE(pStruct, "CombatActive", bSuccess, 0));
        m_pCombatAreaInfo->SetCombatMusicState(pRes->ReadFieldINT(pStruct, "CombatMusicState", bSuccess, 0));
        CCombatAreaInfo* pInfo = m_pCombatAreaInfo;
        pInfo->m_cRandomRewards.m_nXP = pRes->ReadFieldINT(pStruct, "RRewardXP", bSuccess, 0);
        pInfo->m_cRandomRewards.m_nSilver = pRes->ReadFieldINT(pStruct, "RRewardSilver", bSuccess, 0);
        pInfo->m_cRandomRewards.m_nTreasure = pRes->ReadFieldINT(pStruct, "RRewardTreasure", bSuccess, 0);
        pInfo->m_cRandomRewards.m_nPowerUpChance = pRes->ReadFieldINT(pStruct, "RRewardPUpChance", bSuccess, 0);
        pInfo->m_cRandomRewards.m_sPowerUpClass = pRes->ReadFieldCExoString(pStruct, "RRewardPUpClass", bSuccess, "");
        pInfo->m_cRandomRewards.m_nWeight = pRes->ReadFieldINT(pStruct, "RRewardWeight", bSuccess, 0);
        pInfo->m_cRandomRewards.m_nRefresh = pRes->ReadFieldINT(pStruct, "RRewardRefresh", bSuccess, 1);
        pInfo->m_cRandomRewards.m_bWeightOverride = pRes->ReadFieldINT(pStruct, "RRewardWOver", bSuccess, 0);
        pInfo->m_cRandomRewards.m_bActive = pRes->ReadFieldINT(pStruct, "RRewardActive", bSuccess, 1);
        m_pCombatAreaInfo->m_fInitialCameraAngle = pRes->ReadFieldFLOAT(pStruct, "InitialCamAngle", bSuccess, 90.0f);
        BOOL bFlatCombat;
        if (!g_pRules->Get2DArrays()->Get2DA(TWODA_ISFLAT_COMBAT)->GetINTEntry(m_sTag, ISFLAT_COLUMN_FLAT, &bFlatCombat))
        {
            m_pCombatAreaInfo->m_bFlatCombat = FALSE;
            return TRUE;
        }
        m_pCombatAreaInfo->m_bFlatCombat = bFlatCombat;
    }
    return TRUE;
}

// PC 0x004FAB00
BOOL CTrigger::Save(CResGFF* pRes, CResStruct* pStruct)
{
    if (!CGameObject::Save(pRes, pStruct))
    {
        return FALSE;
    }
    if (m_nRandomEncounter)
    {
        pRes->WriteFieldINT(pStruct, m_nRandomEncounter, "RandomEncounter");
    }
    if (!m_cGeometry.Save(pRes, pStruct))
    {
        return FALSE;
    }
    BOOL bCombatArea = m_pCombatAreaInfo != NULL;
    pRes->WriteFieldBYTE(pStruct, bCombatArea, "CombatArea", 0);
    if (bCombatArea)
    {
        if (GetCombatAreaInfo()->m_bStartActive)
        {
            BOOL bActive = GetCombatAreaInfo()->m_bStartActive;
            pRes->WriteFieldBYTE(pStruct, bActive, "CombatActive", 0);
        }
        else
        {
            BOOL bActive = GetCombatAreaInfo()->m_bActive;
            pRes->WriteFieldBYTE(pStruct, bActive, "CombatActive", 0);
        }
        pRes->WriteFieldINT(pStruct, m_pCombatAreaInfo->GetCombatMusicState(), "CombatMusicState");
        CCombatAreaInfo* pInfo = m_pCombatAreaInfo;
        if (pInfo->m_cRandomRewards.m_nXP)
        {
            pRes->WriteFieldINT(pStruct, pInfo->m_cRandomRewards.m_nXP, "RRewardXP");
        }
        if (pInfo->m_cRandomRewards.m_nSilver)
        {
            pRes->WriteFieldINT(pStruct, pInfo->m_cRandomRewards.m_nSilver, "RRewardSilver");
        }
        if (pInfo->m_cRandomRewards.m_nTreasure)
        {
            pRes->WriteFieldINT(pStruct, pInfo->m_cRandomRewards.m_nTreasure, "RRewardTreasure");
        }
        if (pInfo->m_cRandomRewards.m_nPowerUpChance)
        {
            pRes->WriteFieldINT(pStruct, pInfo->m_cRandomRewards.m_nPowerUpChance, "RRewardPUpChance");
        }
        pRes->WriteFieldCExoString(pStruct, pInfo->m_cRandomRewards.m_sPowerUpClass, "RRewardPUpClass", "");
        if (pInfo->m_cRandomRewards.m_nWeight)
        {
            pRes->WriteFieldINT(pStruct, pInfo->m_cRandomRewards.m_nWeight, "RRewardWeight");
        }
        if (pInfo->m_cRandomRewards.m_nRefresh != 1)
        {
            pRes->WriteFieldINT(pStruct, pInfo->m_cRandomRewards.m_nRefresh, "RRewardRefresh");
        }
        if (pInfo->m_cRandomRewards.m_bWeightOverride)
        {
            pRes->WriteFieldINT(pStruct, pInfo->m_cRandomRewards.m_bWeightOverride, "RRewardWOver");
        }
        if (pInfo->m_cRandomRewards.m_bActive != TRUE)
        {
            pRes->WriteFieldINT(pStruct, pInfo->m_cRandomRewards.m_bActive, "RRewardActive");
        }
        float fCameraAngle = (float)(unsigned char)m_pCombatAreaInfo->m_fInitialCameraAngle;
        if (fCameraAngle != 90.0f)
        {
            pRes->WriteFieldFLOAT(pStruct, fCameraAngle, "InitialCamAngle");
        }
    }
    return TRUE;
}

// PC 0x004FAD30
void CTrigger::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject((char*)m_cResRef.GetResRef(), RESTYPE_TRG);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResTrigger();
        strncpy(((CResTrigger*)m_pStaticCResObject)->m_szFileType, "TRG ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_TRG, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
}

// PC 0x004FAE00
void CTrigger::Activate()
{
    CGameObject::Activate();
    if (m_pCombatAreaInfo)
    {
        m_pCombatAreaInfo->m_cRandomRewards.Load(this);
    }
}

// PC 0x004FD620
void CTrigger::Update()
{
    DefaultUpdate();
    if (m_nRoom >= 0)
    {
        AddToRender();
    }
    else
    {
        m_cGeometry.RemoveFromRender();
    }
    if (m_pCombatAreaInfo && m_pCombatAreaInfo->m_bStartActive)
    {
        m_pCombatAreaInfo->SetActive(COMBATAREA_ACTIVATE);
        m_pCombatAreaInfo->SetStartActive(FALSE);
    }
}

// PC 0x004FD670
void CTrigger::Deactivate(BOOL bKeepActive)
{
    CGameObject::Deactivate(bKeepActive);
    if (m_pCombatAreaInfo)
    {
        m_pCombatAreaInfo->SetActive(FALSE);
    }
    m_cGeometry.RemoveFromRender();
}

// PC 0x004FD870
void CTrigger::EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    CExoString sScript;
    if (GetArea()->GetId() != g_pAppBase->GetCampaign()->GetActiveArea()->GetId())
    {
        cData.Free();
        return;
    }
    if (nEventId == CAIMaster::EVENT_TIMED_EVENT)
    {
        CVirtualMachineScript* pScript = cData.GetAsCVirtualMachineScript();
        if (pScript)
        {
            g_pAppBase->GetVirtualMachine()->RunScriptSituation(pScript, GetId().GetId(), TRUE);
            cData.SetNull();
        }
    }
    if (nEventId == CAIMaster::EVENT_DESTROY_OBJECT)
    {
        Deactivate(FALSE);
        cData.Free();
        return;
    }
    if (nEventId == CAIMaster::EVENT_SIGNAL_EVENT)
    {
        CScriptEvent* pEvent = cData.ReleaseAsCScriptEvent();
        EXOASSERTMSG(pEvent, "CTrigger::EventHandler is processing an event without a CScriptEvent when one was expected.");
        CResRef* pScript;
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_SPAWN)
        {
            pScript = GetScript(SCRIPT_ONSPAWN);
            if (pScript)
            {
                pScript->CopyToString(sScript);
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, GetId().GetId(), TRUE);
            }
            GetCGameObject_AI()->m_nPriorActivation = TRUE;
            delete pEvent;
            return;
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_ENTER)
        {
            m_oidLastEntered = pEvent->GetObjectID(0);
            if (GetIsAreaTransition())
            {
                OnEnterAreaTransition();
            }
            else if (GetCombatAreaInfo())
            {
                GetCombatAreaInfo()->AddParticipant(CObjectId(pEvent->GetObjectID(0)));
            }
            if (GetIsTrap())
            {
                OnEnterTrap(pEvent->GetInteger(0));
            }
            else
            {
                pScript = GetScript(SCRIPT_ONENTER);
                if (pScript)
                {
                    pScript->CopyToString(sScript);
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, GetId().GetId(), TRUE);
                }
            }
            if (GetIsOneShot())
            {
                CScriptEvent* pDestroy = new CScriptEvent();
                pDestroy->m_nType = SCRIPTEVENT_TYPE_DESTROY;
                pDestroy->SetObjectID(0, GetId().GetId());
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, GetId(), GetId(), CAIMaster::EVENT_DESTROY_OBJECT, pDestroy);
            }
            delete pEvent;
            return;
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_EXIT)
        {
            if (!IsActive())
            {
                return;
            }
            m_oidLastExited = pEvent->GetObjectID(0);
            if (GetIsTrap())
            {
                OnExitTrap(GetLastExited());
            }
            pScript = GetScript(SCRIPT_ONEXIT);
            if (pScript)
            {
                pScript->CopyToString(sScript);
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
            }
            if (m_pCombatAreaInfo)
            {
                GetCombatAreaInfo()->RemoveParticipant(CObjectId(pEvent->GetObjectID(0)));
            }
            delete pEvent;
            return;
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_USERDEFINED)
        {
            GetCGameObject_AI()->SetUserDefinedEventNumber(pEvent->GetInteger(0));
            pScript = GetScript(SCRIPT_ONUSERDEFINED);
            if (pScript)
            {
                pScript->CopyToString(sScript);
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
            }
            delete pEvent;
            return;
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_DISARM)
        {
            m_oidLastDisarmed = oidCaller;
            pScript = GetScript(SCRIPT_ONDISARM);
            if (pScript)
            {
                pScript->CopyToString(sScript);
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
            }
            delete pEvent;
            if (GetIsDisarmable())
            {
                CScriptEvent* pDestroy = new CScriptEvent();
                pDestroy->m_nType = SCRIPTEVENT_TYPE_DESTROY;
                pDestroy->SetObjectID(0, m_oidSelf.GetId());
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidSelf, m_oidSelf, CAIMaster::EVENT_DESTROY_OBJECT, pDestroy);
            }
            return;
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_CLICKED)
        {
            m_oidLastEntered = oidCaller;
            pScript = GetScript(SCRIPT_ONCLICK);
            if (pScript)
            {
                pScript->CopyToString(sScript);
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
            }
            delete pEvent;
            if (GetIsDisarmable())
            {
                CScriptEvent* pDisarm = new CScriptEvent();
                pDisarm->m_nType = SCRIPTEVENT_TYPE_DISARM;
                pDisarm->SetObjectID(0, m_oidSelf.GetId());
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidSelf, m_oidSelf, CAIMaster::EVENT_DESTROY_OBJECT, pDisarm);
            }
            return;
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_TRAPTRIGGERED)
        {
            pScript = GetScript(SCRIPT_ONTRAPTRIGGERED);
            if (pScript)
            {
                pScript->CopyToString(sScript);
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
            }
            delete pEvent;
            return;
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_CONVERSATION)
        {
            // Wait for the voice of whoever speaks first
            CGameObject* pCaller = g_pAppBase->GetCampaign()->GetGameObject(oidCaller);
            if (!pEvent->GetInteger(0))
            {
                if (GetCGameObject_AI()->m_pVOSoundBank &&
                    !GetCGameObject_AI()->m_pVOSoundBank->IsPrepared())
                {
                    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 1, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    return;
                }
            }
            else if (pCaller && pCaller->GetCGameObject_AI()->m_pVOSoundBank &&
                     !pCaller->GetCGameObject_AI()->m_pVOSoundBank->IsPrepared())
            {
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 1, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                return;
            }
            SetHasDelayedConversation(FALSE);
            if (pCaller)
            {
                pCaller->SetHasDelayedConversation(FALSE);
            }
            unsigned long oidConversation = oidCaller.GetId();
            GetCGameObject_AI()->m_oidDelayedConversation = oidConversation;
            GetCGameObject_AI()->SetConversation(pEvent->GetString(0));
            BOOL bOneLiner = pEvent->GetInteger(1);
            GetCGameObject_AI()->m_bConversationOneLiner = bOneLiner;
            pScript = GetScript(SCRIPT_ONDIALOGUE);
            CExoString sDialogueScript;
            if (pScript)
            {
                sDialogueScript = pScript->GetResRefStr();
            }
            if (sDialogueScript.IsEmpty())
            {
                sDialogueScript = "W_G0_Conversat";
            }
            CExoDebug* pExoDebug = g_pExoBase->GetExoDebug();
            pExoDebug->m_sLogString.DummyFormat("%x: Conversation Event Received, running script %s\n", m_oidSelf.m_nId, sDialogueScript.CStr());
            g_pAppBase->GetVirtualMachine()->RunScript(&sDialogueScript, m_oidSelf.GetId(), TRUE);
            delete pEvent;
            return;
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_ONELINER)
        {
            if (GetCGameObject_AI()->m_pVOSoundBank &&
                !GetCGameObject_AI()->m_pVOSoundBank->IsPrepared())
            {
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 1, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                return;
            }
            SetHasDelayedConversation(FALSE);
            RunConversationOneLiner(pEvent->GetString(0), g_pAppBase->m_pCampaign->GetPlayerCreature()->GetId().GetId(), pEvent->GetInteger(0));
            delete pEvent;
            return;
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_SUBCOMBATSTART)
        {
            if (m_pCombatAreaInfo && m_pCombatAreaInfo->m_bActive)
            {
                m_pCombatAreaInfo->ActivateSubCombatStart();
            }
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_STOPSUBCOMBAT)
        {
            if (m_pCombatAreaInfo)
            {
                m_pCombatAreaInfo->StopSubCombat();
            }
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_SUBCOMBATEND)
        {
            if (m_pCombatAreaInfo)
            {
                m_pCombatAreaInfo->ActivateSubCombatEnd();
            }
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_SUBCOMBATENDSCRIPT)
        {
            if (m_pCombatAreaInfo)
            {
                m_pCombatAreaInfo->RunCombatAreaScript(COMBATAREA_SCRIPT_SUBCOMBATEND);
            }
        }
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_COMBATEND)
        {
            pScript = GetScript(SCRIPT_ONCOMBATEND);
            if (pScript)
            {
                pScript->CopyToString(sScript);
                g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
            }
            delete pEvent;
            return;
        }
        delete pEvent;
    }
    cData.Free();
}

// Dead code: not in the PC executable
void CCombatAreaInfo::ActivateSubCombatEndForTransformation()
{
    RunCombatAreaScript(COMBATAREA_SCRIPT_SUBCOMBATEND);
}

// Dead code: not in the PC executable
void CCombatAreaInfo::OnEnter(const CObjectId& oidObject)
{
    AddParticipant(oidObject);
}

// PC 0x004FAE20
void CTrigger::OnEnterTrap(BOOL bForce)
{
    CExoString sScript;
    g_pAppBase->GetCampaign()->GetGameObject(m_oidLastEntered);
    CResRef* pScript = GetScript(SCRIPT_ONTRAPTRIGGERED);
    if (pScript)
    {
        pScript->CopyToString(sScript);
        g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
    }
}

// Dead code: not in the PC executable
BOOL CTrigger::GetCanFireTrapOnObject(CObjectId oidCreatureEntered, BOOL bForceSet)
{
    return TRUE;
}

// Dead code: not in the PC executable
void CCombatAreaInfo::OnExit(const CObjectId& oidObject)
{
    RemoveParticipant(oidObject);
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

// PC 0x004FB5B0
void CTrigger::OnEnterAreaTransition()
{
    if (CObjectId(m_oidLastEntered).GetObjectType() != OBJECT_TYPE_PLAYERCREATURE)
    {
        return;
    }
    if (GetLinkedToArea() == WORLDMAP_TRANSITION)
    {
        if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_IN_GAME_LOOP, 0);
        }
        ((CPanelInGameLoop*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))->SetActivePage(PANEL_WORLD_MAP);
        ((CPanelInGameLoop*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))->LockCurrentPage(TRUE);
        return;
    }
    CExoString sWaypoint(GetLinkedToTag());
    if (sWaypoint == "")
    {
        sWaypoint = DEFAULT_DESTINATION_WAYPOINT;
    }
    if (m_nRandomEncounter)
    {
        int nRandom = rand() % 2;
        if (nRandom)
        {
            CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
            int nGroup = GetMissionGroup(pArea->GetTag(), GetLinkedToArea());
            if (nGroup != -1)
            {
                g_pAppBase->DoMGEncounter(GetLinkedToArea(), sWaypoint, nGroup, this);
                return;
            }
            EXOWARNING(FALSE, "CTrigger::OnEnterAreaTransition(): Couldn't find from-area/to-area combination in mgrandom.2da");
            g_pAppBase->GetCampaign()->SetPendingNewArea(GetLinkedToArea(), sWaypoint);
        }
        else
        {
            g_pAppBase->GetCampaign()->SetPendingNewArea(GetLinkedToArea(), sWaypoint);
        }
    }
    else
    {
        g_pAppBase->GetCampaign()->SetPendingNewArea(GetLinkedToArea(), sWaypoint);
    }
}

// PC 0x004FB800
void CTrigger::Hilite()
{
    m_bHilited = TRUE;
    UpdateTriggerColor();
    bool bShowText = GetTransitionText().GetString(0) != "" && g_pAppBase->GetCampaign()->GetHexGridSize() <= 0;
    if (bShowText && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION))
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_TRANSITION, 0);
        ((CGuiAreaTransition*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION))->SetAreaTransitionText(GetTransitionText());
        g_pAppBase->GetGuiManager()->SendPanelToBack(g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION));
    }
}

// PC 0x004FB960
void CTrigger::Unhilite()
{
    m_bHilited = FALSE;
    UpdateTriggerColor();
    BOOL bText = GetTransitionText().GetString(0) != "";
    if (bText && g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION))
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AREA_TRANSITION);
    }
}

// Dead code: not in the PC executable
void CTrigger::SetPosition(const Vector& vPosition)
{
    m_cPositional.SetPositionWithHeightCheck(vPosition, GetArea());
}

// Dead code: not in the PC executable
void CTrigger::SetOrientation(const Vector& vOrientation)
{
    m_cPositional.SetOrientation(vOrientation);
}

// PC 0x004FC280
BOOL CTrigger::IsExitable(const CObjectId& oidObject)
{
    BOOL bExitable = TRUE;
    if (m_pCombatAreaInfo && m_pCombatAreaInfo->IsParticipant(oidObject))
    {
        if (!m_pCombatAreaInfo->m_bExitable)
        {
            bExitable = FALSE;
        }
    }
    return bExitable;
}

// PC 0x004FC2C0
BOOL CTrigger::IsEnterable(const CObjectId& oidObject)
{
    BOOL bEnterable = TRUE;
    if (m_pCombatAreaInfo && m_pCombatAreaInfo->IsParticipant(oidObject))
    {
        if (!m_pCombatAreaInfo->m_bEnterable)
        {
            bEnterable = FALSE;
        }
    }
    return bEnterable;
}

// PC 0x004FAEC0
Vector CTrigger::GetHenchmanTriggerLocation(CObjectId oidHenchman)
{
    Vector* pVertices = m_cGeometry.m_pVertices;
    Vector vLocation;
    vLocation = normalize(g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.GetOrientation());
    Vector vPosition = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.GetPosition();
    float fClosest = FLT_MAX;
    int nStart = 0;
    int nEnd = 0;
    for (int i = 0; i < m_cGeometry.m_nVertices; i++)
    {
        int nNext = (i != m_cGeometry.m_nVertices - 1) ? i + 1 : 0;
        float fDistance = DistPointSeg(vPosition, pVertices[i], pVertices[nNext], NULL);
        if (fDistance < fClosest)
        {
            fClosest = fDistance;
            nStart = i;
            nEnd = nNext;
        }
    }
    if (fabs(magnitude(vPosition - pVertices[nStart])) <= fabs(magnitude(vPosition - pVertices[nEnd])))
    {
        vLocation = pVertices[nEnd];
    }
    else
    {
        vLocation = pVertices[nStart];
    }
    return vLocation;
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

// PC 0x004FB050
int CTrigger::GetMissionGroup(const CExoString& sFromArea, const CExoString& sToArea)
{
    CExoString sFrom;
    int nRow = 0;
    CExoString sTo;
    C2DA* p2DA = new C2DA("mgrandom", FALSE);
    int nGroup;
    if (p2DA && p2DA->Load2DArray())
    {
        //
        nGroup = -1;
        if (p2DA->GetNumRows() > 0)
        {
            do
            {
                if (nGroup != -1)
                {
                    break;
                }
                p2DA->GetCExoStringEntry(nRow, MGRANDOM_COLUMN_FROM, &sFrom);
                if (sFrom == sFromArea)
                {
                    p2DA->GetCExoStringEntry(nRow, MGRANDOM_COLUMN_TO, &sTo);
                    if (sTo == sToArea && !p2DA->GetINTEntry(nRow, MGRANDOM_COLUMN_MISSIONGROUP, &nGroup))
                    {
                        nGroup = -1;
                    }
                }
                nRow++;
            }
            while (nRow < p2DA->GetNumRows());
        }
    }
    else
    {
        EXOWARNING(FALSE, "CTrigger::GetMissionRow(): Couldn't load mgrandom.2da");
        nGroup = -1;
    }
    if (p2DA)
    {
        delete p2DA;
    }
    return nGroup;
}

// PC 0x004FB1E0
CRandomRewards* CTrigger::GetRandomRewards()
{
    CRandomRewards* pRewards = NULL;
    if (m_pCombatAreaInfo)
    {
        pRewards = &m_pCombatAreaInfo->m_cRandomRewards;
    }
    return pRewards;
}

// PC 0x004FD400
void CCombatAreaInfo::AddParticipant(const CObjectId& oidParticipant)
{
    if (m_lParticipants.Contains(oidParticipant))
    {
        return;
    }
    m_lParticipants.Add(oidParticipant);
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidParticipant);
    CPlayerCreature* pPlayer;
    BOOL bQueued = FALSE;
    AurPostString("PARTICIPANT ADDED", 5, 4, 3.0f);
    if (pCreature && pCreature->AsCPlayerCreature())
    {
        m_bCutsceneMode = FALSE;
        if (!m_bActive)
        {
            return;
        }
        if (IsHostileInCombatArea(FALSE) && !pCreature->GetCombatState())
        {
            CScriptEvent* pEvent = new CScriptEvent();
            pEvent->m_nType = SCRIPTEVENT_TYPE_SUBCOMBATSTART;
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 500, m_oidTrigger, m_oidTrigger, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            bQueued = TRUE;
        }
    }
    if (m_bActive && IsHostileInCombatArea(FALSE))
    {
        SetExitable(FALSE);
        if (!bQueued)
        {
            if (!pCreature || !pCreature->GetIsSelectedHenchman() || g_pAppBase->GetCampaign()->GetHexGridSize() > 0 ||
                m_bSubCombatActive || (pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature()) == NULL ||
                pPlayer->GetCombatState() || IsPlayerInCombatArea())
            {
                ActivateSubCombatStart();
            }
        }
    }
}

// PC 0x004FB1F0
void CCombatAreaInfo::SetExitable(BOOL bExitable)
{
    m_bExitable = m_bSubCombat ? FALSE : bExitable;
}

// PC 0x004FD6E0
void CCombatAreaInfo::RemoveParticipant(const CObjectId& oidParticipant)
{
    if (!m_lParticipants.Contains(oidParticipant))
    {
        return;
    }
    AurPostString("PARTICIPANT REMOVED", 5, 5, 3.0f);
    m_lParticipants.Remove(oidParticipant);
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidParticipant);
    BOOL bCheckTargets = TRUE;
    CPlayerCreature* pPlayerCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayerCreature->m_bIgnoreCombatEndTransition)
    {
        bCheckTargets = FALSE;
    }
    if (!IsHostileInCombatArea(bCheckTargets) && !m_bCombatOverride)
    {
        if (!pObject || !pObject->AsCCreature() || !pObject->AsCCreature()->GetStatus(STATUS_COMBAT_HOLD))
        {
            SetActive(FALSE);
        }
    }
    if (pObject)
    {
        if (pObject->AsCCreature())
        {
            CTriggerList* pTriggerList = pObject->AsCCreature()->GetTriggerList();
            if (!pTriggerList->IsParticipant(TRUE))
            {
                pObject->AsCCreature()->EndCombatMode(TRUE);
            }
        }
        if (pObject->AsCPlayerCreature())
        {
            m_bCutsceneMode = TRUE;
        }
    }
}

// PC 0x004FD800
void CCombatAreaInfo::SetCombatOverride(BOOL bOverride)
{
    BOOL bWasOverride = m_bCombatOverride;
    m_bCombatOverride = bOverride;
    if (bWasOverride && !bOverride && !ShouldBeInCombat())
    {
        SetActive(FALSE);
    }
}

// PC 0x004FC300
BOOL CCombatAreaInfo::ShouldBeInCombat()
{
    BOOL bCheckTargets = TRUE;
    if (g_pAppBase->GetCampaign()->GetPlayerCreature()->m_bIgnoreCombatEndTransition)
    {
        bCheckTargets = FALSE;
    }
    if (IsHostileInCombatArea(bCheckTargets) || m_bCombatOverride)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x004FBA30
CObjectId CCombatAreaInfo::GetParticipant(int nIndex)
{
    CObjectId oidParticipant = CObjectId::INVALID_OID;
    if (m_lParticipants.num > nIndex)
    {
        oidParticipant = m_lParticipants[nIndex];
    }
    return oidParticipant;
}

// PC 0x004FD590
void CCombatAreaInfo::SetActive(int nActive)
{
    BOOL bSubCombat = m_bSubCombat;
    BOOL bActive = FALSE;
    if (nActive == COMBATAREA_ACTIVATE)
    {
        bActive = TRUE;
    }
    if (nActive == COMBATAREA_ACTIVATE_SUBCOMBAT)
    {
        m_bSubCombat = TRUE;
    }
    else
    {
        m_bSubCombat = FALSE;
    }
    BOOL bWasActive = m_bActive;
    m_bActive = bActive;
    if (!bWasActive && bActive)
    {
        if (IsHostileInCombatArea(FALSE) || m_bCombatOverride)
        {
            RunCombatAreaScript(COMBATAREA_SCRIPT_ENTER);
            ActivateSubCombatStart();
        }
    }
    else if (bWasActive && !bActive)
    {
        RunCombatAreaScript(COMBATAREA_SCRIPT_EXIT);
        ActivateSubCombatEnd();
    }
    else if (!bWasActive && !bActive && bSubCombat && !m_bSubCombat)
    {
        m_bExitable = TRUE;
    }
}

// PC 0x004FBA80
BOOL CCombatAreaInfo::IsPlayerInCombatArea()
{
    BOOL bInCombatArea = FALSE;
    for (int i = 0; i < m_lParticipants.num; i++)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_lParticipants[i]);
        if (pObject && pObject->AsCPlayerCreature())
        {
            bInCombatArea = TRUE;
            break;
        }
    }
    return bInCombatArea;
}

// PC 0x004FB210
void CCombatAreaInfo::RunCombatAreaScript(int nScript)
{
    CExoString sScript;
    CGameObject* pObject;
    switch (nScript)
    {
    case COMBATAREA_SCRIPT_ENTER:
        m_cEnterScript.CopyToString(sScript);
        break;
    case COMBATAREA_SCRIPT_EXIT:
        m_cExitScript.CopyToString(sScript);
        break;
    case COMBATAREA_SCRIPT_SUBCOMBATSTART:
        pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidTrigger);
        if (pObject && pObject->AsCTrigger())
        {
            CResRef* pScript = pObject->AsCTrigger()->GetScript(SCRIPT_ONSUBCOMBATSTART);
            pScript->CopyToString(sScript);
        }
        break;
    case COMBATAREA_SCRIPT_SUBCOMBATEND:
        pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidTrigger);
        if (pObject && pObject->AsCTrigger())
        {
            CResRef* pScript = pObject->AsCTrigger()->GetScript(SCRIPT_ONSUBCOMBATEND);
            pScript->CopyToString(sScript);
        }
        break;
    }
    if (!sScript.IsEmpty())
    {
        g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidTrigger.GetId(), TRUE);
    }
}

// PC 0x004FBAF0
BOOL CCombatAreaInfo::IsParticipant(const CObjectId& oidObject)
{
    BOOL bParticipant = FALSE;
    for (int i = 0; i < m_lParticipants.num; i++)
    {
        if (m_lParticipants[i] == oidObject)
        {
            bParticipant = TRUE;
            break;
        }
    }
    return bParticipant;
}

// PC 0x004FBB60
BOOL CCombatAreaInfo::IsHostileInCombatArea(BOOL bCheckTargets)
{
    BOOL bHostile = FALSE;
    if (m_lParticipants.num > 1)
    {
    for (int i = 0; i < m_lParticipants.num; i++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(GetParticipant(i));
        if (!pCreature)
        {
            continue;
        }
        for (int j = i + 1; j < m_lParticipants.num; j++)
        {
            CCreature* pOther = g_pAppBase->GetCampaign()->GetCreature(GetParticipant(j));
            if (!pOther)
            {
                continue;
            }
            int nValidity = pCreature->m_cTargetingSystem.GetCombatTargetValidity(pOther, FALSE);
            if (!bCheckTargets || nValidity)
            {
                if (nValidity == TARGET_VALIDITY_VALID)
                {
                    bHostile = TRUE;
                    break;
                }
            }
            else if ((pOther->GetStatus(STATUS_KNOCKED_DOWN) || pCreature->GetStatus(STATUS_KNOCKED_DOWN)) &&
                     pOther->IsActive() && pCreature->IsActive())
            {
                bHostile = TRUE;
                break;
            }
        }
        if (bHostile)
        {
            break;
        }
    }
}
return bHostile;
}

// PC 0x004FCF60
void CCombatAreaInfo::ActivateSubCombatStart()
{
    ActivateParticipantsCombat();
    if (m_bSubCombatActive)
    {
        return;
    }
    m_bSubCombatActive = TRUE;
    m_bExitable = FALSE;
    if (HasScript(COMBATAREA_SCRIPT_SUBCOMBATSTART))
    {
        SetParticipantsCombatAI(FALSE);
        if (IsPlayerInCombatArea())
        {
            g_pAppBase->StopCombatInput(TRUE);
        }
        RunCombatAreaScript(COMBATAREA_SCRIPT_SUBCOMBATSTART);
    }
    else
    {
        StopSubCombat();
    }
}

// PC 0x004FD000
void CCombatAreaInfo::ActivateSubCombatEnd()
{
    if (!GetSubCombatActive())
    {
        return;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidTrigger);
    CResRef* pScript = NULL;
    CPlayerCreature* pPlayer;
    if (pObject && pObject->AsCTrigger())
    {
        pScript = pObject->AsCTrigger()->GetScript(SCRIPT_ONSUBCOMBATEND);
    }
    if (pScript && pScript->IsValid())
    {
        m_bSubCombatActive = FALSE;
        SetParticipantsCombatAI(FALSE);
        if (IsPlayerInCombatArea())
        {
            g_pAppBase->StopCombatInput(TRUE);
        }
        pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer->GetStatus(STATUS_TRANSFORMED))
        {
            // Turn the player back before the script plays
            pPlayer->SetStatus(STATUS_TRANSFORMATION_DONE, TRUE, (unsigned int)-1, 2.0f);
            m_bSubCombatActive = FALSE;
            pPlayer->SetStatus(STATUS_TRANSFORMATION_PENDING, FALSE, (unsigned int)-1, 2.0f);
            CScriptEvent* pEvent = new CScriptEvent();
            pEvent->m_nType = SCRIPTEVENT_TYPE_SUBCOMBATENDSCRIPT;
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 3000, m_oidTrigger, m_oidTrigger, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            CTemporaryStyle* pStyle = pPlayer->m_cTransformations.GetCurrentTransformation();
            if (pStyle && pStyle->AsCTransformation())
            {
                pPlayer->SetStatus(STATUS_TRANSFORMING, TRUE, 1, 2.0f);
                if (pPlayer->GetCGameObject_Effects()->FindEffect(EFFECT_TYPE_TRANSFORMED, -1))
                {
                    pPlayer->GetCGameObject_Effects()->RemoveEffectById(pStyle->GetEffectId(), FALSE);
                }
                else
                {
                    pPlayer->StartStyleSwitch(pStyle->m_nStyle, FALSE, TRUE);
                    pPlayer->SetStatus(STATUS_TRANSFORMING, FALSE, (unsigned int)-1, 2.0f);
                }
            }
            return;
        }
        CExoString sScript;
        pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidTrigger);
        if (pObject && pObject->AsCTrigger())
        {
            pScript = pObject->AsCTrigger()->GetScript(SCRIPT_ONSUBCOMBATEND);
            pScript->CopyToString(sScript);
        }
        if (!sScript.IsEmpty())
        {
            g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidTrigger.GetId(), TRUE);
        }
    }
    else
    {
        pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer->GetStatus(STATUS_NO_TRANSFORMATION))
        {
            pPlayer->SetStatus(STATUS_TRANSFORMATION_DONE, TRUE, (unsigned int)-1, 2.0f);
            CScriptEvent* pEvent = new CScriptEvent();
            pEvent->m_nType = SCRIPTEVENT_TYPE_SUBCOMBATEND;
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 3000, m_oidTrigger, m_oidTrigger, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            return;
        }
        if (!pPlayer->GetStatus(STATUS_TRANSFORMED) && !pPlayer->GetStatus(STATUS_TRANSFORMATION_PENDING))
        {
            m_bSubCombatActive = FALSE;
            StopSubCombat();
            return;
        }
        if (pPlayer->GetCombatState())
        {
            pPlayer->SetStatus(STATUS_TRANSFORMATION_DONE, TRUE, (unsigned int)-1, 2.0f);
        }
        m_bSubCombatActive = FALSE;
        pPlayer->SetStatus(STATUS_TRANSFORMATION_PENDING, FALSE, (unsigned int)-1, 2.0f);
        CScriptEvent* pEvent = new CScriptEvent();
        pEvent->m_nType = SCRIPTEVENT_TYPE_STOPSUBCOMBAT;
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 4500, m_oidTrigger, m_oidTrigger, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        CTemporaryStyle* pStyle = pPlayer->m_cTransformations.GetCurrentTransformation();
        if (pStyle && pStyle->AsCTransformation())
        {
            pPlayer->SetStatus(STATUS_TRANSFORMING, TRUE, 1, 2.0f);
            if (pPlayer->GetCGameObject_Effects()->FindEffect(EFFECT_TYPE_TRANSFORMED, -1))
            {
                pPlayer->GetCGameObject_Effects()->RemoveEffectById(pStyle->GetEffectId(), FALSE);
            }
            else
            {
                pPlayer->StartStyleSwitch(pStyle->m_nStyle, FALSE, TRUE);
                pPlayer->SetStatus(STATUS_TRANSFORMING, FALSE, (unsigned int)-1, 2.0f);
            }
        }
    }
}

// No PC copy: inlined into its callers
BOOL CCombatAreaInfo::HasScript(int nScript)
{
    CGameObject* pObject;
    CResRef* pScript;
    switch (nScript)
    {
    case COMBATAREA_SCRIPT_ENTER:
        return m_cEnterScript.IsValid();
    case COMBATAREA_SCRIPT_EXIT:
        return m_cExitScript.IsValid();
    case COMBATAREA_SCRIPT_SUBCOMBATSTART:
        pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidTrigger);
        if (pObject && pObject->AsCTrigger())
        {
            pScript = pObject->AsCTrigger()->GetScript(SCRIPT_ONSUBCOMBATSTART);
            return pScript && pScript->IsValid();
        }
        break;
    case COMBATAREA_SCRIPT_SUBCOMBATEND:
        pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidTrigger);
        if (pObject && pObject->AsCTrigger())
        {
            pScript = pObject->AsCTrigger()->GetScript(SCRIPT_ONSUBCOMBATEND);
            return pScript && pScript->IsValid();
        }
        break;
    }
    return FALSE;
}

BOOL CCombatAreaInfo::IsPlayerInCombatArea(const CObjectId& oidObject)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    return pObject && pObject->AsCPlayerCreature();
}

// PC 0x004FCDB0
void CCombatAreaInfo::StopSubCombat()
{
    if ((GetSubCombatActive() && HasScript(COMBATAREA_SCRIPT_SUBCOMBATSTART)) ||
        (!GetSubCombatActive() && HasScript(COMBATAREA_SCRIPT_SUBCOMBATEND)))
    {
        if (IsPlayerInCombatArea())
        {
            g_pAppBase->StopCombatInput(FALSE);
        }
        SetParticipantsCombatAI(TRUE);
    }
    if (GetSubCombatActive())
    {
        CalculateCombatAreaRewards();
        return;
    }
    DeactivateParticipantsCombat();
    m_bExitable = !GetSubCombat();
    CCombat* pCombat = g_pAppBase->GetCombat();
    CCutsceneMoveSystem* pCutsceneMoveSystem = pCombat->GetCutsceneMoveSystem();
    pCutsceneMoveSystem->m_lMoves.num = 0;
    CScriptEvent* pEvent = new CScriptEvent();
    pEvent->m_nType = SCRIPTEVENT_TYPE_COMBATEND;
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidTrigger, m_oidTrigger, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
}

// PC 0x004FCA00
void CCombatAreaInfo::DeactivateParticipantsCombat()
{
    CExoArrayList<CObjectId> lParticipants(m_lParticipants);
    for (int i = 0; i < lParticipants.num; i++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(lParticipants[i]);
        if (pCreature && pCreature->GetTriggerList()->GetCombatActiveAreaCount(m_oidTrigger) <= 0)
        {
            pCreature->EndCombatMode(FALSE);
            pCreature->UpdateIsAllowedToFade(true);
        }
    }
}

void CCombatAreaInfo::TimeStop(CObjectId& oidCreator, float fDuration)
{
    for (int i = 0; i < m_lParticipants.num; i++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(GetParticipant(i));
        if (pCreature && !pCreature->GetStatus(STATUS_TIME_STOPPED))
        {
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_TIME_STOP, 0);
            pEffect->SetCreator(oidCreator);
            pEffect->SetDuration(fDuration);
            pEffect->m_bShowFloaties = FALSE;
            pCreature->ApplyEffect(pEffect, FALSE, FALSE);
        }
    }
}

void CCombatAreaInfo::IterateOverParticipants()
{
}

// PC 0x004FCAF0
void CCombatAreaInfo::ActivateParticipantsCombat()
{
    BOOL bPlayer = IsParticipant(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId());
    CExoArrayList<CObjectId> lParticipants(m_lParticipants);
    for (int i = 0; i < lParticipants.num; i++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(lParticipants[i]);
        if (pCreature)
        {
            pCreature->StartCombatMode();
            pCreature->UpdateIsAllowedToFade(!bPlayer);
        }
    }
}

// PC 0x004FBCF0
void CCombatAreaInfo::SetParticipantsCombatAI(BOOL bEnable)
{
    for (int i = 0; i < m_lParticipants.num; i++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(GetParticipant(i));
        if (pCreature)
        {
            pCreature->DisableCreatureCombatAI(!bEnable);
        }
    }
}

// PC 0x004FBD80
void CCombatAreaInfo::CalculateCombatAreaRewards()
{
    CRandomRewards* pRewards = &m_cRandomRewards;
    if (!pRewards->m_bWeightOverride)
    {
        pRewards->m_nWeight = 0;
    }
    for (int i = 0; i < m_lParticipants.num; i++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(GetParticipant(i));
        if (pCreature)
        {
            int nFaction = pCreature->GetCGameObject_AI()->GetFaction();
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            int nPlayerFaction = pPlayer->GetCGameObject_AI()->GetFaction();
            if (g_pRules->m_cFactions.GetReputation(nFaction, nPlayerFaction) < REPUTATION_NEUTRAL &&
                !pRewards->m_bWeightOverride)
            {
                pRewards->m_nWeight++;
            }
        }
    }
    if (m_cRandomRewards.m_nRefresh)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidTrigger);
        if (pObject)
        {
            m_cRandomRewards.Load(pObject);
        }
    }
}

// PC 0x004FC340
BOOL CTriggerList::HandleSubAreaStateChanges(CExoArrayList<CObjectId>* plSubAreas, CExoArrayList<CObjectId>* plPrevious)
{
    BOOL bChanged = FALSE;
    CObjectId oidLeft;

    // Whatever the creature is still in is not left
    if (plSubAreas && plPrevious)
    {
        for (int i = 0; i < plSubAreas->num; i++)
        {
            CObjectId* pSubAreas = plSubAreas->element;
            CObjectId oidSubArea = pSubAreas[i];
            if (plPrevious->IndexOf(oidSubArea) != -1)
            {
                plPrevious->Remove(oidSubArea);
            }
        }
    }

    if (plPrevious)
    {
        for (int i = 0; i < plPrevious->num; i++)
        {
            CScriptEvent* pEvent = new CScriptEvent();
            pEvent->m_nType = SCRIPTEVENT_TYPE_EXIT;
            pEvent->SetObjectID(0, m_oidOwner.GetId());
            CObjectId* pPrevious = plPrevious->element;
            oidLeft = pPrevious[i];
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidOwner, oidLeft, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            if (m_lTriggers.Contains(oidLeft))
            {
                m_lTriggers.Remove(oidLeft);
            }
            bChanged = TRUE;
        }
    }

    BOOL bUseAreaTransitions = FALSE;
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(m_oidOwner);
    if (pCreature)
    {
        bUseAreaTransitions = pCreature->m_bUseAreaTransitions;
    }

    if (plSubAreas)
    {
        for (int i = 0; i < plSubAreas->num; i++)
        {
            CObjectId* pSubAreas = plSubAreas->element;
            CObjectId oidSubArea = pSubAreas[i];
            CTrigger* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(oidSubArea)->AsCTrigger();
            if (!bUseAreaTransitions || !pTrigger || !pTrigger->GetIsAreaTransition())
            {
                if (!pCreature || !pCreature->GetStatus(STATUS_DO_NOT_ENTER_COMBAT_AREAS) || !pTrigger->GetCombatAreaInfo())
                {
                    CScriptEvent* pEvent = new CScriptEvent();
                    pEvent->m_nType = SCRIPTEVENT_TYPE_ENTER;
                    pEvent->SetObjectID(0, m_oidOwner.GetId());
                    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidOwner, oidSubArea, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
                m_lTriggers.AddUnique(oidSubArea);
                bChanged = TRUE;
            }
        }
    }

    return bChanged;
}

// PC 0x004FCBE0
void CTriggerList::AddToCombatAreas(BOOL bActiveOnly)
{
    for (int i = 0; i < m_lTriggers.GetSize(); i++)
    {
        CTrigger* pTrigger = GetCombatArea(i, bActiveOnly);
        if (pTrigger)
        {
            CScriptEvent* pEvent = new CScriptEvent();
            pEvent->m_nType = SCRIPTEVENT_TYPE_ENTER;
            pEvent->SetObjectID(0, m_oidOwner.GetId());
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidOwner, pTrigger->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        }
    }
}

// PC 0x004FD830
void CTriggerList::RemoveFromCombatAreas(BOOL bActiveOnly)
{
    for (int i = 0; i < m_lTriggers.num; i++)
    {
        CTrigger* pTrigger = GetCombatArea(i, bActiveOnly);
        if (pTrigger)
        {
            pTrigger->GetCombatAreaInfo()->RemoveParticipant(m_oidOwner);
        }
    }
}

// PC 0x004FCCC0
void CTriggerList::DoCombatAreaRewards(CGameObject* pObject, BOOL bActiveOnly)
{
    for (int i = 0; i < m_lTriggers.num; i++)
    {
        CTrigger* pTrigger = GetCombatArea(i, bActiveOnly);
        if (pTrigger)
        {
            pTrigger->GetRandomRewards()->DoRewardPass(pObject, 1, 0);
        }
    }
}

// PC 0x004FC6B0
CTrigger* CTriggerList::GetCombatArea(int nIndex, BOOL bActiveOnly)
{
    CTrigger* pTrigger = NULL;
    if (nIndex < m_lTriggers.num)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(GetTriggerAtIndex(nIndex));
        if (pObject && pObject->AsCTrigger() && pObject->AsCTrigger()->GetCombatAreaInfo())
        {
            CTrigger* pCombatTrigger = pObject->AsCTrigger();
            if (bActiveOnly)
            {
                if (pCombatTrigger->GetCombatAreaInfo()->m_bActive)
                {
                    pTrigger = pObject->AsCTrigger();
                }
            }
            else
            {
                pTrigger = pCombatTrigger;
            }
        }
    }
    return pTrigger;
}

// PC 0x004FBE70
CObjectId CTriggerList::GetTriggerAtIndex(int nIndex)
{
    CObjectId oidTrigger = CObjectId::INVALID_ID;
    if (nIndex >= 0 && nIndex < m_lTriggers.num)
    {
        oidTrigger = m_lTriggers[nIndex];
    }
    return oidTrigger;
}

// PC 0x004FC740
CTrigger* CTriggerList::GetFirstCombatArea(BOOL bActiveOnly)
{
    CTrigger* pTrigger = NULL;
    for (int i = 0; i < m_lTriggers.num; i++)
    {
        pTrigger = GetCombatArea(i, bActiveOnly);
        if (pTrigger)
        {
            break;
        }
    }
    return pTrigger;
}

// PC 0x004FC770
BOOL CTriggerList::IsInCombatArea(int bActiveOnly)
{
    BOOL bResult = FALSE;
    if (GetCombatArea(0, bActiveOnly))
    {
        bResult = TRUE;
    }
    return bResult;
}

BOOL CTriggerList::IsInCombatArea(const CObjectId& oidObject)
{
    for (int i = 0; i < m_lTriggers.num; i++)
    {
        CTrigger* pTrigger = GetCombatArea(i, FALSE);
        if (pTrigger && pTrigger->GetId() == oidObject)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x004FC790
BOOL CTriggerList::IsParticipant(BOOL bActiveOnly)
{
    BOOL bParticipant = FALSE;
    for (int i = 0; i < m_lTriggers.num; i++)
    {
        CTrigger* pTrigger = GetCombatArea(i, bActiveOnly);
        if (pTrigger)
        {
            CCombatAreaInfo* pInfo = pTrigger->GetCombatAreaInfo();
            if (pInfo->IsParticipant(m_oidOwner))
            {
                bParticipant = TRUE;
                break;
            }
        }
    }
    return bParticipant;
}

// PC 0x004FC7F0
BOOL CTriggerList::IsInCombatAreaCutsceneMode(BOOL bCheckAll)
{
    BOOL bCutsceneMode = FALSE;
    for (int i = 0; i < m_lTriggers.num; i++)
    {
        CTrigger* pTrigger = GetCombatArea(i, FALSE);
        if (pTrigger && (!bCheckAll || pTrigger->GetCombatAreaInfo()->m_bActive) &&
            pTrigger->GetCombatAreaInfo()->m_bCutsceneMode)
        {
            bCutsceneMode = TRUE;
            break;
        }
    }
    return bCutsceneMode;
}

BOOL CTriggerList::IsInCombatAreaSuspended()
{
    for (int i = 0; i < m_lTriggers.num; i++)
    {
        CTrigger* pTrigger = GetCombatArea(i, FALSE);
        if (pTrigger && pTrigger->GetCombatAreaInfo()->GetSubCombat())
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x004FC8B0
int CTriggerList::GetCombatActiveAreaCount(CObjectId oidExclude)
{
    int nCount = 0;
    for (int i = 0; i < m_lTriggers.num; i++)
    {
        CTrigger* pTrigger = GetCombatArea(i, TRUE);
        if (pTrigger && pTrigger->GetId() != oidExclude &&
            (pTrigger->GetCombatAreaInfo()->IsHostileInCombatArea(FALSE) || pTrigger->GetCombatAreaInfo()->m_bCombatOverride))
        {
            nCount++;
        }
    }
    return nCount;
}

// PC 0x004FC980
int CTriggerList::GetCombatAreaCount(BOOL bActiveOnly)
{
    int nCount = 0;
    for (int i = 0; i < m_lTriggers.num; i++)
    {
        if (GetCombatArea(i, bActiveOnly))
        {
            nCount++;
        }
    }
    return nCount;
}

// PC 0x004FB340
void CTriggerList::TimeStopAllCombatAreas(BOOL bStop)
{
    float fFactor;
    if (bStop)
        fFactor = 0.000001f;
    else
        fFactor = 1000000.0f;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    int nCreatures = pCampaign->GetListSize(pCampaign->m_oidActiveArea.GetArea(), OBJECT_TYPE_CREATURE, TRUE) + pCampaign->GetListSize(pCampaign->m_oidActiveArea.GetArea(), OBJECT_TYPE_CREATURE, FALSE);
    for (int i = 0; i < nCreatures; i++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetTotalCreature(i);
        pCreature->m_fTimeFactor = fFactor * pCreature->m_fTimeFactor;
        pCreature->m_cAI.m_fTimeFactor = pCreature->m_fTimeFactor;
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->SetTimeFactor(fFactor * g_pAppBase->GetCampaign()->GetPlayerCreature()->GetTimeFactor());
    if (bStop)
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetStatus(STATUS_TIME_STOPPED, TRUE, (unsigned int)-1, 2.0f);
    }
    else
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetStatus(STATUS_TIME_STOPPED, FALSE, (unsigned int)-1, 2.0f);
    }
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    pArea->GetScene()->MultiplySceneSpeed(fFactor, 3, true);
}

// PC 0x004FBEA0
void CTrigger::AddToRender()
{
    if (m_pCombatAreaInfo)
    {
        m_cGeometry.AddToRender(GetArea()->GetScene(), 1.0f, 0.0f, 0.0f, 0.1f);
    }
    else
    {
        m_cGeometry.AddToRender(GetArea()->GetScene(), 1.0f, 1.0f, 1.0f, 0.1f);
    }
    UpdateTriggerColor();
}

// PC 0x004FB480
void CTrigger::UpdateTriggerColor()
{
    if (IsActive())
    {
        BOOL bAreaTransition = GetIsAreaTransition();
        BOOL bTrap = GetIsTrap();
        m_cGeometry.UpdateTriggerColor(m_bHilited, GetIsDetectable(), bTrap, bAreaTransition);
    }
}
