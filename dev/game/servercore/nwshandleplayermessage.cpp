#include "exobase.h"
#include "exoresman.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "serverexoappinternal.h"
#include "netlayer.h"
#include "nwsobject.h"
#include "nwsarea.h"
#include "gameobjectarray.h"
#include "nwsplayer.h"
#include "nwsplaceable.h"
#include "pathfindinfo.h"
#include "nwsitem.h"
#include "nwscombatround.h"
#include "nwupdatestats.h"
#include "nwsscriptevent.h"
#include "nwskill.h"
#define FORFEIT_NO_FORCE_POWERS 1
#define USER_DEFINED_EVENT_FORFEIT_VIOLATION 4001

#include "nwseffect.h"
#include "nwseffectlist.h"
#include "serveraimaster.h"
#include "nwsmodule.h"
#include "nwsparty.h"
#include "partytables.h"
#include "worldtimer.h"
#include "nwscript.h"
#include "nwcreaturelevelstats.h"
#include "nwscreaturestats.h"
#include "nwmessage.h"
#include "nwscreature.h"
#include "nwsdoor.h"
#include "nwsencounter.h"
#include "nwstrigger.h"
#include "serverinfo.h"
#include "nwrules.h"
#include "nwspell.h"
#include "clientexoapp.h"
#include "guiingame.h"
#include "swparty.h"
#include "exotlktable.h"
#include <math.h>
#include <stdlib.h>
#include "nwclass.h"
#include "nwccreature.h"

static const int nVolume = 1;

const int CSWSMessage::GUI_PANEL_PLAYER_DEATH = 0;
const int CSWSMessage::GUI_PANEL_PARTY_INVITATION_RECEIVED = 1;
// PC 0x005A1E10 GOG 0x005A1E80 Xbox 0x002852D0
CSWSMessage::CSWSMessage()
{
}
// PC 0x005A1E30 GOG 0x005A1EA0
CSWSMessage::~CSWSMessage()
{
}

// Dead code: not in the PC executable
int CSWSMessage::HandlePlayerToServerServerChatMessage(CSWSPlayer* pPlayer,  // Xbox 0x0020F710
                                                       unsigned char nMinor)
{
    return 1;
}
// PC 0x005A1E40 GOG 0x005A1EB0 Xbox 0x002852F0
BOOL CSWSMessage::HandlePlayerToServerQuickChatMessage(CSWSPlayer* pPlayer,
                                                       unsigned char nMinor)
{
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    unsigned short nQuickChat = ReadWORD(16);
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (MessageReadUnderflow(1))
    {
        return FALSE;
    }
    CSWSObject* pObject = pPlayer->GetGameObject();
    if (pObject != NULL)
    {
        return SendServerToPlayerQuickChatMessage(pObject->GetId(),
                                                  nQuickChat);
    }
    return FALSE;
}
// PC 0x005A1EA0 GOG 0x005A1F10 Xbox 0x00285350
BOOL CSWSMessage::HandlePlayerToServerChatMessage(CSWSPlayer* pPlayer,
                                                  unsigned char nMinor)
{
    CExoString sMessage;
    CExoString sTarget;
    int nTargetPlayerId;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nMinor == CHAT_TELL)
    {
        if (!ReadBOOL())
        {
            nTargetPlayerId = ReadDWORD(32);
        }
        else
        {
            sTarget = ReadCExoString(32);
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            nTargetPlayerId = pServerExoApp->ResolvePlayerByFirstName(sTarget);
        }
    }
    else
    {
        nTargetPlayerId = -1;
    }
    sMessage = ReadCExoString(32);
    if (MessageReadOverflow(1) || MessageReadUnderflow(1))
    {
        return FALSE;
    }
    CSWSObject* pObject = pPlayer->GetGameObject();
    if (pObject == NULL)
    {
        return FALSE;
    }
    OBJECT_ID oidSpeaker = pObject->GetId();
    int nResult;
    switch (nMinor)
    {
    case CHAT_TALK:
    case CHAT_SHOUT:
    case CHAT_WHISPER:
    case CHAT_TELL:
    case CHAT_PARTY:
    case CHAT_DIALOG_SHOUT:
    {
        nResult = SendServerToPlayerChatMessage(nMinor, oidSpeaker, sMessage,
                                                nTargetPlayerId, sTarget);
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

#define NWSHANDLEPLAYERMESSAGE_DEBUG 0
// PC 0x005A2080 GOG 0x005A20F0 Xbox 0x002854C0
BOOL CSWSMessage::HandlePlayerToServerCheatMessage(CSWSPlayer* pPlayer,
                                                   unsigned char nMinor)
{
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }

    CNetLayer* pNetLayer = g_pAppManager->GetServerExoApp()->GetNetLayer();
    if (nMinor == CSWCMessage::CHEAT_DEBUG_MODE)
    {
        BOOL bDebugMode = ReadBOOL();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }
        CNetLayerPlayerInfo* pPlayerInfo =
            pNetLayer->GetPlayerInfo(pPlayer->GetPlayerId());
        if (!pPlayerInfo->m_bAuthorized)
        {
            return TRUE;
        }
        g_pAppManager->GetServerExoApp()->SetDebugMode(bDebugMode);
        SendServerToPlayerCheatDebugMode(bDebugMode);
    }

    if (nMinor == MESSAGE_CHEAT_INVULNERABILITY)
    {
        BOOL bResult = FALSE;
        if (g_pAppManager->GetServerExoApp() != NULL && g_pAppManager->GetClientExoApp() != NULL &&
            g_pAppManager->GetClientExoApp()->GetSWParty() != NULL)
        {
            int nMembers = g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters;
            CSWCCreature* pCharacter = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
            if (pCharacter != NULL)
            {
                CSWSCreature* pServerCreature = pCharacter->GetServerCreature();
                if (pServerCreature != NULL)
                {
                    BOOL bPlot = pServerCreature->m_bPlotObject == FALSE;
                    for (int nMember = 0; nMember < nMembers; nMember++)
                    {
                        pCharacter = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nMember);
                        if (pCharacter != NULL)
                        {
                            pServerCreature = pCharacter->GetServerCreature();
                            if (pServerCreature != NULL)
                                pServerCreature->m_bPlotObject = bPlot;
                        }
                    }
                    bResult = TRUE;
                }
            }
        }
        return bResult;
    }
    if (nMinor == MESSAGE_CHEAT_RESURRECT)
    {
        CSWSObject* pObject = pPlayer->GetGameObject();
        if (pObject == NULL)
            return FALSE;
        CGameEffect* pEffect = new CGameEffect(1);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_RESURRECTION;
        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pObject->ApplyEffect(pEffect, FALSE, FALSE);
        pEffect = new CGameEffect(1);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_HEAL;
        pEffect->SetInteger(0, pObject->GetMaxHitPoints(TRUE));
        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pObject->ApplyEffect(pEffect, FALSE, FALSE);
        if (pObject->AsSWSCreature() != NULL)
        {
            CSWSCreatureStats* pStats = pObject->AsSWSCreature()->GetStats();
            pStats->m_nCurrentForcePoints = pObject->AsSWSCreature()->GetMaxForcePoints();
        }
        return TRUE;
    }
    if (!g_pAppManager->GetServerExoApp()->GetDebugMode())
    {
        ClearReadMessage();
        return TRUE;
    }

    if (nMinor == MESSAGE_CHEAT_LEVEL_UP)
    {
        if (pPlayer->GetGameObject() != NULL)
        {
            CSWSCreatureStats* pStats = pPlayer->GetGameObject()->AsSWSCreature()->GetStats();
            if (pStats->GetLevel(FALSE) < 50)
            {
                pPlayer->GetGameObject()->AsSWSCreature()->GetStats()->SetExperience(
                    pPlayer->GetGameObject()->AsSWSCreature()->GetStats()->GetExpNeededForLevelUp(), TRUE);
            }
        }
        return FALSE;
    }

    if (nMinor == MESSAGE_CHEAT_MOVE_TO_AREA)
    {
        CExoString sAreaName;
        CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
        OBJECT_ID oidArea;
        BOOL bRun;
        CSWSObject* pObject = pPlayer->GetGameObject();
        if (pObject == NULL)
            return FALSE;
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        sAreaName = ReadCExoString(32);
        float fX = ReadFLOAT(1.0f, 32);
        float fY = ReadFLOAT(1.0f, 32);
        float fZ = ReadFLOAT(1.0f, 32);
        if (MessageReadOverflow(1))
            return FALSE;
        CSWSArea* pArea = pModule->GetArea();
        if (pArea == NULL)
        {
            pArea = pCreature->GetArea();
            if (pArea == NULL)
            {
                CExoString sMessage;
                sMessage.Format("Area %s not valid.", sAreaName.CStr());
                SendServerToPlayerChatMessage(5, OBJECT_INVALID, sMessage,
                    pPlayer->GetPlayerId(), "");
                return FALSE;
            }
            if (sAreaName.GetLength() > 0)
            {
                CExoString sMessage;
                sMessage.Format("Area %s is not a valid area.", sAreaName.CStr());
                SendServerToPlayerChatMessage(5, OBJECT_INVALID, sMessage,
                    pPlayer->GetPlayerId(), "");
                return FALSE;
            }
        }
        if (fX < 0.0f || fX > pArea->GetWidth() * 10.0f)
        {
            CExoString sMessage;
            sMessage.Format("X co-ordinate outside of area, should be in [%f, %f]",
                0.0, (double)(pArea->GetWidth() * 10.0f));
            SendServerToPlayerChatMessage(5, OBJECT_INVALID, sMessage,
                pPlayer->GetPlayerId(), "");
            return FALSE;
        }
        else if (fY < 0.0f || fY > pArea->GetHeight() * 10.0f)
        {
            CExoString sMessage;
            sMessage.Format("Y co-ordinate outside of area, should be in [%f, %f]",
                0.0, (double)(pArea->GetHeight() * 10.0f));
            SendServerToPlayerChatMessage(5, OBJECT_INVALID, sMessage,
                pPlayer->GetPlayerId(), "");
            return FALSE;
        }
        else
        {
            oidArea = pArea->GetId();
            bRun = FALSE;
            {
                Vector vPosition(fX, fY, fZ);
                Vector vSafePosition;
                if (!pArea->ComputeSafeLocation(vPosition, 20.0f,
                        pCreature->GetPathfindInformation(), TRUE, &vSafePosition))
                    vSafePosition = vPosition;
                fX = vSafePosition.m_fX;
                fY = vSafePosition.m_fY;
                fZ = vSafePosition.m_fZ;
            }
            pCreature->AddAction(CSWSObject::ACTION_JUMP_TO_POINT,
                CSWSObject::ACTION_GROUP_NEW,
                CSWSObject::ACTION_PARAM_FLOAT, &fX,
                CSWSObject::ACTION_PARAM_FLOAT, &fY,
                CSWSObject::ACTION_PARAM_FLOAT, &fZ,
                CSWSObject::ACTION_PARAM_OBJECT, &oidArea,
                CSWSObject::ACTION_PARAM_INTEGER, &bRun,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL);
            return TRUE;
        }
    }
    if (nMinor == MESSAGE_CHEAT_PLAYER_PATHFIND_RULE)
    {
        CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
        unsigned char nValue = ReadBYTE(8);
        if (!MessageReadOverflow(1) && pModule != NULL)
            pModule->m_nPlayerPathfindRule = nValue;
        return FALSE;
    }
    if (nMinor == MESSAGE_CHEAT_COMPUTE_SAFE_LOCATION)
    {
        CSWSObject* pObject = pPlayer->GetGameObject();
        if (pObject == NULL)
            return FALSE;
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        CSWSArea* pArea = pCreature->GetArea();
        if (pArea == NULL)
            return FALSE;
        Vector vPosition;
        OBJECT_ID oidArea = pArea->GetId();
        BOOL bRun = TRUE;
        CPathfindInformation* pPathfind = pCreature->GetPathfindInformation();
        float fStepScale = pPathfind->m_fPersonalSpace;
        pPathfind->m_fPersonalSpace = 0.1f;
        pPathfind->ComputeStepTolerance();
        if (pArea->ComputeSafeLocation(pCreature->m_vPosition, 10.0f,
                pCreature->GetPathfindInformation(), TRUE, &vPosition))
        {
            Vector vDifference = vPosition - pCreature->m_vPosition;
            if (vDifference * vDifference > 0.01f)
            {
                pCreature->ClearAllActions(TRUE);
                pCreature->AddAction(CSWSObject::ACTION_JUMP_TO_POINT,
                    CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fX,
                    CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fY,
                    CSWSObject::ACTION_PARAM_FLOAT, &vPosition.m_fZ,
                    CSWSObject::ACTION_PARAM_OBJECT, &oidArea,
                    CSWSObject::ACTION_PARAM_INTEGER, &bRun,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL);
            }
        }
        pPathfind = pCreature->GetPathfindInformation();
        pPathfind->m_fPersonalSpace = fStepScale;
        pPathfind->ComputeStepTolerance();
        return FALSE;
    }
    if (nMinor == MESSAGE_CHEAT_RESURRECT)
    {
        CSWSObject* pObject = pPlayer->GetGameObject();
        if (pObject == NULL)
            return FALSE;
        CGameEffect* pEffect = new CGameEffect(1);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_RESURRECTION;
        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pObject->ApplyEffect(pEffect, FALSE, FALSE);
        pEffect = new CGameEffect(1);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_HEAL;
        pEffect->SetInteger(0, pObject->GetMaxHitPoints(TRUE));
        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pObject->ApplyEffect(pEffect, FALSE, FALSE);
        if (pObject->AsSWSCreature() != NULL)
        {
            CSWSCreatureStats* pStats = pObject->AsSWSCreature()->GetStats();
            pStats->m_nCurrentForcePoints = pObject->AsSWSCreature()->GetMaxForcePoints();
        }
        return TRUE;
    }
    if (nMinor == MESSAGE_CHEAT_KILL)
    {
        CGameObject* pObject = NULL;
        OBJECT_ID oidCreator = ReadOBJECTIDServer();
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        if (MessageReadOverflow(1))
            return FALSE;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(oidTarget, &pObject) !=
                CGameObjectArray::SUCCESS || pObject == NULL || pObject->AsSWSObject() == NULL)
            return FALSE;
        CGameEffect* pEffect = new CGameEffect(1);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_DEATH;
        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pEffect->SetCreator(oidCreator);
        pEffect->SetInteger(0, 1);
        pEffect->SetInteger(1, 1);
        pObject->AsSWSObject()->ApplyEffect(pEffect, FALSE, FALSE);
        return TRUE;
    }
    if (nMinor == MESSAGE_CHEAT_INVULNERABILITY)
    {
        BOOL bResult = FALSE;
        if (g_pAppManager->GetServerExoApp() != NULL && g_pAppManager->GetClientExoApp() != NULL &&
            g_pAppManager->GetClientExoApp()->GetSWParty() != NULL)
        {
            int nMembers = g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters;
            CSWCCreature* pCharacter = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
            if (pCharacter != NULL)
            {
                CSWSCreature* pServerCreature = pCharacter->GetServerCreature();
                if (pServerCreature != NULL)
                {
                    BOOL bPlot = pServerCreature->m_bPlotObject == FALSE;
                    for (int nMember = 0; nMember < nMembers; nMember++)
                    {
                        pCharacter = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nMember);
                        if (pCharacter != NULL)
                        {
                            pServerCreature = pCharacter->GetServerCreature();
                            if (pServerCreature != NULL)
                                pServerCreature->m_bPlotObject = bPlot;
                        }
                    }
                    bResult = TRUE;
                }
            }
        }
        return bResult;
    }
    if (nMinor == MESSAGE_CHEAT_TOGGLE_COMBAT_DEBUGGING)
    {
        BOOL bEnabled = ReadBOOL();
        if (MessageReadOverflow(1))
            return FALSE;
        g_bEnableCombatDebugging = bEnabled;
        g_bEnableSavingThrowDebugging = bEnabled;
        return TRUE;
    }
    if (nMinor == MESSAGE_CHEAT_TOGGLE_MOVEMENT_SPEED_DEBUGGING)
    {
        BOOL bEnabled = ReadBOOL();
        if (MessageReadOverflow(1))
            return FALSE;
        g_bEnableMovementSpeedDebugging = bEnabled;
        return TRUE;
    }
    if (nMinor == MESSAGE_CHEAT_CAST_SPELL)
    {
        CSWSObject* pObject = pPlayer->GetGameObject();
        if (pObject == NULL)
            return FALSE;
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        unsigned long nSpell = ReadDWORD(32);
        unsigned char nFlags = ReadBYTE(8);
        OBJECT_ID oidTarget = OBJECT_INVALID;
        Vector vTarget;
        if (MessageReadOverflow(1))
            return FALSE;
        BOOL bTargetLocation = FALSE;
        if ((nFlags & 1) != 0)
        {
            oidTarget = ReadOBJECTIDServer();
            if (MessageReadOverflow(1))
                return FALSE;
        }
        if ((nFlags & 2) != 0)
        {
            float fX = ReadFLOAT(1.0f, 32);
            float fY = ReadFLOAT(1.0f, 32);
            float fZ = ReadFLOAT(1.0f, 32);
            if (MessageReadOverflow(1))
                return FALSE;
            vTarget = Vector(fX, fY, fZ);
            bTargetLocation = TRUE;
        }
        pCreature->ActionManager(ACTION_MANAGER_SPELL);
        pCreature->AddCastSpellActions(nSpell, 255, 0, 0, FALSE, vTarget,
            oidTarget, 0, bTargetLocation, FALSE, FALSE, 0, FALSE,
            CSWSCreature::SPELL_ACTION_OPTION10_UNSET,
            CSWSCreature::SPELL_ACTION_OPTION11_UNSET, FALSE);
        return TRUE;
    }
    if (nMinor == MESSAGE_CHEAT_TOGGLE_FLOATY_EFFECTS)
    {
        pPlayer->m_bFloatyEffects = pPlayer->m_bFloatyEffects == FALSE;
        return TRUE;
    }
    if (nMinor == MESSAGE_CHEAT_RUN_SCRIPT)
    {
        CSWSObject* pObject = pPlayer->GetGameObject();
        if (pObject == NULL)
            return FALSE;
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature != NULL)
        {
            CExoString sScript = ReadCExoString(32);
            if (!MessageReadOverflow(1) && !MessageReadUnderflow(1))
            {
                g_pVirtualMachine->RunScript(&sScript, pCreature->GetId(), 1);
                return TRUE;
            }
        }
        return FALSE;
    }
    if (nMinor == MESSAGE_CHEAT_PLAY_VISUAL_EFFECT)
    {
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        unsigned short nVisualEffect = ReadWORD(16);
        float fDuration = ReadFLOAT(1.0f, 32);
        OBJECT_ID oidSource = ReadOBJECTIDServer();
        unsigned char nOption = ReadBYTE(8);
        CGameObject* pObject = NULL;
        if (MessageReadOverflow(1))
            return FALSE;
        unsigned char nResult = g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(oidTarget, &pObject);
        if (nResult != CGameObjectArray::SUCCESS)
            return FALSE;
        CGameEffect* pEffect = new CGameEffect(1);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
        pEffect->SetObjectID(0, oidSource);
        pEffect->SetInteger(0, nVisualEffect);
        pEffect->SetInteger(1, nOption);
        if (fDuration == 0.0f)
            pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        else
        {
            pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                CGameEffect::DURATION_TYPE_TEMPORARY;
            pEffect->m_fDuration = fDuration;
        }
        static_cast<CSWSObject*>(pObject)->ApplyEffect(pEffect, 0, 0);
        return TRUE;
    }
    if (nMinor == MESSAGE_CHEAT_SUMMON_NASTY)
    {
        CResRef cItem;
        Vector vSpawn;
        ReadOBJECTIDServer();
        unsigned char nAppearance = ReadBYTE(8);
        cItem = ReadCResRef(16);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        CSWSCreature* pGoon = new CSWSCreature(OBJECT_INVALID, FALSE);
        pGoon->m_cAppearanceInfo.m_nAppearance = nAppearance;
        pGoon->m_cAppearanceInfo.m_nAppearancePart0 = 0;
        pGoon->m_cAppearanceInfo.m_nAppearancePart1 = 0;
        CExoLocString lsName;
        lsName.AddString(0, "Hostile", 0);
        pGoon->GetStats()->m_lsFirstName = lsName;
        lsName.AddString(0, "Nudist", 0);
        pGoon->GetStats()->m_lsLastName = lsName;
        CSWSArea* pArea = g_pAppManager->GetServerExoApp()->GetModule()->GetArea();
        if (pArea != NULL)
        {
            CSWSEncounter* pEncounter = new CSWSEncounter(OBJECT_INVALID);
            pEncounter->AddToArea(pArea, pEncounter->m_vPosition.m_fX,
                pEncounter->m_vPosition.m_fY, pEncounter->m_vPosition.m_fZ, 1);
            CSWSObject* pPlayerObject = pPlayer->GetGameObject();
            Vector vSearch;
            vSearch.m_fX = pPlayerObject->m_vPosition.m_fX;
            vSearch.m_fY = pPlayerObject->m_vPosition.m_fY + 15.0f;
            vSearch.m_fZ = pPlayerObject->m_vPosition.m_fZ;
            CExoString sMessage;
            BOOL bHidden = pArea->ComputeNonVisibleLocation(vSearch,
                pGoon->GetPathfindInformation(), 1, &vSpawn, 30.0f);
            float fX;
            float fY;
            float fZ;
            if (bHidden == TRUE)
            {
                fX = vSpawn.m_fX;
                fY = vSpawn.m_fY;
                fZ = pArea->ComputeHeight(vSpawn, TRUE, NULL);
                sMessage.Format("My spider sense tells me the goon is hiding at (%d, %d, %d).",
                    (int)fX, (int)fY, (int)fZ);
                pPlayer->GetGameObject()->AsSWSCreature()->AddAction(
                    CSWSObject::ACTION_SPEAK_STRING, CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_STRING, &sMessage,
                    CSWSObject::ACTION_PARAM_INTEGER, (void*)&nVolume,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            }
            else if (vSpawn.m_fX == AREA_NON_VISIBLE_INVALID_COORDINATE &&
                vSpawn.m_fY == AREA_NON_VISIBLE_INVALID_COORDINATE &&
                vSpawn.m_fZ == AREA_NON_VISIBLE_INVALID_COORDINATE)
            {
                sMessage.Format("There was no place to spawn the goon.");
                pPlayer->GetGameObject()->AsSWSCreature()->AddAction(
                    CSWSObject::ACTION_SPEAK_STRING, CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_STRING, &sMessage,
                    CSWSObject::ACTION_PARAM_INTEGER, (void*)&nVolume,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                return FALSE;
            }
            else
            {
                fX = vSpawn.m_fX;
                fY = vSpawn.m_fY;
                fZ = pArea->ComputeHeight(vSpawn, TRUE, NULL);
                sMessage.Format("The goon couldn't find a place to hide, he's at (%d, %d, %d)",
                    (int)fX, (int)fY, (int)fZ);
                pPlayer->GetGameObject()->AsSWSCreature()->AddAction(
                    CSWSObject::ACTION_SPEAK_STRING, CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_STRING, &sMessage,
                    CSWSObject::ACTION_PARAM_INTEGER, (void*)&nVolume,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            }
            pGoon->SetScript(CSWSCreature::SCRIPT_HEARTBEAT, "b_heart");
            pGoon->SetScript(CSWSCreature::SCRIPT_ATTACKED, "b_attacked");
            pGoon->SetScript(CSWSCreature::SCRIPT_DAMAGED, "b_damage");
            pGoon->SetScript(CSWSCreature::SCRIPT_DEATH, "b_death");
            pGoon->AddToArea(pArea, fX, fY, fZ, FALSE, FALSE);
            if (g_pExoResMan->Exists(cItem, RESTYPE_UTI, (unsigned long*)NULL))
            {
                CSWSItem* pItem = new CSWSItem(OBJECT_INVALID);
                pItem->LoadFromTemplate(cItem);
                pItem->SetPosition(Vector(fX, fY, fZ), TRUE, TRUE, FALSE);
                pItem->AddToArea(pArea, fX, fY, fZ, TRUE);
            }
            return TRUE;
        }
        return FALSE;
    }
    if (nMinor == CSWCMessage::CHEAT_DO_NASTY)
    {
        ReadBOOL();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        CSWSArea* pArea = pCreature->GetArea();
        CSWSTrigger* pTrigger = new CSWSTrigger(OBJECT_INVALID);
        pTrigger->CreateNewGeometry(2.5f,
            pCreature->m_vPosition + (-pCreature->m_vOrientation) * 2.5f,
            pCreature->GetArea());
        CSWSClient* pClient = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(pCreature->GetId());
        if (pClient != NULL)
        {
            CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
            pMessage->SendServerToPlayerCheatNasty(pClient->GetPlayerId(), pCreature->GetId());
        }
        OBJECT_ID oidObject;
        if (pArea->GetFirstObjectInArea(oidObject))
        {
            do
            {
                CGameObject* pObject;
                if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(oidObject, &pObject) ==
                        CGameObjectArray::SUCCESS && pObject->AsSWSCreature() != NULL &&
                    pObject->GetId() != pCreature->GetId())
                {
                    CSWSCreature* pTarget = pObject->AsSWSCreature();
                    if (pTrigger->InTrigger(pTarget->m_vPosition))
                    {
                        CGameEffect* pEffect = new CGameEffect(1);
                        pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE;
                        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                        pEffect->SetNumIntegers(21);
                        pEffect->SetInteger(0, 10);
                        pEffect->SetInteger(16, 1000);
                        OBJECT_ID oidSelf = pCreature->GetId();
                        if (pCreature == NULL && oidSelf != 0)
                            return FALSE;
                        pEffect->SetObjectID(0, oidSelf);
                        pTarget->ApplyEffect(pEffect, FALSE, FALSE);
                        pClient = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(pTarget->GetId());
                        if (pClient != NULL)
                        {
                            CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
                            OBJECT_ID oidCheater = pCreature->GetId();
                            unsigned long nPlayerId = pClient->GetPlayerId();
                            if (pClient == NULL && nPlayerId != 0)
                                return FALSE;
                            pMessage->SendServerToPlayerCheatNasty(nPlayerId, oidCheater);
                        }
                    }
                }
            } while (pArea->GetNextObjectInArea(oidObject));
        }
        pCreature->SetAnimation(ANIMATION_KNOCKDOWN_BACK);
        delete pTrigger;
        return FALSE;
    }
    if (nMinor == MESSAGE_CHEAT_RAIN_OF_COWS)
    {
        ReadBOOL();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        CSWSArea* pArea = pCreature->GetArea();
        OBJECT_ID oidObject;
        if (pArea->GetFirstObjectInArea(oidObject))
        {
            Vector vPosition = pCreature->m_vPosition + pCreature->m_vOrientation * 4.0f;
            CGameEffect* pEffect = new CGameEffect(1);
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
            pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                CGameEffect::DURATION_TYPE_INSTANTANEOUS;
            pEffect->SetCreator(pCreature->GetId());
            pEffect->SetInteger(0, 32);
            pArea->ApplyEffect(pEffect, vPosition, pCreature->m_vOrientation);
            pCreature->SetAnimation(10017);
            do
            {
                CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidObject);
                if (pTarget != NULL && pTarget->GetId() != pCreature->GetId())
                {
                    for (int i = 0; i < rand() % 3; i++)
                    {
                        pEffect = new CGameEffect(1);
                        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
                        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                        pEffect->SetCreator(pCreature->GetId());
                        unsigned long nDelay = rand() % 2300 + 3000;
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(0, nDelay,
                            pCreature->GetId(), pTarget->GetId(),
                            CServerAIMaster::EVENT_APPLY_EFFECT, pEffect);
                        float fDistance = magnitude(pTarget->m_vPosition - pCreature->m_vPosition);
                        nDelay += (int)(fDistance / (logf(fDistance) * 3.0f + 2.0f) * 1000.0f);
                        pEffect = new CGameEffect(1);
                        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
                        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                        pEffect->SetCreator(pCreature->GetId());
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(0, nDelay,
                            pCreature->GetId(), pTarget->GetId(),
                            CServerAIMaster::EVENT_APPLY_EFFECT, pEffect);
                        pEffect = new CGameEffect(1);
                        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
                        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                        pEffect->SetCreator(pCreature->GetId());
                        pEffect->SetInteger(0, 61);
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(0, nDelay,
                            pCreature->GetId(), pTarget->GetId(),
                            CServerAIMaster::EVENT_APPLY_EFFECT, pEffect);
                        pEffect = new CGameEffect(1);
                        pEffect->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE;
                        pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                        pEffect->SetCreator(pCreature->GetId());
                        pEffect->SetNumIntegers(21);
                        pEffect->SetInteger(0, 50);
                        pEffect->SetInteger(1, -1);
                        pEffect->SetInteger(2, -1);
                        pEffect->SetInteger(3, -1);
                        pEffect->SetInteger(4, -1);
                        pEffect->SetInteger(5, -1);
                        pEffect->SetInteger(6, -1);
                        pEffect->SetInteger(7, -1);
                        pEffect->SetInteger(8, -1);
                        pEffect->SetInteger(9, -1);
                        pEffect->SetInteger(10, -1);
                        pEffect->SetInteger(11, -1);
                        pEffect->SetInteger(12, -1);
                        pEffect->SetInteger(16, 1000);
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(0, nDelay,
                            pCreature->GetId(), pTarget->GetId(),
                            CServerAIMaster::EVENT_APPLY_EFFECT, pEffect);
                    }
                }
            } while (pArea->GetNextObjectInArea(oidObject));
        }
        return FALSE;
    }
    return FALSE;
}
#ifndef _XBOX
BOOL CSWSMessage::HandlePlayerToServerDialogMessage(CSWSPlayer* pPlayer,  // PC 0x005A3D50 GOG 0x005A3DC0
                                                    unsigned char nMinor)
{
    OBJECT_ID oidObject;
    unsigned long nReplyIndex;
    BOOL bEscape;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    unsigned long nEntryId;
    unsigned char nResult;

    if (!MessageReadOverflow(1) && nMinor == MESSAGE_DIALOG_REPLY)
    {
        oidObject = ReadOBJECTIDServer();
        nReplyIndex = ReadDWORD(32);
        bEscape = ReadBYTE(8) != 0;
        nEntryId = ReadDWORD(32);
        if (!MessageReadOverflow(1) && !MessageReadUnderflow(1))
        {
            pServerExoApp = g_pAppManager->GetServerExoApp();
            nResult = pServerExoApp->GetObjectArray()->GetGameObject(
                oidObject, &pObject);
            if (nResult == CGameObjectArray::SUCCESS)
            {
                return ((CSWSObject*)pObject)
                    ->ReplyDialog(pPlayer->GetPlayerId(), nReplyIndex, bEscape,
                                  nEntryId, 0);
            }
        }
    }
    return FALSE;
}
#endif
BOOL CSWSMessage::HandlePlayerToServerGameObjectUpdate(CSWSPlayer* pPlayer,  // PC 0x005A3E10 GOG 0x005A3E80 Xbox 0x002870B0
                                                       unsigned char nMinor)
{
    if (MessageReadOverflow(1))
        return FALSE;
    if (nMinor != PLAYER_OBJECT_UPDATE)
        goto ReadFailed;

    {
    CResRef resTemplate;
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    CGameObjectArray* pObjects = g_pAppManager->GetServerExoApp()->GetObjectArray();
    CNetLayer* pNetLayer = g_pAppManager->GetServerExoApp()->GetNetLayer();
    if (pModule == NULL || pObjects == NULL || pNetLayer == NULL)
    {
        ClearReadMessage();
        return FALSE;
    }

    char nUpdate = ReadCHAR(8);
    if (MessageReadOverflow(1))
        return FALSE;
    CGameObject* pObject;
    float fX, fY, fZ;
    switch (nUpdate)
    {
    case PLAYER_OBJECT_ADD_ITEM:
    {
        ReadOBJECTIDServer();
        fX = ReadFLOAT(1.0f, 32);
        fY = ReadFLOAT(1.0f, 32);
        fZ = ReadFLOAT(1.0f, 32);
        char nModelVariation = ReadBYTE(8);
        ReadBYTE(8);
        ReadBYTE(8);
        resTemplate = ReadCResRef(16);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        if (g_pExoResMan->Exists(resTemplate, RESTYPE_UTI, (unsigned long*)NULL))
        {
            CSWSItem* pItem = new CSWSItem(OBJECT_INVALID);
            pItem->LoadFromTemplate(resTemplate);
            if (nModelVariation != 0)
                pItem->m_nModelVariation = nModelVariation;
            pItem->SetPosition(Vector(fX, fY, fZ), TRUE, TRUE, FALSE);
            CSWSArea* pArea = pModule->GetArea();
            pItem->AddToArea(pArea, fX, fY, fZ, TRUE);
        }
        return TRUE;
    }
    case PLAYER_OBJECT_DELETE:
    {
        OBJECT_ID oidObject = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        pObjects->Delete(oidObject, &pObject);
        if (pObject == NULL)
            return FALSE;
        delete pObject->AsSWSItem();
        return TRUE;
    }
    case PLAYER_OBJECT_APPEARANCE_PART:
    {
        OBJECT_ID oidObject = ReadOBJECTIDServer();
        unsigned char nPart = ReadBYTE(8);
        unsigned char nValue = ReadBYTE(8);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        pObjects->GetGameObject(oidObject, &pObject);
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        switch (nPart)
        {
        case PLAYER_APPEARANCE_PART2:
            pCreature->m_cAppearanceInfo.m_nAppearancePart2 = nValue;
            break;
        case PLAYER_APPEARANCE_PART3:
            pCreature->m_cAppearanceInfo.m_nAppearancePart3 = nValue;
            break;
        case PLAYER_APPEARANCE_PART4:
            pCreature->m_cAppearanceInfo.m_nAppearancePart4 = nValue;
            break;
        case PLAYER_APPEARANCE_PART5:
            pCreature->m_cAppearanceInfo.m_nAppearancePart5 = nValue;
            break;
        }
        return TRUE;
    }
    case PLAYER_OBJECT_APPEARANCE_PART1:
    {
        OBJECT_ID oidObject = ReadOBJECTIDServer();
        unsigned char nValue = ReadBYTE(8);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        pObjects->GetGameObject(oidObject, &pObject);
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        pCreature->m_cAppearanceInfo.m_nAppearancePart1 = nValue;
        return TRUE;
    }
    case PLAYER_OBJECT_APPEARANCE_TYPE:
    {
        OBJECT_ID oidObject = ReadOBJECTIDServer();
        unsigned short nAppearance = ReadWORD(16);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        pObjects->GetGameObject(oidObject, &pObject);
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        unsigned short& nCreatureAppearance = pCreature->m_cAppearanceInfo.m_nAppearance;
        nCreatureAppearance = nAppearance;
        pCreature->GetStats()->m_nAppearance = nCreatureAppearance;
        pCreature->GetStats()->SetMovementRate(CSWSCreatureStats::MOVEMENT_RATE_APPEARANCE);
        if (g_pRules->m_p2DArrays->GetAppearance()->GetFLOATEntry(
                nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_PERSPACE, &fZ))
        {
            CPathfindInformation* pInfo = pCreature->GetPathfindInformation();
            pInfo->m_fPersonalSpace = fZ;
            pInfo->ComputeStepTolerance();
        }
        return TRUE;
    }
    case PLAYER_OBJECT_APPEARANCE_PART0:
    {
        OBJECT_ID oidObject = ReadOBJECTIDServer();
        unsigned char nValue = ReadBYTE(8);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        pObjects->GetGameObject(oidObject, &pObject);
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        pCreature->m_cAppearanceInfo.m_nAppearancePart0 = nValue;
        return TRUE;
    }
    case PLAYER_OBJECT_APPEARANCE:
    {
        OBJECT_ID oidObject = ReadOBJECTIDServer();
        if (MessageReadOverflow(1))
            return FALSE;
        pObjects->GetGameObject(oidObject, &pObject);
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
        {
            ClearReadMessage();
            return FALSE;
        }
        CSWSCreatureAppearanceInfo cAppearance;
        cAppearance.m_nAppearance = ReadWORD(16);
        cAppearance.m_nAppearancePart0 = ReadBYTE(8);
        cAppearance.m_nAppearancePart1 = ReadBYTE(8);
        cAppearance.m_nAppearancePart2 = ReadBYTE(8);
        cAppearance.m_nAppearancePart3 = ReadBYTE(8);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        pCreature->m_cAppearanceInfo.m_nAppearance = cAppearance.m_nAppearance;
        pCreature->m_cAppearanceInfo.m_nAppearancePart0 = cAppearance.m_nAppearancePart0;
        pCreature->m_cAppearanceInfo.m_nAppearancePart1 = cAppearance.m_nAppearancePart1;
        pCreature->m_cAppearanceInfo.m_nAppearancePart2 = cAppearance.m_nAppearancePart2;
        pCreature->m_cAppearanceInfo.m_nAppearancePart3 = cAppearance.m_nAppearancePart3;
        pCreature->UpdatePersonalSpace();
        return TRUE;
    }
    case PLAYER_OBJECT_APPEARANCE_PART6:
    {
        OBJECT_ID oidObject = ReadOBJECTIDServer();
        unsigned char nValue = ReadBYTE(8);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        pObjects->GetGameObject(oidObject, &pObject);
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        pCreature->m_cAppearanceInfo.m_nAppearancePart6 = nValue;
        return TRUE;
    }
    case PLAYER_OBJECT_SUMMON_CREATURE:
    {
        OBJECT_ID oidCreator = ReadOBJECTIDServer();
        fX = ReadFLOAT(1.0f, 32);
        fY = ReadFLOAT(1.0f, 32);
        fZ = ReadFLOAT(1.0f, 32);
        CExoString sTemplate = ReadCExoString(32);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        OBJECT_ID oidPlayer = pPlayer->GetGameObject() ?
            pPlayer->GetGameObject()->GetId() : OBJECT_INVALID;
        CGameEffect* pEffect = new CGameEffect(1);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SUMMON_CREATURE;
        pEffect->m_nSubType = CGameEffect::DURATION_TYPE_INSTANTANEOUS |
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        pEffect->SetObjectID(0, oidCreator);
        pEffect->SetFloat(0, fX);
        pEffect->SetFloat(1, fY);
        pEffect->SetFloat(2, fZ);
        pEffect->SetString(0, sTemplate);
        pPlayer->GetGameObject()->ApplyEffect(pEffect, FALSE, FALSE);
        return TRUE;
    }
    case PLAYER_OBJECT_EFFECT_M:
    {
        OBJECT_ID oidCreator = ReadOBJECTIDServer();
        fX = ReadFLOAT(1.0f, 32);
        fY = ReadFLOAT(1.0f, 32);
        fZ = ReadFLOAT(1.0f, 32);
        CExoString sTemplate = ReadCExoString(32);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        OBJECT_ID oidPlayer = pPlayer->GetGameObject() ?
            pPlayer->GetGameObject()->GetId() : OBJECT_INVALID;
        CGameEffect* pEffect = new CGameEffect(1);
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_SUMMON_PARTY;
        pEffect->m_nSubType = CGameEffect::DURATION_TYPE_INSTANTANEOUS |
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        pEffect->SetObjectID(0, oidCreator);
        pEffect->SetFloat(0, fX);
        pEffect->SetFloat(1, fY);
        pEffect->SetFloat(2, fZ);
        pEffect->SetString(0, sTemplate);
        pPlayer->GetGameObject()->ApplyEffect(pEffect, FALSE, FALSE);
        return TRUE;
    }
    default:
        break;
    }
    }
ReadFailed:
    return FALSE;
}
// PC 0x005A4780 GOG 0x005A47F0 Xbox 0x00287990
BOOL CSWSMessage::HandlePlayerToServerGuiInventoryMessage(CSWSPlayer* pPlayer,
                                                          unsigned char nMinor)
{
    unsigned char nOpen = ReadBYTE(8);
    if (!(MessageReadOverflow(1) || MessageReadUnderflow(1)))
    {
        if (nMinor == MESSAGE_GUI_INVENTORY_STATUS)
        {
            pPlayer->m_pInventoryGUI->SetOpen(nOpen != 0);
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x005A47E0 GOG 0x005A4850 Xbox 0x002879F0
BOOL CSWSMessage::HandlePlayerToServerGuiContainerMessage(CSWSPlayer* pPlayer,
                                                          unsigned char nMinor)
{
    OBJECT_ID oidContainer;
    BOOL bUpdatePlayer;
    CServerExoApp* pServerExoApp;
    CSWSObject* pObject;
    unsigned char nObjectType;
    OBJECT_ID oidPlayer;

    if (nMinor == MESSAGE_GUI_CONTAINER_CLOSE)
    {
        oidContainer = ReadOBJECTIDServer();
        bUpdatePlayer = ReadBOOL();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }
        pServerExoApp = g_pAppManager->GetServerExoApp();
        if (pServerExoApp->GetObjectArray()->GetGameObject(
                oidContainer, (CGameObject**)&pObject) ==
            CGameObjectArray::SUCCESS)
        {
            nObjectType = pObject->m_nObjectType;
            if (nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
            {
                oidPlayer = pPlayer->GetGameObject()->GetId();
                pObject->AsSWSPlaceable()->CloseInventory(oidPlayer,
                                                          bUpdatePlayer);
            }
            else if (nObjectType == CGameObject::OBJECT_TYPE_ITEM)
            {
                oidPlayer = pPlayer->GetGameObject()->GetId();
                pObject->AsSWSItem()->CloseInventory(oidPlayer, bUpdatePlayer);
            }
        }
    }
    return TRUE;
}
// PC 0x005A48C0 GOG 0x005A4930 Xbox 0x00287AD0
BOOL CSWSMessage::HandlePlayerToServerCharacterSheetMessage(CSWSPlayer* pPlayer,
                                                            unsigned char nMinor)
{
    unsigned char nPanel;
    OBJECT_ID oidCreature;
    CSWSCreature* pCreature;
    OBJECT_ID oidDisplayedCreature;

    nPanel = ReadCHAR(8);
    oidCreature = ReadOBJECTIDServer();
    if (MessageReadOverflow(1) || MessageReadUnderflow(1))
    {
        return FALSE;
    }
    if (nMinor == MESSAGE_GUI_CHARACTER_SHEET_STATUS)
    {
        if (!pPlayer->PermittedToDisplayCharacterSheet(oidCreature))
        {
            nPanel = 0xFF;
            SendServerToPlayerGUICharacterSheet_NotPermitted(
                pPlayer->m_nPlayerId, oidCreature);
            oidCreature = OBJECT_INVALID;
        }
        oidDisplayedCreature = pPlayer->m_pCharSheetGUI->m_oidCreatureDisplayed;
        pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            oidDisplayedCreature);
        if (pCreature != NULL)
        {
            pCreature->m_nCharacterSheetDisplayCount--;
        }
        pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            oidCreature);
        if (pCreature != NULL)
        {
            pCreature->m_nCharacterSheetDisplayCount++;
        }
        pPlayer->m_pCharSheetGUI->SetCreatureDisplayed(oidCreature);
        pPlayer->m_pCharSheetGUI->m_nActivePanel = nPanel;
        if (nPanel == 0xFF)
        {
            pPlayer->m_pCharSheetGUI->m_pLastStatsUpdate->ClearEffectIcons();
        }
    }
    return TRUE;
}
// PC 0x005A4990 GOG 0x005A4A00 Xbox 0x00287BA0
BOOL CSWSMessage::HandlePlayerToServerInputDriveControl(CSWSPlayer* pPlayer)
{
    float fPositionX;
    float fPositionY;
    unsigned short nDirection;
    unsigned char nDriveMode;
    unsigned char nFlags;
    CSWSObject* pObject;
    CSWSCreature* pCreature;

    fPositionX = ReadFLOAT(1.0f, 32);
    fPositionY = ReadFLOAT(1.0f, 32);
    nDirection = ReadWORD(12);
    nDriveMode = ReadBYTE(8);
    nFlags = ReadBYTE(8);
    if (MessageReadOverflow(1) || MessageReadUnderflow(1))
    {
        return FALSE;
    }
    pObject = pPlayer->GetGameObject();
    if (pObject == NULL)
    {
        return FALSE;
    }
    Vector vPosition(fPositionX, fPositionY, 0.0f);
    pCreature = pObject->AsSWSCreature();
    if (pCreature == NULL)
    {
        return TRUE;
    }
    if (pCreature->m_nInTransit)
    {
        return FALSE;
    }
    if (pCreature->m_bCommandable == TRUE)
    {
        pCreature->SetCombatMode(0, TRUE);
        pCreature->m_pcCombatRound->ClearAllSpecialAttacks();
        pCreature->ClearAllActions(TRUE);
        pCreature->ActionManager(CSWSCreature::ACTION_MANAGER_REST);
        pCreature->AddDriveAction(0xFFFF, vPosition, nDirection, nDriveMode,
                                  nFlags, 2);
    }
    return TRUE;
}
// PC 0x005A4AB0 GOG 0x005A4B20 Xbox 0x00287CD0
BOOL CSWSMessage::HandlePlayerToServerInputCancelGuiTimingEvent(
    CSWSPlayer* pPlayer)
{
    CSWSObject* pObject = pPlayer->GetGameObject();
    if (pObject == NULL)
    {
        return FALSE;
    }
    CSWSObject* pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL && pCreature->m_bCommandable == TRUE)
    {
        pCreature->ClearAllActions(TRUE);
    }
    return TRUE;
}
// PC 0x005A4AF0 GOG 0x005A4B60 Xbox 0x00287D10
BOOL CSWSMessage::HandlePlayerToServerInputWalkToWaypoint(CSWSPlayer* pPlayer)
{
    OBJECT_ID oidArea = ReadOBJECTIDServer();
    float fPositionX = ReadFLOAT(1.0f, 32);
    float fPositionY = ReadFLOAT(1.0f, 32);
    float fPositionZ = ReadFLOAT(1.0f, 32);
    int nMovementRate = ReadBYTE(8);
    BOOL bRun = ReadBOOL();
    BOOL bUsePath = ReadBOOL();
    unsigned char nClientMoving = ReadBYTE(8);
    OBJECT_ID oidTarget = ReadOBJECTIDServer();

    if (MessageReadOverflow(1) || MessageReadUnderflow(1))
    {
        return FALSE;
    }

    CSWSObject* pObject = pPlayer->GetGameObject();
    if (pPlayer->GetGameObject() == NULL || pObject == NULL ||
        pObject->GetArea() == NULL)
    {
        return FALSE;
    }

    if (pPlayer->GetGameObject()->AsSWSCreature() != NULL)
    {
        if (pPlayer->GetGameObject()->AsSWSCreature()->m_nInTransit)
        {
            return FALSE;
        }

        CPathfindInformation* pPathfind =
            pPlayer->GetGameObject()->AsSWSCreature()->GetPathfindInformation();
        Vector vDestination;
        OBJECT_ID oidDestinationArea;
        if (!pPathfind->m_bReversePoints)
        {
            vDestination = Vector(pPathfind->m_fNewPointEndX, pPathfind->m_fNewPointEndY,
                                  pPathfind->m_fNewPointEndZ);
            oidDestinationArea = pPathfind->m_oidNewPointEndArea;
        }
        else
        {
            vDestination = Vector(pPathfind->m_fNewPointStartX, pPathfind->m_fNewPointStartY,
                                  pPathfind->m_fNewPointStartZ);
            oidDestinationArea = pPathfind->m_oidNewPointStartArea;
        }

        Vector vDelta =
            Vector(fPositionX, fPositionY, fPositionZ) - vDestination;
        if (oidDestinationArea == oidArea && vDelta * vDelta < 0.01f)
        {
            pPathfind->m_nMovementRate = (unsigned char)nMovementRate;
            return TRUE;
        }
        pPathfind->ResetAtEndOfPath();
        if (nClientMoving == 1)
        {
            pPathfind->m_bUsePlotGridPath = TRUE;
        }
    }

    if (pObject->AsSWSCreature() != NULL)
    {
        Vector vWaypoint(fPositionX, fPositionY, fPositionZ);
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        Vector vDelta = pCreature->m_vPosition - vWaypoint;
        if (vDelta * vDelta < 2.25f && pCreature->m_nAIStateAction == 2)
        {
            OBJECT_ID oidAITarget = pCreature->m_oidAIStateActee;
            Vector vCross;
            Vector vToWaypoint;
            Vector vToTarget;
            CGameObject* pGameObject =
                g_pAppManager->GetServerExoApp()->GetGameObject(oidAITarget);
            if (pGameObject == NULL || pGameObject->AsSWSObject() == NULL)
            {
                return TRUE;
            }
            CSWSObject* pTarget = pGameObject->AsSWSObject();
            if (pTarget == NULL)
            {
                return TRUE;
            }
            pCreature->m_pcCombatRound->SetRoundPaused(TRUE, pCreature->GetId());
            pCreature->m_pcCombatRound->SetPauseTimer(500, FALSE);
            vToTarget = normalize(pTarget->m_vPosition - pCreature->m_vPosition);
            vToWaypoint = normalize(vWaypoint - pCreature->m_vPosition);
            vToWaypoint.m_fZ = vToTarget.m_fZ;
            float fDot = vToTarget * vToWaypoint;
            if (fDot >= 0.707f)
            {
                pCreature->DoCombatStep(2, 500, oidAITarget);
            }
            else if (fDot <= -0.707f)
            {
                pCreature->DoCombatStep(3, 500, oidAITarget);
            }
            else
            {
                vCross = cross(vToTarget, vToWaypoint);
                if (vCross.m_fZ >= 0.0f)
                {
                    pCreature->DoCombatStep(4, 500, oidAITarget);
                }
                else
                {
                    pCreature->DoCombatStep(5, 500, oidAITarget);
                }
            }
            return TRUE;
        }
    }

    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL && pCreature->m_bCommandable == TRUE)
    {
        unsigned short nGroupId = CSWSObject::ACTION_GROUP_NEW;
        pCreature->ComputeAIState();
        if (pCreature->m_nAIStateAction == 1)
        {
            nGroupId = CSWSObject::ACTION_GROUP_LAST;
        }
        pObject->AsSWSCreature()->SetCombatMode(0, TRUE);
        pObject->AsSWSCreature()->m_pcCombatRound->ClearAllSpecialAttacks();
        pObject->AsSWSCreature()->ActionManager(CSWSCreature::ACTION_MANAGER_REST);
        pObject->AsSWSCreature()->AddMoveToPointAction(
            nGroupId, Vector(fPositionX, fPositionY, fPositionZ), oidArea,
            oidTarget, bRun, 0.0f, 0.0f, bUsePath, nMovementRate, 0,
            nClientMoving, FALSE, FALSE, Vector(), 0, 0, FALSE);
    }
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWSMessage::HandlePlayerToServerGroupInputWalkToWaypoint(
    CSWSPlayer* pPlayer, CSWSCreature* pCreature, OBJECT_ID oidArea,
    float fPositionX, float fPositionY, float fPositionZ,
    unsigned char nMovementRate, BOOL bRun, BOOL bUsePath,
    OBJECT_ID oidTarget)
{
    float fRange = 2.0f;

    if (pCreature == NULL)
    {
        return TRUE;
    }

    CPathfindInformation* pPathfind = pCreature->GetPathfindInformation();
    Vector vDestination;
    OBJECT_ID oidDestinationArea;
    if (!pPathfind->m_bReversePoints)
    {
        vDestination = Vector(pPathfind->m_fNewPointEndX, pPathfind->m_fNewPointEndY,
                              pPathfind->m_fNewPointEndZ);
        oidDestinationArea = pPathfind->m_oidNewPointEndArea;
    }
    else
    {
        vDestination = Vector(pPathfind->m_fNewPointStartX, pPathfind->m_fNewPointStartY,
                              pPathfind->m_fNewPointStartZ);
        oidDestinationArea = pPathfind->m_oidNewPointStartArea;
    }

    Vector vDelta =
        Vector(fPositionX, fPositionY, fPositionZ) - vDestination;
    if (oidDestinationArea == oidArea && vDelta * vDelta < 0.01f)
    {
        pPathfind->m_nMovementRate = nMovementRate;
    }

    Vector vWaypoint(fPositionX, fPositionY, fPositionZ);
    Vector vOffset = pCreature->m_vPosition - vWaypoint;
    if (vOffset * vOffset < 2.25f && pCreature->m_nAIStateAction == 2)
    {
        OBJECT_ID oidAITarget = pCreature->m_oidAIStateActee;
        Vector vCross;
        Vector vToWaypoint;
        Vector vToTarget;
        CGameObject* pGameObject =
            g_pAppManager->GetServerExoApp()->GetGameObject(oidAITarget);
        if (pGameObject == NULL || pGameObject->AsSWSObject() == NULL)
        {
            return TRUE;
        }
        CSWSObject* pTarget = pGameObject->AsSWSObject();
        if (pTarget == NULL)
        {
            return TRUE;
        }
        pCreature->m_pcCombatRound->SetRoundPaused(TRUE, pCreature->GetId());
        pCreature->m_pcCombatRound->SetPauseTimer(500, FALSE);
        vToTarget = normalize(pTarget->m_vPosition - pCreature->m_vPosition);
        vToWaypoint = normalize(vWaypoint - pCreature->m_vPosition);
        vToWaypoint.m_fZ = vToTarget.m_fZ;
        float fDot = vToTarget * vToWaypoint;
        if (fDot >= 0.707f)
        {
            pCreature->DoCombatStep(2, 500, oidAITarget);
        }
        else if (fDot <= -0.707f)
        {
            pCreature->DoCombatStep(3, 500, oidAITarget);
        }
        else
        {
            vCross = cross(vToTarget, vToWaypoint);
            if (vCross.m_fZ >= 0.0f)
            {
                pCreature->DoCombatStep(4, 500, oidAITarget);
            }
            else
            {
                pCreature->DoCombatStep(5, 500, oidAITarget);
            }
        }
        return TRUE;
    }

    if (pCreature->m_bCommandable == TRUE)
    {
        pCreature->ClearAllActions(TRUE);
        pCreature->ActionManager(CSWSCreature::ACTION_MANAGER_REST);
        pCreature->AddMoveToPointAction(CSWSObject::ACTION_GROUP_NEW,
            Vector(fPositionX, fPositionY, fPositionZ), oidArea, oidTarget,
            bRun, fRange, 0.0f, bUsePath, nMovementRate, 0, FALSE, FALSE, FALSE,
            Vector(), 0, 0, FALSE);
        pCreature->GetPathfindInformation()->ResetAtEndOfPath();
        pCreature->AddAction(CSWSObject::ACTION_CHECK_MOVE_TO_POINT_RADIUS,
            CSWSObject::ACTION_GROUP_NEW,
            CSWSObject::ACTION_PARAM_FLOAT, &fPositionX,
            CSWSObject::ACTION_PARAM_FLOAT, &fPositionY,
            CSWSObject::ACTION_PARAM_FLOAT, &fPositionZ,
            CSWSObject::ACTION_PARAM_OBJECT, &oidArea,
            CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
            CSWSObject::ACTION_PARAM_INTEGER, &bRun,
            CSWSObject::ACTION_PARAM_FLOAT, &fRange,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    }
    return TRUE;
}
// PC 0x005A5000 GOG 0x005A5070 Xbox 0x00288300
BOOL CSWSMessage::HandlePlayerToServerGoldMessage(CSWSPlayer* pPlayer,
                                                  unsigned char nMinor)
{
    Vector vPosition;
    CSWSObject* pObject;
    CSWSCreature* pCreature;

    pObject = pPlayer->GetGameObject();
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
    }
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case MESSAGE_GOLD_GIVE:
    {
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        int nAmount = ReadINT(32);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        if (oidTarget == OBJECT_INVALID)
        {
            vPosition.m_fX = ReadFLOAT(1.0f, 32);
            vPosition.m_fY = ReadFLOAT(1.0f, 32);
            vPosition.m_fZ = ReadFLOAT(1.0f, 32);
        }
        if (MessageReadOverflow(1) || MessageReadOverflow(1))
        {
            return FALSE;
        }
        pCreature->TransferGold(oidTarget, vPosition, nAmount);
        break;
    }
    }
    return FALSE;
}
// PC 0x005A5100 GOG 0x005A5170 Xbox 0x00288400
BOOL CSWSMessage::HandlePlayerToServerInventoryMessage(CSWSPlayer* pPlayer,
                                                       unsigned char nMinor)
{
    CGameObject* pGameObject = NULL;
    CSWSCreature* pCreature;
    if (MessageReadOverflow(1))
        return FALSE;
    switch (nMinor)
    {
    case INVENTORY_EQUIP:
    {
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        unsigned long nSlot = ReadDWORD(32);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        int nOverrideCharacter = g_pAppManager->GetClientExoApp()->GetInGameGui()
                                     ->GetTopMenuOverrideCharacter();
        if (nOverrideCharacter == -1)
        {
            pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        }
        else
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            pCreature = (CSWSCreature*)pServerExoApp->GetGameObject(
                pServerExoApp->GetPartyTable()->GetNPCObject(nOverrideCharacter, FALSE, TRUE));
            if (pCreature == NULL)
                break;
        }
        unsigned long nEquipSlot = nSlot;
        if (nSlot == INVENTORY_SLOT_LEFTHAND2)
            nSlot = INVENTORY_SLOT_LEFTHAND2 | INVENTORY_SLOT_LEFTHAND;
        else if (nSlot == INVENTORY_SLOT_RIGHTHAND2)
            nSlot = INVENTORY_SLOT_RIGHTHAND2 | INVENTORY_SLOT_RIGHTHAND;
        if (pCreature != NULL &&
            g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidItem, &pGameObject) == CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSItem() != NULL)
        {
            if (nSlot & g_pRules->m_pBaseItemArray->GetBaseItem(
                    pGameObject->AsSWSItem()->GetBaseItemType())->m_nEquipableSlots)
            {
                pCreature->ClearAllActions(TRUE);
                pCreature->m_pcCombatRound->RemoveAllActions();
                pCreature->AddEquipItemActions(pGameObject->AsSWSItem(),
                                               nEquipSlot, TRUE, TRUE, 0, 1, FALSE);
                OBJECT_ID oidAttack = pCreature->m_pcCombatRound->m_oidRoundTarget;
                if (oidAttack != OBJECT_INVALID)
                    pCreature->AddAttackActions(oidAttack, 0, 0, FALSE, FALSE, FALSE, TRUE,
                                                1, 10009, 1500, 1, FALSE, 0, 4, 0);
                return TRUE;
            }
        }
        CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
        pMessage->SendServerToPlayerInventory_EquipCancel(
            pPlayer->GetPlayerId(), oidItem, nEquipSlot);
        return FALSE;
    }
    case MESSAGE_INVENTORY_EQUIP_PAIR:
    {
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        BOOL bHasOtherItem = ReadBOOL();
        if (MessageReadOverflow(1))
            return FALSE;
        OBJECT_ID oidOtherItem = bHasOtherItem ? ReadOBJECTIDServer() :
            CGameObjectArray::INVALIDOBJID;
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        CSWInventory* pInventory = pCreature->m_pInventory;
        if (pInventory == NULL)
            return FALSE;
        CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
        CSWSItem* pOtherItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidOtherItem);
        BOOL bItemEquipped = FALSE;
        BOOL bOtherItemEquipped = FALSE;
        if (pItem != NULL && pInventory->GetItemInInventory(pItem))
        {
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
            if (pBaseItem != NULL)
            {
                for (int i = 0; i < CSWInventory::EQUIPMENT_SLOT_COUNT; i++)
                {
                    if (((1 << i) & pBaseItem->m_nEquipableSlots) &&
                        pInventory->GetSlotFromItem(pItem) == (1 << i) &&
                        (oidOtherItem == CGameObjectArray::INVALIDOBJID ||
                         pInventory->GetSlotFromItem(pItem) == INVENTORY_SLOT_RIGHTHAND))
                        bItemEquipped = TRUE;
                }
            }
        }
        if (oidOtherItem == CGameObjectArray::INVALIDOBJID)
            bOtherItemEquipped = TRUE;
        else if (pInventory->GetItemInInventory(pOtherItem))
        {
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pOtherItem->GetBaseItemType());
            if (pBaseItem != NULL)
            {
                for (int i = 0; i < CSWInventory::EQUIPMENT_SLOT_COUNT; i++)
                {
                    if (((1 << i) & pBaseItem->m_nEquipableSlots) &&
                        pInventory->GetSlotFromItem(pOtherItem) == (1 << i))
                        bOtherItemEquipped = TRUE;
                }
            }
        }
        if (pItem == NULL)
            return FALSE;
        if (!pCreature->GetItemRepository(TRUE)->GetItemInRepository(pItem, TRUE) &&
            !pInventory->GetItemInInventory(pItem))
            return FALSE;
        if (bItemEquipped && bOtherItemEquipped)
        {
            pCreature->AddUnequipActions(pItem, CGameObjectArray::INVALIDOBJID, TRUE, FALSE, 0);
            if (pOtherItem != NULL)
                pCreature->AddUnequipActions(pOtherItem, CGameObjectArray::INVALIDOBJID, TRUE, FALSE, 0);
            return TRUE;
        }
        if (pOtherItem != NULL &&
            (pCreature->GetItemRepository(TRUE)->GetItemInRepository(pOtherItem, TRUE) ||
             pInventory->GetItemInInventory(pOtherItem)))
        {
            if (g_pRules->m_pBaseItemArray->GetBaseItem(pOtherItem->GetBaseItemType())->m_nWeaponType)
                pCreature->AddEquipItemActions(pOtherItem, INVENTORY_SLOT_LEFTHAND, TRUE, FALSE, 0, 1, FALSE);
            else
            {
                CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pOtherItem->GetBaseItemType());
                if (pBaseItem == NULL)
                    return FALSE;
                for (int i = 0; i < CSWInventory::TOTAL_SLOT_COUNT; i++)
                {
                    if ((1 << i) & pBaseItem->m_nEquipableSlots)
                    {
                        pCreature->AddEquipItemActions(pOtherItem, 1 << i, TRUE, FALSE, 0, 1, FALSE);
                        break;
                    }
                }
            }
        }
        if (pCreature->GetItemRepository(TRUE)->GetItemInRepository(pItem, TRUE) ||
            pInventory->GetItemInInventory(pItem))
        {
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
            if (pBaseItem == NULL)
                return FALSE;
            if (g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nWeaponType &&
                (pBaseItem->m_nEquipableSlots & INVENTORY_SLOT_RIGHTHAND))
                pCreature->AddEquipItemActions(pItem, INVENTORY_SLOT_RIGHTHAND, TRUE, FALSE, 0, 1, FALSE);
            else
            {
                for (int i = 0; i < CSWInventory::TOTAL_SLOT_COUNT; i++)
                {
                    if ((1 << i) & pBaseItem->m_nEquipableSlots)
                    {
                        pCreature->AddEquipItemActions(pItem, 1 << i, TRUE, FALSE, 0, 1, FALSE);
                        break;
                    }
                }
            }
        }
        if (pOtherItem != NULL)
        {
            CSWSItem* pRightHand = pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
            CSWSItem* pLeftHand = pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
            if (pRightHand != NULL && pRightHand->GetId() != pItem->GetId())
                pCreature->AddUnequipActions(pRightHand, CGameObjectArray::INVALIDOBJID, TRUE, FALSE, 0);
            if (pLeftHand != NULL && pLeftHand->GetId() != pOtherItem->GetId())
                pCreature->AddUnequipActions(pLeftHand, CGameObjectArray::INVALIDOBJID, TRUE, FALSE, 0);
        }
        return TRUE;
    }
    case INVENTORY_PICKUP:
    {
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        OBJECT_ID oidRepository = ReadOBJECTIDServer();
        unsigned char nPanel = ReadBYTE(8);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pCreature != NULL)
        {
            pCreature->ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
            pCreature->AddPickUpItemActions(oidItem, oidRepository, nPanel);
            return TRUE;
        }
        CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        pMessage->SendServerToPlayerInventory_PickupCancel(
            pPlayer->GetPlayerId(), oidItem);
        return FALSE;
    }
    case INVENTORY_UNEQUIP:
    {
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        OBJECT_ID oidRepository = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        int nOverrideCharacter = g_pAppManager->GetClientExoApp()->GetInGameGui()
                                     ->GetTopMenuOverrideCharacter();
        if (nOverrideCharacter == -1)
        {
            pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        }
        else
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            pCreature = (CSWSCreature*)pServerExoApp->GetGameObject(
                pServerExoApp->GetPartyTable()->GetNPCObject(nOverrideCharacter, FALSE, TRUE));
            if (pCreature == NULL)
                break;
        }
        if (pCreature != NULL &&
            g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidItem, &pGameObject) == CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSItem() != NULL)
        {
            pCreature->ClearAllActions(TRUE);
            pCreature->m_pcCombatRound->RemoveAllActions();
            pCreature->AddUnequipActions(pGameObject->AsSWSItem(), oidRepository, TRUE, TRUE, 0);
            OBJECT_ID oidAttack = pCreature->m_pcCombatRound->m_oidRoundTarget;
            if (oidAttack != OBJECT_INVALID)
                pCreature->AddAttackActions(oidAttack, 0, 0, FALSE, FALSE, FALSE, TRUE,
                                            1, 10009, 1500, 1, FALSE, 0, 4, 0);
            return TRUE;
        }
        CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        pMessage->SendServerToPlayerInventory_UnequipCancel(
            pPlayer->GetPlayerId(), oidItem);
        return FALSE;
    }
    case INVENTORY_DROP:
    {
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        float fX = ReadFLOAT(1.0f, 32);
        float fY = ReadFLOAT(1.0f, 32);
        float fZ = ReadFLOAT(1.0f, 32);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        fZ += 0.1f;
        Vector vPosition(fX, fY, fZ);
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pCreature != NULL)
        {
            pCreature->ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
            pCreature->AddDropItemActions(oidItem, vPosition, FALSE);
            return TRUE;
        }
        CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        pMessage->SendServerToPlayerInventory_DropCancel(
            pPlayer->GetPlayerId(), oidItem);
        return FALSE;
    }
    case MESSAGE_INVENTORY_ITEM_USE:
    {
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        CExoString sScript("itemuse");
        g_pVirtualMachine->RunScript(&sScript, oidItem, 1);
        return FALSE;
    }
    case MESSAGE_INVENTORY_LEARN_SCROLL:
    {
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pCreature == NULL)
            return FALSE;
        pCreature->LearnScroll(oidItem);
        pMessage->SendServerToPlayerInventory_LearnScroll(
            pPlayer->GetPlayerId(), oidItem, INVENTORY_LEARN_SCROLL);
        return TRUE;
    }
    }
    return FALSE;
}
// PC 0x005A5AC0 GOG 0x005A5B30 Xbox 0x00288DC0
BOOL CSWSMessage::HandlePlayerToServerLoginMessage(CSWSPlayer* pPlayer,
                                                   unsigned char nMinor)
{
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    EXOXBOXASSERT(pModule);

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nMinor == LOGIN_SERVER_CHARACTER || nMinor == LOGIN_MODULE_CHARACTER || nMinor == LOGIN_SERVER_PLAYER_CHARACTER)
    {
        CResRef resCharacter = ReadCResRef(16);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }
        g_pAppManager->GetServerExoApp()->LoadCharacterStart(
            nMinor, pPlayer, resCharacter, NULL, 0);
        return TRUE;
    }
    else if (nMinor == LOGIN_DEFAULT_MODULE_CHARACTER)
    {
        if (MessageReadUnderflow(1) || MessageReadOverflow(1))
        {
            return FALSE;
        }
        if (pPlayer->m_nPlayerIndex != -1)
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            pServerExoApp->LoadCharacterStart(LOGIN_DEFAULT_MODULE_CHARACTER, pPlayer, "", NULL, 0);
        }
        else
        {
            SendServerToPlayerLogin_NeedCharacter(pPlayer->GetPlayerId());
        }
        return TRUE;
    }
    else if (nMinor == LOGIN_LOCAL_CHARACTER || nMinor == LOGIN_LOCAL_CHARACTER_DATA)
    {
        unsigned long nSize = ReadDWORD(32);
        void* pData = ReadVOIDPtr(nSize);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        pServerExoApp->LoadCharacterStart(nMinor, pPlayer, "", pData, nSize);
        return TRUE;
    }
    else if (nMinor == MESSAGE_LOGIN_FINISH)
    {
        BOOL bSuccess = ReadBOOL();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }
        g_pAppManager->GetServerExoApp()->LoadCharacterFinish(pPlayer, bSuccess);
        return TRUE;
    }
    return FALSE;
}
// PC 0x005A5CD0 GOG 0x005A5D40 Xbox 0x00288FE0
BOOL CSWSMessage::HandlePlayerToServerCharListMessage(CSWSPlayer* pPlayer,
                                                      unsigned char nMinor)
{
    CResRef resFile;
    unsigned char nResponse;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case MESSAGE_CHARLIST_REQUEST:
    {
        if (MessageReadUnderflow(1))
        {
            return FALSE;
        }
        if (!(g_pAppManager->GetServerExoApp()->GetServerMode() == CServerExoAppInternal::SERVER_MODE_LOADING ||
              g_pAppManager->GetServerExoApp()->GetServerMode() == 2))
        {
            g_pAppManager->GetServerExoApp()->AddCharListRequest(
                pPlayer->GetPlayerId());
            return TRUE;
        }
        return SendServerToPlayerCharList(pPlayer);
    }
    case MESSAGE_CHARLIST_UPDATE_CHAR:
    {
        nResponse = ReadBYTE(8);
        resFile = ReadCResRef(16);
        if (!MessageReadUnderflow(1))
        {
            return SendServerToPlayerUpdateCharResponse(pPlayer, nResponse,
                                                        resFile);
        }
        return FALSE;
    }
    }
    return FALSE;
}
// PC 0x005A5DE0 GOG 0x005A5E50 Xbox 0x002890F0
BOOL CSWSMessage::HandlePlayerToServerModuleMessage(CSWSPlayer* pPlayer, unsigned char nMinor)
{
    CExoString sName;
    CExoString sModule;
#ifndef _XBOX
    CExoString sSaveGameName;
#endif
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    BOOL bResult = TRUE;
    if (nMinor == MODULE_LOADED)
    {
        if (pPlayer->m_nAreaLoadState == CSWSPlayer::AREA_LOAD_PENDING &&
            g_pAppManager->GetServerExoApp()->GetServerMode() == CServerExoAppInternal::SERVER_MODE_RUNNING)
        {
            pPlayer->m_bModuleInfoSucceeded = TRUE;
            g_pAppManager->GetServerExoApp()->InitiateModuleForPlayer(pPlayer);
            bResult = SendServerToPlayerPlayerList_Add(
                          CNetLayer::PLAYERID_ALL_PLAYERS, pPlayer) & 1;
            bResult &= SendServerToPlayerPlayerList_All(pPlayer);
        }
        return bResult;
    }
    if (nMinor == MODULE_SAVE_GAME)
    {
        unsigned long nSlot = ReadDWORD(32);
        sName = ReadCExoString(32);
#ifndef _XBOX
        sSaveGameName = ReadCExoString(32); g_pAppManager->GetServerExoApp()->SetSaveGameName(sSaveGameName);
#endif
        if (!MessageReadUnderflow(1) && pPlayer->GetIsAllowedToSave())
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            return pServerExoApp->SaveGame(nSlot, sName, pPlayer, FALSE);
        }
        return FALSE;
    }
    else if (nMinor == MODULE_LOAD_GAME)
    {
        unsigned long nSlot = ReadDWORD(32);
        sName = ReadCExoString(32);
        sModule = ReadCExoString(32);
        if (!MessageReadUnderflow(1) &&
            pPlayer->GetIsAllowedToSave() &&
            g_pAppManager->GetServerExoApp()->GetLoadingModule() != TRUE)
        {
            g_pAppManager->GetServerExoApp()->SetLoadingModule(TRUE);
            SendServerToPlayerModule_Loading(pPlayer);
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            return pServerExoApp->LoadGame(nSlot, sName, sModule, pPlayer);
        }
    }
    else if (nMinor == MODULE_RUN && !MessageReadUnderflow(1))
    {
        g_pAppManager->GetServerExoApp()->RunModule();
        return TRUE;
    }
    return FALSE;
}
// PC 0x005A6160 GOG 0x005A61D0 Xbox 0x00289370
BOOL CSWSMessage::HandlePlayerToServerAreaMessage(CSWSPlayer* pPlayer,
                                                  unsigned char nMinor)
{
    int bSuccess;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    bSuccess = TRUE;
    if (nMinor == MESSAGE_AREA_LOADED)
    {
        if (pPlayer->m_nAreaLoadState == CSWSPlayer::AREA_LOAD_PENDING)
        {
            pPlayer->m_nAreaLoadState = CSWSPlayer::AREA_LOAD_COMPLETE;
        }
        if (g_pAppManager->GetServerExoApp()->GetServerMode() == 2)
        {
            g_pAppManager->GetServerExoApp()->MovePlayerToArea(pPlayer);
            bSuccess = SendServerToPlayerPlayerList_Add(
                           CNetLayer::PLAYERID_ALL_PLAYERS, pPlayer) &
                       1;
            bSuccess &= SendServerToPlayerPlayerList_All(pPlayer);
            if (g_pAppManager->GetServerExoApp()->GetPauseState(1) == TRUE)
            {
                SendServerToPlayerModule_SetPauseState(1, TRUE);
            }
            if (g_pAppManager->GetServerExoApp()->GetPauseState(2) == TRUE)
            {
                SendServerToPlayerModule_SetPauseState(2, TRUE);
            }
        }
        return bSuccess;
    }
    return FALSE;
}
// PC 0x005A6220 GOG 0x005A6290 Xbox 0x00289430
BOOL CSWSMessage::HandlePlayerToServerServerStatusMessage(CSWSPlayer* pPlayer,
                                                          unsigned char nMinor)
{
    if (!(MessageReadOverflow(1) || nMinor != MESSAGE_SERVER_STATUS_STATUS))
    {
        unsigned long nPlayerId = pPlayer->GetPlayerId();
        return SendServerToPlayerServerStatus_Status(nPlayerId);
    }
    return FALSE;
}
// PC 0x005A6250 GOG 0x005A62C0 Xbox 0x00289460
BOOL CSWSMessage::HandlePlayerToServerMapPinSetMapPinAt(CSWSPlayer* pPlayer)
{
    Vector vPosition;
    CExoString sNote;
    CExoString sVariable;
    CSWSObject* pGameObject;
    CSWSObject* pCreature;
    CSWSScriptVarTable* pVariables;
    int nMapPin;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    vPosition.m_fX = ReadFLOAT(1.0f, 32);
    vPosition.m_fY = ReadFLOAT(1.0f, 32);
    vPosition.m_fZ = ReadFLOAT(1.0f, 32);
    sNote = ReadCExoString(32);
    if (MessageReadUnderflow(1))
    {
        return FALSE;
    }
    pGameObject = pPlayer->GetGameObject();
    if (pGameObject == NULL)
    {
        return FALSE;
    }
    pCreature = pGameObject->AsSWSCreature();
    if (pCreature == NULL)
    {
        return FALSE;
    }
    pVariables = &pCreature->m_ScriptVars;
    if (pVariables == NULL)
    {
        return FALSE;
    }
    CExoString sCount("NW_TOTAL_MAP_PINS");
    nMapPin = pVariables->GetInt(sCount) + 1;
    pVariables->SetInt(sCount, nMapPin, FALSE);
    sVariable.Format("NW_MAP_PIN_NTRY_%i", nMapPin);
    pVariables->SetString(sVariable, sNote);
    sVariable.Format("NW_MAP_PIN_XPOS_%i", nMapPin);
    pVariables->SetFloat(sVariable, vPosition.m_fX);
    sVariable.Format("NW_MAP_PIN_YPOS_%i", nMapPin);
    pVariables->SetFloat(sVariable, vPosition.m_fY);
    sVariable.Format("NW_MAP_PIN_ZPOS_%i", nMapPin);
    pVariables->SetFloat(sVariable, vPosition.m_fZ);
    sVariable.Format("NW_MAP_PIN_AREA_%i", nMapPin);
    pVariables->SetObject(sVariable, pCreature->GetArea()->GetId());
    SendServerToPlayerMapPinAdded(pPlayer, vPosition, sNote, nMapPin);
    return TRUE;
}
// PC 0x005A64F0 GOG 0x005A6560 Xbox 0x00289690
BOOL CSWSMessage::HandlePlayerToServerMapPinDestroyMapPin(CSWSPlayer* pPlayer)
{
    CExoString sVariable;
    unsigned long nMapPin;
    CSWSObject* pGameObject;
    CSWSObject* pCreature;
    CSWSScriptVarTable* pVariables;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    nMapPin = ReadINT(32);
    if (MessageReadUnderflow(1))
    {
        return FALSE;
    }
    pGameObject = pPlayer->GetGameObject();
    if (pGameObject == NULL)
    {
        return FALSE;
    }
    pCreature = pGameObject->AsSWSCreature();
    if (pCreature == NULL)
    {
        return FALSE;
    }
    pVariables = &pCreature->m_ScriptVars;
    if (pVariables == NULL)
    {
        return FALSE;
    }
    sVariable.Format("NW_MAP_PIN_NTRY_%i", nMapPin);
    pVariables->DestroyString(sVariable);
    sVariable.Format("NW_MAP_PIN_XPOS_%i", nMapPin);
    pVariables->DestroyFloat(sVariable);
    sVariable.Format("NW_MAP_PIN_YPOS_%i", nMapPin);
    pVariables->DestroyFloat(sVariable);
    sVariable.Format("NW_MAP_PIN_ZPOS_%i", nMapPin);
    pVariables->DestroyFloat(sVariable);
    sVariable.Format("NW_MAP_PIN_AREA_%i", nMapPin);
    pVariables->DestroyObject(sVariable);
    return TRUE;
}
// PC 0x005A6A30 GOG 0x005A6AA0 Xbox 0x00289B10
BOOL CSWSMessage::HandlePlayerToServerInputAbortDriveControl(CSWSPlayer* pPlayer)
{
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (MessageReadUnderflow(1))
    {
        return FALSE;
    }
    CSWSObject* pObject = pPlayer->GetGameObject();
    if (pObject != NULL)
    {
        CSWSObject* pCreature = pObject->AsSWSCreature();
        if (pCreature != NULL && pCreature->m_bCommandable == TRUE)
        {
            CExoLinkedList<CSWSObjectActionNode>* pActionList =
                &pCreature->m_lQueuedActions;
            if (pActionList != NULL)
            {
                CSWSObjectActionNode* pAction = pActionList->GetHead();
                if (pAction != NULL && pAction->m_nActionId == 51)
                {
                    pAction->m_pParameter[5] = NULL;
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x005A6AA0 GOG 0x005A6B10 Xbox 0x00289B80
BOOL CSWSMessage::HandlePlayerToServerInputMessage(CSWSPlayer* pPlayer,
                                                   unsigned char nMinor)
{
    CSWSCreature* pCreature = NULL;
    CSWSCreatureStats* pStats = NULL;
    CSWSObject* pObject = pPlayer->GetGameObject();
    if (pObject != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pCreature != NULL)
        {
            pStats = pCreature->m_pStats;
            if (pCreature->m_nInTransit)
                pCreature = NULL;
        }
    }
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case MESSAGE_INPUT_WALK_TO_WAYPOINT:
        return HandlePlayerToServerInputWalkToWaypoint(pPlayer);
    case MESSAGE_INPUT_DRIVE_CONTROL:
        return HandlePlayerToServerInputDriveControl(pPlayer);
    case MESSAGE_INPUT_ABORT_DRIVE_CONTROL:
        return HandlePlayerToServerInputAbortDriveControl(pPlayer);
    case MESSAGE_INPUT_CANCEL_GUI_TIMING_EVENT:
        return HandlePlayerToServerInputCancelGuiTimingEvent(pPlayer);
    case MESSAGE_INPUT_ATTACK:
    {
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        unsigned short nAction = ReadWORD(16);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) || !pCreature)
            return FALSE;
        pCreature->AddAttackActions(oidTarget, nAction, 1, FALSE, FALSE, FALSE, FALSE,
                                    1, 10009, 1500, 1, FALSE, 0, 4, 0);
        if (pCreature->m_bInParty)
        {
            CGameObject* pTarget =
                g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
            BOOL bTargetCreature = FALSE;
            if (pTarget != NULL && pTarget->AsSWSCreature() != NULL)
                bTargetCreature = TRUE;
            int nMembers = g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters();
            if (!g_pAppManager->GetServerExoApp()->GetPartyTable()->m_bSoloMode &&
                bTargetCreature)
            {
                for (int nMember = 1; nMember < nMembers; nMember++)
                {
                    CSWSCreature* pMember = g_pAppManager->GetClientExoApp()
                        ->GetSWParty()->GetCharacter(nMember)->GetServerCreature();
                    if (pMember->m_oidAttemptedAttackTarget == OBJECT_INVALID)
                    {
                        pMember->AddAttackActions(oidTarget, 0, 0, FALSE, TRUE, TRUE, TRUE,
                                                  1, 10009, 1500, 1, FALSE, 0, 4, 0);
                        pMember->m_oidAttemptedMoveToTarget = oidTarget;
                    }
                }
            }
        }
        if (pCreature->m_oidAttemptedAttackTarget != oidTarget)
            pCreature->m_oidAttemptedMoveToTarget = oidTarget;
        return TRUE;
    }
    case 6:
    {
        unsigned short nFeat = ReadWORD(16);
        unsigned short nAction = ReadWORD(16);
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) ||
            !pCreature || !pCreature->GetArea())
            return FALSE;
        pCreature->UseFeat(nFeat, nAction, oidTarget, pCreature->GetArea()->GetId());
        return TRUE;
    }
    case MESSAGE_INPUT_USE_SKILL:
    {
        unsigned char nSkill = ReadBYTE(8);
        unsigned char nSubSkill = ReadBYTE(8);
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        Vector vTarget;
        vTarget.m_fX = ReadFLOAT(1.0f, 32);
        vTarget.m_fY = ReadFLOAT(1.0f, 32);
        vTarget.m_fZ = ReadFLOAT(1.0f, 32);
        if (!MessageReadOverflow(1) && !MessageReadUnderflow(1) && pCreature)
            pCreature->UseSkill(nSkill, nSubSkill, oidTarget, vTarget,
                pCreature->GetArea()->GetId(), OBJECT_INVALID, 0);
        return FALSE;
    }
    case MESSAGE_INPUT_USE_ITEM:
    {
        Vector vTarget;
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        unsigned char nProperty = ReadBYTE(8);
        unsigned char nOption = ReadBOOL() ? ReadBYTE(8) : 0;
        OBJECT_ID oidTarget = ReadBOOL() == TRUE ? ReadOBJECTIDServer() :
            CGameObjectArray::INVALIDOBJID;
        if (ReadBOOL() == TRUE)
        {
            vTarget.m_fX = ReadFLOAT(1.0f, 32);
            vTarget.m_fY = ReadFLOAT(1.0f, 32);
            vTarget.m_fZ = ReadFLOAT(1.0f, 32);
        }
        if (!MessageReadOverflow(1) && !MessageReadUnderflow(1) && pCreature)
        {
            OBJECT_ID oidArea = pCreature->GetArea()->GetId();
            if (!pCreature->m_bCombatState)
                pCreature->ActionManager(ACTION_MANAGER_SPELL);
            if (!pCreature->UseItem(oidItem, nProperty, nOption, oidTarget,
                                    vTarget, oidArea, TRUE))
                pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_ITEM_NO_USES, NULL);
        }
        return FALSE;
    }
    case 36:
    {
        OBJECT_ID oidCreature = ReadOBJECTIDServer();
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        OBJECT_ID oidPlaceable = ReadOBJECTIDServer();
        int nCount = ReadINT(32);
        if (!MessageReadOverflow(1) && !MessageReadUnderflow(1))
        {
            CSWSCreature* pGiver = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreature);
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
            CSWSPlaceable* pPlaceable = g_pAppManager->GetServerExoApp()->GetPlaceableByGameObjectID(oidPlaceable);
            if (pGiver && pItem && pPlaceable)
                pGiver->AddGiveItemActions(oidItem, oidPlaceable, nCount, FALSE);
        }
        return FALSE;
    }
    case 10:
    {
        unsigned char nMode = ReadBYTE(8);
        if (!MessageReadOverflow(1))
        {
            OBJECT_ID oidTarget;
            if (nMode == CSWSCreature::MODE_COUNTERSPELL)
                oidTarget = ReadOBJECTIDServer();
            if (!MessageReadOverflow(1) && !MessageReadUnderflow(1) &&
                pCreature && pCreature->m_bCommandable)
            {
                if (nMode == CSWSCreature::MODE_COUNTERSPELL)
                    pCreature->AddCounterSpellActions(oidTarget);
                pCreature->ToggleMode(nMode);
            }
        }
        return FALSE;
    }
    case MESSAGE_INPUT_EXAMINE:
    {
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) || !pCreature)
            return FALSE;
        CGameObject* pTarget;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidTarget, &pTarget) == CGameObjectArray::SUCCESS)
        {
            switch (pTarget->m_nObjectType)
            {
            case SW_OBJECT_TYPE_CREATURE:
                return SendServerToPlayerExamineGui_CreatureData(pPlayer, oidTarget);
            case SW_OBJECT_TYPE_ITEM:
                pCreature->UseLoreOnItem(oidTarget);
                return SendServerToPlayerExamineGui_ItemData(pPlayer, oidTarget);
            case SW_OBJECT_TYPE_PLACEABLE:
                return SendServerToPlayerExamineGui_PlaceableData(pPlayer, oidTarget);
            case SW_OBJECT_TYPE_TRIGGER:
            {
                pCreature->UseSkill(CSWRules::SKILL_DEMOLITIONS, CSWSkill::SUBSKILL_EXAMINETRAP, oidTarget, Vector(),
                    pCreature->GetArea()->GetId(), OBJECT_INVALID, 0);
                return TRUE;
            }
            case SW_OBJECT_TYPE_DOOR:
                return SendServerToPlayerExamineGui_DoorData(pPlayer, oidTarget);
            default:
            {
                CExoString sMessage("Feature not implemented: Examine unhandled for this object type.");
                SendServerToPlayerChatMessage(CHAT_SERVER_TELL, OBJECT_INVALID,
                                              sMessage, pPlayer->GetPlayerId(), "");
                break;
            }
            }
        }
        return TRUE;
    }
    case MESSAGE_INPUT_USE_OBJECT:
    {
        OBJECT_ID oidObject = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) || !pCreature)
        {
            return FALSE;
        }
        if (pCreature != NULL)
        {
            pCreature->ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
            pCreature->AddUseObjectAction(oidObject);
            return TRUE;
        }
        return FALSE;
    }
    case MESSAGE_INPUT_CHANGE_DOOR_STATE:
    {
        OBJECT_ID oidDoor = ReadOBJECTIDServer();
        unsigned short nAction = ReadWORD(16);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) || !pCreature)
        {
            return FALSE;
        }
        if (pCreature != NULL)
        {
            pCreature->ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
            if (nAction == 10021)
            {
                pCreature->AddOpenDoorAction(oidDoor, FALSE);
            }
            else
            {
                pCreature->AddCloseDoorAction(oidDoor, FALSE);
            }
            return TRUE;
        }
        return FALSE;
    }
    case MESSAGE_INPUT_UNLOCK_OBJECT:
    {
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        OBJECT_ID oidKey = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) ||
            !pCreature || !pCreature->m_bCommandable)
            return FALSE;
        pCreature->ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
        CGameObject* pTarget;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidTarget, &pTarget) == CGameObjectArray::SUCCESS)
        {
            if (pTarget->AsSWSDoor() && pTarget->AsSWSDoor()->m_bLocked)
                pCreature->AddUnlockObjectAction(oidTarget, oidKey, 0);
            if (pTarget->AsSWSPlaceable() && pTarget->AsSWSPlaceable()->m_bLocked)
                pCreature->AddUnlockObjectAction(oidTarget, oidKey, 0);
        }
        return TRUE;
    }
    case MESSAGE_INPUT_LOCK_OBJECT:
    {
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) || !pCreature)
            return FALSE;
        pCreature->ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
        CGameObject* pTarget;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidTarget, &pTarget) == CGameObjectArray::SUCCESS)
        {
            if (pTarget->AsSWSDoor() && !pTarget->AsSWSDoor()->m_bLocked)
                pCreature->AddLockObjectAction(oidTarget);
            if (pTarget->AsSWSPlaceable() && !pTarget->AsSWSPlaceable()->m_bLocked)
                pCreature->AddLockObjectAction(oidTarget);
        }
        return TRUE;
    }
    case 4:
    {
        unsigned short nAnimationId = ReadWORD(16);
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        float fX = ReadFLOAT(1.0f, 32);
        float fY = ReadFLOAT(1.0f, 32);
        float fZ = ReadFLOAT(1.0f, 32);
        float fSpeed = 1.0f;
        float fDuration = 0.0f;
        int nAnimation = nAnimationId;
        BOOL bLooping = TRUE;
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) ||
            !pCreature || !pCreature->m_bCommandable)
            return FALSE;
        if (pCreature->m_nActivity & CSWSCreature::ACTIVITY_REST)
            pCreature->ClearAllActions(TRUE);
        if (pCreature->GetId() == oidTarget)
        {
            pCreature->AddActionToFront(CSWSObject::ACTION_PLAY_ANIMATION,
                CSWSObject::ACTION_GROUP_NEW,
                CSWSObject::ACTION_PARAM_INTEGER, &nAnimation, CSWSObject::ACTION_PARAM_FLOAT, &fSpeed, CSWSObject::ACTION_PARAM_FLOAT, &fDuration, CSWSObject::ACTION_PARAM_INTEGER, &bLooping,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
        else
        {
            if (oidTarget != OBJECT_INVALID)
                pCreature->AddAction(CSWSObject::ACTION_CHANGE_FACING_OBJECT,
                    CSWSObject::ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_OBJECT, &oidTarget,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL);
            else
                pCreature->AddAction(CSWSObject::ACTION_CHANGE_FACING_POINT,
                    CSWSObject::ACTION_GROUP_NEW,
                    CSWSObject::ACTION_PARAM_FLOAT, &fX, CSWSObject::ACTION_PARAM_FLOAT, &fY, CSWSObject::ACTION_PARAM_FLOAT, &fZ,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            pCreature->AddAction(CSWSObject::ACTION_PLAY_ANIMATION,
                CSWSObject::ACTION_GROUP_LAST,
                CSWSObject::ACTION_PARAM_INTEGER, &nAnimation, CSWSObject::ACTION_PARAM_FLOAT, &fSpeed, CSWSObject::ACTION_PARAM_FLOAT, &fDuration, CSWSObject::ACTION_PARAM_INTEGER, &bLooping,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
        return TRUE;
    }
    case MESSAGE_INPUT_DIALOG:
    {
        if (!pCreature)
            return FALSE;
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        OBJECT_ID oidOther = OBJECT_INVALID;
        pCreature->ActionManager(CSWSCreature::ACTION_MANAGER_REST);
        CExoString sDialog("");
        BOOL bPrivateConversation = FALSE;
        BOOL bPrivate = TRUE;
        BOOL bPlayHello = FALSE;
        if (!pCreature->m_nAILevel)
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->SetAILevel(pObject, 1);
        pObject->AddAction(CSWSObject::ACTION_START_CONVERSATION,
            CSWSObject::ACTION_GROUP_NEW,
            CSWSObject::ACTION_PARAM_OBJECT, &oidTarget, CSWSObject::ACTION_PARAM_STRING, &sDialog, CSWSObject::ACTION_PARAM_INTEGER, &bPrivateConversation, CSWSObject::ACTION_PARAM_INTEGER, &bPrivate,
            CSWSObject::ACTION_PARAM_INTEGER, &bPlayHello, CSWSObject::ACTION_PARAM_OBJECT, &oidOther,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        return TRUE;
    }
    case MESSAGE_INPUT_REST:
        if (pCreature && pCreature->m_bCommandable)
        {
            if (!pCreature->GetActivity(CSWSCreature::ACTIVITY_REST))
                pCreature->Rest(FALSE);
        }
        else
            pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_REST_CANT_UNDER_THIS_EFFECT, NULL);
        return FALSE;
    case 16:
        ReadBYTE(8);
        ReadDWORD(32);
    case 17:
        ReadBYTE(8);
        ReadBYTE(8);
        ReadBYTE(8);
        if (!MessageReadOverflow(1))
        {
            MessageReadUnderflow(1);
        }
        return FALSE;
    case 18:
    {
        BOOL bTargetLocation = FALSE;
        Vector vTarget;
        OBJECT_ID oidTarget = OBJECT_INVALID;
        unsigned long nSpell = ReadDWORD(32);
        unsigned char nClass = ReadBYTE(8);
        unsigned char nLevel = ReadBYTE(8);
        unsigned char nIndex = ReadBYTE(8);
        unsigned char nFlags = ReadBYTE(8);
        if (nFlags & 1)
            oidTarget = ReadOBJECTIDServer();
        if (nFlags & 2)
        {
            vTarget.m_fX = ReadFLOAT(1.0f, 32);
            vTarget.m_fY = ReadFLOAT(1.0f, 32);
            vTarget.m_fZ = ReadFLOAT(1.0f, 32);
            bTargetLocation = TRUE;
        }
        BOOL bItemSpell = (nFlags >> 2) & 1;
        if (!MessageReadOverflow(1) && !MessageReadUnderflow(1) && pCreature && pStats)
        {
            g_pRules->m_pSpellArray->GetSpell(nSpell);
            if (!bItemSpell && pStats->GetSpellUsesLeft(nSpell, nClass, nLevel, nIndex) > 0)
            {
                if (pCreature->m_bCombatState != TRUE)
                    pCreature->ActionManager(ACTION_MANAGER_SPELL);
                pCreature->AddCastSpellActions(nSpell, nClass, nLevel, nIndex,
                    bItemSpell, vTarget, oidTarget, 1, bTargetLocation, TRUE, FALSE, 0, FALSE,
                    CSWSCreature::SPELL_ACTION_OPTION10_UNSET,
                    CSWSCreature::SPELL_ACTION_OPTION11_UNSET, FALSE);
                if (pCreature->m_bInParty)
                {
                    CSWPartyTable* pPartyTable =
                        g_pAppManager->GetServerExoApp()->GetPartyTable();
                    if (pPartyTable != NULL &&
                        (pPartyTable->m_nForfeitConditions & FORFEIT_NO_FORCE_POWERS))
                    {
                        pPartyTable->m_nForfeitViolation = 1;
                        CSWSArea* pArea = pCreature->GetArea();
                        if (pArea != NULL)
                        {
                            CScriptEvent* pEvent = new CScriptEvent;
                            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_USER_DEFINED_EVENT;
                            pEvent->SetInteger(0, USER_DEFINED_EVENT_FORFEIT_VIOLATION);
                            g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                                ->AddEventDeltaTime(0, 0, pArea->GetId(), pArea->GetId(),
                                                    CServerAIMaster::EVENT_SIGNAL_EVENT,
                                                    pEvent);
                        }
                    }
                }
            }
        }
        return FALSE;
    }
    case MESSAGE_INPUT_USE_TALENT:
    {
        Vector vTarget;
        OBJECT_ID oidTarget = OBJECT_INVALID;
        unsigned long nSpell = ReadDWORD(32);
        unsigned char nLevel = ReadBYTE(8);
        unsigned char nFlags = ReadBYTE(8);
        if (nFlags & 1)
            oidTarget = ReadOBJECTIDServer();
        if (nFlags & 2)
        {
            vTarget.m_fX = ReadFLOAT(1.0f, 32);
            vTarget.m_fY = ReadFLOAT(1.0f, 32);
            vTarget.m_fZ = ReadFLOAT(1.0f, 32);
        }
        if (!MessageReadOverflow(1) && !MessageReadUnderflow(1) && pCreature && pStats)
        {
            g_pRules->m_pSpellArray->GetSpell(nSpell);
            pCreature->ActionManager(ACTION_MANAGER_SPELL);
            if (oidTarget != CGameObjectArray::INVALIDOBJID)
                pCreature->AddUseTalentOnObjectActions(CScriptTalent::TALENT_TYPE_SPELL,
                    nSpell, oidTarget, CSWSObject::CASTING_CLASS_INNATE_FE,
                    CGameObjectArray::INVALIDOBJID, CSWSCreature::ITEM_PROPERTY_INVALID,
                    nLevel, 0);
            else
                pCreature->AddUseTalentAtLocationActions(CScriptTalent::TALENT_TYPE_SPELL,
                    nSpell, vTarget, CSWSObject::CASTING_CLASS_INNATE_FE,
                    CGameObjectArray::INVALIDOBJID, CSWSCreature::ITEM_PROPERTY_INVALID,
                    nLevel, 0);
        }
        return FALSE;
    }
    case 20:
    {
        unsigned short nGroupId = ReadWORD(16);
        unsigned short nActionId = ReadWORD(16);
        if (!MessageReadOverflow(1))
        {
            if (pCreature != NULL)
            {
                pCreature->CancelAction(nGroupId, nActionId);
            }
        }
        return FALSE;
    }
    case MESSAGE_INPUT_DEBUG_INFO:
    {
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        if (!MessageReadOverflow(1))
        {
            CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
            if (pTarget != NULL)
            {
                switch (pTarget->m_nObjectType)
                {
                case SW_OBJECT_TYPE_CREATURE:
                    SendServerToPlayerDebugInfo_Creature(pPlayer, oidTarget);
                    break;
                case SW_OBJECT_TYPE_ITEM:
                    SendServerToPlayerDebugInfo_Item(pPlayer, oidTarget);
                    break;
                case SW_OBJECT_TYPE_PLACEABLE:
                    SendServerToPlayerDebugInfo_Placeable(pPlayer, oidTarget);
                    break;
                case SW_OBJECT_TYPE_AREA:
                    SendServerToPlayerDebugInfo_Area(pPlayer, oidTarget);
                    break;
                default:
                    return FALSE;
                }
            }
        }
        return FALSE;
    }
    case MESSAGE_INPUT_MERGE_ITEM:
    {
        CSWSItem* pContainerItem = NULL;
        BOOL bCanMerge = FALSE;
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        OBJECT_ID oidMergeItem = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || !pCreature || !pCreature->m_bCommandable)
            return FALSE;
        CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
        CSWSItem* pMergeItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidMergeItem);
        if (!pItem || !pMergeItem)
            return FALSE;
        if (pItem->m_oidPossessor == pMergeItem->m_oidPossessor &&
            pCreature->GetId() == pMergeItem->m_oidPossessor)
            bCanMerge = TRUE;
        if (pMergeItem->m_oidPossessor == pCreature->GetId())
        {
            bCanMerge = TRUE;
        }
        else
        {
            pContainerItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
                pMergeItem->m_oidPossessor);
            if (pContainerItem != NULL && pContainerItem->m_oidPossessor == pCreature->GetId())
                bCanMerge = TRUE;
        }
        if (pPlayer->m_pContainerGUI->m_oidContainer == pMergeItem->m_oidPossessor &&
            pItem->m_oidPossessor == pCreature->GetId())
        {
            if (pContainerItem != NULL)
            {
                if (pContainerItem->GetId() != pMergeItem->m_oidPossessor)
                    bCanMerge = TRUE;
            }
            else
            {
                CSWSPlaceable* pPlaceable = g_pAppManager->GetServerExoApp()->GetPlaceableByGameObjectID(
                    pMergeItem->m_oidPossessor);
                if (pPlaceable != NULL)
                {
                    pPlaceable->RemoveItem(pMergeItem);
                    if (!pCreature->GetItemRepository(TRUE)->AddItem(&pMergeItem, FALSE, FALSE, TRUE))
                        pPlaceable->m_pcItemRepository->AddItem(&pMergeItem, FALSE, FALSE, TRUE);
                    else
                    {
                        pMergeItem->SetPossessor(pCreature->GetId(), TRUE, FALSE,
                                                OBJECT_INVALID);
                        bCanMerge = TRUE;
                    }
                }
            }
        }
        if (bCanMerge != TRUE)
            return FALSE;
        pCreature->MergeItem(pItem, pMergeItem);
        pItem->SetPossessor(pCreature->GetId(), TRUE, FALSE, OBJECT_INVALID);
        return FALSE;
    }
    case MESSAGE_INPUT_SPLIT_ITEM:
    {
        OBJECT_ID oidItem = ReadOBJECTIDServer();
        unsigned short nCount = ReadWORD(16);
        if (!MessageReadOverflow(1) && pCreature && pCreature->m_bCommandable)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
            if (pItem != NULL)
                pCreature->SplitItem(pItem, nCount);
        }
        return FALSE;
    }
    case MESSAGE_INPUT_TOGGLE_PAUSE:
        if (pCreature && !pCreature->m_nInTransit && pCreature->GetArea() &&
            g_pAppManager->GetServerExoApp()->GetServerInfo()->m_bPauseAndPlay)
            g_pAppManager->GetServerExoApp()->TogglePauseState(2);
        return FALSE;
    case MESSAGE_INPUT_SET_PAUSE:
    {
        BOOL bPause = ReadBOOL();
        if (!MessageReadOverflow(1) && !MessageReadUnderflow(1) &&
            (!pCreature || !pCreature->m_nInTransit))
            g_pAppManager->GetServerExoApp()->SetPauseState(CServerExoAppInternal::PAUSE_STATE_COMBAT, bPause);
        return FALSE;
    }
    case MESSAGE_INPUT_EXPORT_CHARACTER:
        g_pAppManager->GetServerExoApp()->GetSWSMessage()->SendServerToPlayerModule_ExportReply(pPlayer);
        return FALSE;
    case 26:
        ReadBOOL();
        if (!MessageReadOverflow(1))
        {
            pPlayer->m_bAlwaysRun = TRUE;
        }
        return FALSE;
    case MESSAGE_INPUT_CHANGE_FACING:
    {
        Vector vOrientation;
        vOrientation.m_fX = ReadFLOAT(1.0f, 32);
        vOrientation.m_fY = ReadFLOAT(1.0f, 32);
        vOrientation.Normalize();
        if (!MessageReadOverflow(1))
        {
            CSWSObject* pControlled = pPlayer->GetGameObject();
            if (pControlled != NULL)
            {
                BOOL bDeadTemp = FALSE;
                if (pControlled->AsSWSCreature())
                    bDeadTemp = pControlled->AsSWSCreature()->GetDeadTemp();
                if (pControlled->m_bCommandable && pControlled->GetIsPCDying() != TRUE &&
                    pControlled->GetDead() != TRUE && bDeadTemp != TRUE &&
                    (!pCreature || !pCreature->m_nInTransit))
                    pControlled->SetOrientation(vOrientation);
            }
        }
        return FALSE;
    }
    case 30:
    {
        OBJECT_ID oidCreature = ReadOBJECTIDServer();
        if (MessageReadOverflow(1))
            return FALSE;
        CExoArrayList<CGameEffect*>* pEffects = NULL;
        CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreature);
        if (pTarget && !pTarget->m_nInTransit)
            pEffects = &pTarget->m_appliedEffects;
        if (pEffects != NULL)
        {
            for (int i = 0; i < pEffects->num; i++)
            {
                if ((*pEffects)[i]->m_nType ==
                    CSWSEffectListHandler::EFFECT_DISGUISE)
                {
                    pTarget->RemoveEffectById((*pEffects)[i]->m_nID);
                    break;
                }
            }
        }
        return FALSE;
    }
    case 37:
    {
        CGameObject* pObject = NULL;
        OBJECT_ID oidDoor = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) || !pCreature ||
            !pCreature->m_bCommandable)
            return FALSE;
        pCreature->ActionManager(2);
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidDoor, &pObject) == CGameObjectArray::SUCCESS)
        {
            CSWSDoor* pDoor = pObject->AsSWSDoor();
            if (pDoor == NULL)
                return FALSE;
            if (pDoor->m_bLocked)
                pCreature->AddDoorSaberAction(oidDoor);
        }
        return TRUE;
    }
    case 38:
    {
        ReadOBJECTIDServer();
        BOOL bInstant = ReadBOOL();
        if (MessageReadOverflow(1))
            return FALSE;
        if (MessageReadUnderflow(1))
            return FALSE;
        CSWSCreature* pSwitcher = pPlayer->GetGameObject()->AsSWSCreature();
        if (pSwitcher == NULL)
            return FALSE;
        return pSwitcher->AddSwitchWeaponsAction(bInstant);
    }
    case 39:
    {
        char nStance = ReadCHAR(8);
        OBJECT_ID oidTarget = ReadOBJECTIDServer();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        pCreature->AddStanceActions(nStance, oidTarget, 1, FALSE, FALSE, FALSE);
        return TRUE;
    }
    default:
        break;
    }
    return FALSE;
}
// PC 0x005A81B0 GOG 0x005A8220 Xbox 0x0028B340
BOOL CSWSMessage::HandlePlayerToServerParty(CSWSPlayer* pPlayer,
                                            unsigned char nMinor)
{
    if (NWSHANDLEPLAYERMESSAGE_DEBUG)
    {
        EXOLOG("CSWSMessage::HandlePlayerToServerParty() input %d\n", HandlePlayerToServerInputMessage(pPlayer, nMinor));
    }
    STR_RES strRes;
    CExoString sMessage;

    if (MessageReadOverflow(1) || pPlayer == NULL)
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case MESSAGE_PARTY_LEAVE:
    {
        ReadOBJECTIDServer();
        OBJECT_ID oidCreature = pPlayer->m_oidPCObject;
        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreature);
        if (g_pAppManager->GetServerExoApp()->GetServerInfo()->m_bOnePartyOnly == TRUE)
        {
            if (pCreature != NULL)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_PARTY_CANNOT_LEAVE_THE_ONE_PARTY, NULL);
            }
            break;
        }
        CSWSPlayer* pClient =
            g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidCreature);
        if (pCreature != NULL && pClient != NULL)
        {
            CSWSFaction* pFaction = pCreature->GetFaction();
            if (pFaction != NULL)
            {
                pFaction->RemoveMember(oidCreature);
                OBJECT_ID* pMembers = pFaction->m_lstMembers.element;
                for (int i = 0; i < pFaction->GetMemberCount(); i++)
                {
                    CSWSCreature* pMember = g_pAppManager->GetServerExoApp()->
                        GetCreatureByGameObjectID(pMembers[i]);
                    if (pMember != NULL)
                    {
                        CSWCCMessageData* pData = new CSWCCMessageData;
                        pData->SetObjectID(0, oidCreature);
                        pMember->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_PARTY_MEMBER_LEFT, pData);
                    }
                }
                pCreature = g_pAppManager->GetServerExoApp()->
                    GetCreatureByGameObjectID(oidCreature);
                if (pCreature != NULL)
                {
                    pCreature->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_PARTY_YOU_LEFT, NULL);
                }
            }
        }
        break;
    }
    case 7:
    {
        OBJECT_ID oidCreature = ReadOBJECTIDServer();
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (g_pAppManager->GetServerExoApp()->GetServerInfo()->m_bOnePartyOnly == TRUE)
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_PARTY_CANNOT_KICK_FROM_THE_ONE_PARTY, NULL);
            break;
        }
        CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->
            GetCreatureByGameObjectID(oidCreature);
        CSWSPlayer* pClient = g_pAppManager->GetServerExoApp()->
            GetClientObjectByObjectId(oidCreature);
        CSWSFaction* pFaction = pCreature->GetFaction();
        if (pTarget != NULL && pClient != NULL && pCreature != NULL &&
            pFaction != NULL)
        {
            if (pFaction->AttemptRemove(oidCreature, pCreature->GetId()) == TRUE)
            {
                OBJECT_ID* pMembers = pFaction->m_lstMembers.element;
                for (int i = 0; i < pFaction->GetMemberCount(); i++)
                {
                    CSWSCreature* pMember = g_pAppManager->GetServerExoApp()->
                        GetCreatureByGameObjectID(pMembers[i]);
                    if (pMember != NULL)
                    {
                        CSWCCMessageData* pData = new CSWCCMessageData;
                        pData->SetObjectID(0, oidCreature);
                        pMember->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_PARTY_MEMBER_KICKED, pData);
                    }
                }
                CSWSCreature* pRemoved = g_pAppManager->GetServerExoApp()->
                    GetCreatureByGameObjectID(oidCreature);
                if (pRemoved != NULL)
                {
                    pRemoved->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_PARTY_KICKED_YOU, NULL);
                }
            }
            if (pTarget->m_bNewAttackTarget)
            {
                pTarget->m_bNewAttackTarget = FALSE;
            }
        }
        break;
    }
    case MESSAGE_PARTY_TRANSFER_LEADERSHIP:
    {
        OBJECT_ID oidCreature = ReadOBJECTIDServer();
        CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->
            GetCreatureByGameObjectID(oidCreature);
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        CSWSFaction* pFaction = pCreature->GetFaction();
        if (pTarget != NULL && pCreature != NULL && pFaction != NULL)
        {
            pFaction->TransferLeadership(oidCreature, pCreature->GetId());
            OBJECT_ID* pMembers = pFaction->m_lstMembers.element;
            for (int i = 0; i < pFaction->GetMemberCount(); i++)
            {
                CSWSCreature* pMember = g_pAppManager->GetServerExoApp()->
                    GetCreatureByGameObjectID(pMembers[i]);
                if (pMember != NULL)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData;
                    pData->SetObjectID(0, oidCreature);
                    pMember->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_PARTY_LEADER_CHANGED, pData);
                }
            }
        }
        break;
    }
    case MESSAGE_PARTY_INVITE:
    {
        OBJECT_ID oidCreature = ReadOBJECTIDServer();
        CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->
            GetCreatureByGameObjectID(oidCreature);
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pTarget != NULL && pCreature != NULL)
        {
            if (pTarget->m_bInvitedToParty || pCreature->GetInvitedToParty())
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, oidCreature);
                pCreature->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_PARTY_ALREADY_CONSIDERING, pData);
            }
            else if (pTarget->GetNumInvited() != 0)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, oidCreature);
                pCreature->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_PARTY_ALREADY_INVOLVED, pData);
            }
            else if (pTarget->GetIsInInvitationsIgnored(pCreature->GetId()) == TRUE)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, oidCreature);
                pCreature->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_PARTY_INVITATION_IGNORED, pData);
            }
            else if (!pTarget->GetFaction()->GetSingletonParty())
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, oidCreature);
                pCreature->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_PARTY_YOU_INVITED_NON_SINGLETON, pData);
            }
            else
            {
                CSWSFaction* pFaction = pCreature->GetFaction();
                if (g_pAppManager->GetServerExoApp()->
                        GetClientObjectByObjectId(oidCreature) != NULL &&
                    pFaction != NULL &&
                    pFaction->InviteMember(oidCreature, pCreature->GetId()) == TRUE)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData;
                    pData->SetObjectID(0, pCreature->GetId());
                    pTarget->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_PARTY_RECEIVED_INVITATION, pData);
                    pData = new CSWCCMessageData;
                    pData->SetObjectID(0, oidCreature);
                    pCreature->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_PARTY_SENT_INVITATION, pData);
                    g_pAppManager->GetServerExoApp()->GetSWSMessage()->
                        SendServerToPlayerPopUpGUIPanel(
                            oidCreature, GUI_PANEL_PARTY_INVITATION_RECEIVED, 0, 0, 0,
                            pCreature->GetStats()->GetFullName());
                }
            }
        }
        break;
    }
    case MESSAGE_PARTY_IGNORE_INVITATION:
    {
        OBJECT_ID oidInviter = ReadOBJECTIDServer();
        CSWSCreature* pInviter = g_pAppManager->GetServerExoApp()->
            GetCreatureByGameObjectID(oidInviter);
        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidInviter);
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pCreature != NULL &&
            pCreature->ReplyToInvitation(2, pInviter->GetId()) == TRUE)
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            pData->SetObjectID(0, pInviter->GetId());
            pCreature->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_PARTY_YOU_IGNORED_INVITATION, pData);
            pData = new CSWCCMessageData;
            pData->SetObjectID(0, pCreature->GetId());
            pInviter->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_PARTY_INVITATION_IGNORED, pData);
        }
        else
        {
            CSWCCMessageData* pData = new CSWCCMessageData;
            pData->SetObjectID(0, pCreature->GetId());
            pInviter->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_INVITATION_EXPIRED, pData);
        }
        break;
    }
    case MESSAGE_PARTY_ACCEPT_INVITATION:
    {
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pCreature != NULL)
        {
            OBJECT_ID oidInviter = ReadOBJECTIDServer();
            if (oidInviter == OBJECT_INVALID)
            {
                oidInviter = pCreature->m_oidInvitedBy;
            }
            CSWSCreature* pInviter = g_pAppManager->GetServerExoApp()->
                GetCreatureByGameObjectID(oidInviter);
            if (pInviter != NULL)
            {
                if (pCreature->ReplyToInvitation(0, pInviter->GetId()) == TRUE)
                {
                    OBJECT_ID* pMembers =
                        pInviter->GetFaction()->m_lstMembers.element;
                    for (int i = 0; i < pInviter->GetFaction()->GetMemberCount(); i++)
                    {
                        CSWSCreature* pMember = g_pAppManager->GetServerExoApp()->
                            GetCreatureByGameObjectID(pMembers[i]);
                        if (pMember != NULL)
                        {
                            CSWCCMessageData* pData = new CSWCCMessageData;
                            pData->SetObjectID(0, pCreature->GetId());
                            pMember->SendFeedbackMessage(
                                CSWSCreature::FEEDBACK_PARTY_MEMBER_JOINED, pData);
                        }
                    }
                }
                else
                {
                    CSWCCMessageData* pData = new CSWCCMessageData;
                    pData->SetObjectID(0, pInviter->GetId());
                    pCreature->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_INVITATION_EXPIRED, pData);
                }
            }
        }
        break;
    }
    case MESSAGE_PARTY_REJECT_INVITATION:
    {
        OBJECT_ID oidInviter = ReadOBJECTIDServer();
        CSWSCreature* pInviter = g_pAppManager->GetServerExoApp()->
            GetCreatureByGameObjectID(oidInviter);
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        CSWSPlayer* pClient = g_pAppManager->GetServerExoApp()->
            GetClientObjectByObjectId(oidInviter);
        if (pInviter != NULL && pClient != NULL && pCreature != NULL)
        {
            if (pCreature->ReplyToInvitation(1, pInviter->GetId()) == TRUE)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, pInviter->GetId());
                pCreature->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_PARTY_YOU_REJECTED_INVITATION, pData);
                pData = new CSWCCMessageData;
                pData->SetObjectID(0, pCreature->GetId());
                pInviter->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_PARTY_INVITATION_REJECTED, pData);
            }
            else
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, pInviter->GetId());
                pCreature->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_INVITATION_EXPIRED, pData);
            }
        }
        break;
    }
    case MESSAGE_PARTY_GET_LIST:
    {
        int nNumMembers = 0;
        OBJECT_ID* pMembers = NULL;
        if (pPlayer->GetGameObject() != NULL)
        {
            CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
            CSWSFaction* pFaction = pCreature->GetFaction();
            pMembers = pFaction->m_lstMembers.element;
            nNumMembers = pFaction->m_lstMembers.num;
            SendServerToPlayerParty_List(pPlayer->GetPlayerId(), nNumMembers,
                                         pMembers, MESSAGE_PARTY_LIST, pCreature->GetId());
        }
        else
        {
            SendServerToPlayerParty_List(pPlayer->GetPlayerId(), nNumMembers,
                                         pMembers, MESSAGE_PARTY_LIST, OBJECT_INVALID);
        }
        break;
    }
    default:
        return FALSE;
    }
    return TRUE;
}
// PC 0x005A8CD0 GOG 0x005A8D40 Xbox 0x0028BD20
BOOL CSWSMessage::HandlePlayerToServerMapPinMessage(CSWSPlayer* pPlayer,
                                                    unsigned char nMinor)
{
    switch (nMinor)
    {
    case MESSAGE_MAP_PIN_SET_MAP_PIN_AT:
    {
        return HandlePlayerToServerMapPinSetMapPinAt(pPlayer);
    }
    case 3:
    {
        return HandlePlayerToServerMapPinDestroyMapPin(pPlayer);
    }
    case 5:
    {
        return HandlePlayerToServerMapPinChangePin(pPlayer);
    }
    default:
    {
        break;
    }
    }
    return TRUE;
}
// PC 0x005A6660 GOG 0x005A66D0 Xbox 0x002897B0
BOOL CSWSMessage::HandlePlayerToServerMapPinChangePin(CSWSPlayer* pPlayer)
{
    Vector vPosition;
    CExoString sNote;
    CExoString sVariable;
    unsigned long nMapPin;
    CSWSObject* pGameObject;
    CSWSObject* pCreature;
    CSWSScriptVarTable* pVariables;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    vPosition.m_fX = ReadFLOAT(1.0f, 32);
    vPosition.m_fY = ReadFLOAT(1.0f, 32);
    vPosition.m_fZ = ReadFLOAT(1.0f, 32);
    sNote = ReadCExoString(32);
    nMapPin = ReadDWORD(32);
    if (MessageReadUnderflow(1))
    {
        return FALSE;
    }
    pGameObject = pPlayer->GetGameObject();
    if (pGameObject == NULL)
    {
        return FALSE;
    }
    pCreature = (CSWSObject*)pGameObject->AsSWSCreature();
    if (pCreature == NULL)
    {
        return FALSE;
    }
    pVariables = &pCreature->m_ScriptVars;
    if (pVariables == NULL)
    {
        return FALSE;
    }
    sVariable.Format("NW_MAP_PIN_NTRY_%i", nMapPin);
    pVariables->SetString(sVariable, sNote);
    sVariable.Format("NW_MAP_PIN_XPOS_%i", nMapPin);
    pVariables->SetFloat(sVariable, vPosition.m_fX);
    sVariable.Format("NW_MAP_PIN_YPOS_%i", nMapPin);
    pVariables->SetFloat(sVariable, vPosition.m_fY);
    sVariable.Format("NW_MAP_PIN_ZPOS_%i", nMapPin);
    pVariables->SetFloat(sVariable, vPosition.m_fZ);
    sVariable.Format("NW_MAP_PIN_AREA_%i", nMapPin);
    pVariables->SetObject(sVariable, pCreature->GetArea()->GetId());
    return TRUE;
}
// PC 0x005A6880 GOG 0x005A68F0 Xbox 0x00289980
BOOL CSWSMessage::HandlePlayerToServerPlayerDeath(CSWSPlayer* pPlayer,
                                                  unsigned char nMinor)
{
    switch (nMinor)
    {
    case MESSAGE_DEATH_RESPAWN:
    {
        OBJECT_ID oidModule =
            g_pAppManager->GetServerExoApp()->GetModule()->GetId();
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_RESPAWN_BUTTON_PRESSED;
        OBJECT_ID oidPlayer = pPlayer->GetGameObject()->GetId();
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        pServer->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, oidPlayer, oidModule, CServerAIMaster::EVENT_SIGNAL_EVENT,
            pEvent);
        break;
    }
    }
    return TRUE;
}
// PC 0x005A6930 GOG 0x005A69A0 Xbox 0x00289A00
BOOL CSWSMessage::HandlePlayerToServerCharacterDownload(CSWSPlayer* pPlayer,
                                                        unsigned char nMinor)
{
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case MESSAGE_CHARACTER_DOWNLOAD_REQUEST:
    {
        if (pPlayer->m_nCharacterType != CHARACTER_TYPE_LOCAL)
        {
            return SendServerToPlayerCharacterDownloadFail(pPlayer);
        }
        return SendServerToPlayerCharacterDownloadReply(pPlayer);
    }
    default:
    {
        return FALSE;
    }
    }
}
// PC 0x005A6970 GOG 0x005A69E0 Xbox 0x00289A40
BOOL CSWSMessage::HandlePlayerToServerShutDownServer(CSWSPlayer* pPlayer,
                                                     unsigned char nMinor)
{
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    BOOL bSave = ReadBOOL();
    if (!(MessageReadOverflow(1) || MessageReadUnderflow(1)))
    {
        g_pAppManager->GetServerExoApp()->Shutdown(bSave == FALSE, TRUE);
        return TRUE;
    }
    return FALSE;
}
// PC 0x005A69D0 GOG 0x005A6A40 Xbox 0x00289AA0
BOOL CSWSMessage::HandlePlayerToServerPlayModuleCharacterList_Stop(
    CSWSPlayer* pPlayer)
{
    if (!(MessageReadOverflow(1) || MessageReadUnderflow(1)))
    {
        pPlayer->m_bPlayModuleListingCharacters = FALSE;
        return TRUE;
    }
    return FALSE;
}
// PC 0x005A8DE0 GOG 0x005A8E50 Xbox 0x0028BE30
BOOL CSWSMessage::HandlePlayerToServerLevelUpMessage(CSWSPlayer* pPlayer,
                                                     unsigned char nMinor)
{
    int nResult = 0;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nMinor == MESSAGE_LEVEL_UP_CONFIRM)
    {
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pCreature == NULL)
        {
            return FALSE;
        }

        CSWLevelStats* pLevelStats = new CSWLevelStats;
        pLevelStats->m_nClass = ReadBYTE(8);
        if ((pCreature->m_pStats->GetLevel(FALSE) + 1) % 4 == 0)
        {
            pLevelStats->m_nAbilityIncrease = ReadBYTE(8);
        }

        CSWClass* pClass = &g_pRules->m_lstClasses[pLevelStats->m_nClass];
        pLevelStats->m_nHitDie = pClass->m_nHitDie;
        pLevelStats->m_nForceDie = pClass->m_nForceDie;

        unsigned long nSkillMask = ReadDWORD(32);
        unsigned char nSkill;
        for (nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
        {
            if ((nSkillMask & (1 << nSkill)) != 0)
            {
                pLevelStats->SetSkillRankChange(nSkill, ReadCHAR(8));
            }
        }

        pLevelStats->m_nSkillPoints = ReadWORD(16);
        unsigned char nFeatCount = ReadBYTE(8);
        while (nFeatCount != 0)
        {
            pLevelStats->AddFeat(ReadWORD(16));
            nFeatCount--;
        }

        unsigned char nFirstCount = ReadBYTE(8);
        while (nFirstCount != 0)
        {
            pLevelStats->m_pAddedKnownSpellList[0].Add(ReadDWORD(32));
            nFirstCount--;
        }

        unsigned char nSecondCount = ReadBYTE(8);
        while (nSecondCount != 0)
        {
            pLevelStats->m_pRemovedKnownSpellList[0].Add(ReadDWORD(32));
            nSecondCount--;
        }

        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }

        BOOL bValid = pCreature->m_pStats->ValidateLevelUp(pLevelStats);
        if (!bValid)
        {
            delete pLevelStats;
        }
        nResult = SendServerToPlayerLevelUp_Confirmation(pPlayer->GetPlayerId(),
                                                         bValid);
        if (pCreature->m_pStats->CanLevelUp())
        {
            pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_LEVEL_UP, NULL);
        }
        if (pCreature->m_bPlayerCreated)
        {
            for (int nNPC = 0; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
            {
                OBJECT_ID oidNPC = g_pAppManager->GetServerExoApp()
                    ->GetPartyTable()->GetNPCObject(nNPC, FALSE, TRUE);
                if (oidNPC != OBJECT_INVALID)
                {
                    CSWSCreature* pNPC = g_pAppManager->GetServerExoApp()
                        ->GetCreatureByGameObjectID(oidNPC);
                    if (pNPC != NULL)
                    {
                        pNPC->HandleAlignmentInfluence();
                    }
                }
            }
        }
    }
    return nResult;
}
// PC 0x005A9160 GOG 0x005A91D0 Xbox 0x0028C180
BOOL CSWSMessage::HandlePlayerToServerPlayModuleCharacterList(
    CSWSPlayer* pPlayer, unsigned char nMinor)
{
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case MESSAGE_PLAY_MODULE_CHARACTER_LIST_START:
    {
        return HandlePlayerToServerPlayModuleCharacterList_Start(pPlayer);
    }
    case 2:
    {
        return HandlePlayerToServerPlayModuleCharacterList_Stop(pPlayer);
    }
    default:
    {
        return FALSE;
    }
    }
}
// PC 0x005A8D20 GOG 0x005A8D90 Xbox 0x0028BD70
BOOL CSWSMessage::HandlePlayerToServerPlayModuleCharacterList_Start(
    CSWSPlayer* pPlayer)
{
    CExoLinkedList<CSWSClient>* pPlayerList;
    CExoLinkedListNode* pNode;
    CExoLinkedListNode* pNext;
    CSWSPlayer* pOtherPlayer;
    OBJECT_ID oidOther;
    CSWSMessage* pMessage;

    if (!(MessageReadOverflow(1) || MessageReadUnderflow(1)))
    {
        pPlayerList = g_pAppManager->GetServerExoApp()->GetPlayerList();
        pNode = pPlayerList->GetHeadPos();
        for (pNext = pNode; pNext != NULL; pNode = pNext)
        {
            pOtherPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pNode);
            if (pOtherPlayer != NULL && pOtherPlayer->GetGameObject() != NULL)
            {
                oidOther = pOtherPlayer->GetGameObject()->GetId();
                if (oidOther != CGameObjectArray::INVALIDOBJID)
                {
                    pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
                    if (pMessage != NULL)
                    {
                        pMessage
                            ->SendServerToPlayerPlayModuleCharacterListResponse(
                                pPlayer->m_nPlayerId, oidOther, TRUE);
                    }
                }
            }
            pPlayerList->GetNext(pNext);
        }
        pPlayer->m_bPlayModuleListingCharacters = TRUE;
        return TRUE;
    }
    return FALSE;
}
// PC 0x005A91A0 GOG 0x005A9210 Xbox 0x0028C1C0
BOOL CSWSMessage::HandlePlayerToServerJournalMessage(CSWSPlayer* pPlayer,
                                                     unsigned char nMinor)
{
    CSWSPlayerJournalGUI* pJournalGUI;
    CExoString sTag;
    CExoString sText;
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();

    switch (nMinor)
    {
    case JOURNAL_QUEST_SCREEN_OPEN:
        pJournalGUI = pPlayer->m_pJournalGUI;
        pJournalGUI->m_bFullUpdate = TRUE;
        SendServerToPlayerJournalFullUpdate(pPlayer);
        break;
    case JOURNAL_QUEST_SCREEN_CLOSE:
    {
        pJournalGUI = pPlayer->m_pJournalGUI;
        pJournalGUI->m_bFullUpdate = FALSE;
        CSWSPlayerJournalGUI* pQuestJournalGUI = pPlayer->m_pJournalGUI;
        pQuestJournalGUI->m_lstQuestUpdates.SetSize(0);
        break;
    }
    case JOURNAL_ADD_WORLD_ENTRY:
    {
        sTag = ReadCExoString(32);
        sText = ReadCExoString(32);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }
        if (pModule != NULL)
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            pServerExoApp->GetWorldTimer()->GetWorldTime(&nCalendarDay,
                                                         &nTimeOfDay);
            pModule->AddWorldJournalEntry(pModule->GetWorldJournalIndexUnique(),
                                          sText, sTag, nCalendarDay,
                                          nTimeOfDay);
        }
        break;
    }
    case JOURNAL_DELETE_WORLD_ENTRY:
    {
        int nIndex = ReadINT(32);
        BOOL bStrRef = ReadBOOL();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }
        if (pModule != NULL)
        {
            if (bStrRef)
            {
                pModule->DeleteWorldJournalEntryStrref(nIndex);
            }
            else
            {
                pModule->DeleteWorldJournalEntry(nIndex);
            }
        }
        break;
    }
    }
    return TRUE;
}
// PC 0x005A93F0 GOG 0x005A9460 Xbox 0x0028C390
int CSWSMessage::HandlePlayerToServerMessage(unsigned long nPlayerId,
                                             unsigned char* pMessage,
                                             unsigned long nSize)
{
    CExoString sMessageType;
    unsigned char nMessageId = pMessage[0];
    unsigned char nMajor = pMessage[1];
    unsigned char nMinor = pMessage[2];
    int nResult = 0;

    SetReadMessage(pMessage + 3, nSize - 3, 0xFFFFFFFF, 1);
    if (MessageReadOverflow(1))
    {
        return 0;
    }
    if (nMessageId != 112)
    {
        return 0;
    }
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSPlayer* pPlayer =
        pServerExoApp->GetClientObjectByPlayerId(nPlayerId, 1);
    if (pPlayer == NULL)
    {
        return 1;
    }
    sMessageType.Format("unknown Major (0x%.2X)", nMajor);
    switch (nMajor)
    {
    case MESSAGE_SERVER_STATUS:
        sMessageType = "ServerStatus";
        nResult = HandlePlayerToServerServerStatusMessage(pPlayer, nMinor);
        break;
    case MESSAGE_LOGIN:
        sMessageType = "Login";
        nResult = HandlePlayerToServerLoginMessage(pPlayer, nMinor);
        break;
    case MESSAGE_MODULE:
        sMessageType = "Module";
        nResult = HandlePlayerToServerModuleMessage(pPlayer, nMinor);
        break;
    case MESSAGE_INPUT_MAJOR:
        sMessageType = "Input";
        nResult = HandlePlayerToServerInputMessage(pPlayer, nMinor);
        break;
    case MESSAGE_GOLD_MAJOR:
        sMessageType = "Gold";
        nResult = HandlePlayerToServerGoldMessage(pPlayer, nMinor);
        break;
    case MESSAGE_CHAT:
        sMessageType = "Chat";
        nResult = HandlePlayerToServerChatMessage(pPlayer, nMinor);
        break;
    case MESSAGE_SERVER_CHAT_MAJOR:
        sMessageType = "Chat";
        nResult = 1;
        break;
    case MESSAGE_INVENTORY:
        sMessageType = "Inventory";
        nResult = HandlePlayerToServerInventoryMessage(pPlayer, nMinor);
        break;
    case MESSAGE_GUI_INVENTORY:
        sMessageType = "GuiInventory";
        nResult = HandlePlayerToServerGuiInventoryMessage(pPlayer, nMinor);
        break;
    case MESSAGE_GUI_CONTAINER:
        sMessageType = "GuiContainer";
        nResult = HandlePlayerToServerGuiContainerMessage(pPlayer, nMinor);
        break;
    case MESSAGE_PARTY:
        sMessageType = "Party";
        nResult = HandlePlayerToServerParty(pPlayer, nMinor);
        break;
    case MESSAGE_CHEAT:
        sMessageType = "Cheat";
        nResult = HandlePlayerToServerCheatMessage(pPlayer, nMinor);
        break;
    case MESSAGE_CHARACTER_LIST:
        sMessageType = "CharList";
        nResult = HandlePlayerToServerCharListMessage(pPlayer, nMinor);
        break;
    case MESSAGE_DIALOG:
        sMessageType = "Dialog";
        nResult = HandlePlayerToServerDialogMessage(pPlayer, nMinor);
        break;
    case MESSAGE_GUI_CHARACTER_SHEET:
        sMessageType = "GuiCharacterSheet";
        nResult = HandlePlayerToServerCharacterSheetMessage(pPlayer, nMinor);
        break;
    case MESSAGE_AREA:
        sMessageType = "Area";
        nResult = HandlePlayerToServerAreaMessage(pPlayer, nMinor);
        break;
    case MESSAGE_QUICK_CHAT:
        sMessageType = "QuickChat";
        nResult = HandlePlayerToServerQuickChatMessage(pPlayer, nMinor);
        break;
    case MESSAGE_LEVEL_UP:
        sMessageType = "LevelUp";
        nResult = HandlePlayerToServerLevelUpMessage(pPlayer, nMinor);
        break;
    case MESSAGE_JOURNAL:
        sMessageType = "Journal";
        nResult = HandlePlayerToServerJournalMessage(pPlayer, nMinor);
        break;
    case MESSAGE_GUI_QUICKBAR:
        sMessageType = "GuiQuickbar";
        nResult = 1;
        break;
    case MESSAGE_MAP_PIN:
        sMessageType = "MapPin";
        nResult = HandlePlayerToServerMapPinMessage(pPlayer, nMinor);
        break;
    case MESSAGE_GAME_OBJECT_UPDATE:
        sMessageType = "GameObjUpdate";
        nResult = HandlePlayerToServerGameObjectUpdate(pPlayer, nMinor);
        break;
    case MESSAGE_DEATH_MAJOR:
        sMessageType = "Death";
        nResult = HandlePlayerToServerPlayerDeath(pPlayer, nMinor);
        break;
    case MESSAGE_CHARACTER_DOWNLOAD:
        sMessageType = "Character_Download";
        nResult = HandlePlayerToServerCharacterDownload(pPlayer, nMinor);
        break;
    case MESSAGE_SHUTDOWN_SERVER:
        sMessageType = "ShutDownServer";
        nResult = HandlePlayerToServerShutDownServer(pPlayer, nMinor);
        break;
    case MESSAGE_PLAY_MODULE_CHARACTER_LIST:
        sMessageType = "PlayModuleCharacterList";
        nResult = HandlePlayerToServerPlayModuleCharacterList(pPlayer, nMinor);
        break;
    }

    CExoString sError;
    if (MessageReadOverflow(0))
    {
        sError.Format("Server message OVERFLOW in %s (0x%.2X)\nFIX this or "
                      "dream up something nasty to do to the person "
                      "responsible!",
                      sMessageType.CStr(), nMinor);
    }
    if (MessageReadUnderflow(0))
    {
        sError.Format("Server message UNDERFLOW in %s (0x%.2X)\nFIX this or "
                      "dream up something nasty to do to the person "
                      "responsible!",
                      sMessageType.CStr(), nMinor);
    }
    return nResult;
}

#ifdef _XBOX

BOOL CSWSMessage::HandlePlayerToServerDialogMessage(CSWSPlayer* pPlayer,  // Xbox 0x00286FE0
                                                    unsigned char nMinor)
{
    OBJECT_ID oidObject;
    unsigned long nReplyIndex;
    BOOL bEscape;
    CServerExoApp* pServerExoApp;
    CGameObject* pObject;
    unsigned long nEntryId;
    unsigned char nResult;

    if (MessageReadOverflow(1) || nMinor != MESSAGE_DIALOG_REPLY) return FALSE;
    {
        oidObject = ReadOBJECTIDServer();
        nReplyIndex = ReadDWORD(32);
        bEscape = ReadBYTE(8) != 0;
        nEntryId = ReadDWORD(32);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1)) return FALSE;
        {
            pServerExoApp = g_pAppManager->GetServerExoApp();
            nResult = pServerExoApp->GetObjectArray()->GetGameObject(
                oidObject, &pObject);
            if (nResult != CGameObjectArray::SUCCESS) return FALSE;
            {
                return ((CSWSObject*)pObject)
                    ->ReplyDialog(pPlayer->GetPlayerId(), nReplyIndex, bEscape,
                                  nEntryId, 0);
            }
        }
    }
    return FALSE;
}
#endif
