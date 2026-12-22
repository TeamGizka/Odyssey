#include "worldtimer.h"

#include "serveraimaster.h"
#include "nwsobject.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "nwmessage.h"
#include "nwscript.h"
#include "clientexoapp.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "nwsplayer.h"
#include "exobase.h"
#include "gameobjectarray.h"
#include "nwsitem.h"
#include "nwsarea.h"
#include "serverexoappinternal.h"
#include "factionmanager.h"
#include "nwsspellimpact.h"
#include "nwsplaceable.h"
#include "guiingame.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "nwcobject.h"
#include "nwcplaceable.h"
#include "nwcanimbase.h"
#include "nwrules.h"
#include "swparty.h"
#include "nwccreature.h"
#include "nwcitem.h"
#include "nwsscriptevent.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "exoinput.h"

#include "clientexoappinternal.h"
#include "nwscombatround.h"
#include "swmain.h"
#include "nwsmodule.h"
#include "pathfindinfo.h"
#include "nwsdoor.h"

#include "nwskill.h"
#include "aurdraw.h"

static inline void DeleteActionNode(CSWSObjectActionNode* pAction)
{
    delete pAction;
}


int RenderAi = 0;

int OverrideReputation = CSWSObject::REPUTATION_NO_OVERRIDE;
// PC 0x005DACE0 GOG 0x005DAD50 Xbox 0x001FDB30
void CSWSCreature::SetPreDialogPosition(Vector vPosition)
{
    m_vPreDialogPosition = vPosition;
}
// PC 0x005DAD00 GOG 0x005DAD70 Xbox 0x001FDB50
void CSWSCreature::SetPreDialogOrientation(Vector vOrientation)
{
    m_vPreDialogOrientation = vOrientation;
}
// PC 0x005DAD20 GOG 0x005DAD90 Xbox 0x001FDB70
int CSWSObject::GetAcceptableAction(unsigned long nActionType)
{
    int nResult;

    switch (nActionType)
    {
    case 1:
    case 7:
    case 9:
    case 12:
    case 15:
    case 20:
    case 21:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 46:
    case 50:
    case 54:
    case 55:
    case 56:
    case 61:
    case 63:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    {
        nResult = 1;
        break;
    }
    default:
    {
        nResult = 0;
        break;
    }
    }

    return nResult;
}
// PC 0x005DADA0 GOG 0x005DAE10 Xbox 0x001FDBF0
unsigned short CSWSObject::GetAQActionIDByID(unsigned short nActionType,
                                  BOOL bSpecialAction)
{

    if (bSpecialAction)
    {
        int nAction = nActionType;
        if (nAction != ACTION_UNEQUIP_ITEM)
            return nAction != ACTION_WAIT ? ::ACTION_INVALID : AQ_ACTION_SPECIAL_WAIT;
        return AQ_ACTION_UNEQUIP_ITEM;
    }

    switch (nActionType)
    {
    case ACTION_MOVE_TO_POINT:
        return ::ACTION_MOVETOPOINT;
    case ACTION_PICK_UP_ITEM:
        return ::ACTION_PICKUPITEM;
    case ACTION_DROP_ITEM:
        return ::ACTION_DROPITEM;
    case ACTION_PHYSICAL_ATTACKS:
        return ::ACTION_ATTACKOBJECT;
    case ACTION_COMBAT:
        return AQ_ACTION_COMBAT;
    case ACTION_CAST_SPELL:
        return ::ACTION_CASTSPELL;
    case ACTION_OPEN_DOOR:
        return ::ACTION_OPENDOOR;
    case ACTION_CLOSE_DOOR:
        return ::ACTION_CLOSEDOOR;
    case ACTION_DIALOG_OBJECT:
        return ::ACTION_DIALOGOBJECT;
    case ACTION_DISARM_MINE:
        return ::ACTION_DISABLETRAP;
    case ACTION_RECOVER_MINE:
        return ::ACTION_RECOVERTRAP;
    case ACTION_FLAG_MINE:
        return ::ACTION_FLAGTRAP;
    case ACTION_EXAMINE_MINE:
        return ::ACTION_EXAMINETRAP;
    case ACTION_SET_MINE:
        return ::ACTION_SETTRAP;
    case ACTION_UNLOCK_OBJECT:
        return ::ACTION_OPENLOCK;
    case ACTION_LOCK_OBJECT:
        return ::ACTION_LOCK;
    case ACTION_USE_OBJECT:
        return ::ACTION_USEOBJECT;
    case ACTION_ANIMAL_EMPATHY:
        return ::ACTION_ANIMALEMPATHY;
    case ACTION_REST:
        return ::ACTION_REST;
    case ACTION_TAUNT:
        return ::ACTION_TAUNT;
    case ACTION_ITEM_CAST_SPELL:
        return ::ACTION_ITEMCASTSPELL;
    case ACTION_COUNTER_SPELL:
        return ::ACTION_COUNTERSPELL;
    case ACTION_HEAL:
        return ::ACTION_HEAL;
    case ACTION_PICK_POCKET:
        return ::ACTION_PICKPOCKET;
    case ACTION_FORCE_FOLLOW_OBJECT:
        return ::ACTION_FOLLOW;
    case ACTION_FOLLOW_LEADER:
        return ::ACTION_FOLLOWLEADER;
    case ACTION_FOLLOW_OWNER:
        return ::ACTION_FOLLOWOWNER;
    case ACTION_WAIT:
        return ::ACTION_WAIT;
    case ACTION_DOOR_SABER:
        return ::ACTION_DOORSABER;
    case ACTION_SWITCH_WEAPONS:
        return ::ACTION_SWITCHWEAPONS;
    case ACTION_STANCE_TOTAL_DEFENSE:
        return ::ACTION_TOTALDEFENSE;
    case ACTION_STANCE_MEDITATIVE:
        return ::ACTION_MEDITATIVE;
    default:
        return ::ACTION_INVALID;
    }

}

// Dead code: not in the PC executable
unsigned short CSWSObject::GetIDByAQActionID(unsigned short nAQActionID)
{
    switch (nAQActionID)
    {
    case ::ACTION_MOVETOPOINT:
        return ACTION_MOVE_TO_POINT;
    case ::ACTION_PICKUPITEM:
        return ACTION_PICK_UP_ITEM;
    case ::ACTION_DROPITEM:
        return ACTION_DROP_ITEM;
    case ::ACTION_ATTACKOBJECT:
        return ACTION_PHYSICAL_ATTACKS;
    case AQ_ACTION_COMBAT:
        return ACTION_COMBAT;
    case ::ACTION_CASTSPELL:
        return ACTION_CAST_SPELL;
    case ::ACTION_OPENDOOR:
        return ACTION_OPEN_DOOR;
    case ::ACTION_CLOSEDOOR:
        return ACTION_CLOSE_DOOR;
    case ::ACTION_DIALOGOBJECT:
        return ACTION_DIALOG_OBJECT;
    case ::ACTION_DISABLETRAP:
        return ACTION_DISARM_MINE;
    case ::ACTION_RECOVERTRAP:
        return ACTION_RECOVER_MINE;
    case ::ACTION_FLAGTRAP:
        return ACTION_FLAG_MINE;
    case ::ACTION_EXAMINETRAP:
        return ACTION_EXAMINE_MINE;
    case ::ACTION_SETTRAP:
        return ACTION_SET_MINE;
    case ::ACTION_OPENLOCK:
        return ACTION_UNLOCK_OBJECT;
    case ::ACTION_LOCK:
        return ACTION_LOCK_OBJECT;
    case ::ACTION_USEOBJECT:
        return ACTION_USE_OBJECT;
    case ::ACTION_ANIMALEMPATHY:
        return ACTION_ANIMAL_EMPATHY;
    case ::ACTION_REST:
        return ACTION_REST;
    case ::ACTION_TAUNT:
        return ACTION_TAUNT;
    case ::ACTION_ITEMCASTSPELL:
        return ACTION_ITEM_CAST_SPELL;
    case AQ_ACTION_UNEQUIP_ITEM:
        return ACTION_UNEQUIP_ITEM;
    case ::ACTION_COUNTERSPELL:
        return ACTION_COUNTER_SPELL;
    case ::ACTION_HEAL:
        return ACTION_HEAL;
    case ::ACTION_FOLLOW:
        return ACTION_FORCE_FOLLOW_OBJECT;
    case ::ACTION_FOLLOWLEADER:
        return ACTION_FOLLOW_LEADER;
    case AQ_ACTION_SPECIAL_WAIT:
    case ::ACTION_WAIT:
        return ACTION_WAIT;
    default:
        return ACTION_TYPE_INVALID;
    }
}
#define NWSOBJECTAI_DEBUG_LINE_LOW 0.01f
#define NWSOBJECTAI_DEBUG_LINE_HIGH 1.0f
// PC 0x005DAFA0 GOG 0x005DB010 Xbox 0x001FDDF0
unsigned long CSWSObject::AIActionDialogObject(CSWSObjectActionNode* pNode)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE)
    {
        SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
        return ACTION_FAILED;
    }

    OBJECT_ID oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
    CExoString sDialog;
    sDialog = *(CExoString*)pNode->m_pParameter[1];
    BOOL bPrivateConversation = (int)pNode->m_pParameter[2];
    int nDialogType = (int)pNode->m_pParameter[3];
    BOOL bIgnoreStartRange = (int)pNode->m_pParameter[4];
    OBJECT_ID oidOriginalLeader = (OBJECT_ID)pNode->m_pParameter[5];

    int nCharacters = g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters;
    if (nCharacters > 0)
    {
#ifdef _XBOX
        for (int nCharacter = 0; nCharacter < nCharacters; nCharacter++)
        {
            CSWCCreature* pCharacter =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nCharacter);
            if (pCharacter != NULL && pCharacter->GetServerCreature() != NULL &&
                pCharacter->GetServerCreature()->GetDeadTemp() == 0)
                goto FoundCharacter;
        }
        SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
        return ACTION_FAILED;
#else
        int nCharacter = 0;
        while (1)
        {
            CSWCCreature* pCharacter =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nCharacter);
            if (pCharacter != NULL && pCharacter->GetServerCreature() != NULL &&
                pCharacter->GetServerCreature()->GetDeadTemp() == 0)
                break;
            if (++nCharacter >= nCharacters)
            {
                SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID);
                g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
                return ACTION_FAILED;
            }
        }
#endif
    }

#ifdef _XBOX
FoundCharacter:
#endif
    if (oidOriginalLeader == OBJECT_INVALID)
    {
        CGameObject* pGameObject;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidTarget, &pGameObject) != CGameObjectArray::SUCCESS)
        {
            SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
            return ACTION_FAILED;
        }
        CSWSObject* pTarget = pGameObject->AsSWSObject();
        if (!pTarget->m_bCommandable || pTarget->GetDead() == TRUE)
        {
            SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
            return ACTION_FAILED;
        }

        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
        CSWSCreature* pPlayerCreature = g_pAppManager->GetServerExoApp()->GetPlayerCreature();
        if (pPlayerCreature == NULL)
            return ACTION_IN_PROGRESS;
        OBJECT_ID oidPlayer = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(
            pPlayerCreature->GetId());
        CSWCObject* pClientPlayer = g_pAppManager->GetClientExoApp()->GetGameObject(oidPlayer);
        if (pClientPlayer == NULL || pClientPlayer->AsSWCObject() == NULL)
            return ACTION_IN_PROGRESS;

        BOOL bDelayDialog = g_pAppManager->GetClientExoApp()->GetAreaNotReadyToDisplay() ||
            g_pAppManager->GetClientExoApp()->GetPausedByCombat() ||
            g_pAppManager->GetClientExoApp()->GetAutoPaused();
        if (bDelayDialog)
        {
            AddActionToFront(ACTION_DIALOG_OBJECT, pNode->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_STRING, &sDialog,
                ACTION_PARAM_INTEGER, &bPrivateConversation,
                ACTION_PARAM_INTEGER, &nDialogType,
                ACTION_PARAM_INTEGER, &bIgnoreStartRange,
                ACTION_PARAM_OBJECT, &oidOriginalLeader,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            return ACTION_COMPLETE;
        }

        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(1);
        if (AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = AsSWSCreature();
            pCreature->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);
            pCreature->SetActivity(CSWSCreature::ACTIVITY_DIALOG, FALSE, 0);
            if (!bIgnoreStartRange)
            {
                if (nDialogType == 0)
                {
                    Vector vDelta = m_vPosition - pTarget->m_vPosition;
                    if (vDelta * vDelta > CSWSArea::MAX_OBJECT_START_CONVERSATION_DISTANCE *
                        CSWSArea::MAX_OBJECT_START_CONVERSATION_DISTANCE)
                    {
                        OBJECT_ID oidArea = pGameObject->AsSWSObject()->m_oidArea;
                        Vector vPosition;
                        float fRange;
                        AsSWSCreature()->GetUseRange(oidTarget, vPosition, fRange, FALSE);
                        fRange += 1.0f;
                        vPosition = (vPosition + m_vPosition) * 0.5f;

                        AddActionToFront(ACTION_DIALOG_OBJECT, pNode->m_nGroupActionId,
                            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_STRING, &sDialog,
                            ACTION_PARAM_INTEGER, &bPrivateConversation,
                            ACTION_PARAM_INTEGER, &nDialogType,
                            ACTION_PARAM_INTEGER, &bIgnoreStartRange,
                            ACTION_PARAM_INTEGER, &oidOriginalLeader,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        pCreature->AddMoveToPointActionToFront(pNode->m_nGroupActionId,
                            vPosition, oidArea, oidTarget, TRUE, fRange, 0.0f,
                            FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, FALSE);
                        return ACTION_COMPLETE;
                    }
                }
                else
                {
                    nDialogType = 0;
                    if (!AsSWSCreature()->GetIsInUseRange(oidTarget, 1.0f, FALSE))
                    {
                        OBJECT_ID oidArea = pGameObject->AsSWSObject()->m_oidArea;
                        Vector vPosition;
                        float fRange;
                        AsSWSCreature()->GetUseRange(oidTarget, vPosition, fRange, FALSE);
                        fRange += 1.0f;
                        vPosition = (vPosition + m_vPosition) * 0.5f;
                        AddActionToFront(ACTION_DIALOG_OBJECT, pNode->m_nGroupActionId,
                            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_STRING, &sDialog,
                            ACTION_PARAM_INTEGER, &bPrivateConversation,
                            ACTION_PARAM_INTEGER, &nDialogType,
                            ACTION_PARAM_INTEGER, &bIgnoreStartRange,
                            ACTION_PARAM_OBJECT, &oidOriginalLeader,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        pCreature->AddMoveToPointActionToFront(pNode->m_nGroupActionId,
                            vPosition, oidArea, oidTarget, TRUE, fRange, 0.0f,
                            FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, FALSE);
                        return ACTION_COMPLETE;
                    }
                }
            }
        }

        CSWSCreature* pTargetCreature = pTarget->AsSWSCreature();
        OBJECT_ID oidPlayerCreature = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayerCreature);
        if (pPlayer != NULL && GetClientObject() != NULL &&
            GetClientObject()->AsSWCCreature() != NULL &&
            GetClientObject()->AsSWCCreature()->m_bInParty && GetId() != pPlayer->m_oidPCObject)
        {
            if (pTarget->m_bPartyInteract || !pTarget->GetDialogResref().IsValid() ||
                pTarget->GetId() == pPlayer->m_oidPCObject)
            {
                if (pTarget->GetId() == pPlayer->m_oidPCObject && pTarget->GetClientObject() != NULL &&
                    pTarget->GetClientObject()->AsSWCCreature() != NULL &&
                    pTarget->GetClientObject()->AsSWCCreature()->m_bInParty)
                {
                    g_pAppManager->GetClientExoApp()->ChangeCharacter(CSWParty::LEADER_PLAYER, FALSE);
                }
            }
            else
            {
                CSWSCreature* pOriginalPlayer = g_pAppManager->GetServerExoApp()->GetGameObject(
                    pPlayer->m_oidPCObject)->AsSWSCreature();
                if (pOriginalPlayer != NULL && pOriginalPlayer->m_bInParty)
                {
                    if (pOriginalPlayer->m_bCombatState && pOriginalPlayer->m_nItemUseState == CSWSCreature::COMBAT_STATE_NOTIFY)
                    {
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
                        return ACTION_FAILED;
                    }
                    CSWCCreature* pLeader = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
                    OBJECT_ID oidServerLeader = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(pLeader->GetId());
                    CSWSCreature* pServerLeader = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidServerLeader);
                    Vector vLeaderPosition = pServerLeader->m_vPosition;
                    pLeader->ClearAllActions();
                    pServerLeader->ClearAllActions(TRUE);
                    for (int nMember = 1; nMember < CSWParty::MAX_MEMBERS; nMember++)
                    {
                        CSWCCreature* pMember =
                            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nMember);
                        if (pMember != NULL)
                        {
                            OBJECT_ID oidServerMember = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(pMember->GetId());
                            CGameObject* pServerMember = g_pAppManager->GetServerExoApp()->GetGameObject(oidServerMember);
                            if (pServerMember != NULL && pServerMember->AsSWSCreature() != NULL)
                            {
                                pServerMember->AsSWSCreature()->ClearAllActions(TRUE);
                                pMember->ClearAllActions();
                            }
                            Vector vDelta = vLeaderPosition - pMember->m_vPosition;
                            if (vDelta * vDelta >= DIALOG_FOLLOWER_RELOCATE_DISTANCE_SQUARED)
                            {
                                AurDrawLine(vLeaderPosition + Vector(0.0f, 0.0f, NWSOBJECTAI_DEBUG_LINE_LOW),
                                                     pMember->m_vPosition + Vector(0.0f, 0.0f, NWSOBJECTAI_DEBUG_LINE_LOW), 0);
                                AurDrawLine(vLeaderPosition + Vector(0.0f, 0.0f, NWSOBJECTAI_DEBUG_LINE_HIGH),
                                                     pMember->m_vPosition + Vector(0.0f, 0.0f, NWSOBJECTAI_DEBUG_LINE_HIGH), 1);
                                CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
#ifdef _XBOX
                                Vector vOffset = *pParty->GetMemberFormationOffset(nMember);
                                Vector vFollow = pParty->GetMemberData(nMember)->m_vFormationPosition;
                                int nPathIndex = pParty->GetMemberData(nMember)->m_nFormationPathIndex;
#else
                                Vector vOffset = pParty->m_aPartyMemberData[nMember].m_vFormationOffset;
                                Vector vFollow = pParty->m_aPartyMemberData[nMember].m_vFormationPosition;
                                int nPathIndex = pParty->m_aPartyMemberData[nMember].m_nFormationPathIndex;
#endif
                                CSWPartyFollowData* pPathData = pParty->m_cFollowPaths.GetPathData(nPathIndex);
                                float fFacing = pPathData->m_fFacing;
                                Vector vAxis(0.0f, 0.0f, 1.0f);
                                Vector vPosition = vFollow + Quaternion(vAxis, DegToRad(fFacing)) * vOffset;
                                g_pAppManager->GetServerExoApp()->ComputeSafeLocation(
                                    vPosition, 10.0f, pServerMember->GetId(), 0, &vPosition);
                                pMember->SetPosition(vPosition);
                            }
                        }
                    }
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->StartGlobalFade(
                        0, 0.0f, 0.75f, Vector(0.0f, 0.0f, 0.0f));
                    g_pExoInput->SetActive(FALSE);
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bHoldWorldFadeInForDialog = TRUE;
                    oidOriginalLeader = pServerLeader->GetId();
                    if (pOriginalPlayer->GetDeadTemp())
                    {
                        CGameEffect* pEffect = new CGameEffect(1);
                        pEffect->m_nType = CSWSEffectListHandler::EFFECT_RESURRECTION;
                        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                        pOriginalPlayer->ApplyEffect(pEffect, FALSE, FALSE);
                        pOriginalPlayer->m_bRaiseable = TRUE;
                    }
                    pOriginalPlayer->AddActionToFront(ACTION_DIALOG_OBJECT, pNode->m_nGroupActionId,
                        ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_STRING, &sDialog,
                        ACTION_PARAM_INTEGER, &bPrivateConversation,
                        ACTION_PARAM_INTEGER, &nDialogType,
                        ACTION_PARAM_INTEGER, &bIgnoreStartRange,
                        ACTION_PARAM_OBJECT, &oidOriginalLeader,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    return ACTION_FAILED;
                }
            }

        }
        pTargetCreature = pTarget->AsSWSCreature();
        if (pTargetCreature != NULL && pTargetCreature->m_bInParty)
        {
            pTargetCreature->m_bPreDialogPositionSaved = TRUE;
            pTargetCreature->SetPreDialogPosition(pTargetCreature->m_vPosition);
            pTargetCreature->SetPreDialogOrientation(pTargetCreature->m_vOrientation);
        }
    }
    else
    {
        if (!g_pAppManager->GetClientExoApp()->GetInGameGui()->IsGlobalFading())
        {
            CGameObject* pOriginalLeader = g_pAppManager->GetServerExoApp()->GetGameObject(oidOriginalLeader);
            if (pOriginalLeader != NULL && pOriginalLeader->AsSWSCreature() != NULL)
            {
                CSWSCreature* pLeaderCreature = pOriginalLeader->AsSWSCreature();
                Vector vPosition = m_vPosition;
                Vector vLeaderPosition = pLeaderCreature->m_vPosition;
                Vector vOrientation = pLeaderCreature->m_vOrientation;
                if (pLeaderCreature->m_bInParty)
                {
                    pLeaderCreature->m_bPreDialogPositionSaved = TRUE;
                    pLeaderCreature->SetPreDialogPosition(vLeaderPosition);
                    pLeaderCreature->SetPreDialogOrientation(vOrientation);
                }
                CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
                if (pTarget != NULL && pTarget->AsSWSObject() != NULL)
                {
                    const Vector& vTargetPosition = pTarget->AsSWSObject()->m_vPosition;
                    vOrientation = vTargetPosition - vLeaderPosition;
                }
                SetPosition(vLeaderPosition, TRUE, TRUE, FALSE);
                SetOrientation(vOrientation);
                pOriginalLeader->AsSWSCreature()->SetPosition(vPosition, TRUE, TRUE, FALSE);
                if (GetClientObject() != NULL && GetClientObject()->AsSWCCreature() != NULL)
                {
                    GetClientObject()->AsSWCCreature()->SetPosition(vLeaderPosition);
                    GetClientObject()->AsSWCCreature()->SetOrientation(vOrientation);
                }
                OBJECT_ID oidServerLeader = pOriginalLeader->AsSWSCreature()->GetId();
                OBJECT_ID oidClientLeader = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidServerLeader);
                g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidClientLeader);
                if (pOriginalLeader->AsSWSCreature() != NULL &&
                    pOriginalLeader->AsSWSCreature()->GetClientCreature() != NULL)
                    pOriginalLeader->AsSWSCreature()->GetClientCreature()->SetPosition(vPosition);
                OBJECT_ID oidPlayerCreature = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
                g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayerCreature);
                g_pAppManager->GetClientExoApp()->ChangeCharacter(CSWParty::LEADER_PLAYER, FALSE);
                OBJECT_ID oidPostDialogLeader = oidOriginalLeader;
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_oidPostDialogCharacterSwitch = oidPostDialogLeader;
                g_pExoInput->SetActive(TRUE);
            }
        }
        else
        {
            AddActionToFront(ACTION_DIALOG_OBJECT, pNode->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_STRING, &sDialog,
                ACTION_PARAM_INTEGER, &bPrivateConversation,
                ACTION_PARAM_INTEGER, &nDialogType,
                ACTION_PARAM_INTEGER, &bIgnoreStartRange,
                ACTION_PARAM_OBJECT, &oidOriginalLeader,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            return ACTION_FAILED;
        }
    }

    CScriptEvent* pEvent = new CScriptEvent;
    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DIALOGUE;
    pEvent->SetInteger(0, -1);
    pEvent->SetInteger(1, -1);
    pEvent->SetInteger(2, bPrivateConversation);
    pEvent->SetInteger(3, bIgnoreStartRange);
    pEvent->SetString(0, sDialog);
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
        0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    return ACTION_COMPLETE;
}
// PC 0x005DC030 GOG 0x005DC0A0 Xbox 0x001FEFF0
unsigned long CSWSObject::AIActionPauseDialog(CSWSObjectActionNode* pNode)
{
    CSWSCreature* pCreature;
    int nDeadTemp = 0;

    if (AsSWSCreature() != NULL)
    {
        pCreature = AsSWSCreature();
        nDeadTemp = pCreature->GetDeadTemp();
    }

    if (GetDead() == TRUE || GetIsPCDying() == TRUE || nDeadTemp == 1)
    {
        SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID);
        return ACTION_FAILED;
    }

    m_bDialogPaused = TRUE;
    if (AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature2 = AsSWSCreature();
        pCreature2->m_nActivitiesLocked |= CSWSCreature::DIALOG_PAUSED;
    }
    return ACTION_COMPLETE;
}
// PC 0x005DC0D0 GOG 0x005DC140 Xbox 0x001FF090
unsigned long CSWSObject::AIActionResumeDialog(CSWSObjectActionNode* pNode)
{
    int nDeadTemp = 0;

    if (AsSWSCreature() != NULL)
        nDeadTemp = AsSWSCreature()->GetDeadTemp();

    if (GetDead() == TRUE || GetIsPCDying() == TRUE || nDeadTemp == 1)
    {
        SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID);
        return ACTION_FAILED;
    }
    else
    {
        m_bDialogPaused = FALSE;
        if (AsSWSCreature() != NULL)
        {
            AsSWSCreature()->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);
            CSWSCreature* pCreature = AsSWSCreature();
            pCreature->m_nActivitiesLocked &= ~CSWSCreature::DIALOG_PAUSED;
            AsSWSCreature()->SetActivity(CSWSCreature::ACTIVITY_STEALTH, FALSE, 0);
        }
        return ACTION_COMPLETE;
    }
}
// PC 0x005DC190 GOG 0x005DC200 Xbox 0x001FF150
unsigned long CSWSObject::AIActionSpeakStrRef(CSWSObjectActionNode* pNode)
{
    if (AsSWSCreature() != NULL)
    {
        AsSWSCreature()->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);
        AsSWSCreature()->SetActivity(CSWSCreature::ACTIVITY_STEALTH, FALSE, 0);
    }

    unsigned long nPlayer = (unsigned long)pNode->m_pParameter[0];
    unsigned long nStrRef = (unsigned long)pNode->m_pParameter[1];
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    pServer->GetSWSMessage()->SendServerToPlayerChatStrRefMessage(
        nStrRef, m_nId, nPlayer);
    return ACTION_COMPLETE;
}
// PC 0x005DC1F0 GOG 0x005DC260 Xbox 0x001FF1B0
unsigned long CSWSObject::AIActionSpeak(CSWSObjectActionNode* pNode)
{
    CExoString sMessage;

    if (AsSWSCreature() != NULL)
    {
        AsSWSCreature()->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);
        AsSWSCreature()->SetActivity(CSWSCreature::ACTIVITY_STEALTH, FALSE, 0);
    }

    sMessage = *(CExoString*)pNode->m_pParameter[0];
    unsigned long nType = (unsigned long)pNode->m_pParameter[1];
    {
        CExoString sTargetName("");
        g_pAppManager->GetServerExoApp()->GetSWSMessage()
            ->SendServerToPlayerChatMessage(nType, m_nId, sMessage, -1,
                                            sTargetName);
    }
    return ACTION_COMPLETE;
}
// PC 0x005DC2F0 GOG 0x005DC360 Xbox 0x001FF270
unsigned long CSWSObject::AIActionDoCommand(CSWSObjectActionNode* pNode)
{
    int nDeadTemp = 0;

    if (AsSWSCreature() != NULL)
    {
        nDeadTemp = AsSWSCreature()->GetDeadTemp();
    }

    if (GetDead() == TRUE || GetIsPCDying() == TRUE || nDeadTemp == 1)
    {
        return ACTION_FAILED;
    }

    g_pVirtualMachine->RunScriptSituation(pNode->m_pParameter[0], m_nId, TRUE);
    pNode->m_pParameter[0] = NULL;
    return ACTION_COMPLETE;
}
// PC 0x005DC380 GOG 0x005DC3F0 Xbox 0x001FF300
unsigned long CSWSObject::AIActionWait(CSWSObjectActionNode* pNode)
{
    int nDeadTemp = 0;

    if (AsSWSCreature() != NULL)
    {
        nDeadTemp = AsSWSCreature()->GetDeadTemp();
    }

    if (GetDead() == TRUE || GetIsPCDying() == TRUE || nDeadTemp != 0)
    {
        return ACTION_FAILED;
    }
    float fWaitDuration;
    memcpy(&fWaitDuration, &pNode->m_pParameter[0], sizeof(float));
    unsigned long nCurrentDay;
    unsigned long nCurrentTime;
    unsigned long nElapsedDay;
    unsigned long nElapsedTime;

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    pServer->GetWorldTimer()->GetWorldTime(
        &nCurrentDay, &nCurrentTime);
    pServer = g_pAppManager->GetServerExoApp();
    pServer->GetWorldTimer()->SubtractWorldTimes(
        nCurrentDay, nCurrentTime, m_nStartActionCalendarDay, m_nStartActionTimeOfDay,
        &nElapsedDay, &nElapsedTime);
    if (nElapsedTime < (unsigned long)(fWaitDuration * 1000.0f))
    {
        return ACTION_IN_PROGRESS;
    }
    return ACTION_COMPLETE;
}
// PC 0x005E08F0 GOG 0x005E0920 Xbox 0x002036D0
unsigned long CSWSObject::AIActionGiveItem(CSWSObjectActionNode* pNode)
{
    CSWSItem* pItem = NULL;
    if (pNode->m_nNumParams < 2)
        return ACTION_FAILED;

    OBJECT_ID oidItem = (OBJECT_ID)pNode->m_pParameter[0];
    OBJECT_ID oidTarget = (OBJECT_ID)pNode->m_pParameter[1];
    int nQuantity = (int)pNode->m_pParameter[2];
    BOOL bAddToQueue = (int)pNode->m_pParameter[3];
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
        return ACTION_FAILED;

    if (AsSWSCreature() != NULL &&
        !AsSWSCreature()->GetIsInUseRange(oidTarget, 0.0f, FALSE))
    {
        Vector vPosition;
        float fRange;
        BOOL bRun = FALSE;
        BOOL bCheckRange = TRUE;
        AsSWSCreature()->GetUseRange(oidTarget, vPosition, fRange, FALSE);
        Vector vDelta = m_vPosition - vPosition;
        if (vDelta * vDelta > GIVE_ITEM_RUN_DISTANCE_SQUARED)
            bRun = TRUE;

        AddActionToFront(ACTION_GIVE_ITEM, pNode->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_INTEGER, &nQuantity, ACTION_PARAM_INTEGER, &bAddToQueue,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_POINT, pNode->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &vPosition.m_fX,
            ACTION_PARAM_FLOAT, &vPosition.m_fY,
            ACTION_PARAM_FLOAT, &vPosition.m_fZ,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, pNode->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
            ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_FLOAT, &fRange,
            ACTION_PARAM_INTEGER, &bCheckRange,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        OBJECT_ID oidArea = m_oidArea;
        Vector vOrientation;
        AsSWSCreature()->AddMoveToPointActionToFront(
            pNode->m_nGroupActionId, vPosition, oidArea, oidTarget,
            bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, vOrientation, 0, 0, FALSE);
        return ACTION_COMPLETE;
    }

    pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem == NULL)
        return ACTION_FAILED;
    if (pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_CREDITS)
    {
        if (AsSWSCreature() != NULL)
        {
            int nGold = pItem->m_nStackSize;
            AsSWSCreature()->RemoveGold(nGold, TRUE);
        }
    }
    else if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_PAZAAK_CARD &&
             AsSWSCreature() != NULL)
        AsSWSCreature()->RemovePazaakCard(pItem);

    BOOL bDisplayFeedback = TRUE;
    if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_CREDITS)
        bDisplayFeedback = FALSE;
    if (nQuantity != GIVE_ITEM_QUANTITY_ALL)
    {
        CSWSItem* pSplitItem = pItem->SplitItem(nQuantity);
        if (pSplitItem != NULL)
            pItem = pSplitItem;
    }

    if (pTarget->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
    {
        {
            CExoLocString sName;
            if (pItem != NULL)
            {
                sName = pItem->m_sLocalizedName;
            }
            OBJECT_ID oidPossessor = pItem->m_oidPossessor;
            pTarget->AsSWSCreature()->AcquireItem(&pItem, oidPossessor,
                                                 OBJECT_INVALID, bDisplayFeedback);
            if (bAddToQueue && pTarget->AsSWSCreature()->m_bInParty)
            {
                g_pAppManager->GetClientExoApp()->GetInGameGui()->AddReceivedItemToList(sName);
                g_pAppManager->GetClientExoApp()->GetInGameGui()
                    ->UpdateStatus(GUI_STATUS_ITEM_RECEIVED, 0);
            }
        }
    }
    else if (pTarget->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
    {
        {
            OBJECT_ID oidPossessor = pItem->m_oidPossessor;
            pTarget->AsSWSPlaceable()->AcquireItem(&pItem, oidPossessor,
                                                  bDisplayFeedback);
        }
    }
    else if (pTarget->m_nObjectType == SW_OBJECT_TYPE_ITEM)
    {
        {
            int nBaseItem = pTarget->AsSWSItem()->GetBaseItemType();
            if (g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem)->m_bContainer == TRUE)
            {
                OBJECT_ID oidPossessor = pItem->m_oidPossessor;
                pTarget->AsSWSItem()->AcquireItem(&pItem, oidPossessor,
                                                 bDisplayFeedback);
            }
        }
    }
    return ACTION_COMPLETE;
}
// PC 0x005DC480 GOG 0x005DC4F0 Xbox 0x001FF400
unsigned long CSWSObject::AIActionTakeItem(CSWSObjectActionNode* pNode)
{
    if (pNode->m_nNumParams < 1)
    {
        return ACTION_FAILED;
    }

    OBJECT_ID oidItem = (OBJECT_ID)pNode->m_pParameter[0];
    OBJECT_ID oidPossessor = (OBJECT_ID)pNode->m_pParameter[1];
    BOOL bAddToQueue = (int)pNode->m_pParameter[2];
    CGameObject* pGameObject;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CGameObjectArray* pObjectArray = pServer->GetObjectArray();
    CSWSItem* pItem = NULL;
    if (pObjectArray->GetGameObject(
            oidItem, &pGameObject) == CGameObjectArray::SUCCESS &&
        pGameObject != NULL)
    {
        pItem = pGameObject->AsSWSItem();
    }
    if (pItem == NULL)
    {
        return ACTION_FAILED;
    }
    if (m_nObjectType == SW_OBJECT_TYPE_CREATURE)
    {
        if (AsSWSCreature()->AcquireItem(&pItem, oidPossessor,
                                        OBJECT_INVALID, bAddToQueue) &&
            bAddToQueue)
        {
            CSWSCreature* pPossessor = g_pAppManager->GetServerExoApp()
                ->GetCreatureByGameObjectID(oidPossessor);
            if (pPossessor != NULL && pPossessor->m_bInParty)
            {
                g_pAppManager->GetClientExoApp()->GetInGameGui()
                    ->UpdateStatus(GUI_STATUS_ITEM_LOST, 0);
                return ACTION_COMPLETE;
            }
        }
    }
    else if (m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
    {
        AsSWSPlaceable()->AcquireItem(&pItem, oidPossessor, TRUE);
    }
    return ACTION_COMPLETE;
}
// PC 0x005DC590 GOG 0x005DC600 Xbox 0x001FF510
unsigned long CSWSObject::AIActionCloseDoor(CSWSObjectActionNode* pNode)
{
    float fDelay;
    float fRange;
    int nDeadTemp = 0;
    if (AsSWSCreature() != NULL)
        nDeadTemp = AsSWSCreature()->GetDeadTemp();

    if (GetDead() != TRUE && GetIsPCDying() != TRUE && nDeadTemp != 1)
    {
        if (AsSWSCreature() != NULL)
            AsSWSCreature()->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);

        BOOL bRun = FALSE;
        OBJECT_ID oidDoor = (OBJECT_ID)pNode->m_pParameter[0];
        if (pNode->m_nNumParams > 1 && pNode->m_pParameter[1] != NULL)
            bRun = (int)pNode->m_pParameter[1];

        CGameObject* pObject;
        Vector vPosition;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        if (pServer->GetObjectArray()->GetGameObject(
                oidDoor, &pObject) == CGameObjectArray::SUCCESS)
        {
            if (AsSWSCreature() != NULL)
            {
                if (pObject->AsSWSDoor() == NULL && pObject->AsSWSPlaceable() == NULL)
                    return ACTION_FAILED;

                CSWSArea* pArea = ((CSWSObject*)pObject)->GetArea();
                AsSWSCreature()->GetUseRange(oidDoor, vPosition, fRange, FALSE);
                if (GetArea() != pObject->AsSWSObject()->GetArea() ||
                    !AsSWSCreature()->GetIsInUseRange(oidDoor, 0.0f, FALSE))
                {
                    AsSWSCreature()->AddActionToFront(
                        ACTION_CLOSE_DOOR, ACTION_GROUP_NEW,
                        ACTION_PARAM_OBJECT, &oidDoor, ACTION_PARAM_INTEGER, &bRun,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    Vector vOrientation;
                    AsSWSCreature()->AddMoveToPointActionToFront(
                        pNode->m_nGroupActionId, vPosition,
                        pObject->AsSWSObject()->m_oidArea, OBJECT_INVALID,
                        bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, vOrientation, 0, 0, FALSE);
                    return ACTION_COMPLETE;
                }
            }

            SetLockOrientationToObject(oidDoor);
            pServer = g_pAppManager->GetServerExoApp();
            pServer->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, m_nId, oidDoor, CServerAIMaster::EVENT_CLOSE_OBJECT, NULL);
            fDelay = 0.5f;
            AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId,
                             ACTION_PARAM_FLOAT, &fDelay,
                             0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            return ACTION_COMPLETE;
        }
    }
    return ACTION_FAILED;
}
// PC 0x005DC870 GOG 0x005DC8E0 Xbox 0x001FF7F0
unsigned long CSWSObject::AIActionLockObject(CSWSObjectActionNode* pNode)
{
    int bSuccess = FALSE;
    BOOL bTake20 = FALSE;
    int nDeadTemp = 0;
    if (AsSWSCreature() != NULL)
        nDeadTemp = AsSWSCreature()->GetDeadTemp();

    if (GetDead() != TRUE && GetIsPCDying() != TRUE && nDeadTemp != 1)
    {
        if (AsSWSCreature() != NULL)
            AsSWSCreature()->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);

        OBJECT_ID oidObject = (OBJECT_ID)pNode->m_pParameter[0];
        CGameObject* pGameObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidObject);
        CSWSObject* pObject = pGameObject->AsSWSObject();
        if (pObject == NULL)
        {
            if (AsSWSCreature() != NULL)
            {
                AsSWSCreature()->StopGuiTimingBar();
                AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
            }
            return ACTION_FAILED;
        }

        if (AsSWSCreature() != NULL)
        {
            Vector vPosition;
            float fRange;
            if (!AsSWSCreature()->GetIsInUseRange(oidObject, 0.0f, FALSE))
            {
                AsSWSCreature()->GetUseRange(oidObject, vPosition, fRange, FALSE);
                AddActionToFront(ACTION_LOCK_OBJECT, pNode->m_nGroupActionId,
                    ACTION_PARAM_OBJECT, &oidObject,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
                    pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                {
                    AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pNode->m_nGroupActionId,
                        ACTION_PARAM_OBJECT, &oidObject,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                }
                else
                {
                    AddActionToFront(ACTION_CHANGE_FACING_POINT, pNode->m_nGroupActionId,
                        ACTION_PARAM_FLOAT, &vPosition.m_fX,
                        ACTION_PARAM_FLOAT, &vPosition.m_fY,
                        ACTION_PARAM_FLOAT, &vPosition.m_fZ,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                }
                OBJECT_ID oidArea = pObject->m_oidArea;
                Vector vOrientation;
                AsSWSCreature()->AddMoveToPointActionToFront(
                    pNode->m_nGroupActionId, vPosition, oidArea, oidObject,
                    TRUE, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, vOrientation, 0, 0, FALSE);
                return ACTION_COMPLETE;
            }
        }

        if (AsSWSCreature() != NULL && !AsSWSCreature()->m_bLockAnimationPlayed)
        {
            AsSWSCreature()->m_bLockAnimationPlayed = TRUE;
            int nAnimation;
            BOOL bLooping = TRUE;
            if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                nAnimation = CREATURE_ANIMATION_LOCKPICK_DOOR;
            else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                nAnimation = CREATURE_ANIMATION_LOCKPICK_PLACEABLE;
            float fSpeed = 1.0f;
            float fDuration = 1.5f;
            AddActionToFront(ACTION_LOCK_OBJECT, pNode->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidObject,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_PLAY_ANIMATION, pNode->m_nGroupActionId,
                ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
                ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bLooping,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AsSWSCreature()->StartGuiTimingBar(CSWSCreature::LOCK_ACTION_TIME_MS,
                                               CSWSCreature::GUI_TIMING_LOCK);
            return ACTION_COMPLETE;
        }

        if (AsSWSCreature() != NULL && AsSWSCreature()->EvaluateLock(pObject, TRUE) == TRUE)
        {
            AsSWSCreature()->StopGuiTimingBar();
            AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
            return ACTION_COMPLETE;
        }

        if (AsSWSCreature() == NULL ||
            AsSWSCreature()->GetIsInUseRange(oidObject, 0.0f, FALSE))
        {
            if (pObject->AsSWSDoor() != NULL)
            {
                if (pObject->AsSWSDoor()->m_bLocked)
                {
                    if (AsSWSCreature() != NULL)
                    {
                        CSWCCMessageData* pData = new CSWCCMessageData;
                        pData->SetObjectID(0, pObject->GetId());
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_LOCKED, pData);

                        if (pData != NULL)
                        {
                            AsSWSCreature()->StopGuiTimingBar();
                            AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
                        }
                        else
                        {
                            AsSWSCreature()->StopGuiTimingBar();
                            AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
                        }
                    }
                    return ACTION_FAILED;
                }
                if (pObject->AsSWSDoor()->m_bKeyRequired)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidObject, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    if (AsSWSCreature() != NULL)
                    {
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_KEY_REQUIRED, NULL);
                        AsSWSCreature()->StopGuiTimingBar();
                        AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
                    }
                    return ACTION_FAILED;
                }
                if (pObject->GetId() == GetId())
                {
                    pObject->AsSWSDoor()->m_bLocked = TRUE;
                    bSuccess = TRUE;
                }
            }
            else if (pObject->AsSWSPlaceable() != NULL)
            {
                if (pObject->AsSWSPlaceable()->m_bLocked)
                {
                    if (AsSWSCreature() != NULL)
                    {
                        CSWCCMessageData* pData = new CSWCCMessageData;
                        pData->SetObjectID(0, pObject->GetId());
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_LOCKED, pData);
                        if (pData != NULL)
                        {
                            AsSWSCreature()->StopGuiTimingBar();
                            AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
                        }
                        else
                        {
                            AsSWSCreature()->StopGuiTimingBar();
                            AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
                        }
                    }
                    return ACTION_FAILED;
                }
                if (pObject->AsSWSPlaceable()->m_bKeyRequired)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidObject, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    if (AsSWSCreature() != NULL)
                    {
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_KEY_REQUIRED, NULL);
                        AsSWSCreature()->StopGuiTimingBar();
                        AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
                    }
                    return ACTION_FAILED;
                }
                if (pObject->GetId() == GetId())
                {
                    pObject->AsSWSPlaceable()->m_bLocked = TRUE;
                    bSuccess = TRUE;
                }
            }

            int nRoll;
            int nSkillRank;

            int nDC;
            if (AsSWSCreature() != NULL)
            {
                if (AsSWSCreature()->m_bCombatState)
                    nRoll = rand() % 20 + 1;
                else
                {
                    nRoll = 20;
                    bTake20 = TRUE;
                }
                nSkillRank = AsSWSCreature()->GetStats()->GetSkillRank(CSWSkill::SKILL_SECURITY, NULL, FALSE);
                if (pObject->AsSWSDoor() != NULL)
                {
                    if (pObject->AsSWSDoor()->m_nCloseLockDC < 1)
                        nDC = 1;
                    else
                    {
                        unsigned char nCloseLockDC = pObject->AsSWSDoor()->m_nCloseLockDC;
                        nDC = nCloseLockDC;
                    }
                    if (nRoll + nSkillRank >= nDC)
                    {
                        pObject->AsSWSDoor()->m_bLocked = TRUE;
                        bSuccess = TRUE;
                    }
                }
                else if (pObject->AsSWSPlaceable() != NULL)
                {
                    if (pObject->AsSWSPlaceable()->m_nCloseLockDC < 1)
                        nDC = 1;
                    else
                    {
                        unsigned char nCloseLockDC = pObject->AsSWSPlaceable()->m_nCloseLockDC;
                        nDC = nCloseLockDC;
                    }
                    if (nRoll + nSkillRank >= nDC)
                    {
                        pObject->AsSWSPlaceable()->m_bLocked = TRUE;
                        bSuccess = TRUE;
                    }
                }
            }

            if (bSuccess)
            {
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidObject, CServerAIMaster::EVENT_LOCK_OBJECT, NULL);
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_LOCKED;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), pObject->GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
            if (AsSWSCreature() != NULL)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(CSWCCMessageData::SKILL_DATA_CREATURE, GetId());
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME, CSWCCMessageData::SKILL_DATA_SECURITY_STRREF);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, nRoll);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, nSkillRank);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, nDC);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, bTake20);
                if (nRoll + nSkillRank >= nDC)
                    pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_SUCCESS);
                else if (bTake20)
                    pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_RETRY);
                else
                    pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_FAILED);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION, CSWCCMessageData::SKILL_DATA_SECURITY_STRREF);
                AsSWSCreature()->BroadcastSkillData(pData);
            }
        }
        if (AsSWSCreature() != NULL)
        {
            AsSWSCreature()->StopGuiTimingBar();
            AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
        }
        return ACTION_COMPLETE;
    }
    if (AsSWSCreature() != NULL)
    {
        AsSWSCreature()->StopGuiTimingBar();
        AsSWSCreature()->m_bLockAnimationPlayed = FALSE;
    }
    return ACTION_FAILED;
}
// PC 0x005DD170 GOG 0x005DD1E0 Xbox 0x00200070
unsigned long CSWSObject::AIActionSwitchWeapons(CSWSObjectActionNode* pNode)
{
    CSWSCreature* pCreature = AsSWSCreature();
    ClearAllActions(TRUE);
    if (pCreature != NULL)
    {
        CSWSItem* pRight = pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        CSWSItem* pLeft = pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
        CSWSItem* pRight2 = pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND2);
        CSWSItem* pLeft2 = pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND2);
        pCreature->ClearAllActions(TRUE);
        pCreature->m_pcCombatRound->RemoveAllActions();
        BOOL bHasAlternateWeapons = TRUE;
        if (pRight2 == NULL && pLeft2 == NULL)
        {
            bHasAlternateWeapons = FALSE;
        }
        BOOL bInstant = bHasAlternateWeapons;
        if (g_pAppManager->GetClientExoApp()->GetPlayerMovementInput())
        {
            bInstant = TRUE;
        }
        if (pLeft2 != NULL)
        {
            pCreature->RunUnequip(pLeft2->GetId(), CGameObjectArray::INVALIDOBJID, FALSE, NULL, FALSE, bInstant);
        }
        if (pRight2 != NULL)
        {
            pCreature->RunUnequip(pRight2->GetId(), CGameObjectArray::INVALIDOBJID, FALSE, NULL, FALSE, bInstant);
        }
        if (pLeft != NULL)
        {
            pCreature->RunUnequip(pLeft->GetId(), CGameObjectArray::INVALIDOBJID, FALSE, NULL, FALSE, bInstant);
        }
        if (pRight != NULL)
        {
            pCreature->RunUnequip(pRight->GetId(), CGameObjectArray::INVALIDOBJID, FALSE, NULL, FALSE, bInstant);
        }
        if (pRight2 != NULL)
        {
            pCreature->RunEquip(pRight2->GetId(), INVENTORY_SLOT_RIGHTHAND, FALSE);
        }
        if (pLeft2 != NULL)
        {
            pCreature->RunEquip(pLeft2->GetId(), INVENTORY_SLOT_LEFTHAND, FALSE);
        }
        if (pRight != NULL)
        {
            pCreature->RunEquip(pRight->GetId(), INVENTORY_SLOT_RIGHTHAND2, FALSE);
        }
        if (pLeft != NULL)
        {
            pCreature->RunEquip(pLeft->GetId(), INVENTORY_SLOT_LEFTHAND2, FALSE);
        }
        if (pCreature->m_bCombatState && pCreature->m_nItemUseState == 1)
        {
            OBJECT_ID oidTarget = pCreature->m_pcCombatRound->m_oidRoundTarget;
            if (oidTarget != OBJECT_INVALID)
            {
                pCreature->AddAttackActions(oidTarget, 0, 0, FALSE, FALSE, FALSE, FALSE, 1, 10009,
                                            1500, 1, FALSE, 0, 4, 0);
            }
        }
    }
    return ACTION_COMPLETE;
}
// PC 0x005DD350 GOG 0x005DD3C0 Xbox 0x00200250
unsigned long CSWSObject::AIActionSetCommandable(CSWSObjectActionNode* pNode)
{
    int nDeadTemp = 0;

    if (AsSWSCreature() != NULL)
    {
        nDeadTemp = AsSWSCreature()->GetDeadTemp();
    }

    if (GetDead() || GetIsPCDying() || nDeadTemp)
    {
        return ACTION_FAILED;
    }

    BOOL bCommandable;
    memcpy(&bCommandable, &pNode->m_pParameter[0], sizeof(bCommandable));
    m_bCommandable = bCommandable;
    return ACTION_COMPLETE;
}
// PC 0x005DD3C0 GOG 0x005DD430 Xbox 0x002002C0
BOOL CSWSObject::AddUseObjectAction(OBJECT_ID oidObject)
{
    if (!m_bCommandable)
    {
        return FALSE;
    }

    AddAction(0x28u, 0xffffu, ACTION_PARAM_OBJECT, &oidObject, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
              NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
BOOL CSWSObject::AddGiveItemActions(OBJECT_ID oidItem, OBJECT_ID oidTarget,  // PC 0x005DD420 GOG 0x005DD490 Xbox 0x00200320
                                  int nQuantity, BOOL bAddToQueue)
{
    CGameObject* pGameObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pGameObject == NULL)
    {
        return FALSE;
    }
    if (pGameObject->AsSWSObject() == NULL)
    {
        return FALSE;
    }

    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        CSWSCreature* pCreature = AsSWSCreature();
        OBJECT_ID oidPossessor = pItem->m_oidPossessor;
        CSWSCreature* pPossessor =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidPossessor);
        if ((pPossessor == NULL || pCreature == NULL ||
             !pPossessor->m_bInParty || !pCreature->m_bInParty) &&
            pItem->m_oidPossessor != GetId())
        {
            return FALSE;
        }

        if (m_bCommandable)
        {
            int nStackSize = pItem->m_nStackSize;
            if (nQuantity > nStackSize)
            {
                nQuantity = nStackSize;
            }
            AddAction(ACTION_GIVE_ITEM, ACTION_GROUP_LAST,
                      ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_OBJECT, &oidTarget,
                      ACTION_PARAM_INTEGER, &nQuantity, ACTION_PARAM_INTEGER, &bAddToQueue,
                      0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}
BOOL CSWSObject::AddTakeItemActions(OBJECT_ID oidItem, OBJECT_ID oidTarget,  // PC 0x005DD530 GOG 0x005DD5A0 Xbox 0x00200430
                                  BOOL bAddToQueue)
{
    int bRun = FALSE;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CGameObject* pGameObject = pServer->GetGameObject(oidTarget);
    if (pGameObject == NULL)
    {
        return FALSE;
    }
    CSWSObject* pTarget = pGameObject->AsSWSObject();
    if (pTarget == NULL)
    {
        return FALSE;
    }
    pServer = g_pAppManager->GetServerExoApp();
    CSWSItem* pItem = pServer->GetItemByGameObjectID(oidItem);
    if (pItem == NULL || pItem->m_oidPossessor == m_nId || !m_bCommandable)
    {
        return FALSE;
    }
    if (AsSWSCreature() != NULL)
    {
        Vector vDifference = m_vPosition - pTarget->m_vPosition;
        if (vDifference.m_fX * vDifference.m_fX +
            vDifference.m_fY * vDifference.m_fY +
            vDifference.m_fZ * vDifference.m_fZ > TAKE_ITEM_RUN_DISTANCE_SQUARED)
        {
            bRun = TRUE;
        }
        Vector vOrientation;
        OBJECT_ID oidArea = pTarget->GetArea()->GetId();
        AsSWSCreature()->AddMoveToPointAction(
            ACTION_GROUP_NEW, pTarget->m_vPosition, oidArea,
            oidTarget, bRun, 1.0f, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, vOrientation, 0, 0, FALSE);
    }
    AddAction(ACTION_TAKE_ITEM, ACTION_GROUP_NEW,
              ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_OBJECT, &oidTarget,
              ACTION_PARAM_INTEGER, &bAddToQueue,
              0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x005DD6C0 GOG 0x005DD730 Xbox 0x002005E0
BOOL CSWSObject::AddDoCommandAction(void* pScriptSituation)
{
    if (!m_bCommandable)
    {
        g_pVirtualMachine->DeleteScriptSituation(pScriptSituation);
        return FALSE;
    }

    AddAction(0x25u, 0xffffu, 5u, pScriptSituation, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
              NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
#ifndef _XBOX
int CSWSObject::GetReputation(OBJECT_ID oidObject, BOOL bUseOriginalFaction)  // PC 0x005DD730 GOG 0x005DD7A0
{
    if (OverrideReputation != REPUTATION_NO_OVERRIDE)
    {
        return OverrideReputation;
    }

    CGameObject* pObject;
    CGameObject* pCreator;
    int nTargetFaction;
    int nSourceFaction;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    int nReputation = REPUTATION_MIN;
    if (pServer->GetObjectArray()->GetGameObject(
            oidObject, &pObject) == CGameObjectArray::SUCCESS)
    {
        CFactionManager* pFactionManager =
            g_pAppManager->GetServerExoApp()->m_pcExoAppInternal->m_pFactionManager;
        if (pFactionManager != NULL)
        {
            if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT &&
                pObject->AsSWSAreaOfEffectObject() != NULL)
            {
                oidObject = pObject->AsSWSAreaOfEffectObject()->m_oidCreator;
            }

            if (AsSWSAreaOfEffectObject() != NULL)
            {
                OBJECT_ID oidCreator = AsSWSAreaOfEffectObject()->m_oidCreator;
                pServer = g_pAppManager->GetServerExoApp();
                if (pServer->GetObjectArray()->GetGameObject(
                        oidCreator, &pCreator) == CGameObjectArray::SUCCESS)
                {
                    return pCreator->AsSWSObject()->GetReputation(oidObject, bUseOriginalFaction);
                }
            }
            else
            {
                pServer = g_pAppManager->GetServerExoApp();
                if (pServer->GetFactionOfObject(
                        oidObject, &nTargetFaction))
                {
                    OBJECT_ID oidSource = m_nId;
                    pServer = g_pAppManager->GetServerExoApp();
                    if (pServer->GetFactionOfObject(oidSource, &nSourceFaction))
                    {
                        if (oidObject == m_nId)
                        {
                            return REPUTATION_MAX;
                        }
                        if (!pFactionManager->GetIsNPCFaction(nTargetFaction) &&
                            pFactionManager->GetIsNPCFaction(nSourceFaction) == TRUE)
                        {
                            OBJECT_ID oidSelf = m_nId;
                            return pObject->AsSWSObject()->GetReputation(oidSelf, FALSE);
                        }
                        if (AsSWSCreature() != NULL)
                        {
                            nReputation = AsSWSCreature()->GetCreatureReputation(
                                oidObject, nTargetFaction);
                        }
                        else if (AsSWSPlaceable() != NULL || AsSWSEncounter() != NULL ||
                                 AsSWSDoor() != NULL || AsSWSTrigger() != NULL)
                        {
                            nReputation = pFactionManager->GetNPCFactionReputation(
                                nTargetFaction, nSourceFaction);
                        }
                        if (nReputation < REPUTATION_MIN)
                        {
                            nReputation = REPUTATION_MIN;
                        }
                        else if (nReputation > REPUTATION_MAX)
                        {
                            nReputation = REPUTATION_MAX;
                        }
                        return nReputation;
                    }
                }
            }
        }
    }
    return REPUTATION_DEFAULT;
}
#endif
unsigned char CSWSObject::GetAIStateReputation(OBJECT_ID oidObject)  // PC 0x005DD940 GOG 0x005DD9B0 Xbox 0x00200870
{
    CServerExoApp* pServer;
    int nReputation;
    CGameObject* pGameObject;

    GetArea();
    pServer = g_pAppManager->GetServerExoApp();
    pServer->GetObjectArray()->GetGameObject(oidObject, &pGameObject);
    if (pGameObject != NULL)
    {
        if (pGameObject->AsSWSObject() != NULL)
        {
            OBJECT_ID oidSelf = m_nId;
            nReputation = pGameObject->AsSWSObject()->GetReputation(oidSelf, FALSE);
            if (nReputation >= 90)
            {
                return 1;
            }
            if (nReputation <= 10)
            {
                return 2;
            }
        }
    }
    return 0;
}
// PC 0x005DD9B0 GOG 0x005DDA20 Xbox 0x002008E0
unsigned long CSWSObject::AIActionBarkString(CSWSObjectActionNode* pNode)
{
    unsigned long nStrRef = (unsigned long)pNode->m_pParameter[0];
    STR_RES cResult;
    CClientExoApp* pClientExoApp;
    OBJECT_ID oidClientObject;
    OBJECT_ID oidServerObject;

    g_pTlkTable->Fetch(nStrRef, cResult, CTlkTable::GENDER_MALE);
    CResRef resSound(cResult.m_resSound);
    CExoString sBarkString(cResult.m_sString);
    oidServerObject = m_nId;
    pClientExoApp = g_pAppManager->GetClientExoApp();
    oidClientObject = pClientExoApp->ServerToClientObjectId(oidServerObject);
    pClientExoApp = g_pAppManager->GetClientExoApp();
    pClientExoApp->BarkString(oidClientObject, sBarkString, resSound, 0);
    return ACTION_COMPLETE;
}
// PC 0x005DDAB0 GOG 0x005DDB20 Xbox 0x002009A0
unsigned long CSWSObject::AIActionPlaySound(CSWSObjectActionNode* pNode)
{
    CExoLinkedListNode* pPosition;
    CSWSPlayer* pPlayer;
    CSWSObject* pPlayerObject;
    CSWSMessage* pMessage;
    CExoString sSound;
    CExoLinkedList<CSWSClient>* pPlayerList;

    sSound = *(CExoString*)pNode->m_pParameter[0];
    pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    pPlayerList = g_pAppManager->GetServerExoApp()->GetPlayerList();
    for (pPosition = pPlayerList->GetHeadPos(); pPosition != NULL;
         pPlayerList->GetNext(pPosition))
    {
        pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        if (pPlayer->GetGameObject() != NULL)
        {
            pPlayerObject = pPlayer->GetGameObject();
            if (pPlayerObject != NULL)
            {
                CSWSArea* pArea = pPlayerObject->GetArea();
                Vector vPosition = pPlayerObject->m_vPosition;
                if (pArea == GetArea())
                {
                    Vector vDistance = vPosition - m_vPosition;
                    if (vDistance * vDistance <=
                            CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE *
                                CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE &&
                        pMessage != NULL)
                    {
                        pMessage->SendServerToPlayerAIActionPlaySound(
                            pPlayer->GetPlayerId(), m_nId, sSound);
                    }
                }
            }
        }
    }
    return ACTION_COMPLETE;
}

// PC 0x005DDC30 GOG 0x005DDCA0 Xbox 0x00200B00
unsigned long CSWSObject::AIActionPlayAnimation(CSWSObjectActionNode* pNode)
{
    int nDeadTemp = 0;
    if (AsSWSCreature() != NULL)
        nDeadTemp = AsSWSCreature()->GetDeadTemp();

    if (GetDead() == TRUE || GetIsPCDying() == TRUE || nDeadTemp == 1)
    {
        return ACTION_FAILED;
    }

    int nAnimation = (int)pNode->m_pParameter[0];
    float fSpeed;
    memcpy(&fSpeed, &pNode->m_pParameter[1], sizeof(float));
    float fDuration;
    memcpy(&fDuration, &pNode->m_pParameter[2], sizeof(float));
    BOOL bFirstUpdate = (int)pNode->m_pParameter[3];
    BOOL bSoundPlayed = (int)pNode->m_pParameter[4];
    unsigned long nSoundDelay = (unsigned long)pNode->m_pParameter[5];
    unsigned long nCurrentDay;
    unsigned long nCurrentTime;
    unsigned long nElapsedDay;
    unsigned long nElapsedTime;

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    pServer->GetWorldTimer()->GetWorldTime(&nCurrentDay, &nCurrentTime);
    if (bFirstUpdate == TRUE)
    {
        m_nLastAnimationCalendarDay = nCurrentDay;
        m_nLastAnimationTimeOfDay = nCurrentTime;
        pNode->m_pParameter[3] = (void*)0;
        pServer = g_pAppManager->GetServerExoApp();
        if (GetId() == pServer->GetPlayerCreatureId())
        {
            switch (nAnimation)
            {
            case CREATURE_ANIMATION_LOCKPICK_DOOR:
            case CREATURE_ANIMATION_LOCKPICK_PLACEABLE:
                nSoundDelay = 250;
                break;
            case CREATURE_ANIMATION_MINE_DISARM_1:
            case CREATURE_ANIMATION_UNLOCK_DOOR:
            case CREATURE_ANIMATION_UNLOCK_CONTAINER:
                nSoundDelay = 750;
                break;
            case CREATURE_ANIMATION_MINE_ARM:
                nSoundDelay = 750;
                break;
            case CREATURE_ANIMATION_MINE_DISARM_4:
                nSoundDelay = 750;
                break;
            case CREATURE_ANIMATION_DOOR_SABER:
                nSoundDelay = 0;
                break;
            default:
                bSoundPlayed = TRUE;
                pNode->m_pParameter[4] = (void*)bSoundPlayed;
                break;
            }
            pNode->m_pParameter[5] = (void*)nSoundDelay;
        }
    }
    pServer = g_pAppManager->GetServerExoApp();
    pServer->GetWorldTimer()->SubtractWorldTimes(
        nCurrentDay, nCurrentTime, m_nLastAnimationCalendarDay, m_nLastAnimationTimeOfDay,
        &nElapsedDay, &nElapsedTime);

    BOOL bDone = FALSE;
    if (fDuration >= 30.0)
    {
        while (!m_lQueuedActions.IsEmpty() && !bDone)
        {
            bDone = TRUE;
            CSWSObjectActionNode* pAction = m_lQueuedActions.RemoveHead();
            if (pAction != NULL && pAction->m_nActionId == ACTION_PLAY_ANIMATION)
            {
                int nActionAnimation = (int)pAction->m_pParameter[0];
                void* pActionSpeed = pAction->m_pParameter[1];
                if (nActionAnimation == nAnimation &&
                    *(float*)&pActionSpeed == fSpeed && fDuration >= 30.0)
                {
                    delete pAction;
                    bDone = FALSE;
                    continue;
                }
            }
            m_lQueuedActions.AddHead(pAction);
        }
    }

    float fAnimationLength = 1000.0f;
    float fAbsSpeed = (float)fabs(fSpeed);
    BOOL bFireAndForget = FALSE;
    if (GetClientObject() != NULL)
    {
        float fLength = GetClientObject()->GetAnimationLength(nAnimation);
        if (fLength > 0.0f)
        {
            fAnimationLength = fLength;
        }
        bFireAndForget = GetClientObject()->AnimationFireAndForget(nAnimation);
    }
    if (fAbsSpeed != 0.0f)
    {
        fAnimationLength = fAnimationLength / fAbsSpeed;
    }
    if (fDuration > 0.0f && !bFireAndForget)
    {
        fAnimationLength = fDuration * 1000.0f;
    }

    if (!bSoundPlayed && nSoundDelay <= nElapsedTime)
    {
        pNode->m_pParameter[4] = (void*)1;
        CExoString sSound;
        BOOL bPlaySound = TRUE;
        switch (nAnimation)
        {
        case CREATURE_ANIMATION_LOCKPICK_DOOR:
        case CREATURE_ANIMATION_LOCKPICK_PLACEABLE:
            sSound = "gui_lockpick";
            break;
        case CREATURE_ANIMATION_MINE_DISARM_1:
        case CREATURE_ANIMATION_UNLOCK_DOOR:
        case CREATURE_ANIMATION_UNLOCK_CONTAINER:
        case CREATURE_ANIMATION_MINE_DISARM_4:
            sSound = "gui_minedisarm";
            break;
        case CREATURE_ANIMATION_MINE_ARM:
            sSound = "gui_minearm";
            break;
        case CREATURE_ANIMATION_DOOR_SABER:
            sSound = "gui_doorsaber";
            break;
        default:
            bPlaySound = FALSE;
            break;
        }
        if (bPlaySound)
        {
            CResRef cSound(sSound.CStr());
            g_pExoSound->PlayOneShotSound(cSound, CExoSound::PRIORITY_GROUP_ACTION_ANIMATION, 0, 0, 0.0f, 0.0f);
        }
    }

    if (nElapsedTime < (unsigned long)fAnimationLength)
    {
        m_fAnimSpeed = fSpeed;
        SetAnimation((unsigned short)nAnimation);
        return ACTION_IN_PROGRESS;
    }
    if (AsSWSCreature() != NULL)
    {
        m_fAnimSpeed = 1.0f;
        SetAnimation(ANIMATION_COMBAT_READY);
    }
    return ACTION_COMPLETE;
}
#ifndef _XBOX
unsigned long CSWSObject::AIActionOpenDoor(CSWSObjectActionNode* pNode)  // PC 0x005DE080 GOG 0x005DE0F0
{
    int nDeadTemp = 0;
    if (AsSWSCreature() != NULL)
        nDeadTemp = AsSWSCreature()->GetDeadTemp();

    if (GetDead() != TRUE && GetIsPCDying() != TRUE && nDeadTemp != 1)
    {
        if (AsSWSCreature() != NULL)
            AsSWSCreature()->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);

        BOOL bRun = TRUE;
        OBJECT_ID oidDoor = (OBJECT_ID)pNode->m_pParameter[0];
        if (pNode->m_nNumParams > 1 && pNode->m_pParameter[1] != NULL)
            bRun = (int)pNode->m_pParameter[1];

        CGameObject* pObject;
        Vector vPosition;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidDoor, &pObject) == CGameObjectArray::SUCCESS)
        {
            if (AsSWSCreature() != NULL)
            {
                CSWSDoor* pDoor = pObject->AsSWSDoor();
                if (pDoor == NULL)
                {
                    m_bOpenDoorAnimationPlayed = FALSE;
                    return ACTION_FAILED;
                }
                CSWSArea* pArea = ((CSWSObject*)pObject)->GetArea();
                float fRange;
                AsSWSCreature()->GetUseRange(oidDoor, vPosition, fRange, FALSE);
                if (pDoor->m_nAnimation != DOOR_ANIMATION_CLOSED)
                    return ACTION_COMPLETE;

                if (GetArea() != pObject->AsSWSObject()->GetArea() ||
                    !AsSWSCreature()->GetIsInUseRange(oidDoor, 0.0f, FALSE))
                {
                    AsSWSCreature()->AddActionToFront(
                        ACTION_OPEN_DOOR, ACTION_GROUP_NEW,
                        ACTION_PARAM_OBJECT, &oidDoor, ACTION_PARAM_INTEGER, &bRun,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    if (pDoor->m_bPreciseUse && pDoor->m_bLocked)
                    {
                        float fWait = 0.5f;
                        AsSWSCreature()->AddActionToFront(
                            ACTION_WAIT, ACTION_GROUP_LAST, ACTION_PARAM_FLOAT, &fWait,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        AsSWSCreature()->AddActionToFront(
                            ACTION_CHANGE_FACING_OBJECT, ACTION_GROUP_LAST,
                            ACTION_PARAM_OBJECT, &oidDoor,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    }
                    Vector vOrientation;
                    AsSWSCreature()->AddMoveToPointActionToFront(
                        ACTION_GROUP_LAST, vPosition,
                        pObject->AsSWSObject()->m_oidArea, OBJECT_INVALID,
                        bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, vOrientation, 0, 0, FALSE);
                    m_bOpenDoorAnimationPlayed = TRUE;
                    return ACTION_COMPLETE;
                }
                else
                {
                    if (pDoor->m_bTrapFlag &&
                        pDoor->GetReputation(GetId(), FALSE) < MIN_FRIENDLY_REPUTATION)
                    {
                        int nDoorFaction = pDoor->m_nFactionId;
                        if (nDoorFaction != AsSWSCreature()->GetFactionId())
                        {
                            CScriptEvent* pEvent = new CScriptEvent;
                            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                            OBJECT_ID oidSelf = m_nId;
                            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                                0, 0, oidSelf, oidDoor, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                            return ACTION_FAILED;
                        }
                    }
                    if (!AsSWSCreature()->EvaluateLock(pObject->AsSWSObject(), FALSE))
                    {
                        CScriptEvent* pEvent = new CScriptEvent;
                        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN;
                        OBJECT_ID oidSelf = m_nId;
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                            0, 0, oidSelf, oidDoor, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        m_bOpenDoorAnimationPlayed = FALSE;
                        return ACTION_FAILED;
                    }
                    SetLockOrientationToObject(oidDoor);
                    if (!m_bOpenDoorAnimationPlayed)
                    {
                        AsSWSCreature()->AddActionToFront(
                            ACTION_OPEN_DOOR, ACTION_GROUP_NEW,
                            ACTION_PARAM_OBJECT, &oidDoor, ACTION_PARAM_INTEGER, &bRun,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        m_bOpenDoorAnimationPlayed = TRUE;
                        return ACTION_COMPLETE;
                    }
                }
            }
            m_bOpenDoorAnimationPlayed = FALSE;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, m_nId, oidDoor, CServerAIMaster::EVENT_OPEN_OBJECT, NULL);
            float fDelay = 0.5f;
            AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId,
                ACTION_PARAM_FLOAT, &fDelay,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            return ACTION_COMPLETE;
        }
    }
    m_bOpenDoorAnimationPlayed = FALSE;
    return ACTION_FAILED;
}
#endif
// PC 0x005DE5D0 GOG 0x005DE640 Xbox 0x00201470
unsigned long CSWSObject::AIActionUnlockObject(CSWSObjectActionNode* pNode)
{
    int bSuccess = FALSE;
    BOOL bTake20 = FALSE;
    int nDeadTemp = 0;
    if (AsSWSCreature() != NULL)
        nDeadTemp = AsSWSCreature()->GetDeadTemp();

    if (GetDead() != TRUE && GetIsPCDying() != TRUE && nDeadTemp != 1)
    {
        if (AsSWSCreature() != NULL)
            AsSWSCreature()->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);

        OBJECT_ID oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
        OBJECT_ID oidItem = (OBJECT_ID)pNode->m_pParameter[1];
        int nProperty = (int)pNode->m_pParameter[2];
        CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
        if (pObject != NULL)
        {
            CSWSObject* pTarget = pObject->AsSWSObject();
            if (pTarget == NULL)
            {
                if (AsSWSCreature() != NULL)
                {
                    AsSWSCreature()->StopGuiTimingBar();
                    AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
                    AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                }
                return ACTION_FAILED;
            }

            if (AsSWSCreature() != NULL)
            {
                Vector vPosition;
                float fRange;
                if (!AsSWSCreature()->GetIsInUseRange(oidTarget, 0.0f, FALSE))
                {
                    AsSWSCreature()->GetUseRange(oidTarget, vPosition, fRange, FALSE);
                    AddActionToFront(ACTION_UNLOCK_OBJECT, pNode->m_nGroupActionId,
                        ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_OBJECT, &oidItem,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
                        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pNode->m_nGroupActionId,
                            ACTION_PARAM_OBJECT, &oidTarget,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    else
                        AddActionToFront(ACTION_CHANGE_FACING_POINT, pNode->m_nGroupActionId,
                            ACTION_PARAM_FLOAT, &vPosition.m_fX, ACTION_PARAM_FLOAT, &vPosition.m_fY,
                            ACTION_PARAM_FLOAT, &vPosition.m_fZ,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    OBJECT_ID oidArea = pTarget->m_oidArea;
                    Vector vOrientation;
                    AsSWSCreature()->AddMoveToPointActionToFront(pNode->m_nGroupActionId,
                        vPosition, oidArea, oidTarget, TRUE, fRange, 0.0f,
                        FALSE, 0, 0, FALSE, FALSE, FALSE, vOrientation, 0, 0, FALSE);
                    return ACTION_COMPLETE;
                }
                if (!AsSWSCreature()->m_bUnlockObjectFacingSet)
                {
                    AsSWSCreature()->m_bUnlockObjectFacingSet = TRUE;
                    AsSWSCreature()->GetUseRange(oidTarget, vPosition, fRange, FALSE);
                    AddActionToFront(ACTION_UNLOCK_OBJECT, pNode->m_nGroupActionId,
                        ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_OBJECT, &oidItem,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
                        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pNode->m_nGroupActionId,
                            ACTION_PARAM_OBJECT, &oidTarget,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    else
                        AddActionToFront(ACTION_CHANGE_FACING_POINT, pNode->m_nGroupActionId,
                            ACTION_PARAM_FLOAT, &vPosition.m_fX, ACTION_PARAM_FLOAT, &vPosition.m_fY,
                            ACTION_PARAM_FLOAT, &vPosition.m_fZ,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    if (rand() % 100 < 20)
                        AsSWSCreature()->BroadcastVoiceChat(CSWSCreature::VOICE_CHAT_PICK_LOCK);
                    return ACTION_COMPLETE;
                }
            }

            if (AsSWSCreature() != NULL && !AsSWSCreature()->m_bUnlockObjectAnimationPlayed)
            {
                AsSWSCreature()->m_bUnlockObjectAnimationPlayed = TRUE;
                SetLockOrientationToObject(oidTarget);
                int nAnimation = CREATURE_ANIMATION_LOCKPICK_PLACEABLE;
                BOOL bLoopAnimation = TRUE;
                if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                    nAnimation = CREATURE_ANIMATION_LOCKPICK_DOOR;
                else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                    nAnimation = CREATURE_ANIMATION_LOCKPICK_PLACEABLE;
                float fSpeed = 1.0f;
                float fDuration = 1.5f;
                AddActionToFront(ACTION_UNLOCK_OBJECT, pNode->m_nGroupActionId,
                    ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_OBJECT, &oidItem,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                AddActionToFront(ACTION_PLAY_ANIMATION, pNode->m_nGroupActionId,
                    ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
                    ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bLoopAnimation,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                AsSWSCreature()->StartGuiTimingBar(CSWSCreature::UNLOCK_OBJECT_DURATION,
                                                 CSWSCreature::GUI_TIMING_UNLOCK_OBJECT);
                return ACTION_COMPLETE;
            }

            CSWSDoor* pDoor = pTarget->AsSWSDoor();
            CSWSPlaceable* pPlaceable = pTarget->AsSWSPlaceable();
            if (pDoor != NULL && pDoor->m_bTrapFlag && AsSWSCreature() != NULL)
            {
                int nReputation = pDoor->GetReputation(GetId(), FALSE);
                if (nReputation < MIN_FRIENDLY_REPUTATION)
                {
                    int nFaction = pDoor->m_nFactionId;
                    if (nFaction != AsSWSCreature()->GetFactionId())
                    {
                        CScriptEvent* pEvent = new CScriptEvent;
                        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                            0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
                        AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                        return ACTION_FAILED;
                    }
                }
            }
            else if (pPlaceable != NULL && pPlaceable->m_nTrapFlag && AsSWSCreature() != NULL &&
                     pPlaceable->GetReputation(GetId(), FALSE) < MIN_FRIENDLY_REPUTATION)
            {
                int nFaction = pPlaceable->m_nFaction;
                if (nFaction != AsSWSCreature()->GetFactionId())
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
                    AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                    return ACTION_FAILED;
                }
            }
            if (AsSWSCreature() != NULL && AsSWSCreature()->EvaluateLock(pTarget, FALSE) == TRUE)
            {
                if (pDoor != NULL)
                    pDoor->OpenDoor(GetId());
                else if (pPlaceable != NULL)
                {
                    OBJECT_ID oidPlaceable = pPlaceable->GetId();
                    AddActionToFront(ACTION_USE_OBJECT, pNode->m_nGroupActionId,
                        ACTION_PARAM_OBJECT, &oidPlaceable,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                }
                AsSWSCreature()->StopGuiTimingBar();
                AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
                AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                return ACTION_COMPLETE;
            }
            if (AsSWSCreature() == NULL || AsSWSCreature()->GetIsInUseRange(oidTarget, 0.0f, FALSE))
            {
            if (pDoor != NULL)
            {
                if (!pDoor->m_bLocked)
                {
                    if (AsSWSCreature() != NULL)
                    {
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_ALREADY_UNLOCKED, NULL);
                        AsSWSCreature()->StopGuiTimingBar();
                        AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
                        AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                    }
                    return ACTION_FAILED;
                }
                if (pDoor->m_bKeyRequired)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    if (AsSWSCreature() != NULL)
                    {
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_KEY_REQUIRED, NULL);
                        AsSWSCreature()->StopGuiTimingBar();
                        AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
                        AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                    }
                    if (AsSWSCreature() != NULL)
                    {
                        CSWCCMessageData* pData = new CSWCCMessageData;
                        pData->SetObjectID(CSWCCMessageData::SKILL_DATA_CREATURE, GetId());
                        pData->SetObjectID(CSWCCMessageData::SKILL_DATA_TARGET, oidTarget);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME, CSWCCMessageData::SKILL_DATA_SECURITY_STRREF);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, 0);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, 0);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, 0);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, 0);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_IMPOSSIBLE);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION, CSWCCMessageData::SKILL_DATA_SECURITY_STRREF);
                        AsSWSCreature()->BroadcastSkillData(pData);
                        AsSWSCreature()->BroadcastVoiceChat(CSWSCreature::VOICE_CHAT_PICK_LOCK_FAILED);
                    }
                    return ACTION_FAILED;
                }
                if (pTarget->GetId() == GetId())
                {
                    pDoor->m_bLocked = FALSE;
                    pDoor->OpenDoor(GetId());
                    bSuccess = TRUE;
                }
            }
            else if (pPlaceable != NULL)
            {
                if (!pPlaceable->m_bLocked)
                {
                    if (AsSWSCreature() != NULL)
                    {
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_ALREADY_UNLOCKED, NULL);
                        AsSWSCreature()->StopGuiTimingBar();
                        AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
                        AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                    }
                    return ACTION_FAILED;
                }
                if (pPlaceable->m_bKeyRequired)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    if (AsSWSCreature() != NULL)
                    {
                        AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_KEY_REQUIRED, NULL);
                        AsSWSCreature()->StopGuiTimingBar();
                        AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
                        AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                    }
                    if (AsSWSCreature() != NULL)
                    {
                        CSWCCMessageData* pData = new CSWCCMessageData;
                        pData->SetObjectID(CSWCCMessageData::SKILL_DATA_CREATURE, GetId());
                        pData->SetObjectID(CSWCCMessageData::SKILL_DATA_TARGET, oidTarget);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME, CSWCCMessageData::SKILL_DATA_SECURITY_STRREF);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, 0);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, 0);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, 0);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, 0);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_IMPOSSIBLE);
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION, CSWCCMessageData::SKILL_DATA_SECURITY_STRREF);
                        AsSWSCreature()->BroadcastSkillData(pData);
                        AsSWSCreature()->BroadcastVoiceChat(CSWSCreature::VOICE_CHAT_PICK_LOCK_FAILED);
                    }
                    return ACTION_FAILED;
                }
                if (pTarget->GetId() == GetId())
                {
                    pPlaceable->m_bLocked = FALSE;
                    bSuccess = TRUE;
                }
            }

            int nRoll;
            int nSkill;
            int nDC;
            CSWSItem* pItem;
            if (AsSWSCreature() != NULL)
            {
                if (AsSWSCreature()->m_bCombatState)
                    nRoll = rand() % 20 + 1;
                else
                {
                    nRoll = 20;
                    bTake20 = TRUE;
                }
                nSkill = AsSWSCreature()->GetStats()->GetSkillRank(CSWRules::SKILL_SECURITY, NULL, FALSE);
                int nBonus = 0;
                pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
                if (pItem != NULL)
                {
                    CSWItemProperty* pProperty = pItem->GetActiveProperty(nProperty);
                    if (pProperty != NULL)
                    {
                        unsigned char nUpgradeType = pProperty->m_nUpgradeType;
                        BOOL bActive = pItem->GetIsUpgradeActive(nUpgradeType);
                        if (bActive)
                            nBonus = pProperty->GetCostValue();
                    }
                }
                nSkill += nBonus;
                if (pTarget->AsSWSDoor() != NULL)
                {
                    nDC = pTarget->AsSWSDoor()->GetOpenLockDC() < 1 ? 1 : pTarget->AsSWSDoor()->GetOpenLockDC();
                    if (nRoll + nSkill >= nDC)
                    {
                        pTarget->AsSWSDoor()->m_bLocked = FALSE;
                        pTarget->AsSWSDoor()->OpenDoor(GetId());
                        bSuccess = TRUE;
                    }
                }
                else if (pTarget->AsSWSPlaceable() != NULL)
                {
                    nDC = pTarget->AsSWSPlaceable()->GetOpenLockDC() < 1 ? 1 : pTarget->AsSWSPlaceable()->GetOpenLockDC();
                    if (nRoll + nSkill >= nDC)
                    {
                        pTarget->AsSWSPlaceable()->m_bLocked = FALSE;
                        if (AsSWSCreature()->GetStats()->GetIsPC() ||
                            g_pAppManager->GetServerExoApp()->GetPartyTable()->GetIsLeader(GetId()))
                        {
                            OBJECT_ID oidPlaceable = pTarget->GetId();
                            AddActionToFront(ACTION_USE_OBJECT, pNode->m_nGroupActionId,
                                ACTION_PARAM_OBJECT, &oidPlaceable,
                                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        }
                        bSuccess = TRUE;
                    }
                }
            }
            if (bSuccess)
            {
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_UNLOCK_OBJECT, NULL);
                CScriptEvent* pUnlockEvent = new CScriptEvent;
                pUnlockEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_UNLOCKED;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), pTarget->GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pUnlockEvent);
                if (AsSWSCreature() != NULL && rand() % 100 < 20)
                    AsSWSCreature()->BroadcastVoiceChat(CSWSCreature::VOICE_CHAT_PICK_LOCK_SUCCESS);
                if (AsSWSCreature() != NULL && AsSWSCreature()->GetInParty())
                {
                    CSWSCreature* pPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreature();
                    int nExperience;
                    if (nDC < pPlayer->GetStats()->GetLevel(FALSE) + 20)
                        nExperience = 5 * pPlayer->GetStats()->GetLevel(FALSE);
                    else
                        nExperience = 10 * pPlayer->GetStats()->GetLevel(FALSE);
                    g_pAppManager->GetServerExoApp()->GetPartyTable()->DistributeExperience(nExperience, TRUE);
                }
            }
            else
            {
                if (AsSWSCreature() != NULL)
                    AsSWSCreature()->BroadcastVoiceChat(CSWSCreature::VOICE_CHAT_PICK_LOCK_FAILED);
                CScriptEvent* pFailEvent = new CScriptEvent;
                pFailEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN;
                pFailEvent->SetInteger(0, 1);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventAbsoluteTime(
                    0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pFailEvent);
            }

            if (AsSWSCreature() != NULL)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(CSWCCMessageData::SKILL_DATA_CREATURE, GetId());
                pData->SetObjectID(CSWCCMessageData::SKILL_DATA_TARGET, oidTarget);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME, CSWCCMessageData::SKILL_DATA_SECURITY_STRREF);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, nRoll);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, nSkill);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, nDC);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, bTake20);
                if (nRoll + nSkill >= nDC && nDC < CSWSCreature::UNLOCK_OBJECT_IMPOSSIBLE_DC)
                    pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_SUCCESS);
                else if (bTake20 && nRoll + nSkill < nDC)
                {
                    if (nDC >= CSWSCreature::UNLOCK_OBJECT_IMPOSSIBLE_DC)
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_IMPOSSIBLE);
                    else
                        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_RETRY);
                }
                else if (nRoll + nSkill < nDC)
                    pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_FAILED);
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION, CSWCCMessageData::SKILL_DATA_SECURITY_STRREF);
                AsSWSCreature()->BroadcastSkillData(pData);
                if (pItem != NULL && AsSWSCreature()->GetItemRepository(TRUE)->GetItemInRepository(pItem, TRUE))
                {
                    if (pItem->m_nStackSize > 1)
                        pItem->m_nStackSize--;
                    else if (AsSWSCreature()->RemoveItem(pItem, TRUE, TRUE, NULL))
                    {
                        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
                        if (pPlayer != NULL)
                            g_pAppManager->GetServerExoApp()->GetSWSMessage()->SendServerPlayerItemUpdate_DestroyItem(pPlayer, pItem->GetId());
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                            0, 0, GetId(), pItem->GetId(), CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
                    }
                }
            }
            }
            if (AsSWSCreature() != NULL)
            {
                AsSWSCreature()->StopGuiTimingBar();
                AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
                AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
            }
            return ACTION_COMPLETE;
        }
    }
    if (AsSWSCreature() != NULL)
    {
        AsSWSCreature()->StopGuiTimingBar();
        AsSWSCreature()->m_bUnlockObjectAnimationPlayed = FALSE;
        AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
    }
    return ACTION_FAILED;
}
// PC 0x005DF660 GOG 0x005DF6A0 Xbox 0x00202470
unsigned long CSWSObject::AIActionDoorSaber(CSWSObjectActionNode* pNode)
{
    int nDeadTemp = 0;
    if (AsSWSCreature() != NULL)
        nDeadTemp = AsSWSCreature()->GetDeadTemp();

    if (!GetDead() && !GetIsPCDying() && !nDeadTemp)
    {
        if (AsSWSCreature() != NULL)
            AsSWSCreature()->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);

        OBJECT_ID oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
        CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
        if (pObject != NULL)
        {
            CSWSObject* pTarget = pObject->AsSWSObject();
            if (pTarget != NULL)
            {
                CSWSItem* pItem = AsSWSCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
                if (pItem != NULL && pItem->GetBaseItem() != NULL &&
                    pItem->GetBaseItem()->m_bPoweredItem)
                    pItem->GetClientItem()->PowerItem(TRUE, FALSE, TRUE, FALSE);
                pItem = AsSWSCreature()->GetInventory()->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
                if (pItem != NULL && pItem->GetBaseItem() != NULL &&
                    pItem->GetBaseItem()->m_bPoweredItem)
                    pItem->GetClientItem()->PowerItem(TRUE, FALSE, TRUE, FALSE);
                AsSWSCreature()->SetCombatState(TRUE, CSWSCreature::COMBAT_STATE_EQUIPMENT);

                if (AsSWSCreature() != NULL)
                {
                    Vector vPosition;
                    float fRange = 0.0f;
                    if (!AsSWSCreature()->GetIsInUseRange(oidTarget, 0.0f, FALSE, TRUE))
                    {
                        AsSWSCreature()->GetUseRange(oidTarget, vPosition, fRange, FALSE, TRUE);
                        AddActionToFront(ACTION_DOOR_SABER, pNode->m_nGroupActionId,
                            ACTION_PARAM_OBJECT, &oidTarget,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pNode->m_nGroupActionId,
                            ACTION_PARAM_OBJECT, &oidTarget,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        Vector vOrientation;
                        AsSWSCreature()->AddMoveToPointActionToFront(pNode->m_nGroupActionId,
                            vPosition, pTarget->GetAreaId(), oidTarget, TRUE, fRange, 0.0f,
                            FALSE, 0, 0, FALSE, FALSE, FALSE, vOrientation, 0, 0, FALSE);
                        return ACTION_COMPLETE;
                    }
                    if (!AsSWSCreature()->m_bUnlockObjectFacingSet)
                    {
                        AsSWSCreature()->m_bUnlockObjectFacingSet = TRUE;
                        AsSWSCreature()->GetUseRange(oidTarget, vPosition, fRange, FALSE);
                        AddActionToFront(ACTION_DOOR_SABER, pNode->m_nGroupActionId,
                            ACTION_PARAM_OBJECT, &oidTarget,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pNode->m_nGroupActionId,
                            ACTION_PARAM_OBJECT, &oidTarget,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        return ACTION_COMPLETE;
                    }
                }

                if (AsSWSCreature() != NULL && !AsSWSCreature()->m_bDoorSaberAnimationPlayed)
                {
                    AsSWSCreature()->m_bDoorSaberAnimationPlayed = TRUE;
                    SetLockOrientationToObject(oidTarget);
                    int nAnimation = CSWSCreature::ANIMATION_DOOR_SABER;
                    BOOL bLoopAnimation = TRUE;
                    float fSpeed = 1.0f;
                    float fDuration = 2.0f;
                    AddActionToFront(ACTION_DOOR_SABER, pNode->m_nGroupActionId,
                        ACTION_PARAM_OBJECT, &oidTarget,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    AddActionToFront(ACTION_PLAY_ANIMATION, pNode->m_nGroupActionId,
                        ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
                        ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bLoopAnimation,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    AsSWSCreature()->StartGuiTimingBar(CSWSCreature::DOOR_SABER_DURATION,
                                                     CSWSCreature::GUI_TIMING_DOOR_SABER);
                    return ACTION_COMPLETE;
                }

                CSWSDoor* pDoor = pTarget->AsSWSDoor();
                if (pDoor != NULL && pDoor->GetTrapped() && AsSWSCreature() != NULL &&
                    pDoor->GetReputation(GetId(), FALSE) < MIN_FRIENDLY_REPUTATION)
                {
                    int nFaction = pDoor->m_nFactionId;
                    if (nFaction != AsSWSCreature()->GetFactionId())
                    {
                        CScriptEvent* pEvent = new CScriptEvent;
                        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                            0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        AsSWSCreature()->StopGuiTimingBar();
                        AsSWSCreature()->m_bDoorSaberAnimationPlayed = FALSE;
                        AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                        return ACTION_FAILED;
                    }
                }
                if (AsSWSCreature() == NULL || AsSWSCreature()->GetIsInUseRange(oidTarget, 0.0f, FALSE, TRUE))
                {
                    if (pDoor != NULL && !pDoor->m_bLocked)
                    {
                        if (AsSWSCreature() != NULL)
                        {
                            AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_ALREADY_UNLOCKED, NULL);
                            AsSWSCreature()->StopGuiTimingBar();
                            AsSWSCreature()->m_bDoorSaberAnimationPlayed = FALSE;
                            AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                        }
                        return ACTION_FAILED;
                    }
                    if (AsSWSCreature() != NULL)
                    {
                        pTarget->AsSWSDoor()->m_bLocked = FALSE;
                        pTarget->AsSWSDoor()->OpenDoor(GetId());
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                            0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_UNLOCK_OBJECT, NULL);
                        if (AsSWSCreature() != NULL && rand() % 100 < 20)
                            AsSWSCreature()->BroadcastVoiceChat(CSWSCreature::VOICE_CHAT_PICK_LOCK_SUCCESS);
                    }
                    else if (AsSWSCreature() != NULL)
                        AsSWSCreature()->BroadcastVoiceChat(CSWSCreature::VOICE_CHAT_PICK_LOCK_FAILED);
                }
                if (AsSWSCreature() != NULL)
                {
                    AsSWSCreature()->StopGuiTimingBar();
                    AsSWSCreature()->m_bDoorSaberAnimationPlayed = FALSE;
                    AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
                }
                return ACTION_COMPLETE;
            }
        }
    }
    if (AsSWSCreature() != NULL)
    {
        AsSWSCreature()->StopGuiTimingBar();
        AsSWSCreature()->m_bDoorSaberAnimationPlayed = FALSE;
        AsSWSCreature()->m_bUnlockObjectFacingSet = FALSE;
    }
    return ACTION_FAILED;
}
// PC 0x005DFD00 GOG 0x005DFD30 Xbox 0x00202B60
unsigned long CSWSObject::AIActionUseObject(CSWSObjectActionNode* pNode)
{
    int nDeadTemp = 0;
    if (AsSWSCreature() != NULL)
        nDeadTemp = AsSWSCreature()->GetDeadTemp();

    if (GetDead() == TRUE || GetIsPCDying() == TRUE || nDeadTemp == 1)
        return ACTION_FAILED;

    if (AsSWSCreature() != NULL && AsSWSCreature()->GetInParty() &&
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState)
        return ACTION_FAILED;

    OBJECT_ID oidObject = (OBJECT_ID)pNode->m_pParameter[0];
    CGameObject* pGameObject;
    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidObject, &pGameObject) != CGameObjectArray::SUCCESS)
        return ACTION_FAILED;

    CSWSObject* pObject = pGameObject->AsSWSObject();
    int nTargetDeadTemp = 0;
    if (pObject->AsSWSCreature() != NULL)
        nTargetDeadTemp = pObject->AsSWSCreature()->GetDeadTemp();
    if (pObject->GetDead() == TRUE || pObject->GetIsPCDying() == TRUE ||
        nTargetDeadTemp == 1)
        return ACTION_FAILED;

    if (pObject->GetArea() != NULL && AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = AsSWSCreature();
        pCreature->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);
        pCreature->SetActivity(CSWSCreature::ACTIVITY_INDEX_USE_OBJECT, FALSE, 0);
        if (!pCreature->GetIsInUseRange(oidObject, 0.0f, FALSE))
        {
            Vector vPosition;
            float fRange;
            BOOL bUseRange = TRUE;
            pCreature->GetUseRange(oidObject, vPosition, fRange, FALSE);
            BOOL bRun = TRUE;
            AddActionToFront(ACTION_USE_OBJECT, pNode->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidObject,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            float fWait = 0.5f;
            AsSWSCreature()->AddActionToFront(ACTION_WAIT, ACTION_GROUP_LAST,
                ACTION_PARAM_FLOAT, &fWait,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_CHANGE_FACING_OBJECT, ACTION_GROUP_LAST,
                ACTION_PARAM_OBJECT, &oidObject,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, pNode->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidObject, ACTION_PARAM_INTEGER, &bRun,
                ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_INTEGER, &bUseRange,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            Vector vOrientation;
            pCreature->AddMoveToPointActionToFront(pNode->m_nGroupActionId,
                vPosition, m_oidArea, oidObject, bRun, fRange, 0.0f,
                FALSE, 0, 0, FALSE, FALSE, TRUE, vOrientation, 0, 0, FALSE);
            return ACTION_COMPLETE;
        }
    }

    SetLockOrientationToObject(oidObject);
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
        BOOL bUseable = pPlaceable->m_bUseable;
        if (!bUseable)
            return ACTION_FAILED;

        if (pPlaceable->m_nTrapFlag && AsSWSCreature() != NULL &&
            pPlaceable->GetReputation(GetId(), FALSE) < MIN_FRIENDLY_REPUTATION)
        {
            int nFaction = pPlaceable->m_nFaction;
            if (nFaction != AsSWSCreature()->GetFactionId())
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidObject, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                return ACTION_FAILED;
            }
        }

        BOOL bHasInventory = pPlaceable->m_bHasInventory;
        if (bHasInventory)
        {
            BOOL bLocked = pPlaceable->m_bLocked;
            if (bLocked)
            {
                if (AsSWSCreature() != NULL &&
                    !AsSWSCreature()->EvaluateLock(pPlaceable, FALSE))
                {
                    CSWCCMessageData* pData = new CSWCCMessageData;
                    pData->SetObjectID(0, pPlaceable->GetId());
                    AsSWSCreature()->SendFeedbackMessage(CSWSCreature::FEEDBACK_OBJECT_LOCKED, pData);
                }
                else
                {
                    CExoString sOpened("");
                    int nSoundAppType;
                    BOOL bSoundAppType;
                    {
                        CExoString sColumn("SoundAppType");
                        unsigned long nAppearance = pPlaceable->m_nAppearance;
                        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                        C2DA* pPlaceables = p2DArrays->m_pPlaceables;
                        bSoundAppType = pPlaceables->GetINTEntry(nAppearance, sColumn, &nSoundAppType);
                    }
                    if (bSoundAppType)
                    {
                        bool bFailed;
                        {
                            CExoString sColumn("Opened");
                            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                            C2DA* pSounds = p2DArrays->m_pPlaceableSounds;
                            bFailed = !pSounds->GetCExoStringEntry(nSoundAppType, sColumn, &sOpened);
                        }
                        if (bFailed)
                            sOpened = "";
                    }
                    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
                    if (pPlayer != NULL)
                    {
                        BOOL bOpen = pPlaceable->m_bOpen;
                        if (!bOpen)
                        {
                            BOOL bOpening = pPlaceable->m_bInventoryOpening;
                            if (bOpening)
                            {
                                pPlaceable->OpenInventory(GetId(), FALSE);
                                pPlaceable->m_bInventoryOpening = FALSE;
                                pPlaceable->m_fAnimSpeed = 1.0f;
                            }
                            else
                            {
                                AddActionToFront(ACTION_USE_OBJECT, pNode->m_nGroupActionId,
                                    ACTION_PARAM_OBJECT, &oidObject,
                                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                                float fDelay;
                                CSWCPlaceable* pClientPlaceable = pPlaceable->GetClientPlaceable();
                                if (pClientPlaceable != NULL)
                                {
                                    fDelay = pClientPlaceable->GetAnimationLength(PLACEABLE_ANIMATION_CLIENT_OPEN) * 0.001f;
                                    CResRef cSound(sOpened);
                                    unsigned long nSoundLength = g_pExoSound->Play3DOneShotSound(
                                        cSound, pPlaceable->m_vPosition, 0.0f,
                                        CExoSound::PRIORITY_GROUP_PLACEABLE, 0, 0, 0.0f, 0.0f);
                                    if (nSoundLength * 0.001f > fDelay && fDelay != 0.0f)
                                        fDelay = nSoundLength * 0.001f;
                                }
                                else
                                    fDelay = 0.5f;
                                AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId,
                                    ACTION_PARAM_FLOAT, &fDelay,
                                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                                pPlaceable->SetAnimation(PLACEABLE_ANIMATION_OPEN);
                                pPlaceable->m_bInventoryOpening = TRUE;
                                return ACTION_COMPLETE;
                            }
                        }
                        else
                            return ACTION_COMPLETE;
                    }
                    else
                    {
                        BOOL bOpening = pPlaceable->m_bInventoryOpening;
                        if (bOpening)
                            pPlaceable->m_bInventoryOpening = FALSE;
                        SetAnimation(PLACEABLE_ANIMATION_OPEN);
                        CResRef cSound(sOpened);
                        g_pExoSound->Play3DOneShotSound(cSound,
                            pPlaceable->m_vPosition, 0.0f, CExoSound::PRIORITY_GROUP_PLACEABLE,
                            0, 0, 0.0f, 0.0f);
                    }
                }
            }
            else
            {
                CExoString sOpened("");
                int nSoundAppType;
                BOOL bSoundAppType;
                {
                    CExoString sColumn("SoundAppType");
                    unsigned long nAppearance = pPlaceable->m_nAppearance;
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    C2DA* pPlaceables = p2DArrays->m_pPlaceables;
                    bSoundAppType = pPlaceables->GetINTEntry(nAppearance, sColumn, &nSoundAppType);
                }
                if (bSoundAppType)
                {
                    bool bFailed;
                    {
                        CExoString sColumn("Opened");
                        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                        C2DA* pSounds = p2DArrays->m_pPlaceableSounds;
                        bFailed = !pSounds->GetCExoStringEntry(nSoundAppType, sColumn, &sOpened);
                    }
                    if (bFailed)
                        sOpened = "";
                }
                CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
                if (pPlayer != NULL)
                {
                    BOOL bOpen = pPlaceable->m_bOpen;
                    if (!bOpen)
                    {
                        CSWCPlaceable* pClientPlaceable = pPlaceable->GetClientPlaceable();
                        if (pPlaceable->m_bInventoryOpening)
                        {
                            pPlaceable->OpenInventory(GetId(), FALSE);
                            pPlaceable->m_bInventoryOpening = FALSE;
                            pPlaceable->m_fAnimSpeed = 1.0f;
                        }
                        else
                        {
                            AddActionToFront(ACTION_USE_OBJECT, pNode->m_nGroupActionId,
                                ACTION_PARAM_OBJECT, &oidObject,
                                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                            float fDelay;
                            if (pClientPlaceable != NULL)
                            {
                                fDelay = pClientPlaceable->GetAnimationLength(PLACEABLE_ANIMATION_CLIENT_OPEN) * 0.001f;
                                CResRef cSound(sOpened);
                                unsigned long nSoundLength = g_pExoSound->Play3DOneShotSound(
                                    cSound, pPlaceable->m_vPosition, 0.0f,
                                    CExoSound::PRIORITY_GROUP_PLACEABLE, 0, 0, 0.0f, 0.0f);
                                if (nSoundLength * 0.001f > fDelay && fDelay != 0.0)
                                    fDelay = nSoundLength * 0.001f;
                            }
                            else
                                fDelay = 0.5f;
                            AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId,
                                ACTION_PARAM_FLOAT, &fDelay,
                                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                            pPlaceable->SetAnimation(PLACEABLE_ANIMATION_OPEN);
                            pPlaceable->m_bInventoryOpening = TRUE;
                            return ACTION_COMPLETE;
                        }
                    }
                    else
                        return ACTION_COMPLETE;
                }
                else
                {
                    if (pPlaceable->m_bInventoryOpening)
                        pPlaceable->m_bInventoryOpening = FALSE;
                    SetAnimation(PLACEABLE_ANIMATION_OPEN);
                    CResRef cSound(sOpened);
                    g_pExoSound->Play3DOneShotSound(cSound,
                        pPlaceable->m_vPosition, 0.0f, CExoSound::PRIORITY_GROUP_PLACEABLE,
                        0, 0, 0.0f, 0.0f);
                }
            }
        }
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_USED;
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, GetId(), oidObject, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        return ACTION_COMPLETE;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {
        CSWSItem* pItem = pObject->AsSWSItem();
        if (g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_bContainer)
        {
            CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
            if (pPlayer != NULL)
            {
                if (pPlayer->m_pContainerGUI->m_oidContainer != oidObject)
                {
                    pItem->OpenInventory(GetId());
                    return ACTION_COMPLETE;
                }
                pItem->CloseInventory(GetId(), TRUE);
            }
        }
    }
    return ACTION_COMPLETE;
}

inline BOOL CSWSObject::TerminateAISliceAfterAction(unsigned long nAction)
{
    if (nAction == ACTION_JUMP_TO_POINT || nAction == ACTION_JUMP_TO_OBJECT ||
        nAction == ACTION_MOVE_TO_POINT || nAction == ACTION_DRIVE)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x005E0D90 GOG 0x005E0DC0 Xbox 0x00203B60
void CSWSObject::RunActions(unsigned long nDay, unsigned long nTime,
                            unsigned __int64 nTimer)
{
    unsigned long nResult = ACTION_FAILED;
    BOOL bDone = FALSE;
    int nAction = 0;
    int nObjectType = m_nObjectType;

    if (RenderCombat)
    {
        CExoString sActions;
        m_sTag.CStr();

        if (AsSWSCreature() != NULL)
        {

            AsSWSCreature()->m_oidAttackTarget;
            AsSWSCreature()->m_oidAttemptedAttackTarget;
            AsSWSCreature()->m_oidAttemptedMovementTarget;
            AsSWSCreature()->m_oidSpellTarget;
            AsSWSCreature()->m_nAttackAction;
            AsSWSCreature()->m_nLastAttackAction;
            AsSWSCreature()->m_nAnimation;
            AsSWSCreature()->m_nAnimationState;
            if (AsSWSCreature()->GetCombatRound()->m_bRoundPaused)
                AsSWSCreature()->GetCombatRound()->m_nPauseTimer;
            AsSWSCreature()->GetCombatRound()->m_nTimer;

        }
        if (!m_lQueuedActions.IsEmpty())
        {
            CExoLinkedListNode* pPosition = m_lQueuedActions.GetHeadPos();
            sActions = " ";
            while (pPosition != NULL)
            {
                CExoString sAction;
                CSWSObjectActionNode* pNode = m_lQueuedActions.GetAtPos(pPosition);
                sAction.Format(" %d(%d)", pNode->m_nActionId, pNode->m_nGroupActionId);
                sActions = sActions + sAction;
                m_lQueuedActions.GetNext(pPosition);
            }
            sActions.CStr();

        }
    }
    if (!m_lQueuedActions.IsEmpty())
    {
        OBJECT_ID oidSelf = GetId();
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        OBJECT_ID oidLeader = pClient->GetSWParty()->m_aPartyMemberData[0].m_oidCreature;
        if (pClient->ServerToClientObjectId(oidSelf) == oidLeader &&
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode ==
                CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
        {
            g_bShowIndicator = TRUE;
            g_pAppManager->GetClientExoApp()->GetModule()->RestoreCamera();
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
        }
    }
    do
    {
        if (!m_lQueuedActions.IsEmpty())
        {
            CSWSObjectActionNode* pNode = m_lQueuedActions.RemoveHead();
            if (m_nStartActionCalendarDay == 0 && m_nStartActionTimeOfDay == 0)
            {
                m_nStartActionCalendarDay = nDay;
                m_nStartActionTimeOfDay = nTime;
            }
            m_pCurrentActionNode = pNode;
            nAction = pNode->m_nActionId;
            m_nCurrentAction = pNode->m_nActionId;
            nResult = ACTION_FAILED;
            switch (nAction)
            {
            case ACTION_MOVE_TO_POINT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionMoveToPoint(pNode);
                break;
            case ACTION_FOLLOW_LEADER:
                if (g_pAppManager->GetClientExoApp()->GetPlayerCreatureId() == OBJECT_INVALID)
                    nResult = ACTION_IN_PROGRESS;
                else if (AsSWSCreature() != NULL && AsSWSCreature()->GetIsPCDying())
                    nResult = ACTION_IN_PROGRESS;
                else if (nObjectType == SW_OBJECT_TYPE_CREATURE &&
                         AsSWSCreature() != NULL && AsSWSCreature()->GetInParty())
                    nResult = AsSWSCreature()->AIActionPartyFollowLeader(pNode);
                break;
            case ACTION_FOLLOW_OWNER:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE &&
                    AsSWSCreature() != NULL && AsSWSCreature()->m_bIsPuppet)
                    nResult = AsSWSCreature()->AIActionFollowOwner(pNode);
                break;
            case ACTION_RANDOM_WALK:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionRandomWalk(pNode);
                break;
            case ACTION_FORCE_FOLLOW_OBJECT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionForceFollowObject(pNode);
                break;
            case ACTION_CHECK_FORCE_FOLLOW_OBJECT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCheckForceFollowObject(pNode);
                break;
            case ACTION_PLAY_SOUND:
                nResult = AIActionPlaySound(pNode);
                break;
            case ACTION_CAST_SPELL:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                {
                    nResult = AsSWSCreature()->AIActionCastSpell(pNode);
                    if (nResult == ACTION_FAILED || nResult == ACTION_COMPLETE)
                        AsSWSCreature()->m_pcCombatRound->GetSpellActionPending();
                }
                else if (nObjectType == SW_OBJECT_TYPE_PLACEABLE)
                    nResult = AsSWSPlaceable()->AIActionCastSpell(pNode);
                break;
            case ACTION_JUMP_TO_POINT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionJumpToPoint(pNode);
                break;
            case ACTION_JUMP_TO_OBJECT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionJumpToObject(pNode);
                break;
            case ACTION_CHECK_MOVE_TO_OBJECT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCheckMoveToObject(pNode);
                break;
            case ACTION_CHECK_MOVE_TO_OBJECT_RADIUS:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCheckMoveToObjectRadius(pNode);
                break;
            case ACTION_ITEM_CAST_SPELL:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                {
                    nResult = AsSWSCreature()->AIActionItemCastSpell(pNode);
                    if (nResult != ACTION_IN_PROGRESS)
                    {
                        AsSWSCreature()->m_oidAttemptedSpellTarget = OBJECT_INVALID;
                        AsSWSCreature()->m_oidSpellTarget = OBJECT_INVALID;
                    }
                }
                break;
            case ACTION_SET_COMMANDABLE:
                nResult = AIActionSetCommandable(pNode);
                break;
            case ACTION_CHECK_MOVE_AWAY_FROM_OBJECT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCheckMoveAwayFromObject(pNode);
                break;
            case ACTION_CHECK_MOVE_AWAY_FROM_LOCATION:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCheckMoveAwayFromLocation(pNode);
                break;
            case ACTION_CHECK_INTER_AREA_PATHFINDING:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCheckInterAreaPathfinding(pNode);
                break;
            case ACTION_CHANGE_FACING_POINT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionChangeFacingPoint(pNode);
                break;
            case ACTION_CHANGE_FACING_OBJECT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionChangeFacingObject(pNode);
                break;
            case ACTION_ORIENT_CAMERA:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionOrientCamera(pNode);
                break;
            case ACTION_PLAY_ANIMATION:
                nResult = AIActionPlayAnimation(pNode);
                break;
            case ACTION_PICK_UP_ITEM:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionPickUpItem(pNode);
                break;
            case ACTION_GIVE_ITEM:
                nResult = AIActionGiveItem(pNode);
                break;
            case ACTION_TAKE_ITEM:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE ||
                    nObjectType == SW_OBJECT_TYPE_PLACEABLE)
                    nResult = AIActionTakeItem(pNode);
                break;
            case ACTION_EQUIP_ITEM:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionEquipItem(pNode);
                break;
            case ACTION_DROP_ITEM:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionDropItem(pNode);
                break;
            case ACTION_UNEQUIP_ITEM:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionUnequipItem(pNode);
                break;
            case ACTION_CHECK_MOVE_TO_POINT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCheckMoveToPoint(pNode);
                break;
            case ACTION_CHECK_MOVE_TO_POINT_RADIUS:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCheckMoveToPointRadius(pNode);
                break;
            case ACTION_CHECK_MOVE_TO_FOLLOW_RADIUS:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE &&
                    AsSWSCreature() != NULL && AsSWSCreature()->GetInParty())
                    nResult = AsSWSCreature()->AIActionCheckMoveToFollowRadius(pNode);
                break;
            case ACTION_PHYSICAL_ATTACKS:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                {
                    m_oidCurrentActionTarget = (OBJECT_ID)pNode->m_pParameter[0];
                    nResult = AsSWSCreature()->AIActionPhysicalAttacks(pNode);
                    m_oidCurrentActionTarget = OBJECT_INVALID;
                    if (nResult != ACTION_IN_PROGRESS)
                    {
                        unsigned long nCurrentDay, nCurrentTime;
                        g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
                            &nCurrentDay, &nCurrentTime);
                    }
                }
                break;
            case ACTION_COMBAT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCombat(pNode);
                break;
            case ACTION_SPEAK_STR_REF:
                nResult = AIActionSpeakStrRef(pNode);
                break;
            case ACTION_SPEAK_STRING:
                nResult = AIActionSpeak(pNode);
                break;
            case ACTION_WAIT_FOR_END_OF_ROUND:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionWaitForEndOfRound(pNode);
                break;
            case ACTION_CLOSE_DOOR:
                nResult = AIActionCloseDoor(pNode);
                break;
            case ACTION_OPEN_DOOR:
                nResult = AIActionOpenDoor(pNode);
                break;
            case ACTION_DIALOG_OBJECT:
                nResult = AIActionDialogObject(pNode);
                break;
            case ACTION_PAUSE_DIALOG:
                nResult = AIActionPauseDialog(pNode);
                break;
            case ACTION_RESUME_DIALOG:
                nResult = AIActionResumeDialog(pNode);
                break;
            case ACTION_BARK_STRING:
                nResult = AIActionBarkString(pNode);
                break;
            case ACTION_FLAG_MINE:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionFlagMine(pNode);
                break;
            case ACTION_DISARM_MINE:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionDisarmMine(pNode);
                break;
            case ACTION_RECOVER_MINE:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionRecoverMine(pNode);
                break;
            case ACTION_EXAMINE_MINE:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionExamineMine(pNode);
                break;
            case ACTION_WAIT:
                nResult = AIActionWait(pNode);
                break;
            case ACTION_SET_MINE:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionSetMine(pNode);
                break;
            case ACTION_ENCOUNTER_CREATURE_DESTROY_SELF:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionEncounterCreatureDestroySelf();
                break;
            case ACTION_DO_COMMAND:
                nResult = AIActionDoCommand(pNode);
                break;
            case ACTION_UNLOCK_OBJECT:
                nResult = AIActionUnlockObject(pNode);
                break;
            case ACTION_LOCK_OBJECT:
                nResult = AIActionLockObject(pNode);
                break;
            case ACTION_USE_OBJECT:
                nResult = AIActionUseObject(pNode);
                break;
            case ACTION_ANIMAL_EMPATHY:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionAnimalEmpathy(pNode);
                break;
            case ACTION_REST:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionRest(pNode);
                break;
            case ACTION_TAUNT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionTaunt(pNode);
                break;
            case ACTION_COUNTER_SPELL:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionCounterSpell(pNode);
                break;
            case ACTION_DRIVE:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionDrive(pNode);
                break;
            case ACTION_APPEAR:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionAppear(pNode);
                break;
            case ACTION_DISAPPEAR:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionDisappear(pNode);
                break;
            case ACTION_PICK_POCKET:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionPickPocket(pNode);
                break;
            case ACTION_HEAL:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionHeal(pNode);
                break;
            case ACTION_AREA_WAIT:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionAreaWait(pNode);
                break;
            case ACTION_SURRENDER_TO_ENEMIES:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionSurrenderToEnemies(pNode);
                break;
            case ACTION_DOOR_SABER:
                nResult = AIActionDoorSaber(pNode);
                break;
            case ACTION_SWITCH_WEAPONS:
                nResult = AIActionSwitchWeapons(pNode);
                break;
            case ACTION_STANCE_TOTAL_DEFENSE:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionStanceTotalDefense(pNode);
                break;
            case ACTION_STANCE_MEDITATIVE:
                if (nObjectType == SW_OBJECT_TYPE_CREATURE)
                    nResult = AsSWSCreature()->AIActionStanceMeditative(pNode);
                break;
#ifdef _XBOX
            default:
                EXOXBOXASSERT(0);
                break;
#endif
            }
            if (RenderCombat && AsSWSCreature() != NULL && AsSWSCreature()->GetInParty())
            {
                AsSWSCreature()->GetCombatRound()->DEBUGDumpCombatRoundToScreen(
                    10, AsSWSCreature()->GetTag());
                OBJECT_ID oidTarget = AsSWSCreature()->m_oidAttemptedAttackTarget;
                if (oidTarget != OBJECT_INVALID)
                {
                    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
                    if (pTarget != NULL && pTarget->AsSWSCreature() != NULL)
                    {
                        CSWSCreature* pCreature = pTarget->AsSWSCreature();
                        pCreature->m_pcCombatRound->DEBUGDumpCombatRoundToScreen(30, pCreature->m_sTag);
                    }
                }
            }
            m_pCurrentActionNode = NULL;
            {
                CServerAIMaster* pAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
                pAIMaster->m_nLastEvent[CServerAIMaster::LAST_EVENT_ACTION] = m_nCurrentAction;
            }
            m_nCurrentAction = ACTION_TYPE_INVALID;
            m_nLastUpdateCalendarDay = nDay;
            m_nLastUpdateTimeOfDay = nTime;
            if (nResult == ACTION_IN_DELAY)
                m_lQueuedActions.AddTail(pNode);
            else if (nResult == ACTION_IN_PROGRESS)
                m_lQueuedActions.AddHead(pNode);
            else
            {
                if (GetLockOrientationToObject() != OBJECT_INVALID &&
                    nAction != ACTION_PHYSICAL_ATTACKS)
                {
                    GetLockOrientationToObject();
                    SetLockOrientationToObject(OBJECT_INVALID);
                }
                delete pNode;
                m_nStartActionCalendarDay = 0;
                m_nStartActionTimeOfDay = 0;
            }
        }
        else if (AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = AsSWSCreature();
            if (pCreature->m_oidAttemptedAttackTarget != OBJECT_INVALID)
                pCreature->SetAttemptedAttackTarget(OBJECT_INVALID);
            if (pCreature->m_oidAttackTarget != OBJECT_INVALID)
                pCreature->m_oidAttackTarget = OBJECT_INVALID;
            if (pCreature->m_oidAttemptedSpellTarget != OBJECT_INVALID)
                pCreature->m_oidAttemptedSpellTarget = OBJECT_INVALID;
            if (pCreature->m_oidSpellTarget != OBJECT_INVALID)
                pCreature->m_oidSpellTarget = OBJECT_INVALID;
            AsSWSCreature()->m_oidAttemptedMovementTarget = OBJECT_INVALID;
            CPathfindInformation* pInfo = AsSWSCreature()->m_pPathfindInformation;
            pInfo->m_oidBlockingCreature = OBJECT_INVALID;
            pInfo->m_vBlockingCreaturePosition = Vector(0.0f, 0.0f, 0.0f);
        }
        if (nResult == ACTION_IN_PROGRESS ||
            g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() - nTimer > AI_TIME_SLICE ||
            TerminateAISliceAfterAction(nAction) == TRUE)
            bDone = TRUE;
    } while (!m_lQueuedActions.IsEmpty() && !bDone);

    if (m_lQueuedActions.Count() > ACTION_QUEUE_WARNING_LIMIT)
    {
        ReportOverflow(CSWSCreature::FEEDBACK_ACTION_LIST_OVERFLOW, m_lQueuedActions.Count(),
                       ACTION_QUEUE_WARNING_LIMIT, FALSE);
        if (m_lQueuedActions.Count() > ACTION_QUEUE_CLEAR_LIMIT)
        {
            ReportOverflow(CSWSCreature::FEEDBACK_ACTION_LIST_ERASED, m_lQueuedActions.Count(),
                           ACTION_QUEUE_CLEAR_LIMIT, TRUE);
            BOOL bClear = TRUE;
            while (!m_lQueuedActions.IsEmpty() && bClear == TRUE)
            {
                CSWSObjectActionNode* pNode = m_lQueuedActions.RemoveHead();
                if (ClearAction(pNode, TRUE) == TRUE)
                    delete pNode;
                else
                {
                    bClear = FALSE;
                    m_lQueuedActions.AddHead(pNode);
                }
            }
            if (m_lQueuedActions.Count() > ACTION_QUEUE_DELETE_LIMIT)
            {
                while (!m_lQueuedActions.IsEmpty())
                    delete m_lQueuedActions.RemoveHead();
            }
        }
    }
    if (m_appliedEffects.num > EFFECT_WARNING_LIMIT)
    {
        ReportOverflow(CSWSCreature::FEEDBACK_EFFECT_LIST_OVERFLOW, m_appliedEffects.num, EFFECT_WARNING_LIMIT, FALSE);
        if (m_appliedEffects.num > EFFECT_REMOVE_LIMIT)
        {
            ReportOverflow(CSWSCreature::FEEDBACK_EFFECT_LIST_ERASED, m_appliedEffects.num, EFFECT_REMOVE_LIMIT, TRUE);
            RemoveSomeEffectsOfDurationType(CGameEffect::DURATION_TYPE_TEMPORARY);
            RemoveSomeEffectsOfDurationType(CGameEffect::DURATION_TYPE_PERMANENT);
        }
    }
}

#ifdef _XBOX

int CSWSObject::GetReputation(OBJECT_ID oidObject, BOOL bUseOriginalFaction)  // Xbox 0x00200650
{
    if (OverrideReputation != REPUTATION_NO_OVERRIDE)
    {
        return OverrideReputation;
    }

    CGameObject* pObject;
    CGameObject* pCreator;
    int nTargetFaction;
    int nSourceFaction;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    int nReputation = REPUTATION_MIN;
    if (pServer->GetObjectArray()->GetGameObject(
            oidObject, &pObject) != CGameObjectArray::SUCCESS)
    {
        return REPUTATION_DEFAULT;
    }
    {
        CFactionManager* pFactionManager =
            g_pAppManager->GetServerExoApp()->m_pcExoAppInternal->m_pFactionManager;
        if (pFactionManager != NULL)
        {
            if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT &&
                pObject->AsSWSAreaOfEffectObject() != NULL)
            {
                oidObject = pObject->AsSWSAreaOfEffectObject()->GetCreator();
            }

            if (AsSWSAreaOfEffectObject() != NULL)
            {
                OBJECT_ID oidCreator = AsSWSAreaOfEffectObject()->GetCreator();
                pServer = g_pAppManager->GetServerExoApp();
                if (pServer->GetObjectArray()->GetGameObject(
                        oidCreator, &pCreator) == CGameObjectArray::SUCCESS)
                {
                    return pCreator->AsSWSObject()->GetReputation(oidObject, bUseOriginalFaction);
                }
            }
            else
            {
                pServer = g_pAppManager->GetServerExoApp();
                if (pServer->GetFactionOfObject(
                        oidObject, &nTargetFaction))
                {
                    OBJECT_ID oidSource = m_nId;
                    pServer = g_pAppManager->GetServerExoApp();
                    if (pServer->GetFactionOfObject(oidSource, &nSourceFaction))
                    {
                        if (oidObject == m_nId)
                        {
                            return REPUTATION_MAX;
                        }
                        if (!pFactionManager->GetIsNPCFaction(nTargetFaction) &&
                            pFactionManager->GetIsNPCFaction(nSourceFaction) == TRUE)
                        {
                            OBJECT_ID oidSelf = m_nId;
                            return pObject->AsSWSObject()->GetReputation(oidSelf, FALSE);
                        }
                        if (AsSWSCreature() != NULL)
                        {
                            nReputation = AsSWSCreature()->GetCreatureReputation(
                                oidObject, nTargetFaction);
                        }
                        else if (AsSWSPlaceable() != NULL || AsSWSEncounter() != NULL ||
                                 AsSWSDoor() != NULL || AsSWSTrigger() != NULL)
                        {
                            nReputation = pFactionManager->GetNPCFactionReputation(
                                nTargetFaction, nSourceFaction);
                        }
                        if (nReputation < REPUTATION_MIN)
                        {
                            nReputation = REPUTATION_MIN;
                        }
                        else if (nReputation > REPUTATION_MAX)
                        {
                            nReputation = REPUTATION_MAX;
                        }
                        return nReputation;
                    }
                }
            }
        }
    }
    return REPUTATION_DEFAULT;
}

unsigned long CSWSObject::AIActionOpenDoor(CSWSObjectActionNode* pNode)  // Xbox 0x00200F20
{
    int nDeadTemp = 0;
    if (AsSWSCreature() != NULL)
        nDeadTemp = AsSWSCreature()->GetDeadTemp();

    if (GetDead() != TRUE && GetIsPCDying() != TRUE && nDeadTemp != 1)
    {
        if (AsSWSCreature() != NULL)
            AsSWSCreature()->ActivityManager(CSWSCreature::ACTIVITY_ACTION_OBJECT_INTERACTION);

        BOOL bRun = TRUE;
        OBJECT_ID oidDoor = (unsigned long)pNode->m_pParameter[0];
        if (pNode->m_nNumParams > 1 && pNode->m_pParameter[1] != NULL)
            bRun = (int)pNode->m_pParameter[1];

        CGameObject* pObject;
        Vector vPosition;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidDoor, &pObject) != CGameObjectArray::SUCCESS)
        {
            m_bOpenDoorAnimationPlayed = FALSE;
            return ACTION_FAILED;
        }
        {
            if (AsSWSCreature() != NULL)
            {
                CSWSDoor* pDoor = pObject->AsSWSDoor();
                if (pDoor == NULL)
                {
                    m_bOpenDoorAnimationPlayed = FALSE;
                    return ACTION_FAILED;
                }
                CSWSArea* pArea = ((CSWSObject*)pObject)->GetArea();
                float fRange;
                AsSWSCreature()->GetUseRange(oidDoor, vPosition, fRange, FALSE);
                if (pDoor->GetAnimation() != DOOR_ANIMATION_CLOSED)
                    return ACTION_COMPLETE;

                if (GetArea() != pObject->AsSWSObject()->GetArea() ||
                    !AsSWSCreature()->GetIsInUseRange(oidDoor, 0.0f, FALSE))
                {
                    AsSWSCreature()->AddActionToFront(
                        ACTION_OPEN_DOOR, ACTION_GROUP_NEW,
                        ACTION_PARAM_OBJECT, &oidDoor, ACTION_PARAM_INTEGER, &bRun,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    if (pDoor->m_bPreciseUse && pDoor->m_bLocked)
                    {
                        float fWait = 0.5f;
                        AsSWSCreature()->AddActionToFront(
                            ACTION_WAIT, ACTION_GROUP_LAST, ACTION_PARAM_FLOAT, &fWait,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        AsSWSCreature()->AddActionToFront(
                            ACTION_CHANGE_FACING_OBJECT, ACTION_GROUP_LAST,
                            ACTION_PARAM_OBJECT, &oidDoor,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    }
                    Vector vOrientation;
                    AsSWSCreature()->AddMoveToPointActionToFront(
                        ACTION_GROUP_LAST, vPosition,
                        pObject->AsSWSObject()->m_oidArea, OBJECT_INVALID,
                        bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, vOrientation, 0, 0, FALSE);
                    m_bOpenDoorAnimationPlayed = TRUE;
                    return ACTION_COMPLETE;
                }
                else
                {
                    if (pDoor->m_bTrapFlag &&
                        pDoor->GetReputation(GetId(), FALSE) < MIN_FRIENDLY_REPUTATION)
                    {
                        int nDoorFaction = pDoor->GetFactionId();
                        if (nDoorFaction != AsSWSCreature()->GetFactionId())
                        {
                            CScriptEvent* pEvent = new CScriptEvent;
                            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                            OBJECT_ID oidSelf = m_nId;
                            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                                0, 0, oidSelf, oidDoor, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                            return ACTION_FAILED;
                        }
                    }
                    if (!AsSWSCreature()->EvaluateLock(pObject->AsSWSObject(), FALSE))
                    {
                        CScriptEvent* pEvent = new CScriptEvent;
                        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN;
                        OBJECT_ID oidSelf = m_nId;
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                            0, 0, oidSelf, oidDoor, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        m_bOpenDoorAnimationPlayed = FALSE;
                        return ACTION_FAILED;
                    }
                    SetLockOrientationToObject(oidDoor);
                    if (!m_bOpenDoorAnimationPlayed)
                    {
                        AsSWSCreature()->AddActionToFront(
                            ACTION_OPEN_DOOR, ACTION_GROUP_NEW,
                            ACTION_PARAM_OBJECT, &oidDoor, ACTION_PARAM_INTEGER, &bRun,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                        m_bOpenDoorAnimationPlayed = TRUE;
                        return ACTION_COMPLETE;
                    }
                }
            }
            m_bOpenDoorAnimationPlayed = FALSE;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, m_nId, oidDoor, CServerAIMaster::EVENT_OPEN_OBJECT, NULL);
            float fDelay = 0.5f;
            AddActionToFront(ACTION_WAIT, pNode->m_nGroupActionId,
                ACTION_PARAM_FLOAT, &fDelay,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            return ACTION_COMPLETE;
        }
    }
    m_bOpenDoorAnimationPlayed = FALSE;
    return ACTION_FAILED;
}

#endif
