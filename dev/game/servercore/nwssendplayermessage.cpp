#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "gameobjectarray.h"
#include "netlayer.h"
#include "nwitem.h"
#include "nwrules.h"
#include "nwclass.h"
#include "serverexoapp.h"

template void CExoArrayList<long>::Allocate(int);
#include "swguiabilitieschargen.h"
#include "nwmessage.h"
#include "nwupdatestats.h"
#include "nwportrait.h"
#include "exotlktable.h"
#include "factionmanager.h"
#include "nwsparty.h"
#include "nwjournal.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "resgff.h"
#include "pathfindinfo.h"
#include "guiingame.h"
#include "serverinfo.h"
#include "nwscombatround.h"

class CFeatUseListEntry;
template unsigned short& CExoArrayList<unsigned short>::operator[](int);
template CFeatUseListEntry*& CExoArrayList<CFeatUseListEntry*>::operator[](int);
template int CExoArrayList<unsigned long>::Contains(unsigned long) const;

#include "nwcanimbase.h"

#include "serverexoappinternal.h"
#include "nwsarea.h"
#include "nwsdoor.h"
#include "nwsitem.h"
#include "nwsmodule.h"
#include "nwsplaceable.h"
#include "nwscreaturestats.h"
#include "nwsplayer.h"
#include "nwsplayerluo.h"
#include "nwsspellimpact.h"
#include "nwstrigger.h"
#include "nwfeat.h"
#include "nwspell.h"

#define NWSSENDPLAYERMESSAGE_DEBUG 0

// PC 0x0058B7E0 GOG 0x0058B860 Xbox 0x00266AD0
void CSWSMessage::AddDoorAppearanceToMessage(CSWSDoor* pDoor)
{
    WriteBOOL(pDoor->m_bStatic);
    WriteBYTE(pDoor->m_nAppearanceType, 8);
    if (pDoor->m_nAppearanceType == 0)
    {
        WriteBYTE(pDoor->m_nGenericType, 8);
    }
}
// PC 0x0058B830 GOG 0x0058B8B0 Xbox 0x00266B20
void CSWSMessage::AddPlaceableAppearanceToMessage(CSWSPlaceable* pPlaceable)
{
    WriteINT(pPlaceable->m_nAppearance, 32);
    int nAnimation = pPlaceable->m_nAnimation;
    WriteWORD(nAnimation, 16);
    BOOL bPlot = pPlaceable->m_bPlotObject;
    WriteBOOL(bPlot);
    BOOL bUseable = pPlaceable->m_bUseable;
    WriteBOOL(bUseable);
    BOOL bTrapDisarmable = pPlaceable->m_bTrapDisarmable;
    WriteBOOL(bTrapDisarmable);
    BOOL bLockable = pPlaceable->m_bLockable;
    WriteBOOL(bLockable);
    BOOL bLocked = pPlaceable->m_bLocked;
    WriteBOOL(bLocked);
    BOOL bNotBlastable = pPlaceable->m_bNotBlastable;
    WriteBOOL(bNotBlastable);
    BOOL bUnknown = pPlaceable->m_n32C;
    WriteBOOL(bUnknown);

    CExoString sDescription;

    GetLocStringServer(-1, pPlaceable->m_lsDescription,
                       CExoLocString(), sDescription, 0);
    BOOL bHasDescription = FALSE;
    if (!sDescription.IsEmpty())
    {
        bHasDescription = TRUE;
    }
    WriteBOOL(bHasDescription);
}
// PC 0x0058B960 GOG 0x0058B9E0 Xbox 0x00266C10
void CSWSMessage::AddActiveItemPropertiesToMessage(CSWSItem* pItem,
                                                   CSWSCreature* pCreature)
{
    int bCanUseItem;
    int nActiveProperties;
    int i;
    CSWItemProperty* pActiveProperty;
    unsigned char* pUsesLeft;
    int j;

    if (pItem->GetBaseItem()->m_nItemType >= 31 &&
        pItem->GetBaseItem()->m_nItemType <= 38)
    {
        WriteSHORT(pItem->m_nBaseAC, 16);
    }
    WriteCExoLocStringServer(pItem->m_sLocalizedName, 0);
    WriteBOOL(1);
    WriteDWORD(pItem->GetCost(), 32);
    WriteDWORD(pItem->m_nStackSize, 32);
    if (pCreature != NULL)
    {
        bCanUseItem = pCreature->CanUseItem(pItem, 1);
    }
    else
    {
        bCanUseItem = FALSE;
    }
    WriteBOOL(bCanUseItem);
    WriteBOOL(pItem->m_bStolen != 0);
    nActiveProperties = pItem->m_nActiveProperties;
    WriteBYTE(nActiveProperties, 8);
    for (i = 0; i < nActiveProperties; i++)
    {
        pActiveProperty = pItem->GetActiveProperty(i);
        WriteWORD(pActiveProperty->m_nPropertyName, 16);
        pActiveProperty = pItem->GetActiveProperty(i);
        WriteWORD(pActiveProperty->m_nSubtype, 16);
        pActiveProperty = pItem->GetActiveProperty(i);
        WriteWORD(pActiveProperty->m_nCostValue, 16);
        pActiveProperty = pItem->GetActiveProperty(i);
        WriteBYTE(pActiveProperty->m_nParam1Value, 8);
    }
    WriteBYTE(pItem->m_nUsableActivePropertyMask, 8);
    WriteBYTE(0xFF, 8);
    pUsesLeft = pItem->m_aActivePropertyUsesLeft;
    for (j = 8; j != 0; j--)
    {
        WriteBYTE(*pUsesLeft++, 8);
    }
}
// PC 0x00595500 GOG 0x00595570 Xbox 0x00270420
void CSWSMessage::AssignVisualEffectLists(
    CExoArrayList<CLoopingVisualEffect*>* pDestination,
    CExoArrayList<CLoopingVisualEffect*>* pSource)
{
    for (int i = 0; i < pDestination->num; i++)
    {
        delete (*pDestination)[i];
        (*pDestination)[i] = NULL;
    }
    pDestination->SetSize(0);

    for (int i = 0; i < pSource->num; i++)
    {
        BOOL bFound = FALSE;
        for (int j = 0; j < pDestination->num; j++)
        {
            if ((*pSource)[i]->m_nVisualEffectId ==
                (*pDestination)[j]->m_nVisualEffectId &&
                (!(*pSource)[i]->GetIsBeam() ||
                 ((*pSource)[i]->m_nVisualEffectId ==
                  (*pDestination)[j]->m_nVisualEffectId &&
                  (*pSource)[i]->m_oidCreator ==
                  (*pDestination)[j]->m_oidCreator &&
                  (*pSource)[i]->m_nBeamFlag ==
                  (*pDestination)[j]->m_nBeamFlag)))
            {
                bFound = TRUE;
            }
        }
        if (!bFound)
        {
            CLoopingVisualEffect* pEffect = new CLoopingVisualEffect;
            pEffect->m_nVisualEffectId = (*pSource)[i]->m_nVisualEffectId;
            pEffect->m_oidCreator = (*pSource)[i]->m_oidCreator;
            pEffect->m_nBeamFlag = (*pSource)[i]->m_nBeamFlag;
            pDestination->AddUnique(pEffect);
        }
    }
}
// PC 0x005956C0 GOG 0x00595730 Xbox 0x002705E0
void CSWSMessage::AssignCreatureLists(CExoArrayList<unsigned long>* pSource,
                                     CExoArrayList<unsigned long>* pDestination)
{
    pDestination->SetSize(0);
    for (int i = 0; i < pSource->num; i++)
    {
        pDestination->Add((*pSource)[i]);
    }
}
// PC 0x00595770 GOG 0x005957E0 Xbox 0x00270690
void CSWSMessage::UpdateLastUpdateVisibilityList(
    CSWSCreature* pCreature, CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    CExoArrayList<CSWVisibilityNode*>* pLastVisibility =
        &pLastUpdateObject->m_lstVisibility;

    if (pLastVisibility->num > 0)
    {
        for (int i = pLastVisibility->num - 1; i >= 0; i--)
        {
            CSWVisibilityNode* pNode = (*pLastVisibility)[i];
            pLastVisibility->DelIndex(i);
            if (pNode != NULL)
            {
                delete pNode;
            }
        }
    }

    for (int j = 0; j < pCreature->m_lstVisibilityList.num; j++)
    {
        CSWVisibilityNode* pNode = pCreature->m_lstVisibilityList[j];
        CSWVisibilityNode* pNewNode = new CSWVisibilityNode;
        pNewNode->m_oidObject = pNode->m_oidObject;
        pNewNode->m_bHeard = pNode->m_bHeard;
        pNewNode->m_bSeen = pNode->m_bSeen;
        pNewNode->m_bInvisible = pNode->m_bInvisible;
        pLastVisibility->Add(pNewNode);
    }
}
// PC 0x00595900 GOG 0x00595970 Xbox 0x00270820
BOOL CSWSMessage::ComputeLastUpdate_GuiKnownSpells(CSWSCreature* pCreature,
    CSWSPlayerLastUpdateObject* pLastUpdate)
{
    CSWSCreatureStats* pStats = pCreature->m_pStats;
    unsigned char nClass;
    int nLevel;
    for (nClass = 0; nClass < 2; nClass++)
    {
        unsigned char nCurrent[1];
        memset(nCurrent, 0, sizeof(nCurrent));
        for (nLevel = 0; nLevel < 1; nLevel++)
        {
            for (unsigned char nOld = 0;
                 nOld < (unsigned short)pLastUpdate->m_aKnownSpells[nClass].num;
                 nOld++)
            {
                unsigned long nSpell = pLastUpdate->GetKnownSpell(nClass, nLevel, nOld);
                if (nSpell == pStats->GetKnownSpell(nClass, nLevel, nCurrent[nLevel]))
                    nCurrent[nLevel]++;
                else
                    pLastUpdate->m_lstKnownSpellsToDelete[nClass + nLevel].Add(nSpell);
            }
        }
        for (nLevel = 0; nLevel < 1; nLevel++)
        {
            for (unsigned char nNew = nCurrent[nLevel];
                 nNew < pStats->GetNumberKnownSpells(nClass, nLevel); nNew++)
                pLastUpdate->m_lstKnownSpellsToAdd[nClass].Add(
                    pStats->GetKnownSpell(nClass, nLevel, nNew));
        }
    }
    for (nClass = 0; nClass < 2; nClass++)
        if (pLastUpdate->m_lstKnownSpellsToAdd[nClass].num != 0 ||
            pLastUpdate->m_lstKnownSpellsToDelete[nClass].num != 0)
            return TRUE;
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWSMessage::ComputeLastUpdate_GuiMemorizedSpells(CSWSCreature* pCreature,
    CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    return FALSE;
}
// PC 0x00595B70 GOG 0x00595BE0 Xbox 0x00270A90
void CSWSMessage::ComputeLastUpdate_StoreUpdateSpellLikeAbility(
    CSWSCreature* pCreature, CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    CSWSCreatureStats* pStats = pCreature->m_pStats;
    CExoArrayList<CSWSStats_SpellLikeAbility>* pLastAbilities =
        pLastUpdateObject->m_pSpellLikeAbilityList;
    CExoArrayList<CSWSStats_SpellLikeAbility>* pAbilities =
        pStats->m_pSpellLikeAbilityList;
    int nCount = pAbilities->num;
    if (pLastAbilities == NULL)
    {
        CExoArrayList<CSWSStats_SpellLikeAbility>* pNewAbilities =
            new CExoArrayList<CSWSStats_SpellLikeAbility>(0);
        pLastUpdateObject->m_pSpellLikeAbilityList = pNewAbilities;
        pLastAbilities = pLastUpdateObject->m_pSpellLikeAbilityList;
    }
    if (nCount != 0)
        pLastAbilities->SetSize(nCount);
    for (int nIndex = 0; nIndex < nCount; ++nIndex)
    {
        pLastAbilities->element[nIndex].m_nSpellFlags =
            pAbilities->element[nIndex].m_nSpellFlags;
        pLastAbilities->element[nIndex].m_nLevel =
            pAbilities->element[nIndex].m_nLevel;
        pLastAbilities->element[nIndex].m_nSpell =
            pAbilities->element[nIndex].m_nSpell;
    }
}
// PC 0x00595C30 GOG 0x00595CA0 Xbox 0x00276610
BOOL CSWSMessage::SendServerToPlayerUpdateCharResponse(
    CSWSPlayer* pPlayer, unsigned char nResponse, CResRef resFile)
{
    CSWSCreature* pCreature = NULL;
    CExoArrayList<CExoString> lstDirectories;
    CExoString sDirectory;
    CExoString sCharacter;
    CExoString sPlayerName;
    CResStruct cStruct;
    CResStruct cPlayerStruct;
    CResGFF* pGFF;

    switch (nResponse)
    {
    case UPDATE_CHARACTER_LOCAL:
        {
            pGFF = new CResGFF(RESTYPE_BIC, "BIC ", resFile);
            if (!pGFF->m_bLoaded)
            {
                delete pGFF;
                return FALSE;
            }
            pGFF->GetTopLevelStruct(&cStruct);
            pCreature = new CSWSCreature(OBJECT_INVALID, 1);
            CSWSCreatureStats* pLoadedStats = pCreature->m_pStats;
            int nReadResult = pLoadedStats->ReadStatsFromGff(
                    pGFF, &cStruct, &pCreature->m_cAppearanceInfo);
            if (nReadResult != 0)
            {
                delete pCreature;
                delete pGFF;
                return FALSE;
            }
            delete pGFF;
            break;
        }

    case UPDATE_CHARACTER_MODULE:
        {
            resFile.CopyToString(sCharacter);
            CResRef resModule("Module");
            pGFF = (CResGFF*)g_pExoResMan->GetResObject(resModule, RESTYPE_IFO);
            if (pGFF == NULL)
                return FALSE;
            pGFF->Demand();
            pGFF->GetTopLevelStruct(&cStruct);
            CResList lstPlayers;
            if (!pGFF->GetList(&lstPlayers, &cStruct, "Mod_PlayerList"))
            {
                pGFF->Release();
                g_pExoResMan->ReleaseResObject(pGFF);
                return FALSE;
            }
            if (!pGFF->GetListElement(&cPlayerStruct, &lstPlayers, sCharacter.AsINT()))
            {
                pGFF->Release();
                g_pExoResMan->ReleaseResObject(pGFF);
                return FALSE;
            }
            pCreature = new CSWSCreature(OBJECT_INVALID, 1);
            if (pCreature->m_pStats->ReadStatsFromGff(
                    pGFF, &cPlayerStruct, &pCreature->m_cAppearanceInfo))
            {
                delete pCreature;
                pGFF->Release();
                g_pExoResMan->ReleaseResObject(pGFF);
                return FALSE;
            }
            pGFF->Release();
            g_pExoResMan->ReleaseResObject(pGFF);
            break;
        }

    case UPDATE_CHARACTER_SERVER_VAULT:
        sPlayerName = pPlayer->GetPlayerName();
        g_pExoBase->GetDirectoryList(&lstDirectories, "SERVERVAULT:", RESTYPE_INVALID, 1, 0);
        if (!lstDirectories.Contains(sPlayerName))
            return FALSE;
        sDirectory.Format("SERVERVAULT:%s", sPlayerName.CStr());
        g_pExoResMan->AddResourceDirectory(sDirectory);
        pGFF = new CResGFF(RESTYPE_BIC, "BIC ", resFile);
        if (!pGFF->m_bLoaded)
        {
            delete pGFF;
            g_pExoResMan->RemoveResourceDirectory(sDirectory);
            return FALSE;
        }
        pGFF->GetTopLevelStruct(&cStruct);
        pCreature = new CSWSCreature(OBJECT_INVALID, 1);
        if (pCreature->m_pStats->ReadStatsFromGff(
                pGFF, &cStruct, &pCreature->m_cAppearanceInfo))
        {
            delete pCreature;
            delete pGFF;
            g_pExoResMan->RemoveResourceDirectory(sDirectory);
            return FALSE;
        }
        delete pGFF;
        g_pExoResMan->RemoveResourceDirectory(sDirectory);
        break;

    default:
        break;
    }

    if (pCreature == NULL)
        return FALSE;

    pGFF = new CResGFF;
    CResStruct* pStruct = new CResStruct;
    if (pGFF->CreateGFFFile(pStruct, "BIC ", "V2.0"))
    {
        CExoString sFile;
        CExoString sUnused;
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        pStats->SaveStats(pGFF, pStruct);
        sFile = "TEMP:temp_charfile";
        pGFF->WriteGFFFile(sFile, RESTYPE_BIC);
        g_pExoResMan->AddResourceDirectory("TEMP:");
        CExoFile* pFile = new CExoFile(sFile, RESTYPE_BIC, "rb");
        if (pFile->FileOpened())
        {
            int nFileSize = pFile->GetSize();
            unsigned char* pData = new unsigned char[nFileSize];
            pFile->Read(pData, 1, nFileSize);
            delete pFile;
            CreateWriteMessage(21, RECIPIENT_UNSPECIFIED, 1);
            WriteBYTE(nResponse, 8);
            WriteCResRef(resFile, 16);
            WriteDWORD(nFileSize, 32);
            WriteVOIDPtr(pData, nFileSize);
            g_pExoResMan->RemoveResourceDirectory("TEMP:");
            g_pExoResMan->RemoveFile(sFile, RESTYPE_BIC);
            delete[] pData;
        }
        else
        {
            delete pFile;
            delete pStruct;
            delete pGFF;
            return FALSE;
        }
    }
    else
    {
        delete pStruct;
        delete pGFF;
        return FALSE;
    }
    delete pStruct;
    delete pGFF;
    unsigned char* pMessage;
    unsigned long nMessageSize;
    if (GetWriteMessage(&pMessage, &nMessageSize))
        return SendServerToPlayerMessage(pPlayer->GetPlayerId(), MESSAGE_CHARACTER_LIST,
                                         UPDATE_CHARACTER_RESPONSE, pMessage, nMessageSize);
    return FALSE;
}
// PC 0x00596540 GOG 0x005965B0 Xbox 0x00270B20
BOOL CSWSMessage::SendServerToPlayerChatMultiLangMessage(unsigned char nType,
    unsigned long oidSpeaker, CExoLocString& lsMessage,
    unsigned long oidTarget, unsigned char nGender,
    unsigned long* pnRecipients, unsigned long nRecipientCount,
    BOOL bExcludeUnlisted, const CResRef& resSound,
    unsigned long oidSound, int nSoundVolume)
{
    Vector vSpeakerPosition;
    if (nType != CHAT_TYPE_MULTILANG)
    {
        return FALSE;
    }
    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->m_pServerExoApp->GetPlayerList();
    if (pPlayerList == NULL)
    {
        return FALSE;
    }
    CGameObject* pObject;
    CSWSArea* pArea;
    int nResult;
    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidSpeaker, &pObject) == CGameObjectArray::SUCCESS)
    {
        CSWSObject* pSpeaker = (CSWSObject*)pObject;
        pArea = pSpeaker->GetArea();
        vSpeakerPosition = pSpeaker->m_vPosition;
        nResult = 1;
    }
    else
    {
        nResult = 0;
    }
    CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
    while (pPosition != NULL && nResult == 1)
    {
        CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        if (pPlayer->GetGameObject() != NULL)
        {
            BOOL bListedRecipient = FALSE;
            BOOL bExclude = bExcludeUnlisted;
            for (unsigned long i = 0; i < nRecipientCount; i++)
            {
                if (pnRecipients[i] == pPlayer->m_nPlayerId)
                {
                    bListedRecipient = TRUE;
                    bExclude = FALSE;
                    break;
                }
            }
            Vector vDifference = pPlayer->GetGameObject()->m_vPosition -
                vSpeakerPosition;
            if (!bExclude && pArea == pPlayer->GetGameObject()->GetArea() &&
                vDifference * vDifference <=
                CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE *
                CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE)
            {
                unsigned long nPlayerId = pPlayer->m_nPlayerId;
                nResult = SendServerToPlayerChatMultiLang_Helper(
                    nPlayerId, CHAT_TYPE_MULTILANG, oidSpeaker,
                    lsMessage, oidTarget, nGender, bListedRecipient,
                    resSound, oidSound, nSoundVolume);
            }
        }
        pPlayerList->GetNext(pPosition);
    }
    return nResult;
}
// PC 0x00596730 GOG 0x005967A0 Xbox 0x00270D30
BOOL CSWSMessage::SendServerToPlayerChatStrRefMessage(unsigned char nType,
    unsigned long oidSpeaker, unsigned long nStrRef)
{
    int nResult = 1;
    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->m_pServerExoApp->GetPlayerList();
    if (pPlayerList == NULL)
    {
        return FALSE;
    }
    switch (nType)
    {
    case CHAT_STRREF_SHOUT:
        nResult &= SendServerToPlayerChat_StrRef(
            CNetLayer::PLAYERID_ALL_PLAYERS, oidSpeaker, nType, nStrRef);
        break;
    case CHAT_STRREF_TALK:
    case CHAT_STRREF_WHISPER:
        {
            CExoLinkedListNode* pPosition = NULL;
            Vector vSpeakerPosition;
            float fDistance;
            if (nType == CHAT_STRREF_TALK)
                fDistance = CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE;
            else
                fDistance = CSWSArea::MAX_OBJECT_CHATWHISPER_DISTANCE;
            CGameObject* pObject;
            CSWSArea* pArea;
            if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                    oidSpeaker, &pObject) == CGameObjectArray::SUCCESS &&
                pObject->AsSWSObject() != NULL)
            {
                pArea = pObject->AsSWSObject()->GetArea();
                vSpeakerPosition = pObject->AsSWSObject()->m_vPosition;
                pPosition = pPlayerList->GetHeadPos();
            }
            while (pPosition != NULL)
            {
                CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
                if (pPlayer->GetGameObject() != NULL)
                {
                    Vector vDifference = pPlayer->GetGameObject()->m_vPosition -
                        vSpeakerPosition;
                    if (pArea == pPlayer->GetGameObject()->GetArea() &&
                        vDifference * vDifference <= fDistance * fDistance)
                    {
                        unsigned long nPlayerId = pPlayer->m_nPlayerId;
                        nResult &= SendServerToPlayerChat_StrRef(
                            nPlayerId, oidSpeaker, nType, nStrRef);
                    }
                }
                pPlayerList->GetNext(pPosition);
            }
        }
        break;
    default:
        nResult = 0;
        break;
    }
    return nResult;
}
// PC 0x00596930 GOG 0x005969A0 Xbox 0x00270F50
BOOL CSWSMessage::SendServerToPlayerChatMessage(unsigned char nType,
    unsigned long oidSpeaker, CExoString sMessage, unsigned long nPlayerId,
    const CExoString& sTargetName)
{
    CExoLinkedListNode* pPosition;
    CGameObject* pShoutObject;
    int nResult = 1;
    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList == NULL)
    {
        return FALSE;
    }
    switch (nType)
    {
    case CHAT_SERVER_TELL:
        SendServerToPlayerChat_ServerTell(nPlayerId, sMessage);
        break;
    case CHAT_TELL:
        {
            CSWSPlayer* pSpeaker =
                g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(
                    oidSpeaker);
            if (pSpeaker != NULL && nPlayerId != pSpeaker->GetPlayerId())
            {
                nResult &= SendServerToPlayerChat_Tell(pSpeaker->GetPlayerId(),
                    oidSpeaker, sMessage);
            }
            nResult &= SendServerToPlayerChat_Tell(nPlayerId, oidSpeaker,
                sMessage);
        }
        break;
    case CHAT_SHOUT:
        {
            nResult &= SendServerToPlayerChat_Shout(
                CNetLayer::PLAYERID_ALL_PLAYERS, oidSpeaker, sMessage);
            if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                    oidSpeaker, &pShoutObject) == CGameObjectArray::SUCCESS &&
                pShoutObject != NULL)
            {
                ((CSWSObject*)pShoutObject)->BroadcastDialog(sMessage,
                    CSWSArea::MAX_OBJECT_VISIBLE_DISTANCE, 0);
            }
        }
        break;
    case CHAT_TALK:
        {
            Vector vSpeakerPosition;
            CGameObject* pObject;
            CSWSArea* pArea;
            if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                    oidSpeaker, &pObject) == CGameObjectArray::SUCCESS &&
                pObject != NULL)
            {
                pArea = ((CSWSObject*)pObject)->GetArea();
                vSpeakerPosition = ((CSWSObject*)pObject)->m_vPosition;
                ((CSWSObject*)pObject)->BroadcastDialog(sMessage,
                    CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE, 0);
            }
            else
            {
                nResult = 0;
            }
            pPosition = pPlayerList->GetHeadPos();
            while (pPosition != NULL && nResult == 1)
            {
                CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
                if (pPlayer->GetGameObject() != NULL)
                {
                    CSWSObject* pPlayerObject = pPlayer->GetGameObject();
                    Vector vDifference(
                        pPlayerObject->m_vPosition.m_fX - vSpeakerPosition.m_fX,
                        pPlayerObject->m_vPosition.m_fY - vSpeakerPosition.m_fY,
                        pPlayerObject->m_vPosition.m_fZ - vSpeakerPosition.m_fZ);
                    if (pArea == pPlayer->GetGameObject()->GetArea() &&
                        vDifference * vDifference <=
                        CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE *
                        CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE)
                    {
                        nResult &= SendServerToPlayerChat_Talk(
                            pPlayer->GetPlayerId(), oidSpeaker, sMessage);
                    }
                }
                pPlayerList->GetNext(pPosition);
            }
        }
        break;
    case CHAT_WHISPER:
        {
            Vector vSpeakerPosition;
            CGameObject* pObject;
            CSWSArea* pArea;
            if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                    oidSpeaker, &pObject) == CGameObjectArray::SUCCESS &&
                pObject->AsSWSCreature() != NULL)
            {
                pArea = pObject->AsSWSCreature()->GetArea();
                vSpeakerPosition = pObject->AsSWSCreature()->m_vPosition;
                ((CSWSObject*)pObject)->BroadcastDialog(sMessage,
                    CSWSArea::MAX_OBJECT_CHATWHISPER_DISTANCE, 0);
            }
            else
            {
                nResult = 0;
            }
            pPosition = pPlayerList->GetHeadPos();
            while (pPosition != NULL && nResult == 1)
            {
                CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
                if (pPlayer->GetGameObject() != NULL)
                {
                    CSWSObject* pPlayerObject = pPlayer->GetGameObject();
                    Vector vDifference(
                        pPlayerObject->m_vPosition.m_fX - vSpeakerPosition.m_fX,
                        pPlayerObject->m_vPosition.m_fY - vSpeakerPosition.m_fY,
                        pPlayerObject->m_vPosition.m_fZ - vSpeakerPosition.m_fZ);
                    if (pArea == pPlayer->GetGameObject()->GetArea() &&
                        vDifference * vDifference <=
                        CSWSArea::MAX_OBJECT_CHATWHISPER_DISTANCE *
                        CSWSArea::MAX_OBJECT_CHATWHISPER_DISTANCE)
                    {
                        nResult &= SendServerToPlayerChat_Whisper(
                            pPlayer->GetPlayerId(), oidSpeaker, sMessage);
                    }
                }
                pPlayerList->GetNext(pPosition);
            }
        }
        break;
    case CHAT_DIALOG:
        {
            CGameObject* pObject;
            if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                    oidSpeaker, &pObject) == CGameObjectArray::SUCCESS &&
                pObject != NULL)
            {
                ((CSWSObject*)pObject)->BroadcastDialog(sMessage,
                    CSWSArea::MAX_OBJECT_CHATTALKSILENT_DISTANCE, 1);
            }
        }
        break;
    case CHAT_DIALOG_SHOUT:
        {
            CGameObject* pObject;
            if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                    oidSpeaker, &pObject) == CGameObjectArray::SUCCESS &&
                pObject != NULL)
            {
                ((CSWSObject*)pObject)->BroadcastDialog(sMessage,
                    CSWSArea::MAX_OBJECT_CHATSHOUTSILENT_DISTANCE, 0);
            }
        }
        break;
    case CHAT_PARTY:
        {
            CSWSFaction* pFaction = g_pAppManager->GetServerExoApp()->
                GetClientObjectByObjectId(oidSpeaker)->GetGameObject()->
                AsSWSCreature()->GetFaction();
            if (pFaction != NULL)
            {
                pFaction->SendChatMessage(oidSpeaker, sMessage);
            }
        }
        break;
    default:
        nResult = 0;
        break;
    }
    return nResult;
}

// Dead code: not in the PC executable
void CSWSMessage::WriteGameObjUpdate_WriteInventorySlotDelete(
    CSWSCreature* pCreature, unsigned long nSlot)
{
    WriteCHAR(GAME_OBJECT_RECORD_DELETE, 8);
    WriteOBJECTIDServer(CGameObjectArray::INVALIDOBJID);
    WriteDWORD(nSlot, 32);
    if (nSlot == INVENTORY_SLOT_RIGHTHAND || nSlot == INVENTORY_SLOT_LEFTHAND)
    {
        WriteBOOL(pCreature->GetLastInstantEquip(nSlot));
    }
}
// PC 0x00596E90 GOG 0x00596F00 Xbox 0x00271530
BOOL CSWSMessage::SendServerToPlayerQuickChatMessage(unsigned long oidSpeaker,
    unsigned short nQuickChat)
{
    int nResult = 1;
    CSWSArea* pArea = NULL;
    Vector vSpeakerPosition;
    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList == NULL)
    {
        return FALSE;
    }
    CGameObject* pObject;
    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidSpeaker, &pObject) == CGameObjectArray::SUCCESS)
    {
        if (pObject->AsSWSCreature() != NULL)
        {
            pArea = pObject->AsSWSCreature()->GetArea();
            vSpeakerPosition = pObject->AsSWSCreature()->m_vPosition;
        }
        else
        {
            nResult = 0;
        }
    }
    else
    {
        nResult = 0;
    }
    CExoLinkedListNode* pPosition = pPlayerList->GetHeadPos();
    while (pPosition != NULL && nResult == 1)
    {
        CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        if (pPlayer->GetGameObject() != NULL)
        {
            Vector vDifference = pPlayer->GetGameObject()->m_vPosition -
                vSpeakerPosition;
            if (pArea == pPlayer->GetGameObject()->GetArea() &&
                vDifference * vDifference <=
                CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE *
                CSWSArea::MAX_OBJECT_CHATTALK_DISTANCE)
            {
                nResult &= SendServerToPlayerQuickChat(pPlayer->GetPlayerId(),
                    oidSpeaker, nQuickChat);
            }
        }
        pPlayerList->GetNext(pPosition);
    }
    return nResult;
}
// PC 0x00597040 GOG 0x005970B0 Xbox 0x00271700
void CSWSMessage::WriteGameObjUpdate_UpdateAppearance(
    CSWSObject* pObject, CLastUpdateObject* pLastUpdateObject,
    unsigned long nAppearanceMask)
{
    unsigned long oidObject = pObject->m_nId;
    if (pObject->m_nObjectType != CGameObject::OBJECT_TYPE_CREATURE)
    {
        return;
    }
    CSWSCreature* pCreature = (CSWSCreature*)pObject;
    WriteCHAR(GAME_OBJECT_RECORD_APPEARANCE, 8);
    WriteBYTE(CGameObject::OBJECT_TYPE_CREATURE, 8);
    WriteOBJECTIDServer(oidObject);
    WriteWORD(nAppearanceMask, 16);
    if (nAppearanceMask & APPEARANCE_UPDATE_NAME)
    {
        WriteCExoLocStringServer(pCreature->GetStats()->m_lsFirstName, 0);
        WriteCExoLocStringServer(pCreature->GetStats()->m_lsLastName, 0);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_TYPE)
    {
        WriteWORD(pCreature->m_cAppearanceInfo.m_nAppearance, 16);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_PART0)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearancePart0, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_PART1)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearancePart1, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_PART6)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearancePart6, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_STATE)
    {
        WriteBOOL(pCreature->m_cAppearanceInfo.m_bUseBackupHead);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_VARIANT)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearanceHead, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_PART7)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearancePart7, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_PART8)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearancePart8, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_PART2)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearancePart2, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_PART3)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearancePart3, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_PART4)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearancePart4, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_PART5)
    {
        WriteBYTE(pCreature->m_cAppearanceInfo.m_nAppearancePart5, 8);
    }
    if (nAppearanceMask & APPEARANCE_UPDATE_FLAGS)
    {
        unsigned short nSoundSetFile = pCreature->m_nSoundSetFile;
        WriteWORD(nSoundSetFile, 16);
    }

    unsigned char nSlotUpdates = 0;
    if (nAppearanceMask == APPEARANCE_UPDATE_ALL)
    {
        nSlotUpdates = 4;
        if (pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_ARMOUR) != NULL)
            nSlotUpdates++;
        if (pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_HEAD) != NULL)
            nSlotUpdates++;
        if (pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_LEFTHAND) != NULL)
            nSlotUpdates++;
        if (pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) != NULL)
            nSlotUpdates++;
        WriteBYTE(nSlotUpdates, 8);
        WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_ARMOUR);
        WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_HEAD);
        WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_LEFTHAND);
        WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_RIGHTHAND);

        CSWSItem* pItem;
        pItem = pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_ARMOUR);
        if (pItem != NULL)
            WriteGameObjUpdate_WriteInventorySlotAdd(pCreature, pItem, INVENTORY_SLOT_ARMOUR);
        pItem = pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_HEAD);
        if (pItem != NULL)
            WriteGameObjUpdate_WriteInventorySlotAdd(pCreature, pItem, INVENTORY_SLOT_HEAD);
        pItem = pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
        if (pItem != NULL)
            WriteGameObjUpdate_WriteInventorySlotAdd(pCreature, pItem, INVENTORY_SLOT_LEFTHAND);
        pItem = pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        if (pItem != NULL)
            WriteGameObjUpdate_WriteInventorySlotAdd(pCreature, pItem, INVENTORY_SLOT_RIGHTHAND);
        pCreature->SetLastInstantEquip(INVENTORY_SLOT_RIGHTHAND, FALSE);
        pCreature->SetLastInstantEquip(INVENTORY_SLOT_LEFTHAND, FALSE);
    }
    else if (nAppearanceMask & APPEARANCE_UPDATE_EQUIPMENT)
    {
        CExoArrayList<unsigned long> lstSlotsToAdd;
        if (pCreature->m_cAppearanceInfo.m_oidAppearanceLeftHand != pLastUpdateObject->m_oidAppearanceLeftHand)
        {
            if (pCreature->m_cAppearanceInfo.m_oidAppearanceLeftHand == OBJECT_INVALID)
                nSlotUpdates++;
            else
                nSlotUpdates += 2;
        }
        if (pCreature->m_cAppearanceInfo.m_oidAppearanceRightHand != pLastUpdateObject->m_oidAppearanceRightHand)
        {
            if (pCreature->m_cAppearanceInfo.m_oidAppearanceRightHand == OBJECT_INVALID)
                nSlotUpdates++;
            else
                nSlotUpdates += 2;
        }
        if (pCreature->m_cAppearanceInfo.m_nAppearance != pLastUpdateObject->m_nAppearance ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart1 != pLastUpdateObject->m_nAppearancePart1 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart0 != pLastUpdateObject->m_nAppearancePart0 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart2 != pLastUpdateObject->m_nAppearancePart2 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart3 != pLastUpdateObject->m_nAppearancePart3 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart4 != pLastUpdateObject->m_nAppearancePart4 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart5 != pLastUpdateObject->m_nAppearancePart5)
        {
            nSlotUpdates += 2;
            if (pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_HEAD) != NULL)
                nSlotUpdates++;
            if (pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_ARMOUR) != NULL)
                nSlotUpdates++;
        }
        else
        {
            if (pCreature->m_cAppearanceInfo.m_oidAppearanceArmour != pLastUpdateObject->m_oidAppearanceArmour)
            {
                if (pCreature->m_cAppearanceInfo.m_oidAppearanceArmour == OBJECT_INVALID)
                    nSlotUpdates++;
                else
                    nSlotUpdates += 2;
            }
            if (pCreature->m_cAppearanceInfo.m_oidAppearanceHead != pLastUpdateObject->m_oidAppearanceHead)
            {
                if (pCreature->m_cAppearanceInfo.m_oidAppearanceHead == OBJECT_INVALID)
                    nSlotUpdates++;
                else
                    nSlotUpdates += 2;
            }
        }
        BOOL bResetRightHand = FALSE;
        BOOL bResetLeftHand = FALSE;
        WriteBYTE(nSlotUpdates, 8);
        if (pCreature->m_cAppearanceInfo.m_oidAppearanceLeftHand != pLastUpdateObject->m_oidAppearanceLeftHand)
        {
            if (pCreature->m_cAppearanceInfo.m_oidAppearanceLeftHand == OBJECT_INVALID)
            {
                WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_LEFTHAND);
            }
            else
            {
                WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_LEFTHAND);
                lstSlotsToAdd.Add(INVENTORY_SLOT_LEFTHAND);
            }
            bResetLeftHand = TRUE;
        }
        if (pCreature->m_cAppearanceInfo.m_oidAppearanceRightHand != pLastUpdateObject->m_oidAppearanceRightHand)
        {
            if (pCreature->m_cAppearanceInfo.m_oidAppearanceRightHand == OBJECT_INVALID)
            {
                WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_RIGHTHAND);
            }
            else
            {
                WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_RIGHTHAND);
                lstSlotsToAdd.Add(INVENTORY_SLOT_RIGHTHAND);
            }
            bResetRightHand = TRUE;
        }
        if (pCreature->m_cAppearanceInfo.m_nAppearance != pLastUpdateObject->m_nAppearance ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart1 != pLastUpdateObject->m_nAppearancePart1 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart0 != pLastUpdateObject->m_nAppearancePart0 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart2 != pLastUpdateObject->m_nAppearancePart2 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart3 != pLastUpdateObject->m_nAppearancePart3 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart4 != pLastUpdateObject->m_nAppearancePart4 ||
            pCreature->m_cAppearanceInfo.m_nAppearancePart5 != pLastUpdateObject->m_nAppearancePart5)
        {
            WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_ARMOUR);
            WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_HEAD);
            CSWSItem* pItem = pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_HEAD);
            if (pItem != NULL)
                WriteGameObjUpdate_WriteInventorySlotAdd(pCreature, pItem, INVENTORY_SLOT_HEAD);
            pItem = pCreature->GetInventory()->GetItemInSlot(INVENTORY_SLOT_ARMOUR);
            if (pItem != NULL)
                WriteGameObjUpdate_WriteInventorySlotAdd(pCreature, pItem, INVENTORY_SLOT_ARMOUR);
        }
        else
        {
            if (pCreature->m_cAppearanceInfo.m_oidAppearanceArmour != pLastUpdateObject->m_oidAppearanceArmour)
            {
                if (pCreature->m_cAppearanceInfo.m_oidAppearanceArmour == OBJECT_INVALID)
                {
                    WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_ARMOUR);
                }
                else
                {
                    WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_ARMOUR);
                    lstSlotsToAdd.Add(INVENTORY_SLOT_ARMOUR);
                }
            }
            if (pCreature->m_cAppearanceInfo.m_oidAppearanceHead != pLastUpdateObject->m_oidAppearanceHead)
            {
                if (pCreature->m_cAppearanceInfo.m_oidAppearanceHead == OBJECT_INVALID)
                {
                    WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_HEAD);
                }
                else
                {
                    WriteGameObjUpdate_WriteInventorySlotDelete(pCreature, INVENTORY_SLOT_HEAD);
                    lstSlotsToAdd.Add(INVENTORY_SLOT_HEAD);
                }
            }
        }
        for (int nSlot = 0; nSlot < lstSlotsToAdd.num; nSlot++)
        {
            CSWSItem* pItem = pCreature->GetInventory()->GetItemInSlot(lstSlotsToAdd[nSlot]);
            WriteGameObjUpdate_WriteInventorySlotAdd(pCreature, pItem,
                lstSlotsToAdd[nSlot]);
        }
        if (bResetRightHand)
            pCreature->SetLastInstantEquip(INVENTORY_SLOT_RIGHTHAND, FALSE);
        if (bResetLeftHand)
            pCreature->SetLastInstantEquip(INVENTORY_SLOT_LEFTHAND, FALSE);
    }
}

// Dead code: not in the PC executable
int CSWSMessage::ComputeGameObjectUpdateForYourself(CSWSPlayer* pPlayer,
    CSWSObject* pPlayerObject, CGameObjectArray* pObjectArray,
    unsigned long oidObject)
{
    ComputeGameObjectUpdateForObject(pPlayer, pPlayerObject, pObjectArray,
        oidObject);
    return 0;
}
// PC 0x00597960 GOG 0x005979D0 Xbox 0x00271FF0
void CSWSMessage::WriteGameObjUpdate_MinorGUIPanels(CSWSPlayer* pPlayer)
{

    CExoArrayList<unsigned long> lstObjectIds;
    CSWSObject* pObject = pPlayer->GetGameObject();
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        unsigned long nUpdateRequired =
            pPlayer->m_pCharSheetGUI->ComputeCharacterSheetUpdateRequired(pPlayer);
        if (nUpdateRequired != 0)
        {
            WriteGameObjUpdate_CharacterSheet(pPlayer, nUpdateRequired);
        }
    }
}
// PC 0x005979F0 GOG 0x00597A60 Xbox 0x00272040
void CSWSMessage::TestPlayerUpdateDifferences(CSWSPlayer* pPlayer,
    CSWSPlayerLastUpdateObject* pPlayerLastUpdate,
    CLastUpdateObject* pLastUpdateObject, unsigned long& nUpdateMask)
{
    CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
    if (pCreature != NULL)
    {
        if (pPlayerLastUpdate->m_nGuiSkills != ComputeLastUpdate_GuiSkills(pCreature))
            nUpdateMask |= PLAYER_UPDATE_GUI_SKILLS;
        if (pPlayerLastUpdate->m_nPlayerState != ComputeLastUpdate_PlayerState(pCreature))
            nUpdateMask |= PLAYER_UPDATE_STATE;
        if (ComputeLastUpdate_GuiKnownSpells(pCreature, pPlayerLastUpdate))
            nUpdateMask |= PLAYER_UPDATE_KNOWN_SPELLS;
        if (ComputeLastUpdate_GuiKnownSpellUses(pCreature, pPlayerLastUpdate))
            nUpdateMask |= PLAYER_UPDATE_KNOWN_SPELL_USES;
        if (ComputeLastUpdate_ActionQueue(pCreature, pPlayerLastUpdate))
            nUpdateMask |= PLAYER_UPDATE_ACTION_QUEUE;
        if (ComputeVisibilityLists(pCreature, pPlayerLastUpdate))
            nUpdateMask |= PLAYER_UPDATE_VISIBILITY;
        if (ComputeLastUpdate_GuiFeats(pCreature, pPlayerLastUpdate))
            nUpdateMask |= PLAYER_UPDATE_GUI_FEATS;

        if (pCreature->GetGold() != pPlayerLastUpdate->m_nGold ||
            pCreature->GetComponent() != pPlayerLastUpdate->m_nComponent ||
            pCreature->GetChemical() != pPlayerLastUpdate->m_nChemical ||
            pPlayerLastUpdate->m_nArmorClass != pCreature->GetArmorClass() ||
            pPlayerLastUpdate->m_nEncumbranceState != pCreature->m_nEncumbranceState ||
            pCreature->m_bLastPickupFailed == TRUE ||
            pPlayerLastUpdate->m_nExperience != pCreature->m_pStats->m_nExperience ||
            pPlayerLastUpdate->m_bCanLevelUp != pCreature->m_pStats->CanLevelUp() ||
            pPlayerLastUpdate->m_nLevel != pCreature->m_pStats->GetLevel(0))
            nUpdateMask |= PLAYER_UPDATE_CHARACTER;

        if (pLastUpdateObject != NULL && pCreature->m_pStats != NULL)
        {
            if (pCreature->m_pStats->m_nStrengthBase != pLastUpdateObject->m_nStrengthBase ||
                pCreature->m_pStats->m_nDexterityBase != pLastUpdateObject->m_nDexterityBase ||
                pCreature->m_pStats->m_nConstitutionBase != pLastUpdateObject->m_nConstitutionBase ||
                pCreature->m_pStats->m_nIntelligenceBase != pLastUpdateObject->m_nIntelligenceBase ||
                pCreature->m_pStats->m_nWisdomBase != pLastUpdateObject->m_nWisdomBase ||
                pCreature->m_pStats->m_nCharismaBase != pLastUpdateObject->m_nCharismaBase)
                nUpdateMask |= PLAYER_UPDATE_ABILITIES;

            if (pCreature->m_pStats->GetSTRStat() != pLastUpdateObject->m_nStrength ||
                pCreature->m_pStats->GetDEXStat() != pLastUpdateObject->m_nDexterity ||
                pCreature->m_pStats->GetCONStat() != pLastUpdateObject->m_nConstitution ||
                pCreature->m_pStats->GetINTStat() != pLastUpdateObject->m_nIntelligence ||
                pCreature->m_pStats->GetWISStat() != pLastUpdateObject->m_nWisdom ||
                pCreature->m_pStats->GetCHAStat() != pLastUpdateObject->m_nCharisma)
                nUpdateMask |= PLAYER_UPDATE_ABILITIES;

            for (int nSkill = 0; nSkill < g_pRules->m_nNumSkills; ++nSkill)
            {
                if ((unsigned char)pCreature->m_pStats->GetSkillRank(nSkill, NULL, 1) !=
                    pLastUpdateObject->m_nSkillBase[nSkill])
                    nUpdateMask |= PLAYER_UPDATE_SKILLS;
                if ((unsigned char)pCreature->m_pStats->GetSkillRank(nSkill, NULL, 0) !=
                    pLastUpdateObject->m_nSkill[nSkill])
                    nUpdateMask |= PLAYER_UPDATE_SKILLS;
            }

            if (pCreature->GetPortrait() != pLastUpdateObject->m_resRef ||
                pCreature->GetPortraitId() != pLastUpdateObject->m_nPortraitId)
                nUpdateMask |= PLAYER_UPDATE_PORTRAIT;
            if (pLastUpdateObject->m_nBaseMaxHitPoints != (short)pCreature->m_nMaxHitPoints ||
                pLastUpdateObject->m_nCurrentHitPoints != pCreature->GetCurrentHitPoints(0) ||
                pLastUpdateObject->m_nTemporaryHitPoints != (short)pCreature->m_nTemporaryHitPoints ||
                pLastUpdateObject->m_nMaxHitPoints != pCreature->GetMaxHitPoints(1))
                nUpdateMask |= PLAYER_UPDATE_HIT_POINTS;
            if (pLastUpdateObject->m_nForcePoints != pCreature->m_pStats->m_nForcePoints ||
                pLastUpdateObject->m_nCurrentForcePoints !=
                    pCreature->m_pStats->GetCurrentForcePoints() ||
                pLastUpdateObject->m_nTemporaryForcePoints != pCreature->m_pStats->m_nTemporaryForcePoints ||
                pLastUpdateObject->m_nMaxForcePoints != pCreature->GetMaxForcePoints())
                nUpdateMask |= PLAYER_UPDATE_FORCE_POINTS;
        }
        if (ComputeLastUpdate_CompareSpellLikeAbility(pCreature, pPlayerLastUpdate))
            nUpdateMask |= PLAYER_UPDATE_SPELL_LIKE_ABILITIES;
    }
}

// Dead code: not in the PC executable
void CSWSMessage::AddAreaOfEffectObjectToMessage(CSWSAreaOfEffectObject* pObject)
{
    WriteINT(pObject->m_nAreaEffectId, 32);
    WriteOBJECTIDServer(pObject->m_oidLinkedToObj);
}
template <class T> inline int ListNum(const CExoArrayList<T>& lst)
{
    return lst.num;
}
// PC 0x00597DA0 GOG 0x00597E10 Xbox 0x002723F0
void CSWSMessage::WriteGameObjUpdate_PlayerUpdate(CSWSPlayer* pPlayer,
    CSWSPlayerLastUpdateObject* pPlayerLastUpdate,
    CLastUpdateObject* pLastUpdateObject, unsigned long nUpdateMask)
{
    CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
    if (pCreature != NULL)
    {
        WriteCHAR(GAME_OBJECT_RECORD_PLAYER_INFO, 8);
        WriteOBJECTIDServer(pCreature->GetId());
        WriteDWORD(nUpdateMask, 32);
        if (nUpdateMask & PLAYER_UPDATE_CHARACTER)
        {
            WriteSHORT(pCreature->GetArmorClass(), 16);
            WriteDWORD(pCreature->GetGold(), 32);
            WriteINT(pCreature->GetComponent(), 32);
            WriteINT(pCreature->GetChemical(), 32);
            WriteINT(pCreature->GetEncumbranceState(), 32);
            WriteBOOL(pCreature->GetStats()->CanLevelUp());
            WriteDWORD(pCreature->GetStats()->GetExperience(), 32);
            if (pCreature->GetStats()->CanLevelUp() == 1)
            {
                unsigned short nSkillPoints = pCreature->GetStats()->m_nSkillPoints;
                WriteWORD(nSkillPoints, 16);
                for (unsigned char nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
                    WriteCHAR(pCreature->GetStats()->GetSkillRank(nSkill, NULL, 1), 8);
                unsigned char nStartingPackage = pCreature->GetStats()->m_nStartingPackage;
                WriteBYTE(nStartingPackage, 8);
                WriteBYTE(pCreature->GetStats()->GetNumClasses() - 1, 8);
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_GUI_SKILLS)
            WriteWORD(ComputeLastUpdate_GuiSkills(pCreature), 16);
        if (nUpdateMask & PLAYER_UPDATE_STATE)
        {
            unsigned short nPlayerState = ComputeLastUpdate_PlayerState(pCreature);
            WriteWORD(nPlayerState, 16);
        }
        if (nUpdateMask & PLAYER_UPDATE_RESERVED_CLASS_SPELL_MASKS)
        {
            unsigned short anSpellMasks[CSWSCreatureStats::MAX_CLASSES];
            unsigned char abClassChanged[CSWSCreatureStats::MAX_CLASSES];
            for (int i = 0; i < CSWSCreatureStats::MAX_CLASSES; i++)
            {
                abClassChanged[i] = 0;
                anSpellMasks[i] = 0;
            }
            unsigned char nChanged = 0;
            for (int i = 0; i < pCreature->GetStats()->GetNumClasses(); i++)
            {
                if (anSpellMasks[i] != 0)
                {
                    abClassChanged[i] = 1;
                    nChanged++;
                }
            }
            WriteBYTE(nChanged, 8);
            for (int i = 0; i < pCreature->GetStats()->GetNumClasses(); i++)
            {
                if (abClassChanged[i])
                {
                    WriteBYTE(i, 8);
                    WriteWORD(anSpellMasks[i], 16);
                    for (int nLevel = 1; nLevel < CSWSCreatureStats_ClassInfo::NUM_SPELL_LEVELS; nLevel++)
                    {
                        if (anSpellMasks[i] & (1 << nLevel))
                            WriteBYTE(pCreature->GetStats()->GetSpellsPerDayLeft(i, nLevel), 8);
                    }
                }
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_KNOWN_SPELLS)
        {
            for (int nClass = 0; nClass < CSWSCreatureStats::MAX_CLASSES; nClass++)
            {
                int nSpellsRemoved = ListNum(pPlayerLastUpdate->m_lstKnownSpellsToDelete[nClass]);
                WriteWORD(nSpellsRemoved, 16);
                for (unsigned char i = 0; i < ListNum(pPlayerLastUpdate->m_lstKnownSpellsToDelete[nClass]); i++)
                    WriteDWORD(pPlayerLastUpdate->m_lstKnownSpellsToDelete[nClass][i], 32);
                int nSpellsAdded = ListNum(pPlayerLastUpdate->m_lstKnownSpellsToAdd[nClass]);
                WriteWORD(nSpellsAdded, 16);
                for (unsigned char i = 0; i < ListNum(pPlayerLastUpdate->m_lstKnownSpellsToAdd[nClass]); i++)
                    WriteDWORD(pPlayerLastUpdate->m_lstKnownSpellsToAdd[nClass][i], 32);
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_RESERVED_SPELL_LISTS)
        {
            for (int nClass = 0; nClass < CSWSCreatureStats::MAX_CLASSES; nClass++)
            {
                WriteWORD(0, 16);
                WriteWORD(0, 16);
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_KNOWN_SPELL_USES)
        {
            unsigned short anSpellMasks[CSWSCreatureStats::MAX_CLASSES];
            unsigned char abClassChanged[CSWSCreatureStats::MAX_CLASSES];
            for (int i = 0; i < CSWSCreatureStats::MAX_CLASSES; i++)
            {
                abClassChanged[i] = 0;
                anSpellMasks[i] = 0;
            }
            unsigned char nChanged = 0;
            for (int i = 0; i < pCreature->GetStats()->GetNumClasses(); i++)
            {
                if (CSWClass::IsJedi(pCreature->GetStats()->GetClass(i)))
                {
                    unsigned char nKnownUses = pPlayerLastUpdate->GetKnownSpellUsesLeft(i, 0);
                    if (nKnownUses != pCreature->GetStats()->GetSpellsPerDayLeft(i, 0))
                        anSpellMasks[i] |= PLAYER_SPELL_USES_LEVEL_ZERO;
                    if (anSpellMasks[i] != 0)
                    {
                        abClassChanged[i] = 1;
                        nChanged++;
                    }
                }
            }
            WriteBYTE(nChanged, 8);
            for (int i = 0; i < pCreature->GetStats()->GetNumClasses(); i++)
            {
                if (abClassChanged[i])
                {
                    WriteBYTE(i, 8);
                    unsigned short nSpellMask = anSpellMasks[i];
                    WriteWORD(nSpellMask, 16);
                    if (nSpellMask & PLAYER_SPELL_USES_LEVEL_ZERO)
                        WriteBYTE(pCreature->GetStats()->GetSpellsPerDayLeft(i, 0), 8);
                }
            }
            for (int i = 0; i < pCreature->GetStats()->GetNumClasses(); i++)
            {
                if (CSWClass::IsJedi(pCreature->GetStats()->GetClass(i)))
                {
                    unsigned char nUsesLeft = pCreature->GetStats()->GetSpellsPerDayLeft(i, 0);
                    pPlayerLastUpdate->SetKnownSpellUsesLeft(i, 0, nUsesLeft);
                }
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_GUI_FEATS)
        {
            CExoArrayList<unsigned short> lstFeats;
            CExoArrayList<unsigned char> lstChanges;
            int i;
            unsigned short nFeat;
            for (i = 0; (unsigned short)i < (unsigned short)pCreature->GetStats()->GetNumFeats(); i++)
            {
                nFeat = pCreature->GetStats()->GetFeat(i);
                BOOL bFound = FALSE;
                int j = 0;
                if (ListNum(pPlayerLastUpdate->m_lstFeats) > 0)
                {
                    do
                    {
                        if (pPlayerLastUpdate->m_lstFeats[j] == nFeat)
                            bFound = TRUE;
                        j++;
                    } while (j < ListNum(pPlayerLastUpdate->m_lstFeats));
                }
                if (!bFound)
                {
                    lstChanges.Add(PLAYER_FEAT_ADD);
                    lstFeats.Add(nFeat);
                }
            }
            for (i = 0; i < ListNum(pPlayerLastUpdate->m_lstFeats); i++)
            {
                nFeat = pPlayerLastUpdate->m_lstFeats[i];
                BOOL bFound = FALSE;
                for (unsigned short j = 0; j < (unsigned short)pCreature->GetStats()->GetNumFeats(); j++)
                    if (pCreature->GetStats()->GetFeat(j) == nFeat)
                        bFound = TRUE;
                if (!bFound)
                {
                    lstChanges.Add(PLAYER_FEAT_DELETE);
                    lstFeats.Add(nFeat);
                }
            }
            for (i = 0; (unsigned short)i < (unsigned short)ListNum(pCreature->GetStats()->m_lstBonusFeats); i++)
            {
                nFeat = pCreature->GetStats()->GetBonusFeat(i);
                BOOL bFound = FALSE;
                int j = 0;
                if (ListNum(pPlayerLastUpdate->m_lstBonusFeats) > 0)
                {
                    do
                    {
                        if (pPlayerLastUpdate->m_lstBonusFeats[j] == nFeat)
                            bFound = TRUE;
                        j++;
                    } while (j < ListNum(pPlayerLastUpdate->m_lstBonusFeats));
                }
                if (!bFound)
                {
                    lstChanges.Add(PLAYER_BONUS_FEAT_ADD);
                    lstFeats.Add(nFeat);
                }
            }
            for (i = 0; i < ListNum(pPlayerLastUpdate->m_lstBonusFeats); i++)
            {
                nFeat = pPlayerLastUpdate->m_lstBonusFeats[i];
                BOOL bFound = FALSE;
                for (unsigned short j = 0; j < (unsigned short)ListNum(pCreature->GetStats()->m_lstBonusFeats); j++)
                    if (pCreature->GetStats()->GetBonusFeat(j) == nFeat)
                        bFound = TRUE;
                if (!bFound)
                {
                    lstChanges.Add(PLAYER_BONUS_FEAT_DELETE);
                    lstFeats.Add(nFeat);
                }
            }
            WriteWORD(ListNum(lstChanges), 16);
            for (i = 0; i < ListNum(lstChanges); i++)
            {
                WriteCHAR(lstChanges[i], 8);
                WriteWORD(lstFeats[i], 16);
            }
            CExoArrayList<CFeatUseListEntry*>* pFeatUses = &pCreature->GetStats()->m_lstFeatUses;
            int nFeatUses = ListNum(*pFeatUses);
            WriteWORD(nFeatUses, 16);
            for (i = 0; i < ListNum(*pFeatUses); i++)
            {
                WriteWORD((*pFeatUses)[i]->m_nFeat, 16);
                WriteBYTE(pCreature->GetStats()->GetFeatRemainingUses((*pFeatUses)[i]->m_nFeat), 8);
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_ACTION_QUEUE)
        {
            CExoArrayList<unsigned char> lstChanges;
            CExoArrayList<unsigned char> lstActions;
            int i;
            int j;
            CSWActionNode* pNode = pCreature->m_pActionQueue;
            for (i = 0; i < 10; i++)
            {
                CSWActionNode* pAction = &pPlayerLastUpdate->m_aActions[i];
                if (pAction->m_nActionId != 0xFFFF)
                {
                    BOOL bFound = FALSE;
                    for (j = 0; j < 10; j++)
                    {
                        if (pNode[j].m_nGroupActionId == pAction->m_nGroupActionId &&
                            pNode[j].m_nActionId == pAction->m_nActionId &&
                            pNode[j].m_nActionType == pAction->m_nActionType)
                        {
                            bFound = TRUE;
                            break;
                        }
                    }
                    if (!bFound)
                    {
                        lstChanges.Add(PLAYER_ACTION_DELETE);
                        lstActions.Add(i);
                    }
                }
            }
            for (i = 0; i < 10; i++)
            {
                CSWActionNode* pAction = &pCreature->m_pActionQueue[i];
                if (pAction->m_nActionId != 0xFFFF)
                {
                    BOOL bFound = FALSE;
                    for (j = 0; j < 10; j++)
                    {
                        if (pAction->m_nGroupActionId == pPlayerLastUpdate->m_aActions[j].m_nGroupActionId &&
                            pAction->m_nActionId == pPlayerLastUpdate->m_aActions[j].m_nActionId &&
                            pAction->m_nActionType == pPlayerLastUpdate->m_aActions[j].m_nActionType)
                        {
                            bFound = TRUE;
                            break;
                        }
                    }
                    if (!bFound)
                    {
                        if (pAction->m_nGroupActionId == ::ACTION_INVALID &&
                            pAction->m_nActionType != 0xFFFF)
                        {
                            lstChanges.Add(PLAYER_ACTION_SPELL);
                            lstActions.Add(i);
                        }
                        else
                        {
                            lstChanges.Add(PLAYER_ACTION_ADD);
                            lstActions.Add(i);
                        }
                    }
                }
            }
            WriteBYTE(ListNum(lstChanges), 8);
            for (i = 0; i < ListNum(lstChanges); i++)
            {
                int nAction = lstActions[i];
                WriteCHAR(lstChanges[i], 8);
                if (lstChanges[i] == PLAYER_ACTION_DELETE)
                {
                    if (pPlayerLastUpdate->m_aActions[nAction].m_nGroupActionId == ::ACTION_INVALID)
                    {
                        WriteWORD(pPlayerLastUpdate->m_aActions[nAction].m_nActionType, 16);
                        WriteWORD(pPlayerLastUpdate->m_aActions[nAction].m_nActionId, 16);
                    }
                    else
                    {
                        WriteWORD(pPlayerLastUpdate->m_aActions[nAction].m_nGroupActionId, 16);
                        WriteWORD(pPlayerLastUpdate->m_aActions[nAction].m_nActionId, 16);
                    }
                }
                else if (lstChanges[i] == PLAYER_ACTION_SPELL)
                {
                    CSWActionNode* pAction = &pCreature->m_pActionQueue[nAction];
                    WriteWORD(pAction->m_nActionType, 16);
                    WriteWORD(pAction->m_nActionId, 16);
                    WriteOBJECTIDServer(pAction->m_oidTarget);
                }
                else if (lstChanges[i] == PLAYER_ACTION_ADD)
                {
                    CSWActionNode* pAction = &pCreature->m_pActionQueue[nAction];
                    WriteWORD(pAction->m_nGroupActionId, 16);
                    WriteWORD(pAction->m_nActionId, 16);
                    if (pAction->m_nGroupActionId != ::ACTION_MOVETOPOINT &&
                        pAction->m_nGroupActionId != ::ACTION_DROPITEM)
                        WriteOBJECTIDServer(pAction->m_oidTarget);
                    if (pAction->m_nGroupActionId == ::ACTION_MOVETOPOINT ||
                        pAction->m_nGroupActionId == ::ACTION_CASTSPELL ||
                        pAction->m_nGroupActionId == ::ACTION_ITEMCASTSPELL ||
                        pAction->m_nGroupActionId == ::ACTION_DROPITEM ||
                        pAction->m_nGroupActionId == ::ACTION_SETTRAP)
                    {
                        WriteFLOAT(pAction->m_vLocation.m_fX, 1.0f, 32);
                        WriteFLOAT(pAction->m_vLocation.m_fY, 1.0f, 32);
                        WriteFLOAT(pAction->m_vLocation.m_fZ, 1.0f, 32);
                    }
                    if (pAction->m_nGroupActionId == ::ACTION_CASTSPELL)
                    {
                        unsigned long nParameter = pAction->m_nParameter;
                        WriteDWORD(nParameter, 32);
                    }
                    else if (pAction->m_nGroupActionId == ::ACTION_ITEMCASTSPELL)
                    {
                        unsigned long nParameter = pAction->m_nParameter;
                        WriteDWORD(nParameter, 32);
                    }
                }
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_VISIBILITY)
        {
            CExoArrayList<CSWVisibilityNode*> lstUpdates;
            CExoArrayList<CSWVisibilityNode*> lstDeletes;
            BOOL bFound;
            int i;
            int j;
            CSWVisibilityNode* pNode;
            for (i = 0; i < ListNum(pPlayerLastUpdate->m_lstVisibility); i++)
            {
                bFound = FALSE;
                pNode = pPlayerLastUpdate->m_lstVisibility[i];
                for (j = 0; j < ListNum(pCreature->m_lstVisibilityList); j++)
                {
                    unsigned long oidCurrent = pCreature->m_lstVisibilityList[j]->m_oidObject;
                    if (pNode->m_oidObject == oidCurrent)
                    {
                        bFound = TRUE;
                        break;
                    }
                }
                if (!bFound)
                    lstDeletes.Add(pNode);
            }
            WriteDWORD(ListNum(lstDeletes), 32);
            for (i = 0; i < ListNum(lstDeletes); i++)
            {
                unsigned long oidDelete = lstDeletes[i]->m_oidObject;
                WriteOBJECTIDServer(oidDelete);
            }
            for (i = 0; i < ListNum(pCreature->m_lstVisibilityList); i++)
            {
                bFound = FALSE;
                pNode = pCreature->m_lstVisibilityList[i];
                for (j = 0; j < ListNum(pPlayerLastUpdate->m_lstVisibility); j++)
                {
                    unsigned long oidLast = pPlayerLastUpdate->m_lstVisibility[j]->m_oidObject;
                    if (pNode->m_oidObject == oidLast &&
                        pNode->m_bHeard == pPlayerLastUpdate->m_lstVisibility[j]->m_bHeard &&
                        pNode->m_bSeen == pPlayerLastUpdate->m_lstVisibility[j]->m_bSeen &&
                        pNode->m_bInvisible == pPlayerLastUpdate->m_lstVisibility[j]->m_bInvisible)
                    {
                        bFound = TRUE;
                        break;
                    }
                }
                if (!bFound)
                    lstUpdates.Add(pNode);
            }
            WriteDWORD(ListNum(lstUpdates), 32);
            for (i = 0; i < ListNum(lstUpdates); i++)
            {
                pNode = lstUpdates[i];
                unsigned long oidUpdate = pNode->m_oidObject;
                WriteOBJECTIDServer(oidUpdate);
                WriteBOOL(pNode->m_bHeard);
                WriteBOOL(pNode->m_bSeen);
                WriteBOOL(pNode->m_bInvisible);
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_ABILITIES)
        {
            if (pLastUpdateObject != NULL)
            {
                if (pCreature->GetStats() != NULL)
                {
                    WriteBOOL(1);
                    WriteBYTE(pCreature->GetStats()->m_nStrengthBase, 8);
                    WriteBYTE(pCreature->GetStats()->m_nDexterityBase, 8);
                    WriteBYTE(pCreature->GetStats()->m_nConstitutionBase, 8);
                    WriteBYTE(pCreature->GetStats()->m_nIntelligenceBase, 8);
                    WriteBYTE(pCreature->GetStats()->m_nWisdomBase, 8);
                    WriteBYTE(pCreature->GetStats()->m_nCharismaBase, 8);
                    WriteBYTE(pCreature->GetStats()->GetSTRStat(), 8);
                    WriteBYTE(pCreature->GetStats()->GetDEXStat(), 8);
                    WriteBYTE(pCreature->GetStats()->GetCONStat(), 8);
                    WriteBYTE(pCreature->GetStats()->GetINTStat(), 8);
                    WriteBYTE(pCreature->GetStats()->GetWISStat(), 8);
                    WriteBYTE(pCreature->GetStats()->GetCHAStat(), 8);
                    WriteCHAR(pCreature->GetStats()->GetWillSavingThrow(0), 8);
                    WriteCHAR(pCreature->GetStats()->GetReflexSavingThrow(0), 8);
                    WriteCHAR(pCreature->GetStats()->GetFortSavingThrow(0), 8);
                }
                else
                    WriteBOOL(0);
            }
            else
                WriteBOOL(0);
        }
        if ((nUpdateMask & PLAYER_UPDATE_SKILLS) && pLastUpdateObject != NULL && pCreature->GetStats() != NULL)
        {
            for (int nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
            {
                WriteCHAR(pCreature->GetStats()->GetSkillRank(nSkill, NULL, 1), 8);
                WriteCHAR(pCreature->GetStats()->GetSkillRank(nSkill, NULL, 0), 8);
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_PORTRAIT)
        {
            WriteWORD(pCreature->GetPortraitId(), 16);
            if (pCreature->GetPortraitId() >= PORTRAIT_ID_FIRST_RESERVED)
                WriteCResRef(pCreature->GetPortrait().GetResRefStr(), 16);
        }
        if (nUpdateMask & PLAYER_UPDATE_HIT_POINTS)
        {
            WriteSHORT(pCreature->m_nMaxHitPoints, 16);
            WriteSHORT(pCreature->GetCurrentHitPoints(0), 16);
            WriteSHORT(pCreature->m_nTemporaryHitPoints, 16);
            WriteSHORT(pCreature->GetMaxHitPoints(1), 16);
        }
        if (nUpdateMask & PLAYER_UPDATE_FORCE_POINTS)
        {
            WriteSHORT(pCreature->GetStats()->m_nForcePoints, 16);
            WriteSHORT(pCreature->GetStats()->GetCurrentForcePoints(), 16);
            WriteSHORT(pCreature->GetStats()->m_nTemporaryForcePoints, 16);
            WriteSHORT(pCreature->GetMaxForcePoints(), 16);
        }
        if (nUpdateMask & PLAYER_UPDATE_SPELL_LIKE_ABILITIES)
            ComputeLastUpdate_WriteSpellLikeAbility(pCreature, pPlayerLastUpdate);
        if (pPlayerLastUpdate != NULL)
            pPlayerLastUpdate->ClearSpellAddDeleteLists();
    }
}
// PC 0x00590630 GOG 0x005906A0 Xbox 0x0026B770
BOOL CSWSMessage::CompareCreatureLists(CExoArrayList<unsigned long>* pFirst,
                                       CExoArrayList<unsigned long>* pSecond)
{
    if (pFirst->num != pSecond->num)
    {
        return FALSE;
    }
    for (int i = 0; i < pFirst->num; i++)
    {
        if ((*pFirst)[i] != (*pSecond)[i])
        {
            return FALSE;
        }
    }
    return TRUE;
}
// PC 0x00590680 GOG 0x005906F0 Xbox 0x0026B7C0
BOOL CSWSMessage::ComputeVisibilityLists(
    CSWSCreature* pCreature, CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    CExoArrayList<CSWVisibilityNode*>* pVisibility =
        &pCreature->m_lstVisibilityList;
    CExoArrayList<CSWVisibilityNode*>* pLastVisibility =
        &pLastUpdateObject->m_lstVisibility;
    int nLastCount = pLastVisibility->num;
    int nCount = pVisibility->num;
    if (nCount != nLastCount)
    {
        return TRUE;
    }
    for (int i = 0; i < nCount; i++)
    {
        CSWVisibilityNode* pNode = (*pVisibility)[i];
        CSWVisibilityNode* pLastNode;
        BOOL bFound = FALSE;
        for (int j = 0; j < nLastCount; j++)
        {
            if (pNode->m_oidObject == (*pLastVisibility)[i]->m_oidObject)
            {
                pLastNode = (*pLastVisibility)[i];
                bFound = TRUE;
            }
        }
        if (bFound != TRUE)
        {
            return TRUE;
        }
        if (pNode->m_bSeen != pLastNode->m_bSeen ||
            pNode->m_bHeard != pLastNode->m_bHeard ||
            pNode->m_bInvisible != pLastNode->m_bInvisible)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00590750 GOG 0x005907C0 Xbox 0x0026B890
unsigned long CSWSMessage::ComputeUpdateRequired(CSWSPlayer* pPlayer,
    CSWSObject* pObject, CLastUpdateObject* pLastUpdateObject, BOOL bPlayerObject)
{
    unsigned long nUpdateMask = 0;
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature == NULL)
            return 0;
        pCreature->ComputeAIState();

        unsigned char nReputation;
        if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
            pPlayer->GetGameObject()->AsSWSCreature() != NULL)
            nReputation = pPlayer->GetGameObject()->AsSWSCreature()->GetAIStateReputation(pCreature->GetId());
        else
            nReputation = CSWSObject::AI_STATE_REPUTATION_DEFAULT;

        if (pLastUpdateObject->m_nAIStateFlags != pCreature->m_nAIStateFlags ||
            pLastUpdateObject->m_nAIState != pCreature->m_nAIState ||
            pLastUpdateObject->m_nActivity != (unsigned short)pCreature->m_nActivity ||
            pLastUpdateObject->m_oidAITarget != pCreature->m_oidAIStateActee ||
            pLastUpdateObject->m_nAIStateReputation != nReputation ||
            pLastUpdateObject->m_bCombatState != pCreature->m_bCombatState ||
            pLastUpdateObject->m_nStealthMode != pCreature->m_nStealthMode)
            nUpdateMask = OBJECT_UPDATE_AI_STATE;

        if (!CompareVisualEffectLists(&pLastUpdateObject->m_lstLoopingVisualEffects,
                                      &pCreature->m_lstLoopingVisualEffects))
            nUpdateMask |= OBJECT_UPDATE_VISUAL_EFFECTS;
        if (pObject->m_fAnimSpeed != pLastUpdateObject->m_fAnimationSpeed ||
            pLastUpdateObject->m_nAnimation != pCreature->m_nAnimation)
            nUpdateMask |= OBJECT_UPDATE_ANIMATION;

        if ((pCreature->GetAnimation() == 10009 || pCreature->GetAnimation() == 10109) &&
            pCreature->m_oidAttackTarget != OBJECT_INVALID &&
            pCreature->m_oidAttackTarget != pLastUpdateObject->m_oidAttackTarget)
            nUpdateMask |= OBJECT_UPDATE_ORIENTATION | OBJECT_UPDATE_ANIMATION;
        if (pCreature->GetLockOrientationToObject() != pLastUpdateObject->m_oidLockOrientationToObject)
            nUpdateMask |= OBJECT_UPDATE_ORIENTATION;

        CPathfindInformation* pPath = pCreature->m_pPathfindInformation;
        BOOL bCharacterDetailsChanged = FALSE;
        int nClass;
        for (nClass = 0; nClass < pCreature->m_pStats->m_nNumMultiClasses; nClass++)
        {
            if (pCreature->m_pStats->GetClass(nClass) != pLastUpdateObject->m_nClass[nClass] ||
                pCreature->m_pStats->GetClassLevel(nClass, 0) != pLastUpdateObject->m_nClassLevel[nClass])
            {
                bCharacterDetailsChanged = TRUE;
                break;
            }
        }
        if (bCharacterDetailsChanged || pCreature->m_pStats->m_nRace != pLastUpdateObject->m_nRace ||
            pCreature->m_pStats->m_sSubrace != pLastUpdateObject->m_sTag ||
            pCreature->m_pStats->m_nSubraceIndex != pLastUpdateObject->m_nSubraceIndex ||
            pCreature->m_pStats->m_nGender != pLastUpdateObject->m_nGender ||
            pCreature->m_pStats->m_nGoodEvilAlignment != pLastUpdateObject->m_nGoodEvilAlignment ||
            pCreature->GetStats()->m_nBaseCNPCAlignment != pLastUpdateObject->m_nBaseCNPCAlignment ||
            pCreature->m_bDeadSelectable != pLastUpdateObject->m_bDeadSelectable ||
            pCreature->GetForm() != pLastUpdateObject->m_nForm ||
            pCreature->GetTag() != pLastUpdateObject->m_sCreatureTag)
        {
            nUpdateMask |= OBJECT_UPDATE_CHARACTER_DETAILS;
        }

        if (!pCreature->AnimationStationary(pCreature->GetAnimation()))
        {
            unsigned short nWayPoints = pPath->m_nWayPointCount / 2;
            float* pWayPoints = pPath->m_pWayPoints;
            if (nWayPoints != 0)
            {
                Vector vDestination(pWayPoints[2 * nWayPoints - 2],
                                    pWayPoints[2 * nWayPoints - 1], 0.0f);
                Vector vDifference;
                vDifference = vDestination - pLastUpdateObject->m_vWalkTo;
                float fDistanceSquared = vDifference * vDifference;
                if (fDistanceSquared >= OBJECT_UPDATE_DISTANCE_SQUARED ||
                    pPath->m_bForceLocationUpdate != FALSE)
                {
                    pPath->m_bForceLocationUpdate = FALSE;
                    nUpdateMask |= OBJECT_UPDATE_LOCATION | OBJECT_UPDATE_ORIENTATION | OBJECT_UPDATE_ANIMATION;
                }
            }
            if (pCreature->m_bDriveMode == TRUE &&
                pLastUpdateObject->m_vOrientation * pCreature->m_vOrientation < OBJECT_UPDATE_ORIENTATION_COSINE)
                nUpdateMask |= OBJECT_UPDATE_LOCATION | OBJECT_UPDATE_ORIENTATION;
        }
        else
        {
            if (nUpdateMask & OBJECT_UPDATE_ANIMATION)
                nUpdateMask |= OBJECT_UPDATE_LOCATION | OBJECT_UPDATE_ORIENTATION;
            else
            {
                Vector vDifference = pLastUpdateObject->m_vPosition - pCreature->m_vPosition;
                if (vDifference * vDifference >= OBJECT_UPDATE_DISTANCE_SQUARED ||
                    (pCreature->GetArea() != NULL && pCreature->GetArea()->GetId() != pLastUpdateObject->m_oidArea) ||
                    pLastUpdateObject->m_vOrientation * pCreature->m_vOrientation < OBJECT_UPDATE_ORIENTATION_COSINE)
                    nUpdateMask |= OBJECT_UPDATE_LOCATION | OBJECT_UPDATE_ORIENTATION;
            }
        }
        if (fabs(pLastUpdateObject->m_fWalkRate - pCreature->GetWalkRate()) > OBJECT_UPDATE_RATE_TOLERANCE ||
            fabs(pLastUpdateObject->m_fRunRate - pCreature->GetRunRate()) > OBJECT_UPDATE_RATE_TOLERANCE)
            nUpdateMask |= OBJECT_UPDATE_MOVEMENT_RATES;

        if (bPlayerObject || pPlayer->GetGameObject()->AsSWSCreature()->GetFaction()->GetCreatureInParty(pCreature->GetId()))
        {
            if (pLastUpdateObject->m_nBaseMaxHitPoints != (short)pCreature->m_nMaxHitPoints ||
                pLastUpdateObject->m_nCurrentHitPoints != pCreature->GetCurrentHitPoints(1) ||
                pLastUpdateObject->m_nTemporaryHitPoints != (short)pCreature->m_nTemporaryHitPoints ||
                pLastUpdateObject->m_nMaxHitPoints != pCreature->GetMaxHitPoints(1))
                nUpdateMask |= OBJECT_UPDATE_HIT_POINTS;
            if (pLastUpdateObject->m_nForcePoints != pCreature->m_pStats->m_nForcePoints ||
                pLastUpdateObject->m_nCurrentForcePoints != pCreature->m_pStats->m_nCurrentForcePoints ||
                pLastUpdateObject->m_nTemporaryForcePoints != pCreature->m_pStats->m_nTemporaryForcePoints ||
                pLastUpdateObject->m_nMaxForcePoints != pCreature->GetMaxForcePoints())
                nUpdateMask |= OBJECT_UPDATE_FORCE_POINTS;
        }
        if (g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(pCreature->GetId()) != NULL || bPlayerObject)
        {
            if (pCreature->AsSWSCreature()->m_nAreaWaitState != pLastUpdateObject->m_nAreaWaitState ||
                ((pCreature->AsSWSCreature()->m_nAIStateFlags & CSWSCreature::AI_STATE_CAN_USE_MIND) == CSWSCreature::AI_STATE_CAN_USE_MIND) != pLastUpdateObject->m_bFreeWill ||
                pCreature->GetFaction()->GetSingletonParty() != pLastUpdateObject->m_bSingletonParty ||
                pCreature->AsSWSCreature()->m_bInvitedToParty != pLastUpdateObject->m_bInvitedToParty ||
                (pCreature->AsSWSCreature()->GetFaction()->GetLeader() == pCreature->GetId()) != pLastUpdateObject->m_bPartyLeader)
                nUpdateMask |= OBJECT_UPDATE_PARTY_STATE;
        }
        if (pPlayer->GetGameObject() != NULL)
        {
            CSWSCreature* pPlayerCreature = pPlayer->GetGameObject()->AsSWSCreature();
            CSWSCreature* pVisibleCreature = pObject->AsSWSCreature();
            if (pPlayerCreature != NULL && pVisibleCreature != NULL)
            {
                if (pPlayerCreature->GetId() == pVisibleCreature->GetId())
                {
                    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
                    if (pModule != NULL && pModule->m_pInvisibleCreaturesList.Contains(pVisibleCreature->GetId()) != pLastUpdateObject->m_bInvisible)
                        nUpdateMask |= OBJECT_UPDATE_PERCEPTION;
                }
                else
                {
                    CSWVisibilityNode* pNode = pVisibleCreature->GetVisibleListElement(pPlayerCreature->GetId());
                    if (pNode != NULL)
                    {
                        if (pNode->m_bHeard != pLastUpdateObject->m_bHeard ||
                            pNode->m_bSeen != pLastUpdateObject->m_bSeen ||
                            pNode->m_bInvisible != pLastUpdateObject->m_bInvisible)
                            nUpdateMask |= OBJECT_UPDATE_PERCEPTION;
                    }
                    else if (pLastUpdateObject->m_bHeard == 1 || pLastUpdateObject->m_bSeen == 1 || pLastUpdateObject->m_bInvisible == 1)
                        nUpdateMask |= OBJECT_UPDATE_PERCEPTION;
                }
            }
        }
        if (pCreature->GetDamageLevel() != pLastUpdateObject->m_nDamageLevel)
            nUpdateMask |= OBJECT_UPDATE_DAMAGE_LEVEL;
        if (pLastUpdateObject->m_nPortraitId != pObject->GetPortraitId() ||
            pLastUpdateObject->m_resRef != pObject->GetPortrait())
            nUpdateMask |= OBJECT_UPDATE_PORTRAIT;
        if (bPlayerObject && pLastUpdateObject->m_nPlayerPathNumber != pPath->m_nMovementRate)
            nUpdateMask |= OBJECT_UPDATE_LOCATION | OBJECT_UPDATE_ORIENTATION | OBJECT_UPDATE_ANIMATION;
        if (pLastUpdateObject->m_bDeleteNoFade != pCreature->m_bDeleteNoFade ||
            pLastUpdateObject->m_nFadeOutTime != pCreature->m_nFadeOutTime ||
            pLastUpdateObject->m_bKeepCorpse != pCreature->m_bKeepCorpse)
            nUpdateMask |= OBJECT_UPDATE_CORPSE;
    }

    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM ||
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT ||
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        if (pObject->m_fAnimSpeed != pLastUpdateObject->m_fAnimationSpeed)
            nUpdateMask |= OBJECT_UPDATE_ANIMATION;
        if (pLastUpdateObject->m_nAnimation != pObject->m_nAnimation)
            nUpdateMask |= OBJECT_UPDATE_ANIMATION;
        Vector vDifference = pLastUpdateObject->m_vPosition - pObject->m_vPosition;
        if (vDifference * vDifference >= OBJECT_UPDATE_DISTANCE_SQUARED)
            nUpdateMask |= OBJECT_UPDATE_LOCATION;
        if (pLastUpdateObject->m_vOrientation * pObject->m_vOrientation < OBJECT_UPDATE_ORIENTATION_COSINE)
            nUpdateMask |= OBJECT_UPDATE_ORIENTATION;
        if (pLastUpdateObject->m_nPortraitId != pObject->GetPortraitId() || pLastUpdateObject->m_resRef != pObject->GetPortrait())
            nUpdateMask |= OBJECT_UPDATE_PORTRAIT;
        if (pObject->GetArea() != NULL && pObject->GetArea()->GetId() != pLastUpdateObject->m_oidArea)
            nUpdateMask |= OBJECT_UPDATE_LOCATION | OBJECT_UPDATE_ORIENTATION;
        if (!CompareVisualEffectLists(&pLastUpdateObject->m_lstLoopingVisualEffects, &pObject->m_lstLoopingVisualEffects))
            nUpdateMask |= OBJECT_UPDATE_VISUAL_EFFECTS;
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            if (pObject->AsSWSDoor()->m_bLocked != pLastUpdateObject->m_bLocked ||
                pObject->AsSWSDoor()->m_bPlotObject != pLastUpdateObject->m_bPlotObject ||
                pObject->AsSWSDoor()->m_bTrapFlag != pLastUpdateObject->m_bTrapFlag ||
                pObject->AsSWSDoor()->GetFlagged() != pLastUpdateObject->m_bTrapFlagged)
                nUpdateMask |= OBJECT_UPDATE_TRAP_STATE;
            else
            {
                CExoArrayList<unsigned long>* pTrapDetectedBy =
                    &pObject->AsSWSDoor()->m_poidCreatures;
                if (!CompareCreatureLists(pTrapDetectedBy, &pLastUpdateObject->m_lstTrapDetectedBy))
                    nUpdateMask |= OBJECT_UPDATE_TRAP_STATE;
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            if (pObject->AsSWSPlaceable()->m_bLocked != pLastUpdateObject->m_bLocked ||
                pObject->AsSWSPlaceable()->GetPlotObject() != pLastUpdateObject->m_bPlotObject ||
                pObject->AsSWSPlaceable()->GetTrapFlag() != pLastUpdateObject->m_bTrapFlag ||
                pObject->AsSWSPlaceable()->GetFlagged() != pLastUpdateObject->GetTrapFlagged())
                nUpdateMask |= OBJECT_UPDATE_TRAP_STATE;
            else
            {
                CExoArrayList<unsigned long>* pTrapDetectedBy =
                    &pObject->AsSWSPlaceable()->m_poidCreatures;
                if (!CompareCreatureLists(pTrapDetectedBy, &pLastUpdateObject->m_lstTrapDetectedBy))
                    nUpdateMask |= OBJECT_UPDATE_TRAP_STATE;
            }
        }
    }
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER && pObject->AsSWSTrigger()->GetTrapFlag())
    {
        if (pObject->AsSWSTrigger()->GetFlagged() != pLastUpdateObject->m_bTrapFlagged)
            nUpdateMask |= OBJECT_UPDATE_TRAP_STATE;
        unsigned long oidCreator = pObject->AsSWSTrigger()->GetCreator();
        CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreator);
        if (pCreator != NULL)
        {
            if (pObject->AsSWSTrigger()->GetFactionId() != pCreator->GetFactionId())
                pObject->AsSWSTrigger()->m_nFaction = pCreator->GetFactionId();
            if (pLastUpdateObject->m_nFaction != pCreator->GetFactionId())
                nUpdateMask |= OBJECT_UPDATE_TRAP_STATE;
        }
        else if (pLastUpdateObject->m_nFaction != pObject->AsSWSTrigger()->GetFactionId())
            nUpdateMask |= OBJECT_UPDATE_TRAP_STATE;
    }
    return nUpdateMask;
}
// PC 0x00591160 GOG 0x005911D0 Xbox 0x0026C310
BOOL CSWSMessage::ComputeLastUpdate_GuiFeats(CSWSCreature* pCreature,
                                         CSWSPlayerLastUpdateObject* pLastUpdate)
{
    if ((unsigned short)pCreature->m_pStats->GetNumFeats() != pLastUpdate->m_lstFeats.num)
    {
        return TRUE;
    }
    if ((unsigned short)pCreature->m_pStats->m_lstBonusFeats.num != pLastUpdate->m_lstBonusFeats.num)
    {
        return TRUE;
    }
    if (pCreature->m_pStats->m_lstFeatUses.num != pLastUpdate->m_lstFeatUses.num)
    {
        return TRUE;
    }

    for (unsigned short i = 0;
         i < (unsigned short)pCreature->m_pStats->GetNumFeats(); i++)
    {
        unsigned short nFeat = pCreature->m_pStats->GetFeat(i);
        BOOL bFound = FALSE;
        for (int j = 0; j < pLastUpdate->m_lstFeats.num; j++)
        {
            if (pLastUpdate->m_lstFeats[j] == nFeat)
            {
                bFound = TRUE;
            }
        }
        if (!bFound)
        {
            return TRUE;
        }
    }
    for (unsigned short i = 0;
         i < (unsigned short)pCreature->m_pStats->m_lstBonusFeats.num; i++)
    {
        unsigned short nFeat = pCreature->m_pStats->GetBonusFeat(i);
        BOOL bFound = FALSE;
        for (int j = 0; j < pLastUpdate->m_lstBonusFeats.num; j++)
        {
            if (pLastUpdate->m_lstBonusFeats[j] == nFeat)
            {
                bFound = TRUE;
            }
        }
        if (!bFound)
        {
            return TRUE;
        }
    }
    CExoArrayList<CFeatUseListEntry*>* pFeatUses =
        &pCreature->m_pStats->m_lstFeatUses;
    int nFeatUses = pFeatUses->num;
    for (unsigned short i = 0; i < nFeatUses; i++)
    {
        CFeatUseListEntry* pLastFeatUse = pLastUpdate->m_lstFeatUses[i];
        CFeatUseListEntry* pFeatUse = (*pFeatUses)[i];
        if (pFeatUse->m_nFeat != pLastFeatUse->m_nFeat ||
            pFeatUse->m_nUsedToday != pLastFeatUse->m_nUsedToday)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00591280 GOG 0x005912F0 Xbox 0x0026C430
int CSWSMessage::ComputeLastUpdate_CompareSpellLikeAbility(
    CSWSCreature* pCreature, CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    int nChanges = 0;
    CExoArrayList<CSWSStats_SpellLikeAbility>* pLastAbilities =
        pLastUpdateObject->m_pSpellLikeAbilityList;
    CExoArrayList<CSWSStats_SpellLikeAbility>* pAbilities =
        pCreature->m_pStats->m_pSpellLikeAbilityList;
    int nCount = pAbilities->num;
    int nLastCount = 0;
    if (pLastAbilities != NULL)
        nLastCount = pLastAbilities->num;
    if (nLastCount != nCount)
        nChanges = 1;
    for (int nIndex = 0; nIndex < pAbilities->num; nIndex++)
    {
        if (nIndex >= nLastCount ||
            (*pAbilities)[nIndex].m_nSpellFlags !=
                (*pLastAbilities)[nIndex].m_nSpellFlags ||
            (*pAbilities)[nIndex].m_nLevel !=
                (*pLastAbilities)[nIndex].m_nLevel ||
            (*pAbilities)[nIndex].m_nSpell !=
                (*pLastAbilities)[nIndex].m_nSpell)
        {
            nChanges++;
        }
    }
    return nChanges;
}
// PC 0x00591320 GOG 0x00591390 Xbox 0x0026C4D0
void CSWSMessage::ComputeLastUpdate_WriteSpellLikeAbility(
    CSWSCreature* pCreature, CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    WriteWORD(ComputeLastUpdate_CompareSpellLikeAbility(pCreature,
                                                      pLastUpdateObject), 16);
    CExoArrayList<CSWSStats_SpellLikeAbility>* pLastAbilities =
        pLastUpdateObject->m_pSpellLikeAbilityList;

    int nCount = pCreature->m_pStats->m_pSpellLikeAbilityList->num;
    int nLastCount = 0;
    if (pLastAbilities != NULL)
        nLastCount = pLastAbilities->num;
    CSWSCreatureStats * pStats = pCreature->m_pStats;
    CExoArrayList<CSWSStats_SpellLikeAbility>* pAbilities =
        pStats->m_pSpellLikeAbilityList;
    if (nLastCount != nCount)
    {
        WriteBYTE(SPELL_LIKE_ABILITY_SIZE, 8);
        WriteWORD(nCount, 16);
    }
    for (int nIndex = 0; nIndex < nCount; nIndex++)
    {
        if (nIndex >= nLastCount)
        {
            WriteBYTE(SPELL_LIKE_ABILITY_UPDATE, 8);
            WriteWORD(nIndex, 16);
            WriteBOOL(pAbilities->element[nIndex].m_nSpellFlags);
            WriteBYTE(pAbilities->element[nIndex].m_nLevel, 8);
            WriteWORD(pAbilities->element[nIndex].m_nSpell, 16);
        }
        else
        {

            CSWSStats_SpellLikeAbility* pLast = &pLastAbilities->element[nIndex];
            if (pAbilities->element[nIndex].m_nSpellFlags != pLast->m_nSpellFlags ||
                pAbilities->element[nIndex].m_nLevel != pLast->m_nLevel ||
                pAbilities->element[nIndex].m_nSpell !=
                    pLastAbilities->element[nIndex].m_nSpell)
            {
                WriteBYTE(SPELL_LIKE_ABILITY_UPDATE, 8);
                WriteWORD(nIndex, 16);
                WriteBOOL(pAbilities->element[nIndex].m_nSpellFlags);
                WriteBYTE(pAbilities->element[nIndex].m_nLevel, 8);
                WriteWORD(pAbilities->element[nIndex].m_nSpell, 16);
            }
        }
    }
}
// PC 0x00591460 GOG 0x005914D0 Xbox 0x0026C610
BOOL CSWSMessage::SendServerToPlayerCamera_ChangeLocation(CSWSPlayer* pPlayer,
                                                          int nUpdateMask,
                                                          float fX, float fY,
                                                          float fZ, int nMode)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(256, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nUpdateMask, 8);
    if ((nUpdateMask & 1) != 0)
    {
        WriteFLOAT(fX, 1.0f, 32);
    }
    if ((nUpdateMask & 2) != 0)
    {
        WriteFLOAT(fY, 1.0f, 32);
    }
    if ((nUpdateMask & 4) != 0)
    {
        WriteFLOAT(fZ, 1.0f, 32);
    }
    if ((nUpdateMask & 8) != 0)
    {
        WriteBYTE(nMode, 8);
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CAMERA, MESSAGE_CAMERA_CHANGE_LOCATION, pMessage, nMessageSize);
}
// PC 0x00591520 GOG 0x00591590 Xbox 0x0026C6D0
BOOL CSWSMessage::SendServerToPlayerCamera_SetMode(CSWSPlayer* pPlayer,
                                                   unsigned char nMode)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nMode, 8);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CAMERA, MESSAGE_CAMERA_SET_MODE, pMessage, nMessageSize);
}
// PC 0x00591580 GOG 0x005915F0 Xbox 0x0026C730
BOOL CSWSMessage::SendServerToPlayerLogin_CharacterQuery(
    CSWSPlayer* pPlayer, unsigned char& nClassCount, int* pnClasses,
    unsigned char* pnClassLevels, unsigned long& nExperience)
{
    unsigned char i;
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(128, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nClassCount, 8);
    for (i = 0; i < nClassCount; i++)
    {
        WriteINT(pnClasses[i], 32);
        WriteBYTE(pnClassLevels[i], 8);
    }
    WriteDWORD(nExperience, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_LOGIN, CSWCMessage::LOGIN_CHARACTER_QUERY, pMessage, nMessageSize);
}
// PC 0x00591640 GOG 0x005916B0 Xbox 0x0026C7F0
BOOL CSWSMessage::SendServerToPlayerLogin_NeedCharacter(unsigned long nPlayerId)
{
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_LOGIN, CSWCMessage::LOGIN_NEED_CHARACTER, NULL, 0);
}
// PC 0x005916A0 GOG 0x00591710 Xbox 0x0026C870
BOOL CSWSMessage::SendServerToPlayerModule_SaveGameStatus(unsigned char nStatus)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nStatus, 8);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(CNetLayer::PLAYERID_ALL_PLAYERS, MESSAGE_MODULE, MODULE_SAVE_STATUS,
                                     pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerModule_EndGame(unsigned long nPlayerId,
                                                   const CExoString& sMovie)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sMovie, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_MODULE, MODULE_END_GAME, pMessage, nMessageSize);
}
// PC 0x00591700 GOG 0x00591770 Xbox 0x0026C8D0
BOOL CSWSMessage::SendServerToPlayerLoadBar_StartStallEvent(unsigned long nEvent)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteDWORD(nEvent, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(CNetLayer::PLAYERID_ALL_PLAYERS, MESSAGE_LOAD_BAR, LOAD_BAR_START_STALL_EVENT,
                                     pMessage, nMessageSize);
}
// PC 0x00591760 GOG 0x005917D0 Xbox 0x0026C930
BOOL CSWSMessage::SendServerToPlayerLoadBar_UpdateStallEvent(
    unsigned long nEvent, unsigned long nProgress)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteDWORD(nEvent, 32);
    WriteDWORD(nProgress, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(CNetLayer::PLAYERID_ALL_PLAYERS, MESSAGE_LOAD_BAR, LOAD_BAR_UPDATE_STALL_EVENT,
                                     pMessage, nMessageSize);
}
// PC 0x005917D0 GOG 0x00591840 Xbox 0x0026C9A0
BOOL CSWSMessage::SendServerToPlayerLoadBar_EndStallEvent(unsigned long nEvent,
                                                          unsigned long nResult)
{
    int nMessageResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteDWORD(nEvent, 32);
    WriteDWORD(nResult, 3);
    nMessageResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nMessageResult == 0)
    {
        return nMessageResult;
    }
    return SendServerToPlayerMessage(CNetLayer::PLAYERID_ALL_PLAYERS, MESSAGE_LOAD_BAR, LOAD_BAR_END_STALL_EVENT,
                                     pMessage, nMessageSize);
}
// PC 0x00591840 GOG 0x005918B0 Xbox 0x0026CA10
BOOL CSWSMessage::SendServerToPlayerModule_SetPauseState(unsigned char nPauseType,
                                                       BOOL bPause)
{
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    CExoLinkedList<unsigned long>* pClientExclusionList = NULL;
    CExoLinkedList<unsigned long>* pServerExclusionList =
        g_pAppManager->m_pServerExoApp->GetActiveExclusionList();
    CExoLinkedListNode* pPosition;

    if (pServerExclusionList != NULL &&
        pServerExclusionList->GetHeadPos() != NULL)
    {
        pClientExclusionList = new CExoLinkedList<unsigned long>;
        for (pPosition = pServerExclusionList->GetHeadPos();
             pPosition != NULL; pServerExclusionList->GetNext(pPosition))
        {
            pClientExclusionList->AddTail((unsigned long*)
                pClientExoApp->ServerToClientObjectId(
                    (unsigned long)pServerExclusionList->GetAtPos(pPosition)));
        }
    }
    pClientExoApp->SetPauseState(nPauseType, bPause, pClientExclusionList);
    return TRUE;
}
// PC 0x00591910 GOG 0x00591980 Xbox 0x0026CAC0
BOOL CSWSMessage::SendServerToPlayerModule_ExportReply(CSWSPlayer* pPlayer)
{
    CSWSPlayer* pMessagePlayer;
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    pMessagePlayer = pPlayer;
    pPlayer->PackCreatureIntoMessage();
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pMessagePlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_MODULE, MODULE_EXPORT_REPLY, pMessage, nMessageSize);
}
// PC 0x00591960 GOG 0x005919D0 Xbox 0x0026CB10
BOOL CSWSMessage::SendServerToPlayerModule_Loading(CSWSPlayer* pPlayer)
{
    return SendServerToPlayerMessage(pPlayer->m_nPlayerId, MESSAGE_MODULE, MODULE_LOADING, NULL, 0);
}
// PC 0x005919D0 GOG 0x00591A40 Xbox 0x0026CBA0
BOOL CSWSMessage::SendServerToPlayerSaveLoad_Status(CSWSPlayer* pPlayer,
                                                    unsigned char nStatus,
                                                    unsigned long nValue)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    if (pPlayer == 0)
    {
        return FALSE;
    }
    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nStatus, 8);
    WriteDWORD(nValue, 4);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_SAVE_LOAD, MESSAGE_SAVE_LOAD_STATUS, pMessage, nMessageSize);
}
// PC 0x00591A40 GOG 0x00591AB0
BOOL CSWSMessage::SendServerToPlayerModule_StartStartNewModule()
{
    return SendServerToPlayerMessage(CNetLayer::PLAYERID_ALL_PLAYERS, MESSAGE_MODULE, MODULE_START_NEW, NULL, 0);
}
// PC 0x00591AA0 GOG 0x00591B10 Xbox 0x0026CC10
BOOL CSWSMessage::SendServerToPlayerModule_EndStartNewModule(BOOL bSuccess)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bSuccess);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(CNetLayer::PLAYERID_ALL_PLAYERS, MESSAGE_MODULE, MODULE_END_NEW,
                                     pMessage, nMessageSize);
}
// PC 0x00591B00 GOG 0x00591B70 Xbox 0x0026CC70
BOOL CSWSMessage::SendServerToPlayerModule_DumpPlayer(CSWSPlayer* pPlayer)
{
    return SendServerToPlayerMessage(pPlayer->m_nPlayerId, MESSAGE_MODULE, MODULE_UNLOAD, NULL, 0);
}
// PC 0x00591B70 GOG 0x00591BE0 Xbox 0x0026CD00
BOOL CSWSMessage::SendServerToPlayerArea_ClientArea(
    CSWSPlayer* pPlayer, CSWSArea* pArea, float fX, float fY, float fZ,
    const Vector& vOrientation, BOOL bPlayerIsNewToModule)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    if (g_pAppManager->GetServerExoApp()->GetServerMode() !=
            CLIENT_SERVER_MODE_SERVER || pModule == NULL)
    {
        return FALSE;
    }
    CSWSModuleEntryInfo* pEntryInfo = pModule->m_pEntryInfo;
    if (pPlayer->GetGameObject() == NULL || pArea == NULL)
    {
        return FALSE;
    }
    CreateWriteMessage(0x10000, RECIPIENT_UNSPECIFIED, 1);
    if (pPlayer->GetAreaTransitionBMP() == CSWSPlayer::AREA_TRANSITION_DEFAULT ||
        pPlayer->GetAreaTransitionBMP() == CSWSPlayer::AREA_TRANSITION_USER_DEFINED)
    {
        pPlayer->SetAreaTransitionBMP(pArea->GetLoadScreenID(), "");
    }
    if (pPlayer->GetAreaTransitionBMP() >=
        g_pRules->Get2DArrays()->GetAreaTransition()->m_nNumRows)
    {
        pPlayer->SetAreaTransitionBMP(CSWSPlayer::AREA_TRANSITION_RANDOM, "");
    }
    int nTransition = pPlayer->GetAreaTransitionBMP();
    if (nTransition == CSWSPlayer::AREA_TRANSITION_RANDOM)
    {
#ifdef _XBOX
        CExoString sAreaTileSet;
        int nImage = 0;
        int nRows = g_pRules->Get2DArrays()->GetAreaTransition()->m_nNumRows;
#else
        CExoString sAreaTileSet;
        int nRows = g_pRules->Get2DArrays()->GetAreaTransition()->m_nNumRows;
        int nImage = 0;
#endif
        CExoString sTileSet;
        int nMatches = 0;
        for (int nRow = CTwoDimArrays::AREA_TRANSITION_FIRST_IMAGE;
             nRow < nRows; ++nRow)
        {
            bool bFound = g_pRules->Get2DArrays()->GetAreaTransition()->GetCExoStringEntry(
                nRow, "TileSet", &sTileSet) == 1;
            if (bFound && sAreaTileSet.CompareNoCase(sTileSet) == 1)
            {
                ++nMatches;
            }
        }
        if (nMatches > 0)
        {
            int nSelected = rand() % nMatches;
            int nMatchedIndex = 0;
            for (int nRow = CTwoDimArrays::AREA_TRANSITION_FIRST_IMAGE;
                 nRow < nRows; ++nRow)
            {
                bool bFound = g_pRules->Get2DArrays()->GetAreaTransition()->GetCExoStringEntry(
                    nRow, "TILESET", &sTileSet) == 1;
                if (bFound && sAreaTileSet.CompareNoCase(sTileSet) == 1)
                {
                    if (nMatchedIndex == nSelected)
                    {
                        nImage = nRow;
                    }
                    ++nMatchedIndex;
                }
            }
        }
        if (nImage == 0 && nRows > CTwoDimArrays::AREA_TRANSITION_FIRST_IMAGE)
        {
            nImage = rand() % (nRows - CTwoDimArrays::AREA_TRANSITION_FIRST_IMAGE) +
                     CTwoDimArrays::AREA_TRANSITION_FIRST_IMAGE;
        }
        WriteBYTE(nImage, 8);
    }
    else
    {
        WriteBYTE(nTransition, 8);
    }
    pPlayer->SetAreaTransitionBMP(CSWSPlayer::AREA_TRANSITION_DEFAULT, "");
    float fOrientation = (float)atan2(vOrientation.m_fY, vOrientation.m_fX);
    WriteFLOAT(fX, 1.0f, 32);
    WriteFLOAT(fY, 1.0f, 32);
    WriteFLOAT(fZ, 1.0f, 32);
    WriteFLOAT(fOrientation, 1.0f, 32);
    WriteBOOL(bPlayerIsNewToModule);
    if (pArea->PackAreaIntoMessage((int)pEntryInfo->m_fEntryX,
                                  (int)pEntryInfo->m_fEntryY,
                                  (int)pEntryInfo->m_fEntryZ, pPlayer) == 1)
    {
        if (GetWriteMessage(&pMessage, &nMessageSize) != 0)
        {
            nPlayerId = pPlayer->m_nPlayerId;
            return SendServerToPlayerMessage(nPlayerId, MESSAGE_AREA, AREA_MESSAGE_TRANSITION,
                                              pMessage, nMessageSize);
        }
    }
    return FALSE;
}
// PC 0x00591F90 GOG 0x00592000 Xbox 0x0026D0B0
BOOL CSWSMessage::SendServerToPlayerArea_VisualEffect(CSWSPlayer* pPlayer,
                                                      unsigned short nEffect,
                                                      Vector vPosition)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(14, RECIPIENT_UNSPECIFIED, 1);
    WriteWORD(nEffect, 16);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AREA, AREA_MESSAGE_VISUAL_EFFECT, pMessage, nMessageSize);
}
// PC 0x00592030 GOG 0x005920A0 Xbox 0x0026D150
BOOL CSWSMessage::SendServerToPlayerArea_Weather(CSWSPlayer* pPlayer,
                                                 unsigned char nWeather,
                                                 BOOL bEnabled,
                                                 unsigned char nChanceRain)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(5, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nWeather, 8);
    WriteBOOL(bEnabled);
    WriteBYTE(nChanceRain, 8);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AREA, AREA_MESSAGE_WEATHER, pMessage, nMessageSize);
}
// PC 0x005920B0 GOG 0x00592120 Xbox 0x0026D1D0
BOOL CSWSMessage::SendServerToPlayerSetCustomToken(unsigned long nPlayerId,
                                                   int nToken,
                                                   const CExoString& sValue)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    nMessageSize = sValue.GetLength() + 8;
    CreateWriteMessage(nMessageSize, nPlayerId, 1);
    WriteINT(nToken, 32);
    WriteCExoString(sValue, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CUSTOM_TOKEN, CUSTOM_TOKEN_SINGLE, pMessage, nMessageSize);
}
// PC 0x00592140 GOG 0x005921B0 Xbox 0x0026D260
BOOL CSWSMessage::SendServerToPlayerSetCustomTokenList(unsigned long nPlayerId)
{
    unsigned long nTokenCount = g_pTlkTable->m_nCustomTokenCount;
    unsigned long nCustomTokenCount = nTokenCount;
    unsigned long i;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    for (i = 0; i < nTokenCount; i++)
    {
        if ((int)g_pTlkTable->m_pCustomTokens[i].m_nToken <=
            CTlkTable::CUSTOMTOKEN_RESERVED_END)
        {
            nCustomTokenCount--;
        }
    }
    if (nCustomTokenCount == 0)
    {
        return TRUE;
    }
    nMessageSize = nCustomTokenCount * 8 + 4;
    CreateWriteMessage(nMessageSize, nPlayerId, 1);
    WriteDWORD(nCustomTokenCount, 32);
    for (i = 0; i < nTokenCount; i++)
    {
        int nToken = g_pTlkTable->m_pCustomTokens[i].m_nToken;
        if (nToken > CTlkTable::CUSTOMTOKEN_RESERVED_END)
        {
            WriteINT(nToken, 32);
            WriteCExoString(g_pTlkTable->m_pCustomTokens[i].m_sValue, 32);
        }
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CUSTOM_TOKEN, CUSTOM_TOKEN_LIST, pMessage, nMessageSize);
}
// PC 0x00592230 GOG 0x005922A0 Xbox 0x0026D350
BOOL CSWSMessage::SendServerToPlayerChatMultiLang_Helper(unsigned long nPlayerId,
    unsigned char nType, unsigned long oidSpeaker, CExoLocString& lsMessage,
    unsigned long oidTarget, unsigned char nGender, BOOL bListedRecipient,
    const CResRef& resSound, unsigned long oidSound, int nSoundVolume)
{
    unsigned long nMessageSize;
    unsigned char* pMessage;
    if (nType != CHAT_TYPE_MULTILANG)
    {
        return FALSE;
    }
    nMessageSize = 40;
    CreateWriteMessage(nMessageSize, nPlayerId, 1);
    WriteOBJECTIDServer(oidSpeaker);
    WriteOBJECTIDServer(oidTarget);
    WriteCExoLocStringServer(lsMessage, nGender);
    WriteCResRef(resSound, 16);
    WriteOBJECTIDServer(oidSound);
    WriteINT(nSoundVolume, 32);
    if (!GetWriteMessage(&pMessage, &nMessageSize))
    {
        return FALSE;
    }
    if (bListedRecipient)
    {
        nType = CHAT_MULTILANG_LISTED_RECIPIENT;
    }
    else
    {
        nType = CHAT_MULTILANG;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHAT, nType,
                                   pMessage, nMessageSize);
}
// PC 0x00592310 GOG 0x00592380 Xbox 0x0026D430
BOOL CSWSMessage::SendServerToPlayerAIActionPlaySound(unsigned long nPlayerId,
                                                      unsigned long oidSpeaker,
                                                      const CExoString& sSound)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(sSound.GetLength() + 8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSpeaker);
    WriteCExoString(sSound, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHAT, CHAT_SOUND, pMessage, nMessageSize);
}
// PC 0x00592390 GOG 0x00592400 Xbox 0x0026D4B0
BOOL CSWSMessage::SendServerToPlayerSoundObject_Play(CSWSPlayer* pPlayer,
                                                     unsigned long oidSound)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSound);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_SOUND, MESSAGE_SOUND_OBJECT_PLAY, pMessage, nMessageSize);
}
// PC 0x005923F0 GOG 0x00592460 Xbox 0x0026D510
BOOL CSWSMessage::SendServerToPlayerSoundObject_Stop(CSWSPlayer* pPlayer,
                                                     unsigned long oidSound)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSound);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_SOUND, MESSAGE_SOUND_OBJECT_STOP, pMessage, nMessageSize);
}
// PC 0x00592450 GOG 0x005924C0 Xbox 0x0026D570
BOOL CSWSMessage::SendServerToPlayerSoundObject_ChangePosition(
    CSWSPlayer* pPlayer, unsigned long oidSound, Vector vPosition)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(16, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSound);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_SOUND, MESSAGE_SOUND_OBJECT_CHANGE_POSITION, pMessage, nMessageSize);
}
// PC 0x005924F0 GOG 0x00592560 Xbox 0x0026D610
BOOL CSWSMessage::SendServerToPlayerChat_StrRef(unsigned long nPlayerId,
                                                unsigned long oidSpeaker,
                                                unsigned char nMinor,
                                                unsigned long nStrRef)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSpeaker);
    WriteDWORD(nStrRef, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHAT, nMinor, pMessage,
                                     nMessageSize);
}
// PC 0x00592560 GOG 0x005925D0 Xbox 0x0026D680
BOOL CSWSMessage::SendServerToPlayerChat_Party(unsigned long nPlayerId,
                                               unsigned long oidSpeaker,
                                               const CExoString& sMessage)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidSpeaker);
    if (pCreature == NULL)
    {
        return FALSE;
    }
    CreateWriteMessage(sMessage.GetLength() + 8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSpeaker);
    WriteCExoString(sMessage, 32);
    WriteFLOAT(pCreature->m_vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(pCreature->m_vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(pCreature->m_vPosition.m_fZ, 1.0f, 32);
    WriteCExoLocStringServer(*pCreature->GetFirstName(), 0);
    WriteCExoLocStringServer(pCreature->GetLastName(), 0);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHAT, CHAT_PARTY, pMessage, nMessageSize);
}
// PC 0x00592670 GOG 0x005926E0 Xbox 0x0026D790
BOOL CSWSMessage::SendServerToPlayerChat_Talk(unsigned long nPlayerId,
                                              unsigned long oidSpeaker,
                                              const CExoString& sMessage)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(sMessage.GetLength() + 8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSpeaker);
    WriteCExoString(sMessage, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHAT, CHAT_TALK, pMessage, nMessageSize);
}
// PC 0x005926F0 GOG 0x00592760 Xbox 0x0026D810
BOOL CSWSMessage::SendServerToPlayerQuickChat(unsigned long nPlayerId,
                                              unsigned long oidSpeaker,
                                              unsigned short nQuickChat)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(10, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSpeaker);
    WriteWORD(nQuickChat, 16);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_QUICK_CHAT, 0, pMessage, nMessageSize);
}
// PC 0x00592760 GOG 0x005927D0 Xbox 0x0026D880
BOOL CSWSMessage::SendServerToPlayerChat_Tell(unsigned long nPlayerId,
                                            unsigned long oidSpeaker,
                                            const CExoString& sMessage)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidSpeaker);
    if (pCreature == NULL)
    {
        return FALSE;
    }
    CreateWriteMessage(sMessage.GetLength() + 20, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSpeaker);
    WriteCExoString(sMessage, 32);
    WriteFLOAT(pCreature->m_vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(pCreature->m_vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(pCreature->m_vPosition.m_fZ, 1.0f, 32);
    WriteCExoLocStringServer(*pCreature->GetFirstName(), 0);
    WriteCExoLocStringServer(pCreature->GetLastName(), 0);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHAT, CHAT_TELL,
                                     pMessage, nMessageSize);
}
// PC 0x00592870 GOG 0x005928E0 Xbox 0x0026D990
BOOL CSWSMessage::SendServerToPlayerChat_ServerTell(unsigned long nPlayerId,
                                                    const CExoString& sMessage)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(sMessage.GetLength() + 4, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sMessage, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHAT, CHAT_SERVER_TELL, pMessage, nMessageSize);
}
// PC 0x005928F0 GOG 0x00592960 Xbox 0x0026DA10
BOOL CSWSMessage::SendServerToPlayerChat_Shout(unsigned long nPlayerId,
                                               unsigned long oidSpeaker,
                                               const CExoString& sMessage)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidSpeaker);
    CreateWriteMessage(sMessage.GetLength() + 20, RECIPIENT_UNSPECIFIED, 1);
    if (pCreature != NULL)
    {
        WriteOBJECTIDServer(oidSpeaker);
        WriteCExoString(sMessage, 32);
        WriteFLOAT(pCreature->m_vPosition.m_fX, 1.0f, 32);
        WriteFLOAT(pCreature->m_vPosition.m_fY, 1.0f, 32);
        WriteFLOAT(pCreature->m_vPosition.m_fZ, 1.0f, 32);
        WriteCExoLocStringServer(*pCreature->GetFirstName(), 0);
        WriteCExoLocStringServer(pCreature->GetLastName(), 0);
    }
    else
    {
        CExoLocString sFirstName;
        CExoLocString sLastName;
        sFirstName.m_dwStringRef = 67458;
        WriteOBJECTIDServer(OBJECT_INVALID);
        WriteCExoString(sMessage, 32);
        WriteFLOAT(0.0f, 1.0f, 32);
        WriteFLOAT(0.0f, 1.0f, 32);
        WriteFLOAT(0.0f, 1.0f, 32);
        WriteCExoLocStringServer(sFirstName, 0);
        WriteCExoLocStringServer(sLastName, 0);
    }
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHAT, CHAT_SHOUT,
                                     pMessage, nMessageSize);
}
// PC 0x00592AC0 GOG 0x00592B30 Xbox 0x0026DBB0
BOOL CSWSMessage::SendServerToPlayerChat_Whisper(unsigned long nPlayerId,
                                                 unsigned long oidSpeaker,
                                                 const CExoString& sMessage)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(sMessage.GetLength() + 8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSpeaker);
    WriteCExoString(sMessage, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHAT, CHAT_WHISPER, pMessage, nMessageSize);
}
// PC 0x00592B40 GOG 0x00592BB0 Xbox 0x0026DC30
BOOL CSWSMessage::TestObjectVisible(CSWSObject* pObject,
    CSWSObject* pPlayerObject)
{
    if (NWSSENDPLAYERMESSAGE_DEBUG)
    {
        EXOLOG("CSWSMessage::TestObjectVisible() node %p\n", pPlayerObject->AsSWSCreature()->m_lstVisibilityList[0]);
    }
    Vector vObjectPosition = pObject->m_vPosition;
    BOOL bVisible = FALSE;
    Vector vPlayerPosition = pPlayerObject->m_vPosition;
    BOOL bInArea = TRUE;
    if (pPlayerObject->GetArea() == NULL &&
        pPlayerObject->AsSWSCreature() != NULL)
    {
        bInArea = FALSE;
        vPlayerPosition = pPlayerObject->AsSWSCreature()->m_vDesiredAreaLocation;
    }
    float fX = vObjectPosition.m_fX - vPlayerPosition.m_fX;
    float fY = vObjectPosition.m_fY - vPlayerPosition.m_fY;
    float fDistanceSquared = fX * fX + fY * fY;
    float fCheckDistance = 250.0f;
    if (pPlayerObject->AsSWSCreature() != NULL)
    {
        fCheckDistance =
            pPlayerObject->AsSWSCreature()->GetSpotCheckDistance() >=
                pPlayerObject->AsSWSCreature()->GetListenCheckDistance() ?
            pPlayerObject->AsSWSCreature()->GetSpotCheckDistance() :
            pPlayerObject->AsSWSCreature()->GetListenCheckDistance();
    }
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_WAYPOINT ||
        pObject->AsSWSEncounter() != NULL ||
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_STORE ||
        pObject->AsSWSSoundObject() != NULL)
    {
        bVisible = FALSE;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        CSWSArea* pArea = pObject->GetArea();
        if (pPlayerObject->AsSWSCreature() != NULL)
        {
            if (pObject->GetId() == pPlayerObject->GetId() ||
                pObject->AsSWSCreature()->m_bInParty != FALSE)
            {
                bVisible = TRUE;
            }
            else
            {
                bVisible = FALSE;
                if (bInArea == FALSE)
                {
                    if ((fCheckDistance * fCheckDistance >= fDistanceSquared ||
                         pObject->m_bForceAlwaysUpdate != FALSE) &&
                        pObject->AsSWSCreature()->GetInvisible(
                            pPlayerObject->AsSWSCreature()) == 0)
                    {
                        bVisible = TRUE;
                    }
                }
                else
                {
                    CSWVisibilityNode* pNode = pPlayerObject->AsSWSCreature()
                        ->GetVisibleListElement(pObject->GetId());
                    if (pNode != NULL &&
                        (pNode->m_bSeen != 0 || pNode->m_bHeard != 0))
                    {
                        bVisible = TRUE;
                    }
                }
            }
        }
    }
    else if (fCheckDistance * fCheckDistance >= fDistanceSquared ||
             pObject->m_bForceAlwaysUpdate != FALSE)
    {
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
        {
            CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
                ->GetClientObjectByObjectId(pPlayerObject->GetId());
            bVisible = TRUE;
            if (pObject->AsSWSTrigger()->m_bTrap != FALSE)
            {
                if (pObject->AsSWSTrigger()->m_bTrapFlagged != FALSE)
                {
                    bVisible = TRUE;
                }
                else
                {
                    int nFaction = pObject->AsSWSTrigger()->m_nFaction;
                    if (nFaction == pPlayerObject->AsSWSCreature()->m_pStats->m_nFactionId ||
                        pObject->GetReputation(pPlayerObject->GetId(), 0) >=
                            CSWSObject::MIN_FRIENDLY_REPUTATION)
                    {
                        bVisible = TRUE;
                    }
                    else
                    {
                        unsigned long oidPlayer = pPlayerObject->GetId();
                        CSWSTrigger* pTrigger = pObject->AsSWSTrigger();
                        if (pTrigger->m_poidCreatures.Contains(oidPlayer))
                        {
                            bVisible = TRUE;
                        }
                    }
                }
            }
            else if (pObject->AsSWSTrigger()->m_nTriggerType != 0 ||
                     pObject->AsSWSTrigger()->m_nCursor != 0)
            {
                bVisible = TRUE;
            }
        }
        else
        {
            bVisible = TRUE;
        }
    }
    return bVisible;
}
// PC 0x00592E50 GOG 0x00592EC0 Xbox 0x0026DF60
void CSWSMessage::DeleteLastUpdateObjectsInOtherAreas(CSWSPlayer* pPlayer)
{
    CSWSObject* pPlayerObject = pPlayer->GetGameObject();
    CGameObjectArray* pObjectArray =
        g_pAppManager->m_pServerExoApp->GetObjectArray();
    if (pObjectArray == NULL)
    {
        return;
    }

    CExoLinkedListNode* pNode = pPlayer->m_pActiveObjectsLastUpdate->GetHeadPos();
    while (pNode != NULL)
    {
        CLastUpdateObject* pLastUpdateObject =
            pPlayer->m_pActiveObjectsLastUpdate->GetAtPos(pNode);

        if (pPlayerObject != NULL &&
            pLastUpdateObject->m_oidObject == pPlayerObject->m_nId)
        {
            pLastUpdateObject->m_bUpdated = FALSE;
            pPlayer->m_pActiveObjectsLastUpdate->GetNext(pNode);
            continue;
        }

        BOOL bKeep = FALSE;
        CGameObject* pGameObject;
        if (pObjectArray->GetGameObject(pLastUpdateObject->m_oidObject,
                                        &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject->AsSWSObject() != NULL && pPlayerObject != NULL)
        {
            if (pGameObject->AsSWSObject()->GetArea() ==
                pPlayerObject->GetArea())
            {
                bKeep = TRUE;
            }
            else if (pGameObject->AsSWSObject()->GetArea() != NULL &&
                     pPlayerObject->GetArea() == NULL &&
                     pPlayerObject->AsSWSCreature() != NULL &&
                     pGameObject->AsSWSObject()->GetArea()->GetId() ==
                         pPlayerObject->AsSWSCreature()->m_oidDesiredArea)
            {
                bKeep = TRUE;
            }
        }

        if (bKeep == FALSE)
        {
            WriteCHAR(0x44, 8);
            WriteBYTE(pLastUpdateObject->m_nObjectType, 8);
            WriteOBJECTIDServer(pLastUpdateObject->m_oidObject);
            if (pLastUpdateObject->m_nObjectType ==
                    CGameObject::OBJECT_TYPE_CREATURE ||
                pLastUpdateObject->m_nObjectType ==
                    CGameObject::OBJECT_TYPE_PLACEABLE)
            {
                WriteBOOL(1);
                WriteBOOL(pLastUpdateObject->m_bDeleteNoFade);
                WriteDWORD(pLastUpdateObject->m_nFadeOutTime, 32);
                if (pLastUpdateObject->m_nObjectType ==
                    CGameObject::OBJECT_TYPE_CREATURE)
                {
                    WriteBOOL(pLastUpdateObject->m_bKeepCorpse);
                }
            }
            else if (pLastUpdateObject->m_nObjectType ==
                     CGameObject::OBJECT_TYPE_ITEM)
            {
                WriteBOOL(1);
            }
            else if (pLastUpdateObject->m_nObjectType ==
                     CGameObject::OBJECT_TYPE_TRIGGER)
            {
                WriteBYTE(pLastUpdateObject->m_nFadeOutTime, 8);
            }

            CExoLinkedListNode* pDeleteNode = pNode;
            pPlayer->m_pActiveObjectsLastUpdate->GetNext(pNode);
            pPlayer->m_pActiveObjectsLastUpdate->Remove(pDeleteNode);
            delete pLastUpdateObject;
        }
        else
        {
            pPlayer->m_pActiveObjectsLastUpdate->GetNext(pNode);
        }
    }
}
// PC 0x00593080 GOG 0x005930F0 Xbox 0x0026E190
void CSWSMessage::DeleteLastUpdateObjectsForObject(CSWSPlayer* pPlayer,
                                                  unsigned long oidObject)
{
    CSWSObject* pPlayerObject = pPlayer->GetGameObject();
    CGameObjectArray* pObjectArray =
        g_pAppManager->m_pServerExoApp->GetObjectArray();
    if (pObjectArray == NULL)
    {
        return;
    }

    CExoLinkedListNode* pNode = pPlayer->m_pActiveObjectsLastUpdate->GetHeadPos();
    while (pNode != NULL)
    {
        CLastUpdateObject* pLastUpdateObject =
            pPlayer->m_pActiveObjectsLastUpdate->GetAtPos(pNode);
        if (pLastUpdateObject->m_oidObject == oidObject &&
            pLastUpdateObject->m_oidObject != pPlayerObject->m_nId)
        {
            WriteCHAR(GAME_OBJECT_RECORD_DELETE, 8);
            WriteBYTE(pLastUpdateObject->m_nObjectType, 8);
            WriteOBJECTIDServer(pLastUpdateObject->m_oidObject);
            if (pLastUpdateObject->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM ||
                pLastUpdateObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE ||
                pLastUpdateObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
            {
                BOOL bDifferentArea = TRUE;
                CGameObject* pGameObject;
                if (pObjectArray->GetGameObject(pLastUpdateObject->m_oidObject,
                                                &pGameObject) ==
                        CGameObjectArray::SUCCESS &&
                    pGameObject->AsSWSObject() != NULL)
                {
                    if (pGameObject->AsSWSObject()->GetArea() ==
                        pPlayer->GetGameObject()->GetArea())
                    {
                        bDifferentArea = FALSE;
                    }
                }
                WriteBOOL(bDifferentArea);
                if (pLastUpdateObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE ||
                    pLastUpdateObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                {
                    WriteBOOL(pLastUpdateObject->m_bDeleteNoFade);
                    WriteDWORD(pLastUpdateObject->m_nFadeOutTime, 32);
                    if (pLastUpdateObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                    {
                        WriteBOOL(pLastUpdateObject->m_bKeepCorpse);
                    }
                }
            }
            else if (pLastUpdateObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
            {
                WriteBYTE(TRIGGER_DELETE_NORMAL, 8);
            }

            CExoLinkedListNode* pDeleteNode = pNode;
            pPlayer->m_pActiveObjectsLastUpdate->GetNext(pNode);
            pPlayer->m_pActiveObjectsLastUpdate->Remove(pDeleteNode);
            delete pLastUpdateObject;
            return;
        }
        pLastUpdateObject->m_bUpdated = FALSE;
        pPlayer->m_pActiveObjectsLastUpdate->GetNext(pNode);
    }
}
// PC 0x00593250 GOG 0x005932C0 Xbox 0x0026E360
void CSWSMessage::WriteRepositoryUpdate(CSWSPlayer* pPlayer,
    CSWSObject* pObject, CItemRepository* pRepository,
    CSWSPlayerLUOInventory* pLastUpdateInventory, unsigned char nList, char nGUI)
{
    CExoLinkedListNode* pNode = NULL;
    CSWSPlayerLUOInventoryItem* pUpdateItem = NULL;
    int nItem = pRepository->GetNumItems() - 1;
    unsigned long oidItem;
    pLastUpdateInventory->ItemListSetEnd(pNode, nList);

    while (nItem >= 0 || pNode != NULL)
    {
        CSWSItem* pItem = NULL;
        if (nItem >= 0)
        {
            oidItem = pRepository->ItemListGetItemObjectID(nItem);
            pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
            EXOXBOXASSERT(pItem);
        }
        if (pNode != NULL)
        {
            pUpdateItem = pLastUpdateInventory->ItemListGetUpdateItem(pNode, nList);
        }

        if (nItem >= 0)
        {
            if (pNode != NULL)
            {
                if (oidItem != pUpdateItem->m_oidItem)
                {
                    WriteBYTE(GAME_OBJECT_RECORD_GUI_ELEMENTS, 8);
                    WriteBYTE(nGUI, 8);
                    WriteBYTE(GAME_OBJECT_RECORD_DELETE, 8);
                    WriteOBJECTIDServer(pUpdateItem->m_oidItem);
                    CExoLinkedListNode* pDeleteNode = pNode;
                    pLastUpdateInventory->ItemListGetPrev(pNode, nList);
                    pLastUpdateInventory->ItemListRemove(pDeleteNode, nList);
                }
                else if (pItem->m_nStackSize == pUpdateItem->m_nStackSize &&
                         pItem->GetCost() == pUpdateItem->m_nCost)
                {
                    --nItem;
                    pLastUpdateInventory->ItemListGetPrev(pNode, nList);
                }
                else
                {
                    WriteCHAR(GAME_OBJECT_RECORD_GUI_ELEMENTS, 8);
                    WriteCHAR(nGUI, 8);
                    WriteCHAR(GAME_OBJECT_RECORD_UPDATE, 8);
                    WriteOBJECTIDServer(pItem->m_nId);
                    WriteDWORD(pItem->m_nStackSize, 32);
                    WriteDWORD(pItem->GetCost(), 32);
                    pUpdateItem->m_nStackSize = pItem->m_nStackSize;
                    pUpdateItem->m_nCost = pItem->GetCost();
                    --nItem;
                    pLastUpdateInventory->ItemListGetPrev(pNode, nList);
                }
            }
            else
            {
                WriteCHAR(GAME_OBJECT_RECORD_GUI_ELEMENTS, 8);
                WriteCHAR(nGUI, 8);
                WriteCHAR(GAME_OBJECT_RECORD_ADD, 8);
                WriteOBJECTIDServer(oidItem);
                if (pItem->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
                {
                    AddItemAppearanceToMessage(pItem);
                    AddActiveItemPropertiesToMessage(pItem, pObject->AsSWSCreature());
                }
                unsigned long nStackSize = pItem->m_nStackSize;
                pLastUpdateInventory->ItemListAddHead(oidItem, nList,
                    nStackSize, pItem->GetCost());
                --nItem;
            }
        }
        else
        {
            WriteCHAR(GAME_OBJECT_RECORD_GUI_ELEMENTS, 8);
            WriteCHAR(nGUI, 8);
            WriteCHAR(GAME_OBJECT_RECORD_DELETE, 8);
            WriteOBJECTIDServer(pUpdateItem->m_oidItem);
            CExoLinkedListNode* pDeleteNode = pNode;
            pLastUpdateInventory->ItemListGetPrev(pNode, nList);
            pLastUpdateInventory->ItemListRemove(pDeleteNode, nList);
        }
    }
}
// PC 0x0058BAD0 GOG 0x0058BB50 Xbox 0x00266D80
void CSWSMessage::AddItemAppearanceToMessage(CSWSItem* pItem)
{
    int nBaseItem;
    CSWBaseItem* pBaseItem;

    nBaseItem = pItem->m_nBaseItem;
    WriteDWORD(nBaseItem, 32);
    pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem);
#ifdef _XBOX
    if (pBaseItem == NULL)
    {
        EXOXBOXASSERT(0);
    }
    else
#else
    if (pBaseItem != NULL)
#endif
    {
        WriteBYTE(pItem->m_nModelVariation, 8);
        if (pBaseItem->m_nModelType == 1)
        {
            WriteBYTE(pItem->m_nBodyVariation, 8);
            WriteBYTE(pItem->m_nTextureVar, 8);
        }
    }
}
// PC 0x0058BB40 GOG 0x0058BBC0 Xbox 0x00266E00
unsigned long CSWSMessage::ComputeAppearanceUpdateRequired(
    CSWSObject* pObject, CLastUpdateObject* pLastUpdateObject)
{
    unsigned long nAppearanceMask = 0;
    if (pObject->m_nObjectType != CGameObject::OBJECT_TYPE_CREATURE)
    {
        return 0;
    }
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    pCreature->UpdateAppearanceForEquippedItems();
    if (pLastUpdateObject->m_nAppearance != pCreature->m_cAppearanceInfo.m_nAppearance)
    {
        nAppearanceMask = APPEARANCE_UPDATE_TYPE;
    }
    if (pLastUpdateObject->m_nAppearancePart0 != pCreature->m_cAppearanceInfo.m_nAppearancePart0)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_PART0;
    }
    if (pLastUpdateObject->m_nAppearancePart1 != pCreature->m_cAppearanceInfo.m_nAppearancePart1)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_PART1;
    }
    if (pLastUpdateObject->m_nAppearancePart2 != pCreature->m_cAppearanceInfo.m_nAppearancePart2)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_PART2;
    }
    if (pLastUpdateObject->m_nAppearancePart3 != pCreature->m_cAppearanceInfo.m_nAppearancePart3)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_PART3;
    }
    if (pLastUpdateObject->m_nAppearancePart4 != pCreature->m_cAppearanceInfo.m_nAppearancePart4)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_PART4;
    }
    if (pLastUpdateObject->m_nAppearancePart5 != pCreature->m_cAppearanceInfo.m_nAppearancePart5)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_PART5;
    }
    if (pLastUpdateObject->m_nAppearancePart6 != pCreature->m_cAppearanceInfo.m_nAppearancePart6)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_PART6;
    }
    if (pLastUpdateObject->m_nAppearanceState != pCreature->m_cAppearanceInfo.m_bUseBackupHead)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_STATE;
    }
    if (pLastUpdateObject->m_nAppearanceVariant != pCreature->m_cAppearanceInfo.m_nAppearanceHead)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_VARIANT;
    }
    if (pLastUpdateObject->m_nAppearancePart7 != pCreature->m_cAppearanceInfo.m_nAppearancePart7)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_PART7;
    }
    if (pLastUpdateObject->m_nAppearancePart8 != pCreature->m_cAppearanceInfo.m_nAppearancePart8)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_PART8;
    }
    if (pLastUpdateObject->m_oidAppearanceLeftHand != pCreature->m_cAppearanceInfo.m_oidAppearanceLeftHand ||
        pLastUpdateObject->m_oidAppearanceRightHand != pCreature->m_cAppearanceInfo.m_oidAppearanceRightHand ||
        pLastUpdateObject->m_oidAppearanceArmour != pCreature->m_cAppearanceInfo.m_oidAppearanceArmour ||
        pLastUpdateObject->m_oidAppearanceHead != pCreature->m_cAppearanceInfo.m_oidAppearanceHead)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_EQUIPMENT;
    }
    if (pLastUpdateObject->m_nSoundSetFile != pCreature->m_nSoundSetFile)
    {
        nAppearanceMask |= APPEARANCE_UPDATE_FLAGS;
    }
    return nAppearanceMask;
}
// PC 0x0058BC80 GOG 0x0058BD00 Xbox 0x00266F40
BOOL CSWSMessage::ComputeInventoryUpdateRequired(CSWSPlayer* pPlayer,
                                                 unsigned long nSlot)
{
    CSWSObject* pGameObject;
    CSWInventory* pInventory;
    CSWSItem* pItem;

    if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
    {
        int nOverrideCharacter = g_pAppManager->m_pClientExoApp->GetInGameGui()
                                     ->GetTopMenuOverrideCharacter();
        if (nOverrideCharacter != -1)
        {
            pGameObject =
                (CSWSObject*)g_pAppManager->m_pServerExoApp->GetGameObject(
                    g_pAppManager->m_pServerExoApp->GetPartyTable()
                        ->GetNPCObject(nOverrideCharacter, 0, 1));
        }
        else
        {
            pGameObject = pPlayer->GetGameObject();
        }
        if (pGameObject->AsSWSCreature() != NULL &&
            pGameObject->AsSWSCreature()->m_pInventory != NULL)
        {
            pInventory = pGameObject->AsSWSCreature()->m_pInventory;
            pItem = pInventory->GetItemInSlot(1 << nSlot);
            if (pItem != NULL)
            {
                if (pPlayer->m_pInventoryGUI->m_pLastUpdateObject
                        ->m_oidSlot[nSlot] != pItem->m_nId)
                {
                    return TRUE;
                }
                return pItem->m_nStackSize !=
                       pPlayer->m_pInventoryGUI->m_pLastUpdateObject
                           ->m_nStackSizes[nSlot];
            }
            if (pPlayer->m_pInventoryGUI->m_pLastUpdateObject
                    ->m_oidSlot[nSlot] != CGameObjectArray::INVALIDOBJID)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWSMessage::ComputeRepositoryUpdateRequired(CSWSPlayer* pPlayer,  // Xbox 0x00331700
    CExoLinkedListNode* pRepositoryNode, CExoLinkedListNode* pLastUpdateNode)
{
    return TRUE;
}
// PC 0x0058BD80 GOG 0x0058BE00 Xbox 0x00267040
BOOL CSWSMessage::CompareVisualEffectLists(CExoArrayList<CLoopingVisualEffect*>* pFirst,
                                         CExoArrayList<CLoopingVisualEffect*>* pSecond)
{
    int bIsBeam;

    for (int i = 0; i < pFirst->num; i++)
    {
        CLoopingVisualEffect* pEffect = pFirst->element[i];
        unsigned short nVisualEffectId = pEffect->m_nVisualEffectId;
        BOOL bFound = FALSE;
        bIsBeam = pEffect->GetIsBeam();
        for (int j = 0; j < pSecond->num && !bFound; j++)
        {
            if (pSecond->element[j]->m_nVisualEffectId == nVisualEffectId &&
                (!bIsBeam || pSecond->element[j]->m_oidCreator == pEffect->m_oidCreator))
            {
                bFound = TRUE;
            }
        }
        if (!bFound)
        {
            return FALSE;
        }
    }
    for (int i = 0; i < pSecond->num; i++)
    {
        CLoopingVisualEffect* pEffect = pSecond->element[i];
        unsigned short nVisualEffectId = pEffect->m_nVisualEffectId;
        BOOL bFound = FALSE;
        bIsBeam = pEffect->GetIsBeam();
        for (int j = 0; j < pFirst->num && !bFound; j++)
        {
            if (pFirst->element[j]->m_nVisualEffectId == nVisualEffectId &&
                (!bIsBeam || pFirst->element[j]->m_oidCreator == pEffect->m_oidCreator))
            {
                bFound = TRUE;
            }
        }
        if (!bFound)
        {
            return FALSE;
        }
    }
    return TRUE;
}
// PC 0x0058BEC0 GOG 0x0058BF40 Xbox 0x00267180
unsigned short CSWSMessage::ComputeLastUpdate_GuiSkills(CSWSCreature* pCreature)
{
    CSWSCreatureStats* pStats;
    short nSkills;
    int nResult;

    pStats = pCreature->m_pStats;
    nSkills = 0;
    if (pStats->GetCanUseSkill(CSWRules::SKILL_DEMOLITIONS) != 0)
    {
        nSkills = 2;
    }
    if (pStats->GetCanUseSkill(CSWRules::SKILL_STEALTH) != 0)
    {
        nSkills |= 0x10;
    }
    if (pStats->GetCanUseSkill(CSWRules::SKILL_STEALTH) != 0)
    {
        nSkills |= 0x10;
    }
    nResult = pStats->GetCanUseSkill(CSWRules::SKILL_SECURITY);
    if (nResult != 0)
    {
        nSkills |= 0x20;
    }
    return nSkills;
}
// PC 0x0058BF20 GOG 0x0058BFA0 Xbox 0x002671E0
BOOL CSWSMessage::ComputeLastUpdate_GuiKnownSpellUses(
    CSWSCreature* pCreature,
    CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    for (int nClass = 0; nClass < pCreature->m_pStats->m_nNumMultiClasses; nClass++)
    {
        if (CSWClass::IsJedi(int(pCreature->m_pStats->GetClass(nClass))))
        {
            for (int nSpellLevel = 0; nSpellLevel < 1; nSpellLevel++)
            {
                unsigned char nUsesLeft =
                    pLastUpdateObject->GetKnownSpellUsesLeft(nClass, nSpellLevel);
                if (nUsesLeft != pCreature->m_pStats->GetSpellsPerDayLeft(
                                     nClass, nSpellLevel))
                {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
// PC 0x0058BFC0 GOG 0x0058C040 Xbox 0x00267280
void CSWSMessage::UpdateLastUpdateActionQueue(
    CSWSCreature* pCreature,
    CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    int i;
    CSWActionNode* pNode = pCreature->m_pActionQueue;

    for (i = 0; i < 10; i++)
    {
        pLastUpdateObject->m_aActions[i].m_nGroupActionId =
            pNode[i].m_nGroupActionId;
        pLastUpdateObject->m_aActions[i].m_nActionId =
            pNode[i].m_nActionId;
        pLastUpdateObject->m_aActions[i].m_nActionType =
            pNode[i].m_nActionType;
        pLastUpdateObject->m_aActions[i].m_oidTarget =
            pNode[i].m_oidTarget;
        pLastUpdateObject->m_aActions[i].m_vLocation =
            pNode[i].m_vLocation;
        pLastUpdateObject->m_aActions[i].m_nParameter =
            pNode[i].m_nParameter;
    }
}
// PC 0x0058C030 GOG 0x0058C0B0 Xbox 0x002672F0
BOOL CSWSMessage::ComputeLastUpdate_ActionQueue(
    CSWSCreature* pCreature,
    CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    int i;
    CSWActionNode* pNode = pCreature->m_pActionQueue;

    for (i = 0; i < 10; i++)
    {
        if (pNode[i].m_nGroupActionId !=
                pLastUpdateObject->m_aActions[i].m_nGroupActionId ||
            pNode[i].m_nActionId !=
                pLastUpdateObject->m_aActions[i].m_nActionId ||
            pNode[i].m_nActionType !=
                pLastUpdateObject->m_aActions[i].m_nActionType ||
            pNode[i].m_oidTarget !=
                pLastUpdateObject->m_aActions[i].m_oidTarget ||
            equal(pNode[i].m_vLocation,
                pLastUpdateObject->m_aActions[i].m_vLocation) == 0)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWSMessage::ComputeLastUpdate_GuiNumberMemorizedSpells(
    CSWSCreature* pCreature, CSWSPlayerLastUpdateObject* pLastUpdateObject)
{
    return FALSE;
}
// PC 0x0058C0A0 GOG 0x0058C120 Xbox 0x00267360
unsigned short CSWSMessage::ComputeLastUpdate_PlayerState(
    CSWSCreature* pCreature)
{
    short nState;

    nState = 0;
    if (pCreature->GetDetectMode() == 1)
    {
        nState = PLAYER_STATE_DETECT;
    }
    if (pCreature->m_nStealthMode == 1)
    {
        nState |= PLAYER_STATE_STEALTH;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_PARRY)
    {
        nState |= PLAYER_STATE_ASSOCIATE_1;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK)
    {
        nState |= PLAYER_STATE_ASSOCIATE_2;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK)
    {
        nState |= PLAYER_STATE_ASSOCIATE_3;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS)
    {
        nState |= PLAYER_STATE_ASSOCIATE_5;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT)
    {
        nState |= PLAYER_STATE_ASSOCIATE_6;
    }
    if (pCreature->m_bForcedWalk == TRUE)
    {
        nState |= PLAYER_STATE_CREATURE_8E8;
    }
    if (pCreature->m_nSpecialWalkAnimation != 0)
    {
        nState |= PLAYER_STATE_SPECIAL_WALK;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_COUNTERSPELL)
    {
        nState |= PLAYER_STATE_ASSOCIATE_4;
    }
    if (pCreature->m_bPMIsDisguised != FALSE)
    {
        nState |= PLAYER_STATE_DISGUISED;
    }
    if (pCreature->m_bCommandable != 0)
    {
        nState |= PLAYER_STATE_CREATURE_E8;
    }
    if (pCreature->m_nExcitedStateTimer > 0)
    {
        nState |= PLAYER_STATE_CREATURE_384;
    }
    return nState;
}
// PC 0x0058C150 GOG 0x0058C1D0 Xbox 0x00267410
unsigned char CSWSMessage::ComputeLastUpdate_AssociateState(
    CSWSCreature* pCreature)
{
    unsigned char nState;

    nState = 0;
    if (pCreature->GetDetectMode() == 1)
    {
        nState = 1;
    }
    if (pCreature->m_nStealthMode == 1)
    {
        nState |= 2;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_PARRY)
    {
        nState |= 4;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK)
    {
        nState |= 8;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK)
    {
        nState |= 0x10;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS)
    {
        nState |= 0x20;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT)
    {
        nState |= 0x40;
    }
    if (pCreature->m_nActiveCombatMode == SWSOBJECT_COMBAT_MODE_COUNTERSPELL)
    {
        nState |= 0x80;
    }
    return nState;
}
// PC 0x0058C1B0 GOG 0x0058C230 Xbox 0x00267470
void CSWSMessage::WriteGameObjUpdate_WriteInventorySlotAdd(
    CSWSCreature* pCreature, CSWSItem* pItem, unsigned long nSlot)
{
    WriteCHAR(0x41, 8);
    WriteOBJECTIDServer(pItem->GetId());
    WriteDWORD(nSlot, 32);
    if (nSlot == 16 || nSlot == 32)
    {
        WriteBOOL(pCreature->GetLastInstantEquip(nSlot));
    }
    AddItemAppearanceToMessage(pItem);
    AddActiveItemPropertiesToMessage(pItem, pCreature);
}
// PC 0x0058C220 GOG 0x0058C2A0 Xbox 0x002674E0
unsigned long CSWSMessage::SelectCategoryForGameObject(CGameObject* pGameObject,
    CSWSObject* pPlayerObject)
{
    int nCategory = GAME_OBJECT_CATEGORY_NONE;

    if (pGameObject->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pGameObject->AsSWSCreature();
        if (pPlayerObject->m_nId == pGameObject->m_nId)
        {
            nCategory = GAME_OBJECT_CATEGORY_PLAYER;
        }
        else if (pCreature->m_bCombatState == TRUE)
        {
            nCategory = GAME_OBJECT_CATEGORY_CREATURE_COMBAT;
        }
        else
        {
            nCategory = GAME_OBJECT_CATEGORY_CREATURE;
        }
    }
    else if (pGameObject->AsSWSDoor() != NULL)
    {
        nCategory = GAME_OBJECT_CATEGORY_DOOR;
    }
    else if (pGameObject->AsSWSPlaceable() != NULL)
    {
        CSWSPlaceable* pPlaceable = pGameObject->AsSWSPlaceable();
        if (pPlaceable->m_bStatic == FALSE)
        {
            nCategory = GAME_OBJECT_CATEGORY_PLACEABLE;
        }
    }
    else if (pGameObject->AsSWSItem() != NULL)
    {
        nCategory = GAME_OBJECT_CATEGORY_ITEM;
    }
    else if (pGameObject->AsSWSAreaOfEffectObject() != NULL)
    {
        nCategory = GAME_OBJECT_CATEGORY_AREA_OF_EFFECT;
    }
    else if (pGameObject->AsSWSTrigger() != NULL)
    {
        nCategory = GAME_OBJECT_CATEGORY_TRIGGER;
    }

    return nCategory;
}

static CSWSPlayerLUOSortedObjectList* AllocateSortedObjectLists(int nCount)
{
    return new CSWSPlayerLUOSortedObjectList[nCount];
}
// PC 0x0058C2F0 GOG 0x0058C370 Xbox 0x002675B0
CSWSPlayerLUOSortedObjectList* CSWSMessage::SortObjectsForGameObjectUpdate(
    CSWSPlayer* pPlayer, CSWSObject* pPlayerObject,
    CGameObjectArray* pObjectArray, int* pnObjectCount)
{
    int nObjectCount = 0;
    int nAllocated = 0;
    CSWSPlayerLUOSortedObjectList* pObjects = NULL;
    CGameObject* pObject = NULL;
    CSWSArea* pArea = NULL;
    Vector vPlayerPosition;
    if (pPlayerObject != NULL)
    {
        pArea = pPlayerObject->GetArea();
        vPlayerPosition = pPlayerObject->m_vPosition;
    }
    if (pArea == NULL)
    {
        CSWSCreature* pCreature = pPlayerObject->AsSWSCreature();
        if (pCreature != NULL)
        {
            CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
            if (pModule != NULL)
            {
                pArea = pModule->GetArea();
                vPlayerPosition = pCreature->m_vDesiredAreaLocation;
            }
        }
    }
    if (pArea != NULL)
    {
        unsigned long oidObject;
        if (pArea->GetFirstObjectInArea(oidObject) == 1)
        {
            do
            {
                if (pObjectArray->GetGameObject(oidObject, &pObject) ==
                        CGameObjectArray::SUCCESS && pObject != NULL &&
                    pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
                {
                    CSWSObject* pServerObject = (CSWSObject*)pObject;
#ifdef _XBOX
                    float fX = pServerObject->m_vPosition.m_fX - vPlayerPosition.m_fX;
                    float fY = pServerObject->m_vPosition.m_fY - vPlayerPosition.m_fY;
                    BOOL bInclude = FALSE;
                    float fDistanceSquared = fX * fX + fY * fY;
#else
                    float fY = pServerObject->m_vPosition.m_fY - vPlayerPosition.m_fY;
                    float fX = pServerObject->m_vPosition.m_fX - vPlayerPosition.m_fX;
#endif
#ifndef _XBOX
                    float fDistanceSquared = fX * fX + fY * fY;
                    BOOL bInclude = FALSE;
#endif
                    float fVisibleDistance = DEFAULT_OBJECT_VISIBLE_DISTANCE;
                    if (pPlayerObject->AsSWSCreature() != NULL)
                    {
                        fVisibleDistance =
                            pPlayerObject->AsSWSCreature()->GetSpotCheckDistance() >=
                            pPlayerObject->AsSWSCreature()->GetListenCheckDistance() ?
                            pPlayerObject->AsSWSCreature()->GetSpotCheckDistance() :
                            pPlayerObject->AsSWSCreature()->GetListenCheckDistance();
                    }
                    int nOverride = 0;
                    if (pObject->AsSWSObject() != NULL)
                    {
                        nOverride = pObject->AsSWSObject()->m_bForceAlwaysUpdate;
                    }
                    if (fDistanceSquared < fVisibleDistance * fVisibleDistance ||
                        nOverride != 0)
                    {
                        bInclude = TRUE;
                    }
                    else
                    {
                        CLastUpdateObject* pLastUpdateObject =
                            pPlayer->GetLastUpdateObject(pPlayerObject->GetId());
                        if (pLastUpdateObject != NULL)
                        {
                            bInclude = TRUE;
                        }
                    }
                    unsigned long nCategory = SelectCategoryForGameObject(pObject, pPlayerObject);
                    if (bInclude == TRUE && nCategory != GAME_OBJECT_CATEGORY_NONE)
                    {
                        if (nAllocated == nObjectCount)
                        {
                            CSWSPlayerLUOSortedObjectList* pNewObjects = new CSWSPlayerLUOSortedObjectList[nAllocated + CSWSPlayerLUOSortedObjectList::ALLOCATION_INCREMENT];
                            if (nObjectCount > 0)
                            {
                                for (int nCopy = 0; nCopy < nObjectCount; ++nCopy)
                                {
                                    pNewObjects[nCopy].m_fDistance = pObjects[nCopy].m_fDistance;
                                    pNewObjects[nCopy].m_nCategory = pObjects[nCopy].m_nCategory;
                                    pNewObjects[nCopy].m_oidObject = pObjects[nCopy].m_oidObject;
                                }
                                delete[] pObjects;
                            }
                            pObjects = pNewObjects;
                            nAllocated += CSWSPlayerLUOSortedObjectList::ALLOCATION_INCREMENT;
                        }
                        int nInsert;
                        for (nInsert = nObjectCount - 1; nInsert >= 0; --nInsert)
                        {
#ifdef _XBOX
                            float fDistance;
                            if (nCategory < pObjects[nInsert].m_nCategory ||
                                (nCategory == pObjects[nInsert].m_nCategory &&
                                 fDistanceSquared < (fDistance = pObjects[nInsert].m_fDistance) * fDistance))
#else
                            if (nCategory < pObjects[nInsert].m_nCategory ||
                                (nCategory == pObjects[nInsert].m_nCategory &&
                                 fDistanceSquared < pObjects[nInsert].m_fDistance *
                                                    pObjects[nInsert].m_fDistance))
#endif
                            {
                                pObjects[nInsert + 1].m_fDistance = pObjects[nInsert].m_fDistance;
                                pObjects[nInsert + 1].m_nCategory = pObjects[nInsert].m_nCategory;
                                pObjects[nInsert + 1].m_oidObject = pObjects[nInsert].m_oidObject;
                            }
                            else
                                break;
                        }
                        ++nInsert;
                        pObjects[nInsert].m_fDistance = sqrt(fDistanceSquared);
                        pObjects[nInsert].m_nCategory = nCategory;
                        pObjects[nInsert].m_oidObject = oidObject;
                        ++nObjectCount;
                    }
                }
            } while (pArea->GetNextObjectInArea(oidObject) == 1);
        }
    }
    *pnObjectCount = nObjectCount;
    return pObjects;
}
// PC 0x005934E0 GOG 0x00593550 Xbox 0x0026E5F0
int CSWSMessage::SendServerToPlayerSafeProjectileProjectile(
    CSWSPlayer* pPlayer, unsigned long oidSource, unsigned long oidTarget,
    Vector vStart, Vector vEnd, unsigned long nProjectileType,
    unsigned char nProjectileFlags, int nDelay, unsigned char nSpellType,
    unsigned char nSpellLevel, int nSpellId)
{
    int nResult = 0;
    unsigned long nPlayerId;
    unsigned char* pMessage = 0;
    unsigned long nMessageSize = 0;

    CreateWriteMessage(47, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSource);
    WriteOBJECTIDServer(oidTarget);
    WriteVector(vStart);
    WriteVector(vEnd);
    WriteDWORD(nProjectileType, 32);
    WriteBYTE(nProjectileFlags, 8);
    WriteINT(nDelay, 32);
    WriteBYTE(nSpellType, 8);
    WriteBYTE(nSpellLevel, 8);
    WriteINT(nSpellId, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) != 0)
    {
        nPlayerId = pPlayer->m_nPlayerId;
        nResult =
            SendServerToPlayerMessage(nPlayerId, MESSAGE_SAFE_PROJECTILE, MESSAGE_SAFE_PROJECTILE_PROJECTILE, pMessage, nMessageSize);
    }
    return nResult;
}
// PC 0x005935D0 GOG 0x00593640 Xbox 0x0026E6E0
int CSWSMessage::SendServerToPlayerSafeProjectileSpell(
    CSWSPlayer* pPlayer, unsigned long oidSource, unsigned long oidTarget,
    Vector vStart, Vector vEnd, unsigned long nProjectileType,
    unsigned char nSpellType, unsigned long nSpellId, unsigned char nPathType,
    unsigned char nSpellLevel, unsigned char nCasterLevel, unsigned long nDelay,
    int nVisualEffect)
{
    int nResult;
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(49, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidSource);
    WriteOBJECTIDServer(oidTarget);
    WriteFLOAT(vStart.m_fX, 1.0f, 32);
    WriteFLOAT(vStart.m_fY, 1.0f, 32);
    WriteFLOAT(vStart.m_fZ, 1.0f, 32);
    WriteFLOAT(vEnd.m_fX, 1.0f, 32);
    WriteFLOAT(vEnd.m_fY, 1.0f, 32);
    WriteFLOAT(vEnd.m_fZ, 1.0f, 32);
    WriteDWORD(nProjectileType, 32);
    WriteBYTE(nSpellType, 8);
    WriteDWORD(nDelay, 32);
    WriteINT(nVisualEffect, 32);
    if (nSpellType == 6)
    {
        WriteDWORD(nSpellId, 32);
    }
    else if (nSpellType == 7)
    {
        WriteDWORD(nSpellId, 32);
        WriteBYTE(nCasterLevel, 8);
    }
    else
    {
        WriteBYTE(nCasterLevel, 8);
        WriteBYTE(nPathType, 8);
        WriteBYTE(nSpellLevel, 8);
    }
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_SAFE_PROJECTILE, MESSAGE_SAFE_PROJECTILE_SPELL, pMessage, nMessageSize);
}
// PC 0x00593740 GOG 0x005937B0 Xbox 0x0026E850
void CSWSMessage::TestPartyObjectUpdateDifferences(CSWSPlayer* pPlayer,
    CSWSCreature* pCreature, CLastUpdatePartyObject** ppLastUpdateObject,
    unsigned long* pnUpdateMask)
{
    CSWSCreature* pPlayerCreature = pPlayer->GetGameObject()->AsSWSCreature();
    CExoLinkedListNode* pNode = pPlayer->m_pPartyObjectsLastUpdate->GetHeadPos();
    *pnUpdateMask = 0;
    while (pNode != NULL)
    {
        *ppLastUpdateObject =
            pPlayer->m_pPartyObjectsLastUpdate->GetAtPos(pNode);
        if ((*ppLastUpdateObject)->m_oidObject == pCreature->GetId())
        {
            (*ppLastUpdateObject)->m_bUpdated = TRUE;
            *pnUpdateMask = 0;
            pCreature->ComputeAIState();
            unsigned char nAIStateReputation;
            if (pPlayerCreature != NULL)
            {
                nAIStateReputation =
                    pPlayerCreature->GetAIStateReputation(pCreature->GetId());
            }
            else
            {
                nAIStateReputation = 2;
            }

            if ((*ppLastUpdateObject)->m_nAIStateFlags != pCreature->m_nAIStateFlags ||
                (*ppLastUpdateObject)->m_nAIState != pCreature->m_nAIState ||
                (*ppLastUpdateObject)->m_nActivity != (unsigned short)pCreature->m_nActivity ||
                (*ppLastUpdateObject)->m_oidAITarget != pCreature->m_oidAIStateActee ||
                (*ppLastUpdateObject)->m_nAIStateReputation != nAIStateReputation ||
                (*ppLastUpdateObject)->m_bCombatState != pCreature->m_bCombatState ||
                (*ppLastUpdateObject)->m_nStealthMode != pCreature->m_nStealthMode)
            {
                *pnUpdateMask |= OBJECT_UPDATE_AI_STATE;
            }

            if (pCreature->m_oidArea != (*ppLastUpdateObject)->m_oidArea)
            {
                *pnUpdateMask |= OBJECT_UPDATE_AREA | OBJECT_UPDATE_POSITION;
            }

            if (pCreature->m_oidArea == pPlayerCreature->m_oidArea)
            {

                int nTileDeltaX = 1;
                int nTileDeltaY = 0;
                if (abs(nTileDeltaX) + abs(nTileDeltaY) <= 3)
                {
                    Vector vDelta = (*ppLastUpdateObject)->m_vPosition -
                                    pCreature->m_vPosition;
                    if (vDelta * vDelta >= 4.0f)
                    {
                        *pnUpdateMask |= OBJECT_UPDATE_POSITION;
                    }
                }
            }

            if ((*ppLastUpdateObject)->m_nCurrentHitPoints != pCreature->GetCurrentHitPoints(TRUE) ||
                (*ppLastUpdateObject)->m_nBaseMaxHitPoints != (short)pCreature->m_nMaxHitPoints ||
                (*ppLastUpdateObject)->m_nTemporaryHitPoints != (short)pCreature->m_nTemporaryHitPoints ||
                (*ppLastUpdateObject)->m_nMaxHitPoints != pCreature->GetMaxHitPoints(TRUE))
            {
                *pnUpdateMask |= OBJECT_UPDATE_HIT_POINTS;
            }

            if ((*ppLastUpdateObject)->m_nCurrentForcePoints != pCreature->m_pStats->m_nCurrentForcePoints ||
                (*ppLastUpdateObject)->m_nForcePoints != pCreature->m_pStats->m_nForcePoints ||
                (*ppLastUpdateObject)->m_nTemporaryForcePoints != pCreature->m_pStats->m_nTemporaryForcePoints ||
                (*ppLastUpdateObject)->m_nMaxForcePoints != pCreature->GetMaxForcePoints())
            {
                *pnUpdateMask |= OBJECT_UPDATE_FORCE_POINTS;
            }

            if (pCreature->AsSWSCreature()->m_nAreaWaitState != (*ppLastUpdateObject)->m_nAreaWaitState ||
                ((pCreature->AsSWSCreature()->m_nAIStateFlags & CSWSCreature::AI_STATE_CAN_USE_MIND) ==
                    CSWSCreature::AI_STATE_CAN_USE_MIND) != (*ppLastUpdateObject)->m_bFreeWill ||
                (pCreature->AsSWSCreature()->GetFaction()->GetLeader() == pCreature->GetId() ? TRUE : FALSE) !=
                    (*ppLastUpdateObject)->m_bPartyLeader ||
                pCreature->GetFaction()->GetSingletonParty() != (*ppLastUpdateObject)->m_bSingletonParty ||
                pCreature->AsSWSCreature()->GetInvitedToParty() != (*ppLastUpdateObject)->m_bInvitedToParty ||
                pCreature->m_nPoisonState != (*ppLastUpdateObject)->m_nPoisonState ||
                pCreature->m_bDiseased != (*ppLastUpdateObject)->m_bDiseased)
            {
                *pnUpdateMask |= OBJECT_UPDATE_PARTY_STATE;
            }

            if ((*ppLastUpdateObject)->m_nPortraitId != pCreature->GetPortraitId() ||
                (*ppLastUpdateObject)->m_cPortrait != pCreature->GetPortrait())
            {
                *pnUpdateMask |= OBJECT_UPDATE_PORTRAIT;
            }
            return;
        }

        pPlayer->m_pActiveObjectsLastUpdate->GetNext(pNode);
    }

    *ppLastUpdateObject = new CLastUpdatePartyObject;
    (*ppLastUpdateObject)->m_bUpdated = TRUE;
    (*ppLastUpdateObject)->m_oidObject = pCreature->m_nId;
    *pnUpdateMask = OBJECT_UPDATE_NEW_PARTY_OBJECT;
    pPlayer->m_pPartyObjectsLastUpdate->AddHead(*ppLastUpdateObject);
}
// PC 0x00593AD0 GOG 0x00593B40 Xbox 0x0026EBD0
BOOL CSWSMessage::SendServerToPlayerExamineGui_CreatureData(
    CSWSPlayer* pPlayer, unsigned long oidObject)
{
    unsigned long nPlayerId = pPlayer->m_nPlayerId;
    g_pAppManager->m_pServerExoApp->GetNetLayer()->GetPlayerInfo(nPlayerId);
    CGameObject* pGameObject = NULL;
    CGameObjectArray* pObjectArray =
        g_pAppManager->m_pServerExoApp->GetObjectArray();
    CExoLocString lsDescription;
    if (pObjectArray->GetGameObject(oidObject, &pGameObject) !=
        CGameObjectArray::SUCCESS)
        return FALSE;
    CSWSCreature* pCreature = pGameObject->AsSWSCreature();
    if (pCreature == NULL)
        return FALSE;

    lsDescription = pCreature->GetStats()->m_lsDescription;
    unsigned long nMessageSize = 8;
    pPlayer->GetLastUpdateObject(oidObject);
    CreateWriteMessage(nMessageSize, nPlayerId, 1);
    WriteOBJECTIDServer(pCreature->GetId());
    WriteCExoLocStringServer(lsDescription, 0);
    WriteBOOL(1);
    WriteCExoLocStringServer(*pCreature->GetFirstName(), 0);
    WriteCExoLocStringServer(pCreature->GetLastName(), 0);
    unsigned short nPortraitId = pCreature->GetPortraitId();
    WriteWORD(nPortraitId, 16);
    if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
        WriteCResRef(pCreature->GetStats()->m_cPortrait, 16);
    WriteBYTE(pCreature->GetDamageLevel(), 8);
    WriteBYTE(pPlayer->GetGameObject()->AsSWSCreature()->
        GetAIStateReputation(pCreature->GetId()), 8);
    CSWSCreatureStats* pStats = pCreature->GetStats();
    float fChallengeRating;
    if (pStats->GetIsPC())
        fChallengeRating = (float)pStats->GetLevel(0);
    else
        fChallengeRating = pStats->m_fChallengeRating;
    WriteFLOAT(fChallengeRating, 1.0f, 32);
    unsigned char* pMessage;
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
        return FALSE;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_EXAMINE_GUI,
        EXAMINE_GUI_CREATURE_DATA, pMessage, nMessageSize);
}
// PC 0x00593D30 GOG 0x00593DA0 Xbox 0x0026EDF0
BOOL CSWSMessage::SendServerToPlayerExamineGui_ItemData(
    CSWSPlayer* pPlayer, unsigned long oidItem)
{
    unsigned long nPlayerId;
    CSWSItem* pItem;
    int nResult;
    unsigned char* pMessage;
    unsigned long nMessageSize;

    nPlayerId = pPlayer->m_nPlayerId;
    CreateWriteMessage(0x80, nPlayerId, 1);
    pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        WriteOBJECTIDServer(pItem->GetId());

        BOOL bIdentified = TRUE;
        WriteBOOL(bIdentified);
        if (pCreature != NULL)
        {
            WriteBOOL(pCreature->CanUseItem(pItem, 0));
        }
        else
        {
            WriteBOOL(0);
        }

        CExoLocString* pDescription =
            bIdentified ? &pItem->m_sDescIdentified : &pItem->m_sDescription;
        CExoLocString lsDescription = *pDescription;
        if (HasValidString(lsDescription, 0))
        {
            WriteCExoLocStringServer(lsDescription, 0);
        }
        else if (bIdentified)
        {
            pDescription = &pItem->m_sDescription;
            lsDescription = *pDescription;
            WriteCExoLocStringServer(lsDescription, 0);
        }
        else
        {
            WriteCExoLocStringServer(CExoLocString(), 0);
        }

        BOOL bMeetsLevelRequirement = FALSE;
        if (pCreature != NULL)
        {
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            if (pStats->GetLevel(0) >= pItem->GetMinEquipLevel())
            {
                bMeetsLevelRequirement = TRUE;
            }
        }
        WriteBOOL(bMeetsLevelRequirement);
        if (!bMeetsLevelRequirement)
        {
            WriteBYTE(pItem->GetMinEquipLevel(), 8);
        }
        int nCharges = pItem->m_nCharges;
        WriteINT(nCharges, 32);
        WriteINT(pItem->GetWeight(), 32);

        int nActiveProperties = pItem->m_nActiveProperties;
        int nPassiveProperties = pItem->m_nPassiveProperties;
        int i;
        CSWItemProperty* pProperty;
        for (i = 0; i < nPassiveProperties; i++)
        {
            pProperty = pItem->GetPassiveProperty(i);
        }
        WriteWORD(nActiveProperties + nPassiveProperties, 16);
        for (i = 0; i < nActiveProperties; i++)
        {
            pProperty = pItem->GetActiveProperty(i);
            unsigned short nPropertyType = pProperty->m_nPropertyName;
            WriteWORD(nPropertyType, 16);
            unsigned short nSubtype = pProperty->m_nSubtype;
            WriteWORD(nSubtype, 16);
            unsigned short nCostValue = pProperty->m_nCostValue;
            WriteWORD(nCostValue, 16);
            unsigned char nParam1Value = pProperty->m_nParam1Value;
            WriteBYTE(nParam1Value, 8);
        }
        for (i = 0; i < nPassiveProperties; i++)
        {
            pProperty = pItem->GetPassiveProperty(i);
        }
    }
    else
    {
        WriteOBJECTIDServer(CGameObjectArray::INVALIDOBJID);
    }
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_EXAMINE_GUI, EXAMINE_GUI_ITEM_DATA, pMessage,
                                     nMessageSize);
}
// PC 0x00593F90 GOG 0x00594000 Xbox 0x0026F030
BOOL CSWSMessage::SendServerToPlayerExamineGui_PlaceableData(
    CSWSPlayer* pPlayer, unsigned long oidObject)
{
    unsigned long nPlayerId;
    CGameObjectArray* pObjectArray;
    CGameObject* pGameObject;
    CSWSPlaceable* pPlaceable;
    int nResult;
    unsigned char* pMessage;
    unsigned long nMessageSize;

    nPlayerId = pPlayer->m_nPlayerId;
    CreateWriteMessage(0x80, nPlayerId, 1);
    pGameObject = NULL;
    pObjectArray = g_pAppManager->m_pServerExoApp->GetObjectArray();
    if (pObjectArray->GetGameObject(oidObject, &pGameObject) ==
        CGameObjectArray::SUCCESS)
    {
        pPlaceable = pGameObject->AsSWSPlaceable();
        if (pPlaceable != NULL)
        {
            WriteOBJECTIDServer(pPlaceable->m_nId);
            WriteCExoLocStringServer(pPlaceable->m_lsDescription, 0);
        }
    }
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_EXAMINE_GUI, MESSAGE_EXAMINE_GUI_PLACEABLE_DATA, pMessage,
                                     nMessageSize);
}
// PC 0x00594050 GOG 0x005940C0 Xbox 0x0026F0F0
int CSWSMessage::SendServerToPlayerExamineGui_MineData(
    CSWSPlayer* pPlayer, unsigned long oidObject, CSWSCreature* pCreature,
    BOOL bRecoverable)
{
    unsigned long nPlayerId;
    CGameObject* pGameObject;
    int nSkillRank;
    int nDisarmDC;
    unsigned char* pMessage;
    unsigned long nMessageSize;

    nPlayerId = pPlayer->m_nPlayerId;
    pGameObject = g_pAppManager->m_pServerExoApp->GetGameObject(oidObject);
    if (pGameObject == NULL)
        return 0;
    nSkillRank = pCreature->m_pStats->GetSkillRank(
        CSWRules::SKILL_DEMOLITIONS, NULL, 0) + 20;
    g_pAppManager->m_pServerExoApp->GetNetLayer()->GetPlayerInfo(nPlayerId);
    CreateWriteMessage(10, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteBOOL(bRecoverable);
    if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        nDisarmDC = pGameObject->AsSWSTrigger()->GetDisarmDC();
        CSWSTrigger* pTrigger = pGameObject->AsSWSTrigger();
        WriteBYTE(pTrigger->m_nTrapType, 8);
        if (pGameObject->AsSWSTrigger()->m_bTrapDisarmable &&
            nDisarmDC <= CSWRules::MAX_TRAP_DISARM_DC)
        {
            if (nDisarmDC <= nSkillRank - 15)
                WriteBYTE(EXAMINE_MINE_EASY, 8);
            else if (nDisarmDC <= nSkillRank - 10)
                WriteBYTE(EXAMINE_MINE_MODERATE, 8);
            else if (nDisarmDC <= nSkillRank - 5)
                WriteBYTE(EXAMINE_MINE_DIFFICULT, 8);
            else if (nDisarmDC <= nSkillRank)
                WriteBYTE(EXAMINE_MINE_VERY_DIFFICULT, 8);
            else
                WriteBYTE(EXAMINE_MINE_IMPOSSIBLE, 8);
        }
        else
            WriteBYTE(EXAMINE_MINE_IMPOSSIBLE, 8);
    }
    else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        nDisarmDC = pGameObject->AsSWSDoor()->GetDisarmDC();
        CSWSDoor* pDoor = pGameObject->AsSWSDoor();
        WriteBYTE(pDoor->m_nTrapType, 8);
        if (pGameObject->AsSWSDoor()->m_bTrapDisarmable &&
            nDisarmDC <= CSWRules::MAX_TRAP_DISARM_DC)
        {
            if (nDisarmDC <= nSkillRank - 15)
                WriteBYTE(EXAMINE_MINE_EASY, 8);
            else if (nDisarmDC <= nSkillRank - 10)
                WriteBYTE(EXAMINE_MINE_MODERATE, 8);
            else if (nDisarmDC <= nSkillRank - 5)
                WriteBYTE(EXAMINE_MINE_DIFFICULT, 8);
            else if (nDisarmDC <= nSkillRank)
                WriteBYTE(EXAMINE_MINE_VERY_DIFFICULT, 8);
            else
                WriteBYTE(EXAMINE_MINE_IMPOSSIBLE, 8);
        }
        else
            WriteBYTE(EXAMINE_MINE_IMPOSSIBLE, 8);
    }
    else if (pGameObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        nDisarmDC = pGameObject->AsSWSPlaceable()->GetDisarmDC();
        CSWSPlaceable* pPlaceable = pGameObject->AsSWSPlaceable();
        WriteBYTE(pPlaceable->m_nTrapType, 8);
        if (pGameObject->AsSWSPlaceable()->m_bTrapDisarmable &&
            nDisarmDC <= CSWRules::MAX_TRAP_DISARM_DC)
        {
            if (nDisarmDC <= nSkillRank - 15)
                WriteBYTE(EXAMINE_MINE_EASY, 8);
            else if (nDisarmDC <= nSkillRank - 10)
                WriteBYTE(EXAMINE_MINE_MODERATE, 8);
            else if (nDisarmDC <= nSkillRank - 5)
                WriteBYTE(EXAMINE_MINE_DIFFICULT, 8);
            else if (nDisarmDC <= nSkillRank)
                WriteBYTE(EXAMINE_MINE_VERY_DIFFICULT, 8);
            else
                WriteBYTE(EXAMINE_MINE_IMPOSSIBLE, 8);
        }
        else
            WriteBYTE(EXAMINE_MINE_IMPOSSIBLE, 8);
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
        return 0;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_EXAMINE_GUI, MESSAGE_EXAMINE_GUI_MINE_DATA, pMessage,
                                     nMessageSize);
}
// PC 0x00594260 GOG 0x005942D0 Xbox 0x0026F300
BOOL CSWSMessage::SendServerToPlayerExamineGui_DoorData(
    CSWSPlayer* pPlayer, unsigned long oidObject)
{
    unsigned long nPlayerId;
    CGameObjectArray* pObjectArray;
    CGameObject* pGameObject;
    CSWSDoor* pDoor;
    int nResult;
    unsigned char* pMessage;
    unsigned long nMessageSize;

    nPlayerId = pPlayer->m_nPlayerId;
    CreateWriteMessage(0x80, nPlayerId, 1);
    pGameObject = NULL;
    pObjectArray = g_pAppManager->m_pServerExoApp->GetObjectArray();
    if (pObjectArray->GetGameObject(oidObject, &pGameObject) ==
        CGameObjectArray::SUCCESS)
    {
        pDoor = pGameObject->AsSWSDoor();
        if (pDoor != NULL)
        {
            WriteOBJECTIDServer(pDoor->m_nId);
            WriteCExoLocStringServer(pDoor->m_locDescription, 0);
        }
    }
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_EXAMINE_GUI,
                                     EXAMINE_GUI_DOOR_DATA, pMessage,
                                     nMessageSize);
}
// PC 0x00594320 GOG 0x00594390 Xbox 0x0026F3C0
BOOL CSWSMessage::SendServerToPlayerGameObjUpdate_ObjControl(
    unsigned long nPlayerId, unsigned long oidObject)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_GAME_OBJECT_UPDATE, CSWCMessage::GAME_OBJECT_UPDATE_CONTROL_OBJECT, pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerDialogEntry(unsigned long nPlayerId, unsigned long oidTarget,
                                                unsigned long oidSpeaker, unsigned long oidListener,
                                                unsigned long oidCamera, unsigned char nGender,
                                                CExoLocString& sText, unsigned long nAnimations,
                                                unsigned long* pAnimationObjects,
                                                unsigned short* pAnimations,
                                                unsigned long nCameraAngle, int nCameraId,
                                                float fCameraHeight, float fTargetHeight,
                                                unsigned long oidCameraTarget,
                                                unsigned short nCameraAnimation, float fFieldOfView,
                                                unsigned char nFadeType, Vector vFadeColor,
                                                float fFadeDelay, float fFadeLength)
{
    unsigned long nMessageSize;
    unsigned char* pMessage = NULL;
    unsigned long i;

    nMessageSize = nAnimations * 6 + 47;
    if (nFadeType != 0)
    {
        nMessageSize += 20;
    }
    CreateWriteMessage(nMessageSize, nPlayerId, 1);
    WriteOBJECTIDServer(oidTarget);
    WriteOBJECTIDServer(oidSpeaker);
    WriteOBJECTIDServer(oidListener);
    WriteOBJECTIDServer(oidCamera);
    WriteCExoLocStringServer(sText, nGender);
    WriteDWORD(nAnimations, 32);
    for (i = 0; i < nAnimations; i++)
    {
        WriteOBJECTIDServer(pAnimationObjects[i]);
        WriteWORD(pAnimations[i], 16);
    }
    WriteDWORD(nCameraAngle, 32);
    WriteINT(nCameraId, 32);
    WriteFLOAT(fCameraHeight, 1.0f, 32);
    WriteFLOAT(fTargetHeight, 1.0f, 32);
    WriteDWORD(oidCameraTarget, 32);
    WriteWORD(nCameraAnimation, 16);
    WriteFLOAT(fFieldOfView, 1.0f, 32);
    WriteBYTE(nFadeType, 8);
    if (nFadeType != 0)
    {
        WriteFLOAT(vFadeColor.m_fX, 1.0f, 32);
        WriteFLOAT(vFadeColor.m_fY, 1.0f, 32);
        WriteFLOAT(vFadeColor.m_fZ, 1.0f, 32);
        WriteFLOAT(fFadeDelay, 1.0f, 32);
        WriteFLOAT(fFadeLength, 1.0f, 32);
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_DIALOG, MESSAGE_DIALOG_ENTRY, pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerDialogReplies(unsigned long oidPlayer, unsigned long oidSpeaker,
                                                  unsigned char nComputerType, CExoLocString* psText,
                                                  unsigned long* pnReplyIndex,
                                                  unsigned long* poidListener,
                                                  unsigned long* pnCameraAngle, int* pnCameraId,
                                                  float* pfCameraHeight, float* pfTargetHeight,
                                                  unsigned long* pnWaitFlags,
                                                  unsigned short* pnCameraAnimation,
                                                  float* pfFieldOfView, unsigned char* pnFadeType,
                                                  Vector* pvFadeColor, float* pfFadeDelay,
                                                  float* pfFadeLength, unsigned long nEntries,
                                                  unsigned long nReplies,
                                                  unsigned long nReplyContext,
                                                  unsigned long* pnAnimations,
                                                  unsigned long** ppnAnimationIDs,
                                                  unsigned short** ppnAnimationFlags,
                                                  BOOL bEndOfDialog)
{
    unsigned long nMessageSize;
    unsigned char* pMessage = NULL;
    unsigned long i;

    nMessageSize = 12;
    for (i = 0; i < nEntries + nReplies; i++)
    {
        nMessageSize += pnAnimations[i] * 6 + 59;
    }
    CreateWriteMessage(nMessageSize, oidPlayer, 1);
    WriteDWORD(nReplyContext, 32);
    WriteBYTE(bEndOfDialog != FALSE, 8);
    WriteOBJECTIDServer(oidSpeaker);
    WriteDWORD(nEntries, 32);
    WriteDWORD(nReplies, 32);
    for (i = 0; i < nEntries + nReplies; i++)
    {
        WriteCExoLocStringServer(psText[i], nComputerType);
        WriteDWORD(pnReplyIndex[i], 32);
        WriteOBJECTIDServer(poidListener[i]);
        WriteDWORD(pnCameraAngle[i], 32);
        WriteINT(pnCameraId[i], 32);
        WriteFLOAT(pfCameraHeight[i], 1.0f, 32);
        WriteFLOAT(pfTargetHeight[i], 1.0f, 32);
        WriteDWORD(pnWaitFlags[i], 32);
        WriteWORD(pnCameraAnimation[i], 16);
        WriteFLOAT(pfFieldOfView[i], 1.0f, 32);
        WriteBYTE(pnFadeType[i], 8);
        WriteFLOAT(pvFadeColor[i].m_fX, 1.0f, 32);
        WriteFLOAT(pvFadeColor[i].m_fY, 1.0f, 32);
        WriteFLOAT(pvFadeColor[i].m_fZ, 1.0f, 32);
        WriteFLOAT(pfFadeDelay[i], 1.0f, 32);
        WriteFLOAT(pfFadeLength[i], 1.0f, 32);
        WriteDWORD(pnAnimations[i], 32);
        for (int j = 0; j < (int)pnAnimations[i]; j++)
        {
            WriteOBJECTIDServer(ppnAnimationIDs[i][j]);
            WriteWORD(ppnAnimationFlags[i][j], 16);
        }
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    return SendServerToPlayerMessage(oidPlayer, MESSAGE_DIALOG, MESSAGE_DIALOG_REPLIES, pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerDialogReplyChosen(unsigned long oidSpeaker, unsigned long nReply,
                                                      unsigned long nReplyCount,
                                                      CExoLocString& sText, unsigned long nSound,
                                                      unsigned char nFlags, BOOL bSelected)
{
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = 17;
    CreateWriteMessage(17, oidSpeaker, 1);
    WriteBYTE(bSelected != FALSE, 8);
    WriteDWORD(nReply, 32);
    WriteDWORD(nReplyCount, 32);
    WriteOBJECTIDServer(nSound);
    WriteCExoLocStringServer(sText, nFlags);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    return SendServerToPlayerMessage(oidSpeaker, MESSAGE_DIALOG, MESSAGE_DIALOG_REPLY_CHOSEN, pMessage, nMessageSize);
}

// Dead code: not in the PC executable
int CSWSMessage::SendServerToPlayerDialogModels(unsigned long oidPlayer, unsigned long nModels,
                                                unsigned long* pObjectIds, CResRef* pModels,
                                                const CResRef& cCameraModel)
{
    unsigned long nMessageSize;
    unsigned char* pMessage = NULL;
    unsigned long i;

    nMessageSize = nModels * 20 + 20;
    CreateWriteMessage(nMessageSize, oidPlayer, 1);
    WriteDWORD(nModels, 32);
    for (i = 0; i < nModels; i++)
    {
        WriteOBJECTIDServer(pObjectIds[i]);
        WriteCResRef(pModels[i], 16);
    }
    WriteCResRef(cCameraModel, 16);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return 0;
    }
    return SendServerToPlayerMessage(oidPlayer, MESSAGE_DIALOG, MESSAGE_DIALOG_MODELS, pMessage, nMessageSize);
}
// PC 0x00594380 GOG 0x005943F0 Xbox 0x0026F420
void CSWSMessage::WriteGameObjUpdate_CharacterSheet(CSWSPlayer* pPlayer,
                                                  unsigned long nUpdateMask)
{
    CSWSPlayerCharSheetGUI* pGUI = pPlayer->m_pCharSheetGUI;
    CSWCreatureStatsUpdate* pLastStats = pGUI->m_pLastStatsUpdate;
    unsigned long oidCreature = pGUI->m_oidCreatureDisplayed;
    CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->
        GetCreatureByGameObjectID(oidCreature);
    CSWSCreatureStats* pStats = pCreature->m_pStats;

    WriteCHAR('G', 8);
    WriteCHAR('S', 8);
    WriteOBJECTIDServer(pCreature->GetId());
    WriteDWORD(nUpdateMask, 32);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_ABILITIES)
    {
        WriteBYTE(pStats->GetSTRStat(), 8);
        WriteBYTE(pStats->GetDEXStat(), 8);
        WriteBYTE(pStats->GetCONStat(), 8);
        WriteBYTE(pStats->GetINTStat(), 8);
        WriteBYTE(pStats->GetWISStat(), 8);
        WriteBYTE(pStats->GetCHAStat(), 8);
        WriteCHAR(pStats->GetTotalSTRBonus(), 8);
        WriteCHAR(pStats->GetTotalDEXBonus(), 8);
        WriteCHAR(pStats->GetTotalCONBonus(), 8);
        WriteCHAR(pStats->GetTotalINTBonus(), 8);
        WriteCHAR(pStats->GetTotalWISBonus(), 8);
        WriteCHAR(pStats->GetTotalCHABonus(), 8);
        WriteCHAR(pStats->m_nStrengthBase, 8);
        WriteCHAR(pStats->m_nDexterityBase, 8);
        WriteCHAR(pStats->m_nConstitutionBase, 8);
        WriteCHAR(pStats->m_nIntelligenceBase, 8);
        WriteCHAR(pStats->m_nWisdomBase, 8);
        WriteCHAR(pStats->m_nCharismaBase, 8);
        WriteCHAR(pStats->GetDEXMod(1) - pStats->GetDEXMod(0), 8);
    }
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_FORTITUDE)
        WriteCHAR(pStats->GetFortSavingThrow(0), 8);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_WILL)
        WriteCHAR(pStats->GetWillSavingThrow(0), 8);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_REFLEX)
        WriteCHAR(pStats->GetReflexSavingThrow(0), 8);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_EXPERIENCE)
        WriteDWORD(pStats->GetExperience(), 32);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_ATTACK_BONUS)
    {
        WriteBYTE(pStats->GetBaseAttackBonus(), 8);
        WriteBOOL(pStats->GetUseMonkAttackTables(0));
    }
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_COMBAT_INFORMATION)
    {
        CCombatInformation* pCombat = pStats->m_pCombatInformation;
        CExoArrayList<CCombatInformationNode*>* pAttacks = &pCombat->m_pAttackList;
        WriteBYTE(pCombat->GetNumAttacks(), 3);
        WriteCHAR(pCombat->GetOnHandAttackMod(), 8);
        WriteCHAR(pCombat->GetOnHandDamageMod(), 8);
        WriteCHAR(pCombat->GetForceResistance(), 8);
        WriteBYTE(pCombat->GetArcaneSpellFailure(), 7);
        WriteBYTE(pCombat->GetArmorCheckPenalty(), 5);
        WriteBYTE(pCombat->GetUnarmedDamageDice(), 5);
        WriteBYTE(pCombat->GetUnarmedDamageDie(), 5);
        WriteBYTE(pCombat->GetOnHandCriticalRange(), 4);
        WriteBYTE(pCombat->GetOnHandCriticalMultiplier(), 3);
        WriteBOOL(pCombat->GetOffHandWeaponEquipped());
        if (pCombat->GetOffHandWeaponEquipped() == TRUE)
        {
            WriteCHAR(pCombat->GetOffHandAttackMod(), 8);
            WriteCHAR(pCombat->GetOffHandDamageMod(), 8);
            WriteBYTE(pCombat->GetOffHandCriticalRange(), 4);
            WriteBYTE(pCombat->GetOffHandCriticalMultiplier(), 3);
        }
        if (pAttacks != NULL)
        {
            WriteBYTE(pAttacks->num, 8);
            for (int nAttack = 0; nAttack < pAttacks->num; nAttack++)
            {
                WriteCHAR((*pAttacks)[nAttack]->m_nModifier, 8);
                WriteBYTE((*pAttacks)[nAttack]->m_nWeaponWield, 3);
                if ((*pAttacks)[nAttack]->m_nVersusRace != g_pRules->m_nNumRaces)
                {
                    WriteBOOL(TRUE);
                    WriteBYTE((*pAttacks)[nAttack]->m_nVersusRace, 8);
                }
                else
                    WriteBOOL(FALSE);
                if ((*pAttacks)[nAttack]->m_nVersusGoodEvil != 0)
                {
                    WriteBOOL(TRUE);
                    WriteBYTE((*pAttacks)[nAttack]->m_nVersusGoodEvil, 3);
                }
                else
                    WriteBOOL(FALSE);
            }
        }
        else
            WriteBYTE(0, 8);
        CExoArrayList<CCombatInformationNode*>* pDamage = &pCombat->m_pDamageList;
        if (pDamage != NULL)
        {
            WriteBYTE(pCombat->m_pDamageList.num, 8);
            for (int nDamage = 0; nDamage < pDamage->num; nDamage++)
            {
                WriteCHAR((*pDamage)[nDamage]->m_nModifier, 8);
                WriteBYTE((*pDamage)[nDamage]->m_nModifierType, 4);
                WriteBYTE((*pDamage)[nDamage]->m_nWeaponWield, 3);
                if ((*pDamage)[nDamage]->m_nVersusRace != g_pRules->m_nNumRaces)
                {
                    WriteBOOL(TRUE);
                    WriteBYTE((*pDamage)[nDamage]->m_nVersusRace, 8);
                }
                else
                    WriteBOOL(FALSE);
                if ((*pDamage)[nDamage]->m_nVersusGoodEvil != 0)
                {
                    WriteBOOL(TRUE);
                    WriteBYTE((*pDamage)[nDamage]->m_nVersusGoodEvil, 3);
                }
                else
                    WriteBOOL(FALSE);
            }
        }
        else
            WriteBYTE(0, 8);
    }
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_ARMOR_CLASS)
        WriteSHORT(pCreature->GetArmorClass(), 16);
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_SKILL_RANKS)
    {
        WriteDWORD(pLastStats->m_nSkillUpdateFlag, g_pRules->m_nNumSkills);
        for (unsigned char nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
        {
            if (pLastStats->m_nSkillUpdateFlag &
                (CSWCreatureStatsUpdate::SKILL_UPDATE_BIT << nSkill))
            {
                WriteCHAR(pStats->GetSkillRank(nSkill, NULL, 0), 8);
                WriteBOOL(pStats->GetCanUseSkill(nSkill));
            }
        }
    }
    if (nUpdateMask & CSWSPlayerCharSheetGUI::UPDATE_FEAT_LISTS)
    {
        WriteWORD((unsigned short)pCreature->m_pStats->m_lstFeats.num, 16);
        for (unsigned short nFeat = 0;
             nFeat < (unsigned short)pCreature->m_pStats->m_lstFeats.num; nFeat++)
        {
            unsigned short nFeatId = pCreature->m_pStats->GetFeat(nFeat);
            WriteWORD(nFeatId, 16);
        }
        WriteWORD((unsigned short)pCreature->m_pStats->m_lstBonusFeats.num, 16);
        for (unsigned short nBonusFeat = 0;
             nBonusFeat < (unsigned short)pCreature->m_pStats->m_lstBonusFeats.num;
             nBonusFeat++)
        {
            unsigned short nFeatId = pCreature->m_pStats->GetBonusFeat(nBonusFeat);
            WriteWORD(nFeatId, 16);
        }
    }
    pCreature->m_pStats->UpdateLastStatsObject(nUpdateMask, pLastStats);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerDialogClose(unsigned long nPlayerId)
{
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_DIALOG, MESSAGE_DIALOG_CLOSE, NULL, 0);
}
// PC 0x00594A00 GOG 0x00594A70 Xbox 0x0026FAA0
BOOL CSWSMessage::SendServerToPlayerInventory_Drop(unsigned long nPlayerId,
                                                   unsigned long oidObject)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_INVENTORY, INVENTORY_DROP, pMessage, nMessageSize);
}
// PC 0x00594A60 GOG 0x00594AD0 Xbox 0x0026FB00
BOOL CSWSMessage::SendServerToPlayerInventory_DropCancel(unsigned long nPlayerId,
                                                         unsigned long oidObject)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_INVENTORY, INVENTORY_DROP_CANCEL, pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerInventory_Equip(unsigned long nPlayerId,
                                                    unsigned long oidObject,
                                                    unsigned long nInventorySlot,
                                                    BOOL bInstant)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteDWORD(nInventorySlot, 32);
    WriteBOOL(bInstant);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_INVENTORY, INVENTORY_EQUIP, pMessage, nMessageSize);
}
// PC 0x00594AC0 GOG 0x00594B30 Xbox 0x0026FB60
BOOL CSWSMessage::SendServerToPlayerInventory_EquipCancel(
    unsigned long nPlayerId, unsigned long oidObject,
    unsigned long nInventorySlot)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteDWORD(nInventorySlot, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    SendServerToPlayerMessage(nPlayerId, MESSAGE_INVENTORY, INVENTORY_EQUIP_CANCEL, pMessage, nMessageSize);
    g_pAppManager->m_pServerExoApp->GetClientObjectByPlayerId(nPlayerId, 0);
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerInventory_ConfirmDrop(unsigned long oidObject,
                                                          unsigned long oidTarget)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidTarget);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(oidObject, MESSAGE_INVENTORY, INVENTORY_CONFIRM_DROP, pMessage, nMessageSize);
}
// PC 0x00594B40 GOG 0x00594BB0 Xbox 0x0026FBE0
BOOL CSWSMessage::SendServerToPlayerInventory_Pickup(unsigned long nPlayerId,
                                                     unsigned long oidObject)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_INVENTORY, INVENTORY_PICKUP, pMessage, nMessageSize);
}
// PC 0x00594BA0 GOG 0x00594C10 Xbox 0x0026FC40
BOOL CSWSMessage::SendServerToPlayerInventory_PickupCancel(
    unsigned long nPlayerId, unsigned long oidObject)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_INVENTORY, INVENTORY_PICKUP_CANCEL, pMessage, nMessageSize);
}
// PC 0x00594C00 GOG 0x00594C70 Xbox 0x0026FCA0
BOOL CSWSMessage::SendServerToPlayerInventory_Unequip(unsigned long nPlayerId,
                                                      unsigned long oidObject,
                                                      BOOL bInstant, BOOL bSuppressDraw)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteBOOL(bInstant);
    WriteBOOL(bSuppressDraw);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_INVENTORY, INVENTORY_UNEQUIP, pMessage, nMessageSize);
}
// PC 0x00594C80 GOG 0x00594CF0 Xbox 0x0026FD20
BOOL CSWSMessage::SendServerToPlayerInventory_UnequipCancel(
    unsigned long nPlayerId, unsigned long oidObject)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_INVENTORY, INVENTORY_UNEQUIP_CANCEL, pMessage, nMessageSize);
}
// PC 0x00594CE0 GOG 0x00594D50 Xbox 0x0026FD80
BOOL CSWSMessage::SendServerToPlayerLogin_Confirm(unsigned long nPlayerId)
{
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_LOGIN, CSWCMessage::LOGIN_ACCEPTED, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerLogin_Fail(unsigned long nPlayerId,
                                               unsigned long nReason)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteDWORD(nReason, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_LOGIN, CSWCMessage::LOGIN_CHARACTER_FAIL, pMessage, nMessageSize);
}
// PC 0x0058C660 GOG 0x0058C6E0 Xbox 0x00267A80
void CSWSMessage::WriteGameObjUpdate_WorkRemaining(CSWSObject* pObject,
                                                   CSWSArea* pArea, int nStagesCompleted,
                                                   int nCompleteStage)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL && (pArea == NULL || pCreature->m_bDesiredAreaUpdateComplete == FALSE) &&
        (nStagesCompleted != nCompleteStage || pCreature->m_bDesiredAreaUpdateComplete == FALSE))
    {
        WriteBYTE(0x57, 8);
        WriteBYTE(nStagesCompleted, 8);
        WriteBYTE(nCompleteStage, 8);
        if (nStagesCompleted == nCompleteStage)
        {
            pCreature->m_bDesiredAreaUpdateComplete = TRUE;
        }
    }
}
// PC 0x0058C6E0 GOG 0x0058C760 Xbox 0x00267B00
void CSWSMessage::AddTriggerGeometryToMessage(CSWSTrigger* pTrigger)
{
    WriteBYTE(pTrigger->GetNumVertices(), 8);
    for (int i = 0; i < pTrigger->GetNumVertices(); i++)
    {
        WriteFLOAT(pTrigger->GetVertices()[i].m_fX, 1.0f, 32);
        WriteFLOAT(pTrigger->GetVertices()[i].m_fY, 1.0f, 32);
        WriteFLOAT(pTrigger->GetVertices()[i].m_fZ, 1.0f, 32);
    }
}
// PC 0x0058C770 GOG 0x0058C7F0 Xbox 0x00267B90
void CSWSMessage::StoreValuesInLastUpdatePartyObject(
    CSWSCreature* pPlayerCreature, CLastUpdatePartyObject* pLastUpdateObject,
    CSWSCreature* pCreature, unsigned long nUpdateMask)
{
    if (nUpdateMask & OBJECT_UPDATE_AI_STATE)
    {
        pLastUpdateObject->m_nAIStateFlags = pCreature->m_nAIStateFlags;
        pLastUpdateObject->m_nAIState = pCreature->m_nAIState;
        pLastUpdateObject->m_nActivity = pCreature->m_nActivity;
        pLastUpdateObject->m_oidAITarget = pCreature->m_oidAIStateActee;
        pLastUpdateObject->m_nAIStateReputation =
            pPlayerCreature->GetAIStateReputation(pCreature->GetId());
        pLastUpdateObject->m_bCombatState = pCreature->m_bCombatState;
        pLastUpdateObject->m_nStealthMode = pCreature->m_nStealthMode;
    }
    if (nUpdateMask & OBJECT_UPDATE_AREA)
    {
        pLastUpdateObject->m_oidArea = pCreature->m_oidArea;
    }
    if (nUpdateMask & OBJECT_UPDATE_POSITION)
    {
        pLastUpdateObject->m_vPosition.m_fX = pCreature->m_vPosition.m_fX;
        pLastUpdateObject->m_vPosition.m_fY = pCreature->m_vPosition.m_fY;
    }
    if (nUpdateMask & OBJECT_UPDATE_HIT_POINTS)
    {
        pLastUpdateObject->m_nBaseMaxHitPoints = pCreature->m_nMaxHitPoints;
        pLastUpdateObject->m_nCurrentHitPoints = pCreature->GetCurrentHitPoints(1);
        pLastUpdateObject->m_nTemporaryHitPoints = pCreature->m_nTemporaryHitPoints;
        pLastUpdateObject->m_nMaxHitPoints = pCreature->GetMaxHitPoints(1);
    }
    if (nUpdateMask & OBJECT_UPDATE_FORCE_POINTS)
    {
        pLastUpdateObject->m_nForcePoints = pCreature->m_pStats->m_nForcePoints;
        pLastUpdateObject->m_nCurrentForcePoints = pCreature->m_pStats->m_nCurrentForcePoints;
        pLastUpdateObject->m_nTemporaryForcePoints = pCreature->m_pStats->m_nTemporaryForcePoints;
        pLastUpdateObject->m_nMaxForcePoints = pCreature->GetMaxForcePoints();
    }
    if (nUpdateMask & OBJECT_UPDATE_PARTY_STATE)
    {
        pLastUpdateObject->m_nAreaWaitState = pCreature->m_nAreaWaitState;
        pLastUpdateObject->m_bFreeWill =
            (pCreature->m_nAIStateFlags & CSWSCreature::AI_STATE_CAN_USE_MIND) ==
            CSWSCreature::AI_STATE_CAN_USE_MIND;
        pLastUpdateObject->m_bSingletonParty = pCreature->GetFaction()->GetSingletonParty();
        pLastUpdateObject->m_bPartyLeader =
            pCreature->GetFaction()->GetLeader() == pCreature->GetId();
        pLastUpdateObject->m_bInvitedToParty = pCreature->m_bInvitedToParty;
        pLastUpdateObject->m_bDiseased = pCreature->m_bDiseased;
        pLastUpdateObject->m_nPoisonState = pCreature->m_nPoisonState;
    }
    if (nUpdateMask & OBJECT_UPDATE_PORTRAIT)
    {
        pLastUpdateObject->m_nPortraitId = pCreature->GetPortraitId();
        pLastUpdateObject->m_cPortrait = pCreature->GetPortrait();
    }
}
// PC 0x00594D40 GOG 0x00594DB0 Xbox 0x0026FE00
BOOL CSWSMessage::SendServerToPlayerPlayerList_All(CSWSPlayer* pRecipient)
{
    CreateWriteMessage(512, RECIPIENT_UNSPECIFIED, 1);
    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->GetServerExoApp()->GetPlayerList();
    if (pPlayerList == NULL)
    {
        return FALSE;
    }
    unsigned char nPlayers = 0;
    CExoLinkedListNode* pPosition;
    for (pPosition = pPlayerList->GetHeadPos(); pPosition != NULL;
         pPlayerList->GetNext(pPosition))
    {
        CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        if (pPlayer->GetGameObject() != NULL)
        {
            nPlayers++;
        }
    }
    WriteBYTE(nPlayers, 8);
    for (pPosition = pPlayerList->GetHeadPos(); pPosition != NULL;
         pPlayerList->GetNext(pPosition))
    {
        CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        unsigned long nListedPlayerId = pPlayer->m_nPlayerId;
        CGameObject* pObject = pPlayer->GetGameObject();
        if (pObject != NULL)
        {
            unsigned long oidObject = pObject->GetId();
            CExoString sPlayerName(
                g_pAppManager->GetServerExoApp()->GetNetLayer()->GetPlayerInfo(
                    nListedPlayerId)->m_sPlayerName);
            unsigned long oidCharacter = OBJECT_INVALID;
            CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
            if (pCreature != NULL && pCreature->GetStats()->GetIsPC() == 1)
            {
                oidCharacter = pCreature->GetId();
            }
#ifdef _XBOX
            CExoLocString lsFirstName;
            CExoLocString lsLastName;
            CResRef cPortrait;
            BOOL bCharacter = FALSE;
#else
            BOOL bCharacter = FALSE;
            CExoLocString lsFirstName;
            CExoLocString lsLastName;
            CResRef cPortrait;
#endif
            pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                oidCharacter);
            if (pCreature != NULL)
            {
                bCharacter = TRUE;
                lsFirstName = pCreature->GetStats()->m_lsFirstName;
                lsLastName = pCreature->GetStats()->m_lsLastName;
                cPortrait = pCreature->GetStats()->GetPortrait();
            }
            WriteDWORD(nListedPlayerId, 32);
            WriteOBJECTIDServer(oidObject);
            WriteCExoString(sPlayerName, 32);
            WriteBOOL(bCharacter);
            if (bCharacter == TRUE)
            {
                WriteOBJECTIDServer(oidCharacter);
                WriteCExoLocStringServer(lsFirstName, 0);
                WriteCExoLocStringServer(lsLastName, 0);
                unsigned short nPortraitId = pCreature->GetPortraitId();
                WriteWORD(nPortraitId, 16);
                if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
                {
                    WriteCResRef(cPortrait, 16);
                }
            }
        }
    }
    unsigned char* pMessage;
    unsigned long nMessageSize;
    if (nPlayers != 0 && GetWriteMessage(&pMessage, &nMessageSize) != 0)
    {
        return SendServerToPlayerMessage(pRecipient->GetPlayerId(),
            MESSAGE_PLAYER_LIST, PLAYER_LIST_ALL, pMessage, nMessageSize);
    }
    return FALSE;
}
// PC 0x00595080 GOG 0x005950F0 Xbox 0x002700D0
BOOL CSWSMessage::SendServerToAllPlayersCreatureUpdate_StripEquippedItems(
    unsigned long oidCreature)
{
    CServerExoApp* pServerExoApp;
    CExoLinkedList<CSWSClient>* pPlayerList;
    CExoLinkedListNode* pPosition;
    CSWSPlayer* pPlayer;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    pServerExoApp = g_pAppManager->m_pServerExoApp;
    pPlayerList = pServerExoApp->GetPlayerList();
    for (pPosition = pPlayerList->GetHeadPos(); pPosition != NULL;
         pPlayerList->GetNext(pPosition))
    {
        pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pPosition);
        if (pPlayer->GetLastUpdateObject(oidCreature) != NULL)
        {
            CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
            WriteOBJECTIDServer(oidCreature);
            if (GetWriteMessage(&pMessage, &nMessageSize) != 0)
            {
                SendServerToPlayerMessage(pPlayer->m_nPlayerId, MESSAGE_GAME_OBJECT_UPDATE, CSWCMessage::GAME_OBJECT_UPDATE_STRIP_EQUIPPED_ITEMS,
                                          pMessage, nMessageSize);
            }
        }
    }
    return TRUE;
}
// PC 0x00595130 GOG 0x005951A0 Xbox 0x00270180
BOOL CSWSMessage::SendServerToPlayerDebugInfo_Creature(CSWSPlayer* pPlayer,
                                                     unsigned long oidObject)
{
    unsigned char* pMessage;
    unsigned long nMessageSize;
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidObject);
    if (pCreature == NULL || pCreature->GetFaction() == NULL ||
        pCreature->m_pInventory == NULL ||
        pCreature->GetItemRepository(TRUE) == NULL ||
        pCreature->m_pStats == NULL)
    {
        return FALSE;
    }

    CreateWriteMessage(256, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteCExoString(pCreature->m_sTag, 32);
    CSWSFaction* pFaction = pCreature->GetFaction();
    WriteCExoString(pFaction->m_sName, 32);
    WriteCResRef(pCreature->GetDialogResref(), 16);
    WriteSHORT(pCreature->GetCurrentHitPoints(TRUE), 16);
    WriteSHORT(pCreature->GetMaxHitPoints(TRUE), 16);
    WriteSHORT(pCreature->GetArmorClass(), 16);
    int nAILevel = pCreature->m_nAILevel;
    WriteINT(nAILevel, 32);
    CSWSCreatureStats* pStats = pCreature->m_pStats;
    float fChallengeRating = pStats->m_fChallengeRating;
    WriteFLOAT(fChallengeRating, 1.0f, 32);
    if (pCreature->GetArea() != NULL)
    {
        CSWSArea* pArea = pCreature->GetArea();
        WriteCExoString(pArea->m_sTag, 32);
    }
    else
    {
        CExoString sAreaTag("");
        WriteCExoString(sAreaTag, 32);
    }

    unsigned long nEquippedSlots = 0;
    for (unsigned char nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
    {
        CSWInventory* pInventory = pCreature->m_pInventory;
        if (pInventory->GetItemInSlot(1 << nSlot) != NULL)
        {
            nEquippedSlots |= 1 << nSlot;
        }
    }
    WriteDWORD(nEquippedSlots, 32);
    for (unsigned char nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
    {
        CSWInventory* pInventory = pCreature->m_pInventory;
        CSWSItem* pItem = pInventory->GetItemInSlot(1 << nSlot);
        if (pItem != NULL)
        {
            WriteCExoString(pItem->m_sTag, 32);
        }
    }
    WriteDWORD(pCreature->GetItemRepository(TRUE)->GetNumItems(), 32);
    for (unsigned long nItem = 0;
         nItem < pCreature->GetItemRepository(TRUE)->GetNumItems(); nItem++)
    {
        CSWSItem* pItem = pCreature->GetItemRepository(TRUE)->ItemListGetItem(nItem);
        if (pItem != NULL)
        {
            WriteCExoString(pItem->m_sTag, 32);
        }
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    unsigned long nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_DEBUG_INFO,
                                     DEBUG_INFO_CREATURE, pMessage, nMessageSize);
}
// PC 0x0058C920 GOG 0x0058C9A0 Xbox 0x00267D40
BOOL CSWSMessage::SendServerToPlayerMessage(unsigned long nPlayerId,
                                            unsigned char nMajor,
                                            unsigned char nMinor,
                                            unsigned char* pMessage,
                                            unsigned long nMessageSize)
{
    unsigned long nSize;
    int nResult;

    if (nMessageSize != 0)
    {
        nSize = nMessageSize;
    }
    else
    {
        nSize = 3;
        pMessage = new unsigned char[3];
        m_dwPlayerID = 0xFFFFFFFF;
    }
    if (pMessage == NULL)
    {
        return FALSE;
    }
    pMessage[0] = 80;
    pMessage[1] = nMajor;
    pMessage[2] = nMinor;
    EXOXBOXASSERT(m_dwPlayerID == 0xFFFFFFFF || (nPlayerId != CNetLayer::PLAYERID_ALL_PLAYERS && nPlayerId != CNetLayer::PLAYERID_ALL_SERVERADMINS && m_dwPlayerID == nPlayerId));
    nResult =
        g_pAppManager->m_pServerExoApp->GetNetLayer()->SendMessageToPlayer(
            nPlayerId, pMessage, nSize, 0);
    if (nMessageSize == 0)
    {
        delete[] pMessage;
    }
    return nResult;
}

#ifndef _XBOX
BOOL CSWSMessage::SendServerToPlayerModule_Info(unsigned long nPlayerId)  // PC 0x0058C9B0 GOG 0x0058CA30
{
    CSWSModule* pModule;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    pModule = g_pAppManager->m_pServerExoApp->GetModule();
    if ((g_pAppManager->m_pServerExoApp->GetServerMode() == 1 ||
         g_pAppManager->m_pServerExoApp->GetServerMode() == 2) &&
        pModule != NULL)
    {
        CreateWriteMessage(128, RECIPIENT_UNSPECIFIED, 1);
        pModule->PackModuleIntoMessage(nPlayerId);
        if (GetWriteMessage(&pMessage, &nMessageSize) != 0)
        {
            return SendServerToPlayerMessage(nPlayerId, MESSAGE_MODULE, MODULE_LOAD, pMessage,
                                             nMessageSize);
        }
    }
    return FALSE;
}
#endif

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerParty_Invite(unsigned long nPlayerId,  // Xbox 0x0020F710
                                                 unsigned long oidInviter)
{
    return TRUE;
}
BOOL CSWSMessage::SendServerToPlayerParty_List(unsigned long nPlayerId,  // PC 0x0058CA50 GOG 0x0058CAD0 Xbox 0x00267EA0
                                               int nCount,
                                               unsigned long* pMembers,
                                               unsigned char nMinor,
                                               unsigned long oidExclude)
{
    unsigned long nMemberCount;
    int i;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMemberCount = 0;
    for (i = 0; i < nCount; i++)
    {
        if (pMembers[i] != oidExclude)
        {
            nMemberCount++;
        }
    }
    CreateWriteMessage(128, RECIPIENT_UNSPECIFIED, 1);
    WriteINT(nMemberCount, 32);
    for (i = 0; i < nCount; i++)
    {
        if (pMembers[i] != oidExclude)
        {
            WriteOBJECTIDServer(pMembers[i]);
        }
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_PARTY, nMinor, pMessage,
                                     nMessageSize);
}
// PC 0x0058CAF0 GOG 0x0058CB70 Xbox 0x00267F40
BOOL CSWSMessage::SendServerToPlayerPlayerList_Add(unsigned long nPlayerId,
                                                CSWSPlayer* pPlayer)
{
    unsigned long nListedPlayerId = pPlayer->m_nPlayerId;
    unsigned long oidObject = pPlayer->GetGameObject()->GetId();
    CExoString sPlayerName(
        g_pAppManager->GetServerExoApp()->GetNetLayer()->GetPlayerInfo(
            nListedPlayerId)->m_sPlayerName);
    unsigned long oidCharacter = OBJECT_INVALID;
    CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
    if (pCreature != NULL && pCreature->GetStats()->GetIsPC() == 1)
    {
        oidCharacter = pCreature->GetId();
    }
#ifdef _XBOX
    CExoLocString lsFirstName;
    CExoLocString lsLastName;
    CResRef cPortrait;
    BOOL bCharacter = FALSE;
#else
    BOOL bCharacter = FALSE;
    CExoLocString lsFirstName;
    CExoLocString lsLastName;
    CResRef cPortrait;
#endif
    pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
        oidCharacter);
    if (pCreature != NULL)
    {
        bCharacter = TRUE;
        lsFirstName = pCreature->GetStats()->m_lsFirstName;
        lsLastName = pCreature->GetStats()->m_lsLastName;
        cPortrait = pCreature->GetStats()->GetPortrait();
    }
    CreateWriteMessage(256, RECIPIENT_UNSPECIFIED, 1);
    WriteDWORD(nListedPlayerId, 32);
    WriteOBJECTIDServer(oidObject);
    WriteCExoString(sPlayerName, 32);
    WriteBOOL(bCharacter);
    if (bCharacter == TRUE)
    {
        WriteOBJECTIDServer(oidCharacter);
        WriteCExoLocStringServer(lsFirstName, 0);
        WriteCExoLocStringServer(lsLastName, 0);
        unsigned short nPortraitId = pCreature->GetPortraitId();
        WriteWORD(nPortraitId, 16);
        if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
        {
            WriteCResRef(cPortrait, 16);
        }
    }
    unsigned char* pMessage;
    unsigned long nMessageSize;
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_PLAYER_LIST,
                                     PLAYER_LIST_ADD, pMessage, nMessageSize);
}
// PC 0x0058CD70 GOG 0x0058CDF0 Xbox 0x00268180
BOOL CSWSMessage::SendServerToPlayerPlayerList_Delete(unsigned long nPlayerId,
                                                      CSWSPlayer* pPlayer)
{
    unsigned long oidPlayer;
    int nResult;
    unsigned char* pMessage;
    unsigned long nMessageSize;

    oidPlayer = pPlayer->m_nPlayerId;
    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteDWORD(oidPlayer, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_PLAYER_LIST, PLAYER_LIST_DELETE, pMessage, nMessageSize);
}
// PC 0x0058CDD0 GOG 0x0058CE50 Xbox 0x002681E0
BOOL CSWSMessage::SendServerToPlayerServerStatus_Status(unsigned long nPlayerId)
{
    switch (g_pAppManager->m_pServerExoApp->GetServerMode())
    {
    case CServerExoAppInternal::SERVER_MODE_IDLE:
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_SERVER_STATUS,
                                        SERVER_STATUS_RESET, NULL, 0);
    case CServerExoAppInternal::SERVER_MODE_LOADING:
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_SERVER_STATUS,
                                        SERVER_STATUS_RUN_REQUEST, NULL, 0);
    case CServerExoAppInternal::SERVER_MODE_RUNNING:
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_SERVER_STATUS,
                                        SERVER_STATUS_CHARACTER_LOGIN, NULL, 0);
    default:
        return FALSE;
    }
}
// PC 0x0058CE90 GOG 0x0058CF10 Xbox 0x00268250
void CSWSMessage::UpdateLastUpdateInventory(CSWSPlayer* pPlayer,
                                            unsigned long nSlot)
{
    CSWSObject* pGameObject;
    CSWInventory* pInventory;
    CSWSItem* pItem;

    if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
    {
        int nOverrideCharacter = g_pAppManager->m_pClientExoApp->GetInGameGui()
                                     ->GetTopMenuOverrideCharacter();
        if (nOverrideCharacter != -1)
        {
            pGameObject =
                (CSWSObject*)g_pAppManager->m_pServerExoApp->GetGameObject(
                    g_pAppManager->m_pServerExoApp->GetPartyTable()
                        ->GetNPCObject(nOverrideCharacter, 0, 1));
        }
        else
        {
            pGameObject = pPlayer->GetGameObject();
        }
        if (pGameObject->AsSWSCreature() != NULL &&
            pGameObject->AsSWSCreature()->m_pInventory != NULL)
        {
            pInventory = pGameObject->AsSWSCreature()->m_pInventory;
            pItem = pInventory->GetItemInSlot(1 << nSlot);
            if (pItem != NULL)
            {
                pPlayer->m_pInventoryGUI->m_pLastUpdateObject
                    ->m_oidSlot[nSlot] = pItem->m_nId;
                pPlayer->m_pInventoryGUI->m_pLastUpdateObject
                    ->m_nStackSizes[nSlot] = pItem->m_nStackSize;
            }
            else
            {
                pPlayer->m_pInventoryGUI->m_pLastUpdateObject
                    ->m_oidSlot[nSlot] = CGameObjectArray::INVALIDOBJID;
                pPlayer->m_pInventoryGUI->m_pLastUpdateObject
                    ->m_nStackSizes[nSlot] = -1;
            }
        }
    }
}
// PC 0x0058CF80 GOG 0x0058D000 Xbox 0x00268340
void CSWSMessage::UpdateLastUpdateObjectAppearance(
    CSWSObject* pObject, CLastUpdateObject* pLastUpdateObject,
    unsigned long nAppearanceMask)
{
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (nAppearanceMask & APPEARANCE_UPDATE_NAME)
        {
            pLastUpdateObject->m_lsName = pCreature->m_pStats->m_lsFirstName;
            pLastUpdateObject->m_lsDescription = pCreature->m_pStats->m_lsLastName;
        }
        pLastUpdateObject->m_oidAppearanceLeftHand = pCreature->m_cAppearanceInfo.m_oidAppearanceLeftHand;
        pLastUpdateObject->m_oidAppearanceRightHand = pCreature->m_cAppearanceInfo.m_oidAppearanceRightHand;
        pLastUpdateObject->m_oidAppearanceArmour = pCreature->m_cAppearanceInfo.m_oidAppearanceArmour;
        pLastUpdateObject->m_oidAppearanceHead = pCreature->m_cAppearanceInfo.m_oidAppearanceHead;
        pLastUpdateObject->m_nAppearance = pCreature->m_cAppearanceInfo.m_nAppearance;
        pLastUpdateObject->m_nAppearancePart0 = pCreature->m_cAppearanceInfo.m_nAppearancePart0;
        pLastUpdateObject->m_nAppearancePart1 = pCreature->m_cAppearanceInfo.m_nAppearancePart1;
        pLastUpdateObject->m_nAppearancePart2 = pCreature->m_cAppearanceInfo.m_nAppearancePart2;
        pLastUpdateObject->m_nAppearancePart3 = pCreature->m_cAppearanceInfo.m_nAppearancePart3;
        pLastUpdateObject->m_nAppearancePart4 = pCreature->m_cAppearanceInfo.m_nAppearancePart4;
        pLastUpdateObject->m_nAppearancePart5 = pCreature->m_cAppearanceInfo.m_nAppearancePart5;
        pLastUpdateObject->m_nAppearancePart6 = pCreature->m_cAppearanceInfo.m_nAppearancePart6;
        pLastUpdateObject->m_nAppearancePart7 = pCreature->m_cAppearanceInfo.m_nAppearancePart7;
        pLastUpdateObject->m_nAppearancePart8 = pCreature->m_cAppearanceInfo.m_nAppearancePart8;
        pLastUpdateObject->m_nAppearanceState = pCreature->m_cAppearanceInfo.m_bUseBackupHead;
        pLastUpdateObject->m_nAppearanceVariant = pCreature->m_cAppearanceInfo.m_nAppearanceHead;
    }
}
// PC 0x0058D070 GOG 0x0058D0F0 Xbox 0x00268430
BOOL CSWSMessage::SendServerToPlayerCCMessage(unsigned long nPlayerId,
    unsigned char nType, CSWCCMessageData* pMessageData,
    CSWSCombatAttackData* pAttackData)
{
    unsigned char* pMessage = NULL;
    unsigned long nMessageSize = 0;
    if (pMessageData == NULL)
    {
        return FALSE;
    }
    switch (nType)
    {
    case CC_MESSAGE_OBJECT_TEXT:
        CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteDWORD(pMessageData->GetInteger(0), 32);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_DAMAGE_WITHOUT_ATTACKER:
        CreateWriteMessage(6, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        for (int i = 0; i < 15; ++i)
        {
            if (pMessageData->GetInteger(i) > -1)
            {
                WriteBOOL(1);
                WriteWORD((unsigned short)pMessageData->GetInteger(i), 14);
            }
            else
            {
                WriteBOOL(0);
            }
        }
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_DAMAGE:
        CreateWriteMessage(10, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteOBJECTIDServer(pMessageData->GetObjectID(1));
        for (int i = 0; i < 15; ++i)
        {
            if (pMessageData->GetInteger(i) > -1)
            {
                WriteBOOL(1);
                WriteWORD((unsigned short)pMessageData->GetInteger(i), 14);
            }
            else
            {
                WriteBOOL(0);
            }
        }
        WriteBOOL(g_bEnableCombatDebugging);
        if (g_bEnableCombatDebugging)
        {
            WriteCExoString(pMessageData->GetString(0), 32);
        }
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_MELEE_ATTACK:
    case CC_MESSAGE_RANGED_ATTACK:
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType, NULL, 0);

    case CC_MESSAGE_FORCE_RESISTANCE:
        CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteBYTE((unsigned char)pMessageData->GetInteger(0), 8);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_SPELL_RESISTANCE_CHECK:
        if (pMessageData->GetInteger(2) == 0)
        {
            return TRUE;
        }
        CreateWriteMessage(20, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteOBJECTIDServer(pMessageData->GetObjectID(1));
        WriteBYTE((unsigned char)pMessageData->GetInteger(0), 8);
        WriteBYTE((unsigned char)pMessageData->GetInteger(1), 8);
        WriteBYTE((unsigned char)pMessageData->GetInteger(2), 8);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_SAVING_THROW:
        CreateWriteMessage(10, RECIPIENT_UNSPECIFIED, 1);
        WriteBYTE((unsigned char)pMessageData->GetInteger(0), 8);
        WriteBYTE((unsigned char)pMessageData->GetInteger(1), 8);
        WriteBYTE((unsigned char)pMessageData->GetInteger(2), 5);
        WriteCHAR((char)pMessageData->GetInteger(3), 8);
        WriteCHAR((char)pMessageData->GetInteger(4), 8);
        WriteBYTE((unsigned char)pMessageData->GetInteger(5), 7);
        WriteOBJECTIDServer(pMessageData->GetInteger(6));
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_DEATH:
        CreateWriteMessage(12, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteOBJECTIDServer(pMessageData->GetObjectID(1));
        WriteINT(pMessageData->GetInteger(0), 32);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_SPELL_DATA:
        CreateWriteMessage(36, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteOBJECTIDServer(pMessageData->GetObjectID(2));
        WriteINT(pMessageData->GetInteger(0), 32);
        if (pMessageData->GetObjectID(CSWCCMessageData::SPELL_DATA_ITEM) != OBJECT_INVALID)
        {
            WriteBOOL(1);
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
                pMessageData->GetObjectID(CSWCCMessageData::SPELL_DATA_ITEM));
            if (pItem != NULL)
            {
                WriteCExoLocStringServer(pItem->m_sLocalizedName, 0);
            }
        }
        else
        {
            WriteBOOL(0);
        }
        WriteINT(pMessageData->GetInteger(1), 32);
        WriteINT(pMessageData->GetInteger(2), 32);
        WriteINT(pMessageData->GetInteger(3), 32);
        WriteINT(pMessageData->GetInteger(4), 32);
        WriteINT(pMessageData->GetInteger(5), 32);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_SKILL:
        CreateWriteMessage(32, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteOBJECTIDServer(pMessageData->GetObjectID(1));
        WriteDWORD(pMessageData->GetInteger(0), 32);
        WriteBYTE((unsigned char)pMessageData->GetInteger(1), 5);
        WriteCHAR((char)pMessageData->GetInteger(2), 8);
        WriteBYTE((unsigned char)pMessageData->GetInteger(3), 7);
        WriteBOOL(pMessageData->GetInteger(4));
        WriteBYTE((unsigned char)pMessageData->GetInteger(5), 8);
        WriteDWORD(pMessageData->GetInteger(6), 32);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_TOUCH_ATTACK:
        CreateWriteMessage(12, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteOBJECTIDServer(pMessageData->GetObjectID(1));
        WriteCHAR((char)pMessageData->GetInteger(0), 8);
        WriteBYTE((unsigned char)pMessageData->GetInteger(1), 5);
        WriteBYTE((unsigned char)pMessageData->GetInteger(2), 4);
        WriteBOOL(pMessageData->GetInteger(3));
        if (pMessageData->GetInteger(4) > 0)
        {
            WriteBOOL(1);
            WriteBYTE((unsigned char)pMessageData->GetInteger(4), 7);
        }
        else
        {
            WriteBOOL(0);
        }
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_INITIATIVE:
        CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteBYTE((unsigned char)pMessageData->GetInteger(0), 5);
        WriteCHAR((char)pMessageData->GetInteger(1), 8);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_FEEDBACK:
        CreateWriteMessage(128, RECIPIENT_UNSPECIFIED, 1);
        WriteWORD((unsigned short)pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE), 16);
        if (pMessageData->GetObjectID(0) != OBJECT_INVALID &&
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) != CSWSCreature::FEEDBACK_ITEM_RECEIVED &&
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) != CSWSCreature::FEEDBACK_ITEM_LOST &&
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) != CSWSCreature::FEEDBACK_SCRIPT_REPORT &&
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) != CSWSCreature::FEEDBACK_ACTION_LIST_OVERFLOW &&
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) != CSWSCreature::FEEDBACK_EFFECT_LIST_OVERFLOW &&
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) != CSWSCreature::FEEDBACK_ACTION_LIST_ERASED &&
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) != CSWSCreature::FEEDBACK_EFFECT_LIST_ERASED &&
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) != CSWSCreature::FEEDBACK_AI_UPDATE_TIME_OVERFLOW)
        {
            WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_SKILL_COOLDOWN ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_OBJECT_COUNT ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_COUNTER_PAIR ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_ALIGNMENT_SHIFT ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_GOLD_ADDED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_GOLD_REMOVED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_HEALED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_FORCE_POINTS_REGAINED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_EXPERIENCE_POINTS_GAINED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_EXPERIENCE_POINTS_LOST ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_FORCE_POWER_NAME ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_COMPONENTS_ADDED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_CHEMICALS_ADDED)
        {
            WriteINT(pMessageData->GetInteger(0), 32);
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_SPELL_IMMUNITY ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_DAMAGE_RESISTED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_DAMAGE_RESISTANCE_REMAINING ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_DAMAGE_REDUCTION ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_DAMAGE_REDUCTION_REMAINING ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_OBJECT_COUNTER ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_OBJECT_COUNTER_REMAINING ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_COUNTER_PAIR ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_ALIGNMENT_SHIFT ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_ATTRIBUTE_REDUCED)
        {
            WriteINT(pMessageData->GetInteger(1), 32);
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_DAMAGE_RESISTANCE_REMAINING ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_DAMAGE_REDUCTION_REMAINING ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_OBJECT_COUNTER_REMAINING ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_ATTRIBUTE_REDUCED)
        {
            WriteINT(pMessageData->GetInteger(2), 32);
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_ATTRIBUTE_REDUCED)
        {
            WriteFLOAT(pMessageData->GetFloat(0), 1.0f, 32);
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_ITEM_RECEIVED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_ITEM_LOST)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
                pMessageData->GetObjectID(0));
            if (pItem != NULL)
            {
                WriteBOOL(1);
                WriteCExoLocStringServer(pItem->m_sLocalizedName, 0);
            }
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_OBJECT_ITEM_TEXT ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_OBJECT_ITEM_NOTICE)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
                pMessageData->GetObjectID(1));
            if (pItem != NULL)
            {
                WriteBOOL(1);
                WriteCExoLocStringServer(pItem->m_sLocalizedName, 0);
            }
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_FLOATY_DATA &&
            pMessageData->GetObjectID(0) != OBJECT_INVALID)
        {
            WriteINT(pMessageData->GetInteger(0), 32);
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_FLOATY_STRING &&
            pMessageData->GetObjectID(0) != OBJECT_INVALID)
        {
            WriteCExoString(pMessageData->GetString(0), 32);
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_SCRIPT_REPORT)
        {
            WriteOBJECTIDServer(pMessageData->GetObjectID(1));
            WriteCExoString(pMessageData->GetString(0), 32);
            WriteCExoString(pMessageData->GetString(1), 32);
            WriteINT(pMessageData->GetInteger(0), 32);
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_ACTION_LIST_OVERFLOW ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_EFFECT_LIST_OVERFLOW ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_ACTION_LIST_ERASED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_EFFECT_LIST_ERASED ||
            pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_AI_UPDATE_TIME_OVERFLOW)
        {
            WriteOBJECTIDServer(pMessageData->GetObjectID(1));
            WriteCExoString(pMessageData->GetString(1), 32);
            WriteINT(pMessageData->GetInteger(0), 32);
            WriteINT(pMessageData->GetInteger(1), 32);
            if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_AI_UPDATE_TIME_OVERFLOW)
            {
                WriteCExoString(pMessageData->GetString(2), 32);
                WriteINT(pMessageData->GetInteger(2), 32);
                WriteINT(pMessageData->GetInteger(3), 32);
            }
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == CSWSCreature::FEEDBACK_CUSTOM_STRING)
        {
            WriteCExoString(pMessageData->GetString(0), 32);
        }
        if (pMessageData->GetInteger(FEEDBACK_INTEGER_MESSAGE) == FEEDBACK_MESSAGE_EXPERIENCE_GAINED)
        {
            WriteINT(pMessageData->GetInteger(FEEDBACK_INTEGER_EXPERIENCE), 32);
        }
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_DISPEL_MAGIC:
        CreateWriteMessage(pMessageData->GetInteger(0) * 2 + 5,
            RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteBYTE((unsigned char)pMessageData->GetInteger(0), 8);
        for (unsigned char i = 0;
            i < (unsigned char)pMessageData->GetInteger(0); ++i)
        {
            WriteWORD((unsigned short)pMessageData->GetInteger(i + 1), 9);
        }
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_STEALTH_DETECTION:
        CreateWriteMessage(32, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteOBJECTIDServer(pMessageData->GetObjectID(1));
        WriteBOOL(pMessageData->GetInteger(0));
        WriteSHORT((unsigned short)pMessageData->GetInteger(1), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(2), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(3), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(4), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(5), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(6), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(7), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(8), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(9), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(10), 16);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_MINE_DETECTION:
        CreateWriteMessage(12, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteOBJECTIDServer(pMessageData->GetObjectID(1));
        WriteSHORT((unsigned short)pMessageData->GetInteger(0), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(1), 16);
        WriteSHORT((unsigned short)pMessageData->GetInteger(2), 16);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_FORCE_POINTS_SPENT:
        CreateWriteMessage(14, RECIPIENT_UNSPECIFIED, 1);
        WriteCExoString(pMessageData->GetString(0), 32);
        WriteINT(pMessageData->GetInteger(0), 32);
        WriteINT(pMessageData->GetInteger(1), 32);
        WriteINT(pMessageData->GetInteger(2), 32);
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_ATTACK_SUMMARY:
        CreateWriteMessage(42, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteOBJECTIDServer(pMessageData->GetObjectID(1));
        WriteINT(pMessageData->GetInteger(0), 32);
        WriteWORD((unsigned short)pMessageData->GetInteger(1), 16);
        WriteINT(pMessageData->GetInteger(2), 32);
        WriteINT(pMessageData->GetInteger(3), 32);
        WriteINT(pMessageData->GetInteger(4), 32);
        WriteINT(pMessageData->GetInteger(5), 32);
        WriteINT(pMessageData->GetInteger(6), 32);
        WriteINT(pMessageData->GetInteger(7), 32);
        WriteINT(pMessageData->GetInteger(8), 32);
        WriteBOOL(pMessageData->GetInteger(9));
        WriteBOOL(pMessageData->GetInteger(10));
        WriteBOOL(pMessageData->GetInteger(11));
        if (!GetWriteMessage(&pMessage, &nMessageSize))
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);

    case CC_MESSAGE_ATTACK_BREAKDOWN:
        CreateWriteMessage(124, RECIPIENT_UNSPECIFIED, 1);
        WriteINT(pMessageData->GetInteger(0), 32);
        WriteINT(pMessageData->GetInteger(1), 32);
        WriteINT(pMessageData->GetInteger(2), 32);
        WriteINT(pMessageData->GetInteger(3), 32);
        WriteINT(pMessageData->GetInteger(4), 32);
        WriteINT(pMessageData->GetInteger(5), 32);
        WriteINT(pMessageData->GetInteger(6), 32);
        WriteINT(pMessageData->GetInteger(7), 32);
        WriteINT(pMessageData->GetInteger(8), 32);
        WriteINT(pMessageData->GetInteger(9), 32);
        WriteINT(pMessageData->GetInteger(10), 32);
        WriteINT(pMessageData->GetInteger(11), 32);
        WriteINT(pMessageData->GetInteger(12), 32);
        WriteINT(pMessageData->GetInteger(13), 32);
        WriteINT(pMessageData->GetInteger(14), 32);
        WriteINT(pMessageData->GetInteger(15), 32);
        WriteINT(pMessageData->GetInteger(16), 32);
        WriteINT(pMessageData->GetInteger(17), 32);
        WriteINT(pMessageData->GetInteger(18), 32);
        WriteINT(pMessageData->GetInteger(19), 32);
        WriteINT(pMessageData->GetInteger(20), 32);
        WriteINT(pMessageData->GetInteger(21), 32);
        WriteINT(pMessageData->GetInteger(22), 32);
        WriteINT(pMessageData->GetInteger(23), 32);
        WriteINT(pMessageData->GetInteger(24), 32);
        WriteINT(pMessageData->GetInteger(25), 32);
        WriteINT(pMessageData->GetInteger(26), 32);
        WriteINT(pMessageData->GetInteger(27), 32);
        WriteINT(pMessageData->GetInteger(28), 32);
        WriteINT(pMessageData->GetInteger(29), 32);
        WriteDWORD(pMessageData->GetInteger(30), 32);
        break;
    case CC_MESSAGE_THREAT_BREAKDOWN:
        CreateWriteMessage(32, RECIPIENT_UNSPECIFIED, 1);
        WriteINT(pMessageData->GetInteger(0), 32);
        WriteINT(pMessageData->GetInteger(1), 32);
        WriteINT(pMessageData->GetInteger(2), 32);
        WriteINT(pMessageData->GetInteger(3), 32);
        WriteINT(pMessageData->GetInteger(4), 32);
        WriteINT(pMessageData->GetInteger(5), 32);
        WriteDWORD(pMessageData->GetInteger(6), 32);
        break;

    case CC_MESSAGE_DEFENSE_BREAKDOWN:
        CreateWriteMessage(36, RECIPIENT_UNSPECIFIED, 1);
        WriteINT(pMessageData->GetInteger(0), 32);
        WriteINT(pMessageData->GetInteger(1), 32);
        WriteINT(pMessageData->GetInteger(2), 32);
        WriteINT(pMessageData->GetInteger(3), 32);
        WriteINT(pMessageData->GetInteger(4), 32);
        WriteINT(pMessageData->GetInteger(5), 32);
        WriteINT(pMessageData->GetInteger(6), 32);
        WriteINT(pMessageData->GetInteger(7), 32);
        WriteDWORD(pMessageData->GetInteger(8), 32);
        break;

    case CC_MESSAGE_DAMAGE_BREAKDOWN:
        CreateWriteMessage(124, RECIPIENT_UNSPECIFIED, 1);
        {
            int i;
            for (i = 0; i < 15; ++i)
            {
                WriteINT(pMessageData->GetInteger(i), 32);
            }
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteINT(pMessageData->GetInteger(i++), 32);
            WriteDWORD(pMessageData->GetInteger(i++), 32);
            WriteDWORD(pMessageData->GetInteger(i++), 32);
            WriteDWORD(pMessageData->GetInteger(i++), 32);
        }
        break;

    case CC_MESSAGE_EFFECT_APPLICATION_BREAKDOWN:
        CreateWriteMessage(40, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteDWORD(pMessageData->GetInteger(0), 32);
        WriteDWORD(pMessageData->GetInteger(1), 32);
        WriteDWORD(pMessageData->GetInteger(2), 32);
        WriteDWORD(pMessageData->GetInteger(3), 32);
        WriteDWORD(pMessageData->GetInteger(4), 32);
        WriteDWORD(pMessageData->GetInteger(5), 32);
        WriteDWORD(pMessageData->GetInteger(6), 32);
        WriteDWORD(pMessageData->GetInteger(7), 32);
        WriteDWORD(pMessageData->GetInteger(8), 32);
        break;

    case CC_MESSAGE_DEFLECT_BREAKDOWN:
        CreateWriteMessage(72, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteDWORD(pMessageData->GetInteger(0), 32);
        WriteDWORD(pMessageData->GetInteger(1), 32);
        WriteDWORD(pMessageData->GetInteger(2), 32);
        WriteDWORD(pMessageData->GetInteger(3), 32);
        WriteDWORD(pMessageData->GetInteger(4), 32);
        WriteDWORD(pMessageData->GetInteger(5), 32);
        WriteDWORD(pMessageData->GetInteger(6), 32);
        WriteDWORD(pMessageData->GetInteger(7), 32);
        WriteDWORD(pMessageData->GetInteger(8), 32);
        WriteDWORD(pMessageData->GetInteger(9), 32);
        WriteDWORD(pMessageData->GetInteger(10), 32);
        WriteDWORD(pMessageData->GetInteger(11), 32);
        WriteDWORD(pMessageData->GetInteger(12), 32);
        WriteDWORD(pMessageData->GetInteger(13), 32);
        WriteDWORD(pMessageData->GetInteger(14), 32);
        WriteDWORD(pMessageData->GetInteger(15), 32);
        WriteDWORD(pMessageData->GetInteger(16), 32);
        break;
    case CC_MESSAGE_POISONED:
        CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
        WriteOBJECTIDServer(pMessageData->GetObjectID(0));
        WriteDWORD(pMessageData->GetInteger(0), 32);
        break;
    }
    int nResult = 0;
    if (GetWriteMessage(&pMessage, &nMessageSize))
    {
        nResult = SendServerToPlayerMessage(nPlayerId, MESSAGE_CC, nType,
            pMessage, nMessageSize);
    }
    return nResult;
}
// PC 0x0058E910 GOG 0x0058E990 Xbox 0x00269BE0
BOOL CSWSMessage::SendServerToPlayerCheatNasty(unsigned long nPlayerId,
                                               unsigned long oidObject)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHEAT, CSWCMessage::CHEAT_DO_NASTY, pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerCheatPonyRide(unsigned long nPlayerId,
                                                  unsigned long oidObject)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteBOOL(1);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHEAT, CSWCMessage::CHEAT_PONY_RIDE, pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerCheatRainOfCows(unsigned long nPlayerId,
                                                    unsigned long oidObject)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteBOOL(1);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_CHEAT, MESSAGE_CHEAT_RAIN_OF_COWS, pMessage, nMessageSize);
}
// PC 0x0058E970 GOG 0x0058E9F0 Xbox 0x00269C40
BOOL CSWSMessage::SendServerToPlayerCheatDebugMode(BOOL bDebugMode)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bDebugMode);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(CNetLayer::PLAYERID_ALL_PLAYERS, MESSAGE_CHEAT, CSWCMessage::CHEAT_DEBUG_MODE,
                                     pMessage, nMessageSize);
}
// PC 0x0058E9D0 GOG 0x0058EA50 Xbox 0x00269CA0
BOOL CSWSMessage::SendServerToPlayerGameObjUpdateVisEffect(CSWSPlayer* pPlayer,
    unsigned short nVisualEffectId, unsigned long oidTarget,
    unsigned long oidCreator, unsigned long oidBeamTarget,
    unsigned char nBeamType, unsigned char nBeamMode,
    Vector vTargetPosition, float fDuration)
{
    CSWSObject* pCreator = NULL;
    CSWSObject* pTarget = NULL;
    CGameObject* pCreatorObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidCreator);
    CGameObject* pTargetObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    unsigned long nMessageSize;
    unsigned char* pMessage;
    int nResult;

    if (pCreatorObject != NULL)
    {
        pCreator = pCreatorObject->AsSWSObject();
    }
    if (pTargetObject != NULL)
    {
        pTarget = pTargetObject->AsSWSObject();
    }

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidTarget);
    WriteWORD(nVisualEffectId, 16);
    if (pTarget == NULL)
    {
        WriteFLOAT(vTargetPosition.m_fX, 1.0f, 32);
        WriteFLOAT(vTargetPosition.m_fY, 1.0f, 32);
        WriteFLOAT(vTargetPosition.m_fZ, 1.0f, 32);
    }
    else
    {
        WriteFLOAT(pTarget->m_vPosition.m_fX, 1.0f, 32);
        WriteFLOAT(pTarget->m_vPosition.m_fY, 1.0f, 32);
        WriteFLOAT(pTarget->m_vPosition.m_fZ, 1.0f, 32);
    }

    if (CLoopingVisualEffect::GetIsBeam(nVisualEffectId))
    {
        EXOXBOXASSERT(pCreator);
        WriteOBJECTIDServer(oidCreator);
        WriteOBJECTIDServer(oidBeamTarget);
        WriteBYTE(nBeamType, 8);
        WriteBYTE(nBeamMode, 8);
        WriteFLOAT(pCreator->m_vPosition.m_fX, 1.0f, 32);
        WriteFLOAT(pCreator->m_vPosition.m_fY, 1.0f, 32);
        WriteFLOAT(pCreator->m_vPosition.m_fZ, 1.0f, 32);
        if (oidTarget == OBJECT_INVALID)
        {
            WriteFLOAT(fDuration, 1.0f, 32);
        }
    }

    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    unsigned long nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId,
        MESSAGE_GAME_OBJECT_UPDATE, GAME_OBJECT_UPDATE_VISUAL_EFFECT,
        pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerCombatRoundStarted(CSWSPlayer* pPlayer)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(1, 8);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_COMBAT_ROUND, MESSAGE_COMBAT_ROUND_STARTED, pMessage, nMessageSize);
}
// PC 0x0058EBA0 GOG 0x0058EC20 Xbox 0x00269E80
BOOL CSWSMessage::SendServerToPlayerUpdateActiveItemProperties(
    CSWSPlayer* pPlayer, unsigned long oidItem, unsigned char nProperty,
    unsigned char nMask, unsigned char* pValues)
{
    unsigned long nPlayerId;
    unsigned long nPropertyMask;
    int nValue;
    int i;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(5, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidItem);
    WriteBYTE(nProperty, 8);
    WriteBYTE(nMask, 8);
    nPropertyMask = nMask;
    nValue = 0;
    for (i = 8; i != 0; i--)
    {
        if (((1 << nValue) & nPropertyMask) != 0)
        {
            WriteBYTE(pValues[nValue], 8);
        }
        nValue++;
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_ITEM_PROPERTY, MESSAGE_ITEM_PROPERTY_UPDATE_USES, pMessage, nMessageSize);
}
// PC 0x0058EC50 GOG 0x0058ECD0 Xbox 0x00269F30
BOOL CSWSMessage::SendServerToPlayerVoiceChat_Play(CSWSPlayer* pPlayer,
                                                   unsigned long oidObject,
                                                   unsigned char nVolume)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = 5;
    CreateWriteMessage(5, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteBYTE(nVolume, 8);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_VOICE_CHAT, MESSAGE_VOICE_CHAT_PLAY, pMessage, nMessageSize);
}
// PC 0x0058ECD0 GOG 0x0058ED50 Xbox 0x00269FB0
int CSWSMessage::SendServerToPlayerGuiContainerObject_Open(
    CSWSPlayer* pPlayer, unsigned long oidObject, BOOL bOpen)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = 8;
    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteINT(bOpen, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return 0;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_GUI_CONTAINER, MESSAGE_GUI_CONTAINER_OPEN, pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendPlayerToServerGuiInventory_Status(CSWSPlayer* pPlayer, int nStatus)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = 1;
    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nStatus == 1, 8);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_GUI_INVENTORY, MESSAGE_GUI_INVENTORY_STATUS, pMessage, nMessageSize);
}
// PC 0x0058ED50 GOG 0x0058EDD0 Xbox 0x0026A030
BOOL CSWSMessage::SendServerPlayerItemUpdate_DestroyItem(CSWSPlayer* pPlayer,
                                                         unsigned long oidItem)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidItem);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_GAME_OBJECT_UPDATE, CSWCMessage::GAME_OBJECT_UPDATE_DESTROY_ITEM, pMessage, nMessageSize);
}
// PC 0x0058EDB0 GOG 0x0058EE30 Xbox 0x0026A090
BOOL CSWSMessage::SendServerToPlayerJournalAddQuest(
    CSWSPlayer* pPlayer, const CExoString& sQuestTag, int nState,
    unsigned long nDate, unsigned short nTime, BOOL bPicture,
    unsigned long nNameStrRef, unsigned long nTextStrRef, CExoLocString& lsName,
    CExoLocString& lsText, int nPriority, int nPercentComplete, BOOL bComplete)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = sQuestTag.GetLength() + 22;
    CreateWriteMessage(nMessageSize, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoLocStringServer(lsName, 0);
    WriteCExoLocStringServer(lsText, 0);
    WriteDWORD(nNameStrRef, 32);
    WriteDWORD(nTextStrRef, 32);
    WriteCExoString(sQuestTag, 32);
    WriteINT(nState, 32);
    WriteDWORD(nDate, 32);
    WriteWORD(nTime, 16);
    WriteBOOL(bPicture);
    WriteINT(nPriority, 32);
    WriteINT(nPercentComplete, 32);
    WriteINT(bComplete, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_ADD_QUEST, pMessage, nMessageSize);
}
// PC 0x0058EED0 GOG 0x0058EF50 Xbox 0x0026A1B0
BOOL CSWSMessage::SendServerToPlayerJournalRemoveQuest(
    CSWSPlayer* pPlayer, const CExoString& sQuestTag)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = sQuestTag.GetLength();
    CreateWriteMessage(nMessageSize, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sQuestTag, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_REMOVE_QUEST, pMessage, nMessageSize);
}

// Dead code: not in the PC executable
BOOL CSWSMessage::SendServerToPlayerJournalSetQuestPicture(CSWSPlayer* pPlayer,
                                                           const CExoString& sTag, int nPicture)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = sTag.GetLength() + 4;
    CreateWriteMessage(nMessageSize, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sTag, 32);
    WriteINT(nPicture, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_SET_QUEST_PICTURE, pMessage, nMessageSize);
}
// PC 0x0058EF50 GOG 0x0058EFD0 Xbox 0x0026A230
BOOL CSWSMessage::SendServerToPlayerJournalAddWorld(
    CSWSPlayer* pPlayer, int nIndex, const CExoString& sTitle,
    const CExoString& sText, unsigned long nTag, unsigned long nPriority)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = sTitle.GetLength() + sText.GetLength() + 12;
    CreateWriteMessage(nMessageSize, RECIPIENT_UNSPECIFIED, 1);
    WriteINT(nIndex, 32);
    WriteCExoString(sTitle, 32);
    WriteCExoString(sText, 32);
    WriteDWORD(nTag, 32);
    WriteDWORD(nPriority, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_ADD_WORLD, pMessage, nMessageSize);
}
// PC 0x0058F020 GOG 0x0058F0A0 Xbox 0x0026A300
BOOL CSWSMessage::SendServerToPlayerJournalAddWorldStrref(
    CSWSPlayer* pPlayer, unsigned long nIndex, unsigned long nTitleStrRef,
    unsigned long nTextStrRef, unsigned long nTagStrRef)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize = 16;
    unsigned char* pMessage;

    CreateWriteMessage(16, RECIPIENT_UNSPECIFIED, 1);
    WriteDWORD(nIndex, 32);
    WriteDWORD(nTitleStrRef, 32);
    WriteDWORD(nTextStrRef, 32);
    WriteDWORD(nTagStrRef, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_ADD_WORLD_STRREF, pMessage, nMessageSize);
}
// PC 0x0058F0C0 GOG 0x0058F140 Xbox 0x0026A3A0
BOOL CSWSMessage::SendServerToPlayerJournalDeleteWorld(CSWSPlayer* pPlayer,
                                                       int nIndex)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize = 4;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteINT(nIndex, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_DELETE_WORLD, pMessage, nMessageSize);
}
// PC 0x0058F130 GOG 0x0058F1B0 Xbox 0x0026A410
BOOL CSWSMessage::SendServerToPlayerJournalDeleteWorldStrref(
    CSWSPlayer* pPlayer, unsigned long nStrRef)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize = 4;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteDWORD(nStrRef, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_DELETE_WORLD_STRREF, pMessage, nMessageSize);
}
// PC 0x0058F1A0 GOG 0x0058F220 Xbox 0x0026A480
BOOL CSWSMessage::SendServerToPlayerJournalDeleteWorldAll(CSWSPlayer* pPlayer)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize = 1;
    unsigned char* pMessage;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(1, 8);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_DELETE_WORLD_ALL, pMessage, nMessageSize);
}
// PC 0x0058F210 GOG 0x0058F290 Xbox 0x0026A4F0
BOOL CSWSMessage::SendServerToPlayerJournalFullUpdateNotNeeded(
    CSWSPlayer* pPlayer, BOOL bFullUpdate)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    if (bFullUpdate != FALSE)
    {
        CreateWriteMessage(12, RECIPIENT_UNSPECIFIED, 1);
        WriteBOOL(1);
        WriteBOOL(1);
        WriteINT(0, 32);
    }
    else
    {
        CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
        WriteBOOL(0);
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_FULL_UPDATE, pMessage, nMessageSize);
}
// PC 0x0058F2A0 GOG 0x0058F320 Xbox 0x0026A580
BOOL CSWSMessage::SendServerToPlayerJournalUpdated(CSWSPlayer* pPlayer,
                                                   BOOL bAdded, BOOL bCompleted,
                                                   CExoLocString& lsJournalEntry)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = 8;
    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoLocStringServer(lsJournalEntry, 0);
    WriteBOOL(bAdded);
    WriteBOOL(bCompleted);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_UPDATED, pMessage, nMessageSize);
}
// PC 0x0058F320 GOG 0x0058F3A0 Xbox 0x0026A600
BOOL CSWSMessage::SendServerToPlayerLevelUp_Confirmation(unsigned long nPlayerId,
                                                         BOOL bSuccess)
{
    if (bSuccess != FALSE)
    {
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_LEVEL_UP, 1, NULL, 0);
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_LEVEL_UP, 2, NULL, 0);
}
// PC 0x0058F3B0 GOG 0x0058F430 Xbox 0x0026A6B0
BOOL CSWSMessage::SendServerToPlayerModuleUpdate_Time(
    CSWSPlayer* pPlayer, unsigned char nUpdateMask, unsigned long nYear,
    unsigned long nDayOfMonth, unsigned long nMonth, unsigned long nHour,
    unsigned char nTimeOfDayState, unsigned long nTimeOfDayTime)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(13, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nUpdateMask, 8);
    if ((nUpdateMask & 1) != 0)
    {
        WriteBYTE(nTimeOfDayState, 8);
        if (nTimeOfDayState == 3 || nTimeOfDayState == 4)
        {
            WriteDWORD(nTimeOfDayTime, 32);
        }
    }
    if ((nUpdateMask & 2) != 0)
    {
        WriteBYTE(nHour, 8);
    }
    if ((nUpdateMask & 4) != 0)
    {
        WriteBYTE(nMonth, 8);
    }
    if ((nUpdateMask & 8) != 0)
    {
        WriteBYTE(nDayOfMonth, 8);
    }
    if ((nUpdateMask & 16) != 0)
    {
        WriteDWORD(nYear, 32);
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_MODULE, MODULE_UPDATE_TIME, pMessage, nMessageSize);
}
// PC 0x0058F490 GOG 0x0058F510 Xbox 0x0026A790
BOOL CSWSMessage::SendServerToPlayerMapPinEnabled(CSWSPlayer* pPlayer,
                                                  unsigned long oidMapPin,
                                                  BOOL bEnabled)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidMapPin);
    WriteBOOL(bEnabled);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_MAP_PIN, MESSAGE_MAP_PIN_ENABLED, pMessage, nMessageSize);
}
// PC 0x0058F500 GOG 0x0058F580 Xbox 0x0026A800
BOOL CSWSMessage::SendServerToPlayerMapPinAdded(CSWSPlayer* pPlayer,
                                                Vector vPosition,
                                                const CExoString& sNote,
                                                unsigned long nMapPin)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(sNote.GetLength() + 16, RECIPIENT_UNSPECIFIED, 1);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    WriteCExoString(sNote, 32);
    WriteDWORD(nMapPin, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_MAP_PIN, MESSAGE_MAP_PIN_REFERENCE_NUMBER, pMessage, nMessageSize);
}
// PC 0x0058F5C0 GOG 0x0058F640 Xbox 0x0026A8C0
BOOL CSWSMessage::SendServerToPlayerDebugInfo_Item(CSWSPlayer* pPlayer,
                                                   unsigned long oidObject)
{
    CSWSItem* pItem;
    CSWItemProperty* pPassiveProperty;
    int i;
    unsigned char* pMessage;
    unsigned long nMessageSize;
    unsigned long nPlayerId;

    pItem = g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(oidObject);
    if (pItem == NULL)
    {
        return FALSE;
    }
    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteCExoString(pItem->m_sTag, 32);
    WriteINT(pItem->m_nPassiveProperties, 32);
    for (i = 0; i < pItem->m_nPassiveProperties; i++)
    {
        pPassiveProperty = pItem->GetPassiveProperty(i);
        if (pPassiveProperty != NULL)
        {
            WriteWORD(pPassiveProperty->m_nPropertyName, 16);
        }
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_DEBUG_INFO, MESSAGE_DEBUG_INFO_ITEM, pMessage,
                                     nMessageSize);
}

#include "nwstrigger.h"
// PC 0x0058F690 GOG 0x0058F710 Xbox 0x0026A990
BOOL CSWSMessage::SendServerToPlayerDebugInfo_Placeable(CSWSPlayer* pPlayer,
                                                     unsigned long oidObject)
{
    CSWSPlaceable* pPlaceable;
    CServerExoAppInternal* pServer;
    CFactionManager* pFactionManager;
    CSWSFaction* pFaction;
    unsigned char* pMessage;
    unsigned long nMessageSize;
    unsigned long nPlayerId;

    pPlaceable = g_pAppManager->GetServerExoApp()->GetPlaceableByGameObjectID(oidObject);
    if (pPlaceable == NULL)
    {
        return FALSE;
    }
    pServer = g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
    if (pServer == NULL)
    {
        return FALSE;
    }
    pFactionManager = pServer->m_pFactionManager;
    if (pFactionManager == NULL)
    {
        return FALSE;
    }
    int nFaction = pPlaceable->m_nFaction;
    pFaction = pFactionManager->GetFaction(nFaction);
    if (pFaction == NULL)
    {
        return FALSE;
    }
    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteCExoLocStringServer(*pPlaceable->GetFirstName(), 0);
    WriteCExoString(pPlaceable->m_sTag, 32);
    WriteBYTE(pPlaceable->m_nHardness, 8);
    WriteSHORT(pPlaceable->GetCurrentHitPoints(1), 16);
    WriteBYTE(pPlaceable->m_nFortSave, 8);
    WriteBYTE(pPlaceable->m_nReflexSave, 8);
    WriteBYTE(pPlaceable->m_nWillSave, 8);
    WriteCResRef(pPlaceable->m_cTemplateResRef, 16);
    WriteCExoString(pFaction->m_sName, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_DEBUG_INFO,
                                     DEBUG_INFO_PLACEABLE, pMessage,
                                     nMessageSize);
}
// PC 0x0058F800 GOG 0x0058F880 Xbox 0x0026AB00
BOOL CSWSMessage::SendServerToPlayerDebugInfo_Area(CSWSPlayer* pPlayer,
                                                   unsigned long oidObject)
{
    CSWSArea* pArea;
    unsigned char* pMessage;
    unsigned long nMessageSize;
    unsigned long nPlayerId;

    pArea = g_pAppManager->m_pServerExoApp->GetAreaByGameObjectID(oidObject);
    if (pArea == NULL)
    {
        return FALSE;
    }
    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidObject);
    WriteCExoString(pArea->m_sTag, 32);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_DEBUG_INFO, MESSAGE_DEBUG_INFO_AREA, pMessage,
                                     nMessageSize);
}
// PC 0x0058F890 GOG 0x0058F910 Xbox 0x0026AB90
BOOL CSWSMessage::SendServerToPlayerPopUpGUIPanel(unsigned long oidPC,
    int nGUIPanel, int bRespawnButtonEnabled, int bWaitForHelpButtonEnabled,
    int nHelpStringReference, const CExoString& sHelpString)
{
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CSWSPlayer* pPlayer =
        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPC);
    if (pPlayer != NULL)
    {
        if (nGUIPanel == GUI_PANEL_PLAYER_DEATH)
        {
            CSWSCreature* pCreature =
                g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidPC);
            if (pCreature != NULL && pCreature->m_pStats->m_bIsPC)
            {
                CreateWriteMessage(128, RECIPIENT_UNSPECIFIED, 1);
                WriteBOOL(bRespawnButtonEnabled);
                WriteBOOL(bWaitForHelpButtonEnabled);
                WriteINT(nHelpStringReference, 32);
                WriteCExoString(sHelpString, 32);
                if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
                {
                    return FALSE;
                }
                unsigned long nPlayerId = pPlayer->m_nPlayerId;
                return SendServerToPlayerMessage(nPlayerId,
                    MESSAGE_POP_UP_GUI, POP_UP_GUI_PLAYER_DEATH,
                    pMessage, nMessageSize);
            }
        }
        else if (nGUIPanel == GUI_PANEL_PARTY_INVITATION_RECEIVED)
        {
            CSWSCreature* pCreature =
                g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidPC);
            if (pCreature != NULL && pCreature->m_pStats->m_bIsPC)
            {
                CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
                WriteCExoString(sHelpString, 32);
                if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
                {
                    return FALSE;
                }
                unsigned long nPlayerId = pPlayer->m_nPlayerId;
                return SendServerToPlayerMessage(nPlayerId,
                    MESSAGE_POP_UP_GUI, POP_UP_GUI_CUSTOM,
                    pMessage, nMessageSize);
            }
        }
    }
    return TRUE;
}
// PC 0x0058F9F0 GOG 0x0058FA70 Xbox 0x0026ACF0
BOOL CSWSMessage::HasValidString(CExoLocString& lsString, unsigned char nGender)
{
    CExoString sString;
    int nPlayerLanguage;
    int nModuleLanguage;

    if (g_pAppManager->GetServerExoApp() == NULL)
    {
        return FALSE;
    }
    nPlayerLanguage =
        g_pAppManager->GetServerExoApp()->GetPlayerLanguage(m_dwPlayerID);
    nModuleLanguage = g_pAppManager->GetServerExoApp()->GetModuleLanguage();

    if (!lsString.GetStringLoc(nPlayerLanguage, &sString, nGender) &&
        (nPlayerLanguage == 0 ||
         !lsString.GetStringLoc(0, &sString, nGender)) &&
        (nModuleLanguage == nPlayerLanguage || nModuleLanguage == 0 ||
         !lsString.GetStringLoc(nModuleLanguage, &sString, nGender)))
    {
        unsigned char nStringGender;

        if (!lsString.GetString(0, &nPlayerLanguage, &sString,
                                &nStringGender) &&
            (int)lsString.m_dwStringRef != -1)
        {
            return TRUE;
        }
    }
    if (sString.GetLength() > 0)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x0058FB40 GOG 0x0058FBC0 Xbox 0x0026AE00
BOOL CSWSMessage::SendServerToPlayerAmbientMusicPlay(unsigned long nPlayerId,
                                                   BOOL bPlay)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bPlay);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AMBIENT, MESSAGE_AMBIENT_MUSIC_PLAY, pMessage, nMessageSize);
}
// PC 0x0058FBA0 GOG 0x0058FC20 Xbox 0x0026AE60
BOOL CSWSMessage::SendServerToPlayerAmbientMusicSetDelay(unsigned long nPlayerId,
                                                         int nDelay)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteINT(nDelay, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AMBIENT, MESSAGE_AMBIENT_MUSIC_SET_DELAY, pMessage, nMessageSize);
}
// PC 0x0058FC00 GOG 0x0058FC80 Xbox 0x0026AEC0
BOOL CSWSMessage::SendServerToPlayerAmbientMusicChangeTrack(
    unsigned long nPlayerId, BOOL bDay, int nTrack, BOOL bStreamingMusicForMovie)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(12, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bDay);
    WriteINT(nTrack, 32);
    WriteBOOL(bStreamingMusicForMovie);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AMBIENT, MESSAGE_AMBIENT_MUSIC_CHANGE_TRACK, pMessage, nMessageSize);
}
// PC 0x0058FC80 GOG 0x0058FD00 Xbox 0x0026AF40
BOOL CSWSMessage::SendServerToPlayerAmbientBattleMusicPlay(
    unsigned long nPlayerId, BOOL bPlay)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bPlay);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AMBIENT, MESSAGE_AMBIENT_BATTLE_MUSIC_PLAY, pMessage, nMessageSize);
}
// PC 0x0058FCE0 GOG 0x0058FD60 Xbox 0x0026AFA0
BOOL CSWSMessage::SendServerToPlayerAmbientBattleMusicChange(
    unsigned long nPlayerId, int nTrack)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteINT(nTrack, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AMBIENT, MESSAGE_AMBIENT_BATTLE_MUSIC_CHANGE, pMessage, nMessageSize);
}
// PC 0x0058FD40 GOG 0x0058FDC0 Xbox 0x0026B000
BOOL CSWSMessage::SendServerToPlayerAmbientSoundLoopPlay(unsigned long nPlayerId,
                                                         BOOL bPlay)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bPlay);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AMBIENT, MESSAGE_AMBIENT_SOUND_LOOP_PLAY, pMessage, nMessageSize);
}
// PC 0x0058FDA0 GOG 0x0058FE20 Xbox 0x0026B060
BOOL CSWSMessage::SendServerToPlayerAmbientSoundLoopChange(
    unsigned long nPlayerId, BOOL bDay, int nTrack)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bDay);
    WriteINT(nTrack, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AMBIENT, MESSAGE_AMBIENT_SOUND_LOOP_CHANGE, pMessage, nMessageSize);
}
// PC 0x0058FE10 GOG 0x0058FE90 Xbox 0x0026B0D0
BOOL CSWSMessage::SendServerToPlayerAmbientSoundVolumeChange(
    unsigned long nPlayerId, BOOL bDay, int nVolume)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bDay);
    WriteINT(nVolume, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_AMBIENT, MESSAGE_AMBIENT_SOUND_VOLUME, pMessage, nMessageSize);
}
// PC 0x0058FE80 GOG 0x0058FF00 Xbox 0x0026B140
BOOL CSWSMessage::SendServerToPlayerCharacterDownloadReply(CSWSPlayer* pPlayer)
{
    int bRestorePlot = FALSE;
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    if (pPlayer->GetGameObject() != NULL)
    {
        CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pCreature != NULL)
        {
            if (pCreature->m_nInTransit)
            {
                pCreature->m_bPlotObject = FALSE;
                bRestorePlot = TRUE;
            }
            if (pPlayer->PackCreatureIntoMessage() == 0)
            {
                if (bRestorePlot)
                    pCreature->m_bPlotObject = TRUE;
                return FALSE;
            }
            if (bRestorePlot)
                pCreature->m_bPlotObject = TRUE;
            if (GetWriteMessage(&pMessage, &nMessageSize) != 0)
            {
                nPlayerId = pPlayer->m_nPlayerId;
                return SendServerToPlayerMessage(nPlayerId,
                    MESSAGE_CHARACTER_DOWNLOAD, CHARACTER_DOWNLOAD_REPLY,
                    pMessage, nMessageSize);
            }
        }
    }
    return FALSE;
}
// PC 0x0058FF30 GOG 0x0058FFB0 Xbox 0x0026B1F0
BOOL CSWSMessage::SendServerToPlayerCharacterDownloadFail(CSWSPlayer* pPlayer)
{
    CExoString sCharacter;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    if (pPlayer->SaveServerCharacter() == 0)
        return FALSE;
    pPlayer->m_cServerCharacter.CopyToString(sCharacter);
    CreateWriteMessage(sCharacter.GetLength(), RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sCharacter, 32);
    char nCharacterType = pPlayer->m_nCharacterType;
    WriteBOOL(nCharacterType == CHARACTER_TYPE_SERVER_PLAYER);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
        return FALSE;
    return SendServerToPlayerMessage(pPlayer->GetPlayerId(),
        MESSAGE_CHARACTER_DOWNLOAD, CHARACTER_DOWNLOAD_FILE,
        pMessage, nMessageSize);
}
// PC 0x00590040 GOG 0x005900C0 Xbox 0x0026B2C0
BOOL CSWSMessage::SendServerToPlayerInventory_LearnScroll(
    unsigned long nPlayerId, unsigned long oidItem, unsigned char nMinor)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidItem);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    SendServerToPlayerMessage(nPlayerId, MESSAGE_INVENTORY, nMinor, pMessage, nMessageSize);
    return TRUE;
}
// PC 0x005900B0 GOG 0x00590130 Xbox 0x0026B330
BOOL CSWSMessage::SendServerToPlayerShutDownServer(unsigned long nPlayerId,
                                                   unsigned long nReason)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteDWORD(nReason, 32);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    SendServerToPlayerMessage(nPlayerId, MESSAGE_SHUTDOWN_SERVER, 0, pMessage, nMessageSize);
    return TRUE;
}
// PC 0x00590120 GOG 0x005901A0 Xbox 0x0026B3A0
BOOL CSWSMessage::SendServerToPlayerDestroyDeathGUI(unsigned long nPlayerId)
{
    SendServerToPlayerMessage(nPlayerId, MESSAGE_POP_UP_GUI, MESSAGE_POP_UP_GUI_DESTROY_DEATH_GUI, NULL, 0);
    return TRUE;
}
// PC 0x00590180 GOG 0x00590200 Xbox 0x0026B420
BOOL CSWSMessage::SendServerToPlayerGuiTimingEvent(CSWSPlayer* pPlayer,
                                                   BOOL bStarted,
                                                   unsigned char nEventType,
                                                   unsigned long nEventId)
{
    unsigned long nPlayerId;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bStarted);
    if (bStarted != FALSE)
    {
        WriteDWORD(nEventId, 32);
        WriteBYTE(nEventType, 8);
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_GUI_TIMING_EVENT, MESSAGE_GUI_TIMING_EVENT_INFO, pMessage, nMessageSize);
}
// PC 0x00590200 GOG 0x00590280 Xbox 0x0026B4A0
BOOL CSWSMessage::SendServerToPlayerPlayModuleCharacterListResponse(
    unsigned long nPlayerId, unsigned long oidPlayer, BOOL bStart)
{
    unsigned long nMessageSize;
    unsigned char* pMessage;

    nMessageSize = 4;
    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bStart);
    WriteDWORD(oidPlayer, 32);
    if (bStart)
    {
        CSWSCreature* pCreature =
            g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                oidPlayer);
        if (pCreature == NULL)
        {
            return FALSE;
        }

        CExoLocString lsFirstName;
        CExoLocString lsLastName;
        unsigned char nGender = pCreature->GetGender();
        lsFirstName = *pCreature->GetFirstName();
        lsLastName = pCreature->GetLastName();
        WriteCExoLocStringServer(lsFirstName, nGender);
        WriteCExoLocStringServer(lsLastName, nGender);

        unsigned short nPortraitId = pCreature->GetPortraitId();
        WriteWORD(nPortraitId, 16);
        if (nPortraitId == PORTRAIT_ID_CUSTOM ||
            nPortraitId == PORTRAIT_ID_CUSTOM_FEMALE)
        {
            WriteCResRef(pCreature->GetPortrait(), 16);
        }

        CSWSCreatureStats* pStats = pCreature->m_pStats;
        unsigned char nClassCount = pStats->m_nNumMultiClasses;
        WriteBYTE(nClassCount, 8);
        for (int nMultiClass = 0; nMultiClass < nClassCount; nMultiClass++)
        {
            unsigned char nClass = pCreature->m_pStats->GetClass(nMultiClass);
            unsigned char nLevel =
                pCreature->m_pStats->GetClassLevel(nMultiClass, 0);
            WriteBYTE(nClass, 8);
            WriteBYTE(nLevel, 8);
        }
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return FALSE;
    }
    return SendServerToPlayerMessage(nPlayerId,
                                     MESSAGE_PLAY_MODULE_CHARACTER_LIST,
                                     PLAY_MODULE_CHARACTER_LIST_RESPONSE,
                                     pMessage, nMessageSize);
}
// PC 0x00590420 GOG 0x005904A0 Xbox 0x0026B690
BOOL CSWSMessage::SendServerToPlayerGUICharacterSheet_NotPermitted(
    unsigned long nPlayerId, unsigned long oidCreature)
{
    int nResult;
    unsigned long nMessageSize;
    unsigned char* pMessage;
    CreateWriteMessage(128, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(oidCreature);
    nResult = GetWriteMessage(&pMessage, &nMessageSize);
    if (nResult == 0)
    {
        return nResult;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_GUI_CHARACTER_SHEET, MESSAGE_GUI_CHARACTER_SHEET_NOT_PERMITTED, pMessage, nMessageSize);
}
// PC 0x00590480 GOG 0x00590500 Xbox 0x0026B6F0
int CSWSMessage::SendServerToPlayerItemScriptAdd(unsigned long nPlayerId,
                                                 CSWSArea* pArea,
                                                 CSWSItem* pItem,
                                                 Vector vPosition)
{
    unsigned long nMessageSize;
    unsigned char* pMessage;

    CreateWriteMessage(128, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDServer(pItem->m_nId);
    AddItemAppearanceToMessage(pItem);
    AddActiveItemPropertiesToMessage(pItem, NULL);
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
    {
        return 0;
    }
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_GAME_OBJECT_UPDATE, CSWCMessage::GAME_OBJECT_UPDATE_ADD_ITEM_SCRIPT, pMessage, nMessageSize);
}
// PC 0x0059C0B0 GOG 0x0059C120 Xbox 0x00276D10
void CSWSMessage::StoreValuesInLastUpdateObject(
    CSWSPlayer* pPlayer, CLastUpdateObject* pLastUpdateObject,
    CSWSObject* pObject, unsigned long nUpdateMask,
    unsigned long nAppearanceMask)
{
    UpdateLastUpdateObject(pPlayer, pObject, pLastUpdateObject, nUpdateMask);
    UpdateLastUpdateObjectAppearance(pObject, pLastUpdateObject,
                                            nAppearanceMask);
}
// PC 0x0059C0F0 GOG 0x0059C160 Xbox 0x00276D50
CLastUpdateObject* CSWSMessage::CreateNewLastUpdateObject(CSWSPlayer* pPlayer,
    CSWSObject* pObject, unsigned long* pnUpdateMask,
    unsigned long* pnAppearanceMask)
{
    CLastUpdateObject* pLastUpdateObject = new CLastUpdateObject;

    pLastUpdateObject->m_bUpdated = TRUE;
    pLastUpdateObject->m_oidObject = pObject->m_nId;
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        CSWSCreature* pCreature = (CSWSCreature*)pObject;
        pCreature->UpdateAppearanceForEquippedItems();
        pLastUpdateObject->m_nAppearance = pCreature->m_cAppearanceInfo.m_nAppearance;
        pLastUpdateObject->m_nAppearancePart1 = pCreature->m_cAppearanceInfo.m_nAppearancePart1;
        pLastUpdateObject->m_nAppearancePart3 = pCreature->m_cAppearanceInfo.m_nAppearancePart3;
        pLastUpdateObject->m_nAppearancePart6 = pCreature->m_cAppearanceInfo.m_nAppearancePart6;
        pLastUpdateObject->m_nAppearancePart0 = pCreature->m_cAppearanceInfo.m_nAppearancePart0;
        pLastUpdateObject->m_nAppearancePart2 = pCreature->m_cAppearanceInfo.m_nAppearancePart2;
        pLastUpdateObject->m_nAppearancePart7 = pCreature->m_cAppearanceInfo.m_nAppearancePart7;
        pLastUpdateObject->m_nAppearancePart4 = pCreature->m_cAppearanceInfo.m_nAppearancePart4;
        pLastUpdateObject->m_nAppearancePart5 = pCreature->m_cAppearanceInfo.m_nAppearancePart5;
        pLastUpdateObject->m_nAppearancePart8 = pCreature->m_cAppearanceInfo.m_nAppearancePart8;
        pLastUpdateObject->m_oidAppearanceArmour = pCreature->m_cAppearanceInfo.m_oidAppearanceArmour;
        pLastUpdateObject->m_oidAppearanceHead = pCreature->m_cAppearanceInfo.m_oidAppearanceHead;
        pLastUpdateObject->m_oidAppearanceLeftHand = pCreature->m_cAppearanceInfo.m_oidAppearanceLeftHand;
        pLastUpdateObject->m_oidAppearanceRightHand = pCreature->m_cAppearanceInfo.m_oidAppearanceRightHand;
        pLastUpdateObject->m_nAppearanceState = pCreature->m_cAppearanceInfo.m_bUseBackupHead;
        pLastUpdateObject->m_nAppearanceVariant = pCreature->m_cAppearanceInfo.m_nAppearanceHead;
        pLastUpdateObject->m_nSoundSetFile = pCreature->m_nSoundSetFile;
        for (int i = 0; i < CLastUpdateObjectRecord::NUM_RECORDS; i++)
        {
            pLastUpdateObject->m_aRecords[i].m_nUnknown4 = 0;
            pLastUpdateObject->m_aRecords[i].m_oidObject =
                CGameObjectArray::INVALIDOBJID;
            pLastUpdateObject->m_aRecords[i].m_nUnknown8 = CLastUpdateObjectRecord::UNSET_VALUE;
            pLastUpdateObject->m_aRecords[i].m_nUnknownC = 0;
        }
        *pnAppearanceMask = APPEARANCE_UPDATE_ALL;
    }
    else
    {
        memset(pLastUpdateObject, 0, 36);
    }

    unsigned char nObjectType = pObject->m_nObjectType;
    if (nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        *pnUpdateMask = NEW_OBJECT_UPDATE_DOOR;
    }
    else if (nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {
        *pnUpdateMask = NEW_OBJECT_UPDATE_ITEM;
    }
    else if (nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
    {
        *pnUpdateMask = NEW_OBJECT_UPDATE_AREA_EFFECT;
    }
    else if (nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        *pnUpdateMask = NEW_OBJECT_UPDATE_TRIGGER;
    }
    else if (nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        *pnUpdateMask = NEW_OBJECT_UPDATE_PLACEABLE;
    }
    else
    {
        *pnUpdateMask = NEW_OBJECT_UPDATE_CREATURE;
        if (pPlayer != NULL)
        {
            pPlayer->GetGameObject();
        }
    }

    UpdateLastUpdateObject(pPlayer, pObject, pLastUpdateObject, *pnUpdateMask);
    WriteCHAR(GAME_OBJECT_RECORD_ADD, 8);
    WriteBYTE(nObjectType, 8);
    WriteOBJECTIDServer(pObject->GetId());
    if (nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        WriteBYTE(pObject->AsSWSCreature()->GetInParty() != 0, 8);
        WriteFLOAT(pObject->m_vPosition.m_fX, 1.0f, 32);
        WriteFLOAT(pObject->m_vPosition.m_fY, 1.0f, 32);
        WriteFLOAT(pObject->m_vPosition.m_fZ, 1.0f, 32);
        WriteFLOAT(pObject->m_vOrientation.m_fX, 1.0f, 32);
        WriteFLOAT(pObject->m_vOrientation.m_fY, 1.0f, 32);
        WriteFLOAT(pObject->m_vOrientation.m_fZ, 1.0f, 32);
        WriteWORD(pObject->m_nAnimation, 16);
    }
    else if (nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {
        AddItemAppearanceToMessage(pObject->AsSWSItem());
        AddActiveItemPropertiesToMessage(pObject->AsSWSItem(),
            pPlayer->GetGameObject()->AsSWSCreature());
    }
    else if (nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        AddDoorAppearanceToMessage(pObject->AsSWSDoor());
        BOOL bHostile;
        if (pObject->GetReputation(pPlayer->GetGameObject()->GetId(), 0) <
                CSWSObject::MIN_FRIENDLY_REPUTATION &&
            pObject->AsSWSDoor()->GetFactionId() !=
                pPlayer->GetGameObject()->AsSWSCreature()->GetFactionId())
        {
            bHostile = TRUE;
        }
        else
        {
            bHostile = FALSE;
        }
        WriteCExoLocStringServer(*pObject->AsSWSDoor()->GetFirstName(), 0);
        WriteBOOL(bHostile);
        WriteWORD(pObject->AsSWSDoor()->GetAnimation(), 16);
        WriteBOOL(pObject->AsSWSDoor()->m_bLocked);
        WriteBOOL(pObject->AsSWSDoor()->m_bLockable);
        WriteBOOL(pObject->m_bPlotObject);
        WriteBOOL(pObject->AsSWSDoor()->m_bNotBlastable);
        WriteBOOL(pObject->AsSWSDoor()->GetIsLinked());
        WriteCExoLocStringServer(
            pObject->AsSWSDoor()->GetTransitionDestination(), 0);
    }
    else if (nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
    {
        AddAreaOfEffectObjectToMessage(pObject->AsSWSAreaOfEffectObject());
    }
    else if (nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        WriteCExoLocStringServer(*pObject->AsSWSTrigger()->GetFirstName(), 0);
        WriteBOOL(pObject->AsSWSTrigger()->m_bTrap);
        WriteBOOL(pObject->AsSWSTrigger()->m_nTriggerType);
        if (pObject->AsSWSTrigger()->m_bTrap)
        {
            WriteBYTE(CSWSTrigger::CURSOR_MINE, 8);
        }
        else
        {
            WriteBYTE(pObject->AsSWSTrigger()->GetCursor(), 8);
        }
        if (pObject->AsSWSTrigger()->m_bTrap)
        {
            WriteBOOL(pObject->GetReputation(pPlayer->GetGameObject()->GetId(), 0) <
                    CSWSObject::MIN_FRIENDLY_REPUTATION &&
                pObject->AsSWSTrigger()->GetFactionId() !=
                    pPlayer->GetGameObject()->AsSWSCreature()->GetFactionId());
            WriteBYTE(pObject->AsSWSTrigger()->GetTrapType(), 8);
        }
        WriteFLOAT(pObject->AsSWSTrigger()->GetHighlightHeight(), 1.0f, 32);
        WriteCExoLocStringServer(
            pObject->AsSWSTrigger()->GetTransitionDestination(), 0);
        AddTriggerGeometryToMessage(pObject->AsSWSTrigger());
    }
    else if (nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        WriteCExoLocStringServer(*pObject->AsSWSPlaceable()->GetFirstName(), 0);
        WriteBOOL(pObject->GetReputation(pPlayer->GetGameObject()->GetId(), 0) <
                CSWSObject::MIN_FRIENDLY_REPUTATION &&
            pObject->AsSWSPlaceable()->GetFactionId() !=
                pPlayer->GetGameObject()->AsSWSCreature()->GetFactionId());
        AddPlaceableAppearanceToMessage(pObject->AsSWSPlaceable());
    }
    pPlayer->m_pActiveObjectsLastUpdate->AddHead(pLastUpdateObject);
    return pLastUpdateObject;
}
// PC 0x0059C770 GOG 0x0059C7E0 Xbox 0x00277400
void CSWSMessage::WriteGameObjUpdate_MajorGUIPanels(CSWSPlayer* pPlayer)
{
    CExoArrayList<unsigned long> lstEquipmentSlots;
    CGameObject* pGameObject;
    int nOverride = g_pAppManager->m_pClientExoApp->GetInGameGui()
                        ->GetTopMenuOverrideCharacter();
    if (nOverride != -1)
    {
        pGameObject = g_pAppManager->m_pServerExoApp->GetGameObject(
            g_pAppManager->m_pServerExoApp->GetPartyTable()->GetNPCObject(
                nOverride, 0, 1));
    }
    else
    {
        pGameObject = pPlayer->GetGameObject();
    }
    CSWSObject* pObject = (CSWSObject*)pGameObject;
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        CSWSPlayerLastUpdateObject* pPlayerUpdate = pPlayer->m_pPlayerLUO;
        CLastUpdateObject* pObjectUpdate = pPlayer->GetLastUpdateObject(pObject->GetId());
        if (pObjectUpdate != NULL)
        {
            unsigned long nUpdateMask = 0;
            if (pPlayerUpdate == NULL)
            {
                pPlayerUpdate = pPlayer->CreateNewPlayerLastUpdateObject();
                ComputeLastUpdate_GuiKnownSpells(pObject->AsSWSCreature(), pPlayerUpdate);

                pObject->AsSWSCreature();
                for (unsigned char nClass = 0; nClass < 2; nClass++)
                {
                }
                nUpdateMask = PLAYER_UPDATE_ALL;
            }
            else
            {
                TestPlayerUpdateDifferences(pPlayer, pPlayerUpdate, pObjectUpdate, nUpdateMask);
            }
            if (nUpdateMask != 0)
            {
                WriteGameObjUpdate_PlayerUpdate(pPlayer, pPlayerUpdate, pObjectUpdate, nUpdateMask);
                StoreValuesInLastPlayerUpdateObject(pPlayer, pPlayerUpdate, pObjectUpdate, nUpdateMask);
            }
        }
        BOOL bInventoryOpen = pPlayer->GetInventoryGUIInfo()->m_bOpen;
        if (bInventoryOpen == TRUE)
        {
            unsigned long oidContainer = pPlayer->GetContainerGUIInfo()->m_oidContainer;
            if (oidContainer != CGameObjectArray::INVALIDOBJID)
            {
                CGameObject* pContainer;
                CGameObjectArray* pObjectArray = g_pAppManager->m_pServerExoApp->GetObjectArray();
                if (pObjectArray->GetGameObject(
                        oidContainer, &pContainer) == CGameObjectArray::SUCCESS)
                {
                    CItemRepository* pRepository;
                    if (pContainer->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
                    {
                        CSWSItem* pItem = pContainer->AsSWSItem();
                        pRepository = pItem->m_pItemRepository;
                    }
                    unsigned char nObjectType = pContainer->m_nObjectType;
                    if (nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                    {
                        CSWSPlaceable* pPlaceable = pContainer->AsSWSPlaceable();
                        pRepository = pPlaceable->m_pcItemRepository;
                    }
                    CSWSPlayerLUOInventory* pLastUpdate = pPlayer->GetInventoryGUIInfo()->m_pLastUpdateObject;
                    WriteRepositoryUpdate(pPlayer, pObject, pRepository,
                        pLastUpdate, 0, GUI_UPDATE_CONTAINER);
                }
            }
            else
            {
                for (int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
                {
                    if (ComputeInventoryUpdateRequired(pPlayer, nSlot) == 1)
                    {
                        UpdateLastUpdateInventory(pPlayer, nSlot);
                        unsigned long nSlotMask = 1 << nSlot;
                        CSWInventory* pInventory = pObject->AsSWSCreature()->m_pInventory;
                        if (pInventory->GetItemInSlot(nSlotMask) == NULL)
                        {
                            WriteCHAR(GAME_OBJECT_RECORD_GUI_ELEMENTS, 8);
                            WriteCHAR(GUI_UPDATE_INVENTORY, 8);
                            WriteCHAR(GAME_OBJECT_RECORD_DELETE, 8);
                            WriteDWORD(nSlotMask, 32);
                        }
                        else
                        {
                            lstEquipmentSlots.Add(nSlotMask);
                        }
                    }
                }
                for (int nItem = 0; nItem < lstEquipmentSlots.num; nItem++)
                {
                    WriteCHAR(GAME_OBJECT_RECORD_GUI_ELEMENTS, 8);
                    WriteCHAR(GUI_UPDATE_INVENTORY, 8);
                    WriteCHAR(GAME_OBJECT_RECORD_ADD, 8);
                    WriteDWORD(lstEquipmentSlots[nItem], 32);
                    CSWInventory* pInventory = pObject->AsSWSCreature()->m_pInventory;
                    CSWSItem* pItem = pInventory->GetItemInSlot(lstEquipmentSlots[nItem]);
                    WriteOBJECTIDServer(pItem->GetId());
                    AddItemAppearanceToMessage(pItem);
                    AddActiveItemPropertiesToMessage(pItem, pObject->AsSWSCreature());
                }
            }
            CItemRepository* pRepository = pObject->AsSWSCreature()->GetItemRepository(1);
            CSWSPlayerLUOInventory* pLastUpdate = pPlayer->GetInventoryGUIInfo()->m_pLastUpdateObject;
            WriteRepositoryUpdate(pPlayer, pObject, pRepository,
                pLastUpdate, 1, GUI_UPDATE_REPOSITORY);
        }
    }
}
// PC 0x00599420 GOG 0x00599490 Xbox 0x00273A30
void CSWSMessage::StoreValuesInLastPlayerUpdateObject(CSWSPlayer* pPlayer,
    CSWSPlayerLastUpdateObject* pPlayerLastUpdate,
    CLastUpdateObject* pLastUpdateObject, unsigned long nUpdateMask)
{
    CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
    if (pCreature != NULL)
    {
        if (nUpdateMask & PLAYER_UPDATE_CHARACTER)
        {
            pPlayerLastUpdate->m_nArmorClass = pCreature->GetArmorClass();
            pPlayerLastUpdate->m_nGold = pCreature->GetGold();
            pPlayerLastUpdate->m_nEncumbranceState = pCreature->m_nEncumbranceState;
            pPlayerLastUpdate->m_bCanLevelUp = pCreature->GetStats()->CanLevelUp();
            pPlayerLastUpdate->m_nLevel = pCreature->GetStats()->GetLevel(0);
            pPlayerLastUpdate->m_nExperience = pCreature->GetStats()->m_nExperience;
            pPlayerLastUpdate->m_nComponent = pCreature->GetComponent();
            pPlayerLastUpdate->m_nChemical = pCreature->GetChemical();
            pCreature->m_bLastPickupFailed = FALSE;
        }
        if (nUpdateMask & PLAYER_UPDATE_GUI_SKILLS)
            pPlayerLastUpdate->m_nGuiSkills = ComputeLastUpdate_GuiSkills(pCreature);
        if (nUpdateMask & PLAYER_UPDATE_STATE)
            pPlayerLastUpdate->m_nPlayerState = ComputeLastUpdate_PlayerState(pCreature);
        if (nUpdateMask & PLAYER_UPDATE_GUI_FEATS)
        {
            pPlayerLastUpdate->m_lstFeats.num = 0;
            for (int i = 0; i < (unsigned short)pCreature->GetStats()->GetNumFeats(); i++)
                pPlayerLastUpdate->m_lstFeats.Add(pCreature->GetStats()->GetFeat(i));
            pPlayerLastUpdate->m_lstBonusFeats.num = 0;
            for (int i = 0; i < (unsigned short)pCreature->GetStats()->m_lstBonusFeats.num; i++)
                pPlayerLastUpdate->m_lstBonusFeats.Add(pCreature->GetStats()->GetBonusFeat(i));
            for (int i = pPlayerLastUpdate->m_lstFeatUses.num - 1; i >= 0; i--)
            {
                delete pPlayerLastUpdate->m_lstFeatUses[i];
                pPlayerLastUpdate->m_lstFeatUses[i] = NULL;
                pPlayerLastUpdate->m_lstFeatUses.DelIndex(i);
            }
            CExoArrayList<CFeatUseListEntry*>* pFeatUses = &pCreature->GetStats()->m_lstFeatUses;
            for (int i = 0; i < pFeatUses->num; i++)
            {
                CFeatUseListEntry* pEntry = new CFeatUseListEntry;
                pEntry->m_nFeat = (*pFeatUses)[i]->m_nFeat;
                pEntry->m_nUsedToday = (*pFeatUses)[i]->m_nUsedToday;
                pPlayerLastUpdate->m_lstFeatUses.Add(pEntry);
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_KNOWN_SPELLS)
        {
            pPlayerLastUpdate->ClearKnownSpells();
            for (unsigned char nClass = 0; nClass < CSWSCreatureStats::MAX_CLASSES; nClass++)
            {
                for (unsigned char nSpell = 0;
                     nSpell < pCreature->GetStats()->GetNumberKnownSpells(nClass, 0); nSpell++)
                {
                    pPlayerLastUpdate->AddKnownSpell(nClass, 0,
                        pCreature->GetStats()->GetKnownSpell(nClass, 0, nSpell));
                }
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_ACTION_QUEUE)
            UpdateLastUpdateActionQueue(pCreature, pPlayerLastUpdate);
        if (nUpdateMask & PLAYER_UPDATE_VISIBILITY)
            UpdateLastUpdateVisibilityList(pCreature, pPlayerLastUpdate);
        if ((nUpdateMask & PLAYER_UPDATE_ABILITIES) && pLastUpdateObject != NULL && pCreature->GetStats() != NULL)
        {
            pLastUpdateObject->m_nStrengthBase = pCreature->GetStats()->m_nStrengthBase;
            pLastUpdateObject->m_nDexterityBase = pCreature->GetStats()->m_nDexterityBase;
            pLastUpdateObject->m_nConstitutionBase = pCreature->GetStats()->m_nConstitutionBase;
            pLastUpdateObject->m_nIntelligenceBase = pCreature->GetStats()->m_nIntelligenceBase;
            pLastUpdateObject->m_nWisdomBase = pCreature->GetStats()->m_nWisdomBase;
            pLastUpdateObject->m_nCharismaBase = pCreature->GetStats()->m_nCharismaBase;
            pLastUpdateObject->m_nStrength = pCreature->GetStats()->GetSTRStat();
            pLastUpdateObject->m_nDexterity = pCreature->GetStats()->GetDEXStat();
            pLastUpdateObject->m_nConstitution = pCreature->GetStats()->GetCONStat();
            pLastUpdateObject->m_nIntelligence = pCreature->GetStats()->GetINTStat();
            pLastUpdateObject->m_nWisdom = pCreature->GetStats()->GetWISStat();
            pLastUpdateObject->m_nCharisma = pCreature->GetStats()->GetCHAStat();
        }
        if ((nUpdateMask & PLAYER_UPDATE_SKILLS) && pLastUpdateObject != NULL && pCreature->GetStats() != NULL)
        {
            for (int nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
            {
                pLastUpdateObject->m_nSkillBase[nSkill] = pCreature->GetStats()->GetSkillRank(nSkill, NULL, 1);
                pLastUpdateObject->m_nSkill[nSkill] = pCreature->GetStats()->GetSkillRank(nSkill, NULL, 0);
            }
        }
        if (nUpdateMask & PLAYER_UPDATE_PORTRAIT)
        {
            pLastUpdateObject->m_nPortraitId = pCreature->GetPortraitId();
            pLastUpdateObject->m_resRef = pCreature->GetPortrait();
        }
        if (nUpdateMask & PLAYER_UPDATE_HIT_POINTS)
        {
            pLastUpdateObject->m_nBaseMaxHitPoints = pCreature->m_nMaxHitPoints;
            pLastUpdateObject->m_nCurrentHitPoints = pCreature->GetCurrentHitPoints(0);
            pLastUpdateObject->m_nTemporaryHitPoints = pCreature->m_nTemporaryHitPoints;
            pLastUpdateObject->m_nMaxHitPoints = pCreature->GetMaxHitPoints(1);
        }
        if (nUpdateMask & PLAYER_UPDATE_FORCE_POINTS)
        {
            pLastUpdateObject->m_nForcePoints = pCreature->GetStats()->m_nForcePoints;
            pLastUpdateObject->m_nCurrentForcePoints = pCreature->GetStats()->GetCurrentForcePoints();
            pLastUpdateObject->m_nTemporaryForcePoints = pCreature->GetStats()->m_nTemporaryForcePoints;
            pLastUpdateObject->m_nMaxForcePoints = pCreature->GetMaxForcePoints();
        }
        if (nUpdateMask & PLAYER_UPDATE_SPELL_LIKE_ABILITIES)
            ComputeLastUpdate_StoreUpdateSpellLikeAbility(pCreature, pPlayerLastUpdate);
    }
}
// PC 0x0059CA90 GOG 0x0059CB00 Xbox 0x002776F0
BOOL CSWSMessage::WriteGameObjUpdate_PartyAIState(CSWSPlayer* pPlayer)
{
    CGameObjectArray* pObjectArray =
        g_pAppManager->m_pServerExoApp->GetObjectArray();
    CSWSObject* pPlayerObject = pPlayer->GetGameObject();
    CSWSCreature* pPlayerCreature = pPlayerObject->AsSWSCreature();
    CSWSFaction* pFaction = pPlayerCreature->GetFaction();
    if (pFaction != NULL)
    {
        unsigned long* pMembers;
        unsigned long nMembers = pFaction->GetMemberList(&pMembers);
        for (unsigned long nMember = 0; nMember < nMembers; nMember++)
        {
            if (pMembers[nMember] == pPlayerObject->m_nId)
            {
                continue;
            }

            CGameObject* pGameObject;
            if (pObjectArray->GetGameObject(pMembers[nMember], &pGameObject) !=
                CGameObjectArray::SUCCESS)
            {
                continue;
            }

            CSWSCreature* pCreature = pGameObject->AsSWSCreature();
            if (pCreature->m_bExcludeFromPartyUpdate == TRUE)
            {
                continue;
            }

            CLastUpdatePartyObject* pLastUpdateObject = NULL;
            unsigned long nTestMask;
            TestPartyObjectUpdateDifferences(pPlayer, pCreature,
                                             &pLastUpdateObject, &nTestMask);
            unsigned long nUpdateMask = nTestMask;
            if (nUpdateMask != 0)
            {
                WriteGameObjUpdate_UpdateObject(pPlayer, pCreature, NULL,
                                                nUpdateMask, 0);
            }
            StoreValuesInLastUpdatePartyObject(pPlayerCreature,
                                               pLastUpdateObject, pCreature,
                                               nUpdateMask);
        }
    }

    CExoLinkedListNode* pNode = pPlayer->m_pPartyObjectsLastUpdate->GetHeadPos();
    while (pNode != NULL)
    {
        CLastUpdatePartyObject* pLastUpdateObject =
            pPlayer->m_pPartyObjectsLastUpdate->GetAtPos(pNode);
        if (pLastUpdateObject->m_bUpdated == FALSE)
        {
            CExoLinkedListNode* pDeleteNode = pNode;
            pPlayer->m_pPartyObjectsLastUpdate->GetNext(pNode);
            pPlayer->m_pPartyObjectsLastUpdate->Remove(pDeleteNode);
            delete pLastUpdateObject;
        }
        else
        {
            pLastUpdateObject->m_bUpdated = FALSE;
            pPlayer->m_pPartyObjectsLastUpdate->GetNext(pNode);
        }
    }
    return TRUE;
}
// PC 0x00599A40 GOG 0x00599AB0 Xbox 0x00274050
void CSWSMessage::WriteGameObjUpdate_UpdateObject(CSWSPlayer* pPlayer,
    CSWSObject* pObject, CLastUpdateObject* pLastUpdateObject,
    unsigned long nUpdateMask, unsigned long nAppearanceMask)
{
    CSWSObject* pPlayerObject = pPlayer->GetGameObject();
    if (pPlayerObject == NULL)
        return;
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE &&
        pLastUpdateObject != NULL && nAppearanceMask != 0)
        WriteGameObjUpdate_UpdateAppearance(pObject, pLastUpdateObject,
                                            nAppearanceMask);
    WriteCHAR(GAME_OBJECT_RECORD_UPDATE, 8);
    WriteBYTE(pObject->m_nObjectType, 8);
    WriteOBJECTIDServer(pObject->GetId());
    WriteDWORD(nUpdateMask, 32);
    if (nUpdateMask & OBJECT_UPDATE_LOCATION)
    {
        Vector vPosition = pObject->m_vPosition;
        WriteFLOAT(vPosition.m_fX, 1.0f, 32);
        WriteFLOAT(vPosition.m_fY, 1.0f, 32);
        WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    }
    if (nUpdateMask & OBJECT_UPDATE_ORIENTATION)
    {
        Vector vOrientation = pObject->m_vOrientation;
        WriteFLOAT(vOrientation.m_fX, 1.0f, 32);
        WriteFLOAT(vOrientation.m_fY, 1.0f, 32);
        WriteFLOAT(vOrientation.m_fZ, 1.0f, 32);
        if (pObject->AsSWSCreature() != NULL)
        {
            if (pObject->AsSWSCreature()->GetLockOrientationToObject() != CGameObjectArray::INVALIDOBJID)
            {
                WriteBYTE(1, 8);
                WriteOBJECTIDServer(pObject->AsSWSCreature()->GetLockOrientationToObject());
            }
            else
                WriteBYTE(0, 8);
        }
    }
    if (nUpdateMask & OBJECT_UPDATE_PORTRAIT)
    {
        unsigned short nPortrait = pObject->GetPortraitId();
        WriteWORD(nPortrait, 16);
        if (nPortrait >= PORTRAIT_ID_CUSTOM_FEMALE)
            WriteCResRef(pObject->GetPortrait(), 16);
    }
    unsigned short nAnimation;
    BOOL bAnimation = nUpdateMask & OBJECT_UPDATE_ANIMATION;
    if (nUpdateMask & OBJECT_UPDATE_ANIMATION)
    {
        float fAnimSpeed = pObject->m_fAnimSpeed;
        WriteFLOAT(fAnimSpeed, 1.0f, 32);
    }
    if (bAnimation)
    {
        nAnimation = pObject->GetAnimation();
        WriteWORD(nAnimation, 16);
        if (pObject->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();

            if (nAnimation == 10009 || nAnimation == 10109)
            {
#ifdef _XBOX
                int nCurrentAttack = pCreature->GetCombatRound()->m_nCurrentAttack;
                EXOXBOXASSERT(nCurrentAttack >= 0);
                int nAttacks = nCurrentAttack + 1;
#else
                int nAttacks = pCreature->GetCombatRound()->m_nCurrentAttack + 1;
#endif
                WriteBYTE(nAttacks, 2);
                for (int i = 0; i < nAttacks; i++)
                {
                    unsigned long oidReactObject = pCreature->m_pcCombatRound->GetAttack(i)->m_oidReactObject;
                    WriteOBJECTIDServer(oidReactObject);
                    unsigned short nReactionAnimation = pCreature->m_pcCombatRound->GetAttack(i)->m_nReactionAnimation;
                    WriteWORD(nReactionAnimation, 16);
                    unsigned short nReactionAnimationLength = pCreature->m_pcCombatRound->GetAttack(i)->m_nReactionAnimationLength;
                    WriteWORD(nReactionAnimationLength, 16);
                    unsigned short nAnimationLength = pCreature->m_pcCombatRound->GetAttack(i)->m_nAnimationLength;
                    WriteWORD(nAnimationLength, 16);
                    unsigned char nResult = pCreature->m_pcCombatRound->GetAttack(i)->m_nAttackResult;
                    WriteBYTE(nResult, 4);
                    unsigned short nAttackType = pCreature->m_pcCombatRound->GetAttack(i)->m_nAttackType;
                    WriteWORD(nAttackType, 16);
                    unsigned short nDamage = pCreature->m_pcCombatRound->GetAttack(i)->GetTotalDamage(1);
                    WriteWORD(nDamage, 9);
                    BOOL bRangedAttack = pCreature->m_pcCombatRound->GetAttack(i)->m_bRangedAttack;
                    WriteBOOL(bRangedAttack);
                    BOOL bKillingBlow = pCreature->m_pcCombatRound->GetAttack(i)->m_bKillingBlow;
                    WriteBOOL(bKillingBlow);
                    unsigned char nWeaponType = pCreature->m_pcCombatRound->GetAttack(i)->m_nWeaponAttackType;
                    WriteBYTE(nWeaponType, 4);
                }
            }
            if (nAnimation == 10015 || nAnimation == 10016 || nAnimation == 11000 ||
                nAnimation == 10017 || nAnimation == 10018 || nAnimation == 10019 ||
                nAnimation == 10020 || nAnimation == 10061 || nAnimation == 10401)
            {
                int nSpell = pCreature->m_nLastSpellId;
                WriteDWORD(nSpell, 32);
                if (nSpell == CSWSpell::FORCE_POWER_LIGHT_SABER_THROW)
                {
                    CSWSItem* pItem = pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
                    if (pItem != NULL)
                        WriteOBJECTIDServer(pItem->GetId());
                    else
                        WriteOBJECTIDServer(OBJECT_INVALID);
                }
                else
                {
                    unsigned long oidItem = pCreature->m_oidLastSpellCastItem;
                    WriteOBJECTIDServer(oidItem);
                }
            }
            if (nAnimation == 10017 || nAnimation == 10018 || nAnimation == 10019 ||
                nAnimation == 10020 || nAnimation == 10061 || nAnimation == 10401)
            {
                if (pCreature->m_oidLastSpellTarget != OBJECT_INVALID)
                {
                    WriteBYTE(1, 8);
                    unsigned long oidTarget = pCreature->m_oidLastSpellTarget;
                    WriteOBJECTIDServer(oidTarget);
                }
                else
                {
                    WriteBYTE(2, 8);
                    WriteFLOAT(pCreature->m_vLastSpellTarget.m_fX, 1.0f, 32);
                    WriteFLOAT(pCreature->m_vLastSpellTarget.m_fY, 1.0f, 32);
                    WriteFLOAT(pCreature->m_vLastSpellTarget.m_fZ, 1.0f, 32);
                }
                unsigned long nProjectileTime = pCreature->m_nLastSpellProjectileTime;
                WriteDWORD(nProjectileTime, 32);
            }
        }
    }
    if (nUpdateMask & OBJECT_UPDATE_VISUAL_EFFECTS)
    {
        CExoArrayList<CLoopingVisualEffect*>* pEffects = &pObject->m_lstLoopingVisualEffects;
        int nEffects = pEffects->num;
        int nLastEffects = pLastUpdateObject->m_lstLoopingVisualEffects.num;
        CExoArrayList<unsigned __int64> lstChanges;
        CExoArrayList<unsigned short> lstAdded;
        CLoopingVisualEffect* pEffect;
        unsigned short nEffect;
        BOOL bFound;
        int i;
        int j;
        for (i = 0; i < nEffects; i++)
        {
            pEffect = (*pEffects)[i];
            nEffect = pEffect->m_nVisualEffectId;
            bFound = FALSE;
            if (pEffect->GetIsBeam())
            {
                for (j = 0; j < lstChanges.num; j++)
                {
                    unsigned __int64 nChange = lstChanges[j];
                    CLoopingVisualEffect* pAdded = (CLoopingVisualEffect*)(unsigned long)nChange;
                    if (pAdded->m_nVisualEffectId == nEffect &&
                        pAdded->m_nBeamFlag == pEffect->m_nBeamFlag &&
                        pAdded->m_oidCreator == pEffect->m_oidCreator)
                    {
                        bFound = TRUE;
                        break;
                    }
                }
                if (bFound)
                    continue;
            }
            else if (lstAdded.Contains(nEffect) > 0)
                continue;
            for (j = 0; j < nLastEffects && !bFound; j++)
            {
                if (pEffect->GetIsBeam())
                {
                    CLoopingVisualEffect* pLast = pLastUpdateObject->m_lstLoopingVisualEffects[j];
                    if (pLast->m_nVisualEffectId == nEffect &&
                        pLast->m_nBeamFlag == pEffect->m_nBeamFlag &&
                        pLast->m_oidCreator == pEffect->m_oidCreator)
                        bFound = TRUE;
                }
                else if (pLastUpdateObject->m_lstLoopingVisualEffects[j]->m_nVisualEffectId == nEffect)
                    bFound = TRUE;
            }
            if (!bFound)
            {
                unsigned __int64 nChange = (unsigned __int64)(unsigned long)pEffect;
                nChange |= (unsigned __int64)GAME_OBJECT_RECORD_ADD << 32;
                lstChanges.AddUnique(nChange);
                lstAdded.Add(nEffect);
            }
        }
        for (i = 0; i < nLastEffects; i++)
        {
            pEffect = pLastUpdateObject->m_lstLoopingVisualEffects[i];
            nEffect = pEffect->m_nVisualEffectId;
            bFound = FALSE;
            for (j = 0; j < nEffects && !bFound; j++)
            {
                if (pEffect->GetIsBeam())
                {
                    CLoopingVisualEffect* pCurrent = (*pEffects)[j];
                    if (pCurrent->m_nVisualEffectId == nEffect &&
                        pCurrent->m_nBeamFlag == pEffect->m_nBeamFlag &&
                        pCurrent->m_oidCreator == pEffect->m_oidCreator)
                        bFound = TRUE;
                }
                else if ((*pEffects)[j]->m_nVisualEffectId == nEffect)
                    bFound = TRUE;
            }
            if (!bFound)
            {
                unsigned __int64 nChange = (unsigned __int64)(unsigned long)pEffect;
                nChange |= (unsigned __int64)GAME_OBJECT_RECORD_DELETE << 32;
                lstChanges.AddUnique(nChange);
            }
        }
        int nChanges = lstChanges.num;
        WriteWORD(nChanges, 16);
        for (int i = 0; i < lstChanges.num; i++)
        {
            CLoopingVisualEffect* pEffect = (CLoopingVisualEffect*)(unsigned long)lstChanges[i];
            unsigned short nEffect = pEffect->m_nVisualEffectId;
            WriteBYTE((unsigned char)((unsigned long*)&lstChanges[i])[1], 8);
            WriteWORD(nEffect, 16);
            if (pEffect->GetIsBeam())
            {
                WriteOBJECTIDServer(pEffect->m_oidCreator);
                WriteBYTE(pEffect->m_nBeamFlag, 8);
            }
        }
    }
    if (nUpdateMask & OBJECT_UPDATE_TRAP_STATE)
    {
        BOOL bTrap = FALSE;
        BOOL bHostile = FALSE;
        BOOL bLocked = FALSE;
        BOOL bPlot = FALSE;
        if (pObject->AsSWSTrigger() != NULL)
        {
            if (pObject->AsSWSTrigger()->m_bTrap)
            {
                if (pObject->GetReputation(pPlayer->GetGameObject()->GetId(), 0) < CSWSObject::MIN_FRIENDLY_REPUTATION)
                    if (pObject->AsSWSTrigger()->GetFactionId() !=
                        pPlayer->GetGameObject()->AsSWSCreature()->GetFactionId())
                        bHostile = TRUE;
                WriteBOOL(bHostile);
            }
        }
        else if (pObject->AsSWSDoor() != NULL)
        {
            if (pObject->GetReputation(pPlayer->GetGameObject()->GetId(), 0) < CSWSObject::MIN_FRIENDLY_REPUTATION)
                if (pObject->AsSWSDoor()->GetFactionId() !=
                    pPlayer->GetGameObject()->AsSWSCreature()->GetFactionId())
                    bHostile = TRUE;
            if ((unsigned char)pObject->AsSWSDoor()->m_bTrapFlagged ||
                pObject->GetReputation(pPlayer->GetGameObject()->GetId(), 0) >= CSWSObject::MIN_FRIENDLY_REPUTATION ||
                pObject->AsSWSDoor()->GetFactionId() == pPlayer->GetGameObject()->AsSWSCreature()->GetFactionId() ||
                pObject->AsSWSDoor()->m_poidCreatures.Contains(pPlayer->GetGameObject()->AsSWSCreature()->m_nId))
            {
                if (pObject->AsSWSDoor()->m_bTrapFlag)
                    bTrap = TRUE;
            }
            if (pObject->AsSWSDoor()->m_bLocked == TRUE)
                bLocked = TRUE;
            if (pObject->AsSWSDoor()->m_bPlotObject == TRUE)
                bPlot = TRUE;
            WriteBOOL(bHostile);
            WriteBOOL(bTrap);
            WriteBOOL(bLocked);
            WriteBOOL(bPlot);
        }
        else if (pObject->AsSWSPlaceable() != NULL)
        {
            if (pObject->GetReputation(pPlayer->GetGameObject()->GetId(), 0) < CSWSObject::MIN_FRIENDLY_REPUTATION)
                if (pObject->AsSWSPlaceable()->GetFactionId() !=
                    pPlayer->GetGameObject()->AsSWSCreature()->GetFactionId())
                    bHostile = TRUE;
            if ((unsigned char)pObject->AsSWSPlaceable()->m_bTrapFlagged ||
                pObject->GetReputation(pPlayer->GetGameObject()->GetId(), 0) >= CSWSObject::MIN_FRIENDLY_REPUTATION ||
                pObject->AsSWSPlaceable()->GetFactionId() == pPlayer->GetGameObject()->AsSWSCreature()->GetFactionId() ||
                pObject->AsSWSPlaceable()->m_poidCreatures.Contains(pPlayer->GetGameObject()->AsSWSCreature()->m_nId))
            {
                if (pObject->AsSWSPlaceable()->m_nTrapFlag)
                    bTrap = TRUE;
            }
            if (pObject->AsSWSPlaceable()->m_bLocked == TRUE)
                bLocked = TRUE;
            if (pObject->AsSWSPlaceable()->m_bPlotObject == TRUE)
                bPlot = TRUE;
            WriteBOOL(bHostile);
            WriteBOOL(bTrap);
            WriteBOOL(bLocked);
            WriteBOOL(bPlot);
        }
    }
    if (pObject->m_nObjectType != CGameObject::OBJECT_TYPE_CREATURE)
        return;
    CSWSCreature* pCreature = (CSWSCreature*)pObject;
    if (nUpdateMask & OBJECT_UPDATE_ANIMATION)
    {
        unsigned char nPathType = pCreature->m_pPathfindInformation->m_nMovementRate;
        if (pObject->m_nId == pPlayerObject->m_nId)
        {
            if (nPathType != 0 && pCreature->m_bJumpedRecently == TRUE)
            {
                pCreature->m_bJumpedRecently = FALSE;
                nPathType = 0;
            }
        }
        else
            nPathType = 0;
        WriteBYTE(nPathType, 8);
    }
    if (bAnimation)
    {
        CPathfindInformation* pPath = pCreature->m_pPathfindInformation;
        if (pObject->AnimationStationary(nAnimation) == 1)
            WriteWORD(0, 16);
        else
        {
            unsigned short nPoints = pPath->m_nWayPointCount / 2;
            int nFirst = pPath->m_nCurrentWayPoint / 2;
            if (nPoints >= nFirst)
            {
                nPoints -= nFirst;
                WriteWORD(nPoints, 16);
                if (nPoints > 0)
                {
                    WriteBOOL(pCreature->m_bDriveMode);
                    if (pCreature->m_bDriveMode)
                    {
                    float fPathTime = (float)(pCreature->m_fClientPathTime * 1.0f);
                    WriteFLOAT(fPathTime, 1.0f, 32);
                }
                }
                nPoints += nFirst;
            }
            else
                WriteWORD(0, 16);
            if (nPoints != 0)
            {
                float* pPoints = pPath->m_pWayPoints;
                for (int i = nFirst; i < nPoints; i++)
                {
                    WriteFLOAT(pPoints[2 * i], 1.0f, 32);
                    WriteFLOAT(pPoints[2 * i + 1], 1.0f, 32);
                    WriteFLOAT(0.0f, 1.0f, 32);
                }
            }
        }
    }
    if (nUpdateMask & OBJECT_UPDATE_AI_STATE)
    {
        unsigned short nFlags = pCreature->m_nAIStateFlags;
        unsigned short nActivity = pCreature->m_nActivity;
        unsigned char nState = pCreature->m_nAIState;
        BOOL bCombat = pCreature->m_bCombatState;
        unsigned char nStealth = pCreature->m_nStealthMode;
        int nStealthValue = pCreature->m_nStealthModeValue;
        unsigned char nReputation;
        if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
            pPlayer->GetGameObject()->AsSWSCreature() != NULL)
            nReputation = pPlayer->GetGameObject()->AsSWSCreature()->GetAIStateReputation(pObject->m_nId);
        else
            nReputation = 2;
        WriteWORD(nFlags, 16);
        WriteBYTE(nState, 8);
        WriteWORD(nActivity, 16);
        WriteBYTE(nReputation, 8);
        WriteBYTE(nStealth, 8);
        WriteBOOL(nStealthValue);
        WriteBOOL(bCombat);
        if (nState == 2)
            WriteOBJECTIDServer(pCreature->m_oidAIStateActee);
    }
    if (nUpdateMask & OBJECT_UPDATE_MOVEMENT_RATES)
    {
        WriteFLOAT(pCreature->GetWalkRate(), 1.0f, 32);
        WriteFLOAT(pCreature->GetRunRate(), 1.0f, 32);
    }
    if (nUpdateMask & OBJECT_UPDATE_AREA)
        WriteOBJECTIDServer(pObject->m_oidArea);
    if (nUpdateMask & OBJECT_UPDATE_POSITION)
    {
        WriteINT((unsigned long)pObject->m_vPosition.m_fX, 10);
        WriteINT((unsigned long)pObject->m_vPosition.m_fY, 10);
    }
    if (nUpdateMask & OBJECT_UPDATE_HIT_POINTS)
    {
        WriteSHORT(pObject->GetCurrentHitPoints(1), 16);
        WriteSHORT(pObject->m_nMaxHitPoints, 16);
        WriteSHORT(pObject->m_nTemporaryHitPoints, 16);
        WriteSHORT(pObject->GetMaxHitPoints(1), 16);
    }
    if (nUpdateMask & OBJECT_UPDATE_FORCE_POINTS)
    {
        WriteSHORT(pCreature->m_pStats->m_nCurrentForcePoints, 16);
        WriteSHORT(pCreature->m_pStats->m_nForcePoints, 16);
        WriteSHORT(pCreature->m_pStats->m_nTemporaryForcePoints, 16);
        WriteSHORT(pCreature->GetMaxForcePoints(), 16);
    }
    if (nUpdateMask & OBJECT_UPDATE_NAME)
    {
        WriteCExoLocStringServer(pCreature->m_pStats->m_lsFirstName, 0);
        WriteCExoLocStringServer(pCreature->m_pStats->m_lsLastName, 0);
    }
    if (nUpdateMask & OBJECT_UPDATE_PARTY_STATE)
    {
        WriteBOOL(pCreature->m_nAreaWaitState);
        WriteBOOL((pCreature->m_nAIStateFlags & CSWSCreature::AI_STATE_CAN_USE_MIND) == CSWSCreature::AI_STATE_CAN_USE_MIND);
        WriteBOOL(pCreature->GetFaction()->GetSingletonParty());
        WriteBOOL(pCreature->GetFaction()->GetLeader() == pObject->GetId());
        WriteBOOL(pCreature->m_bInvitedToParty);
        if (pCreature->m_bInvitedToParty)
        {
            WriteOBJECTIDServer(pCreature->m_oidInvitedBy);
#ifdef _XBOX
            unsigned long oidInviter = pCreature->m_oidInvitedBy;
            CSWSCreature* pInviter = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(oidInviter);
#else
            CSWSCreature* pInviter = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(pCreature->m_oidInvitedBy);
#endif
            WriteCExoLocStringServer(pInviter->m_pStats->m_lsFirstName, 0);
            WriteCExoLocStringServer(pInviter->m_pStats->m_lsLastName, 0);
        }
        WriteBOOL(pCreature->m_bDiseased);
        WriteBOOL(pCreature->m_nPoisonState);
    }
    if (nUpdateMask & OBJECT_UPDATE_PERCEPTION)
    {
        CSWSCreature* pPlayerCreature = pPlayer->GetGameObject()->AsSWSCreature();
        if (pPlayerCreature != NULL)
        {
            if (pObject->m_nId == pPlayerCreature->m_nId)
            {
                WriteBOOL(1);
                WriteBOOL(1);
                CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
                if (pModule != NULL)
                    WriteBOOL(pModule->m_pInvisibleCreaturesList.Contains(pObject->GetId()));
                else
                    WriteBOOL(0);
            }
            else
            {
                CSWVisibilityNode* pNode = pCreature->GetVisibleListElement(pPlayerCreature->m_nId);
                if (pNode != NULL)
                {
                    WriteBOOL(pNode->m_bHeard);
                    WriteBOOL(pNode->m_bSeen);
                    WriteBOOL(pNode->m_bInvisible);
                }
                else
                {
                    WriteBOOL(0);
                    WriteBOOL(0);
                    WriteBOOL(0);
                }
            }
        }
    }
    if (nUpdateMask & OBJECT_UPDATE_ASSOCIATE_STATE)
    {
        unsigned char nModes = 0;
        if (pCreature->GetDetectMode() == 1) nModes |= CREATURE_MODE_DETECT;
        if (pCreature->m_nStealthMode == 1) nModes |= CREATURE_MODE_STEALTH;
        unsigned char nCombatMode = pCreature->m_nActiveCombatMode;
        if (nCombatMode == SWSOBJECT_COMBAT_MODE_PARRY) nModes |= CREATURE_MODE_PARRY;
        if (nCombatMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK) nModes |= CREATURE_MODE_POWER_ATTACK;
        if (nCombatMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK) nModes |= CREATURE_MODE_IMPROVED_POWER_ATTACK;
        if (nCombatMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS) nModes |= CREATURE_MODE_FLURRY;
        if (nCombatMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT) nModes |= CREATURE_MODE_RAPID_SHOT;
        if (nCombatMode == SWSOBJECT_COMBAT_MODE_COUNTERSPELL) nModes |= CREATURE_MODE_COUNTERSPELL;
        WriteBYTE(nModes, 8);
    }
    if (nUpdateMask & OBJECT_UPDATE_DAMAGE_LEVEL)
        WriteBYTE(pObject->GetDamageLevel(), 8);
    if (nUpdateMask & OBJECT_UPDATE_CHARACTER_DETAILS)
    {
        WriteWORD(pCreature->m_pStats->m_nRace, 16);
        WriteCExoString(pCreature->m_pStats->m_sSubrace, 32);
        WriteBYTE(pCreature->m_pStats->m_nSubraceIndex, 8);
        WriteBYTE(pCreature->m_pStats->m_nGender, 8);
        WriteSHORT(pCreature->m_pStats->m_nGoodEvilAlignment, 16);
        WriteWORD(pCreature->m_pStats->m_nBaseCNPCAlignment, 16);
        WriteINT(pCreature->m_nCurrentForm, 32);
        WriteCExoString(pCreature->m_sTag, 32);
        WriteBOOL(pObject->m_bDeadSelectable);
        WriteBYTE(pCreature->m_pStats->m_nNumMultiClasses, 8);
        for (int i = 0; i < pCreature->m_pStats->m_nNumMultiClasses; i++)
        {
            WriteBYTE(pCreature->m_pStats->GetClass(i), 8);
            WriteBYTE(pCreature->m_pStats->GetClassLevel(i, 0), 8);
        }
    }
}
// PC 0x0059AD20 GOG 0x0059AD90 Xbox 0x002752F0
void CSWSMessage::UpdateLastUpdateObject(
    CSWSPlayer* pPlayer, CSWSObject* pObject,
    CLastUpdateObject* pLastUpdateObject, unsigned long nUpdateMask)
{
    pLastUpdateObject->m_nObjectType = pObject->m_nObjectType;
    if (nUpdateMask & OBJECT_UPDATE_ANIMATION)
        pLastUpdateObject->m_fAnimationSpeed = pObject->GetAnimationSpeed();
    if (nUpdateMask & OBJECT_UPDATE_ANIMATION)
        pLastUpdateObject->m_nAnimation = pObject->m_nAnimation;
    if (nUpdateMask & OBJECT_UPDATE_LOCATION)
    {
        pLastUpdateObject->m_vPosition = pObject->m_vPosition;
        if (pObject->GetArea() != NULL)
            pLastUpdateObject->m_oidArea = pObject->GetArea()->GetId();
        else
            pLastUpdateObject->m_oidArea = OBJECT_INVALID;
    }
    if (nUpdateMask & OBJECT_UPDATE_ORIENTATION)
    {
        pLastUpdateObject->m_vOrientation = pObject->m_vOrientation;
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
            pLastUpdateObject->m_oidLockOrientationToObject =
                pObject->AsSWSCreature()->GetLockOrientationToObject();
        if (pObject->m_nAnimation == 10009 ||
            pObject->m_nAnimation == CREATURE_ANIMATION_MELEE_SEQUENCE)
            pLastUpdateObject->m_oidAttackTarget =
                pObject->AsSWSCreature()->m_oidAttackTarget;
    }
    if (nUpdateMask & OBJECT_UPDATE_PORTRAIT)
    {
        pLastUpdateObject->m_nPortraitId = pObject->GetPortraitId();
        pLastUpdateObject->m_resRef = pObject->GetPortrait();
    }
    if (nUpdateMask & OBJECT_UPDATE_VISUAL_EFFECTS)
        AssignVisualEffectLists(&pLastUpdateObject->m_lstLoopingVisualEffects,
                                &pObject->m_lstLoopingVisualEffects);
    if (nUpdateMask & OBJECT_UPDATE_TRAP_STATE)
    {
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            CExoArrayList<unsigned long>* pTrapDetectedBy =
                &pObject->AsSWSDoor()->m_poidCreatures;
            AssignCreatureLists(pTrapDetectedBy, &pLastUpdateObject->m_lstTrapDetectedBy);
            CSWSDoor* pDoor = pObject->AsSWSDoor();
            pLastUpdateObject->m_bTrapFlag = pDoor->m_bTrapFlag;
            pLastUpdateObject->m_bTrapFlagged =
                (unsigned char)pObject->AsSWSDoor()->m_bTrapFlagged;
            pLastUpdateObject->m_bLocked = pObject->AsSWSDoor()->m_bLocked;
            pLastUpdateObject->m_bPlotObject = pObject->AsSWSDoor()->GetPlotObject();
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            CExoArrayList<unsigned long>* pTrapDetectedBy =
                &pObject->AsSWSPlaceable()->m_poidCreatures;
            AssignCreatureLists(pTrapDetectedBy, &pLastUpdateObject->m_lstTrapDetectedBy);
            CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
            pLastUpdateObject->m_bTrapFlag = pPlaceable->m_nTrapFlag;
            pLastUpdateObject->m_bTrapFlagged =
                (unsigned char)pObject->AsSWSPlaceable()->m_bTrapFlagged;
            pLastUpdateObject->m_bLocked = pObject->AsSWSPlaceable()->m_bLocked;
            pLastUpdateObject->m_bPlotObject = pObject->AsSWSPlaceable()->GetPlotObject();
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
        {
            if (pObject->AsSWSTrigger()->GetTrapFlag())
            {
                pLastUpdateObject->m_nFaction = pObject->AsSWSTrigger()->GetFactionId();
                pLastUpdateObject->m_bTrapFlagged = pObject->AsSWSTrigger()->m_bTrapFlagged;
            }
        }
    }
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE &&
        (nUpdateMask & OBJECT_UPDATE_LOCATION))
    {
        CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
        pLastUpdateObject->m_bDeleteNoFade = pPlaceable->m_bDeleteNoFade;
        pLastUpdateObject->m_nFadeOutTime = pPlaceable->m_nFadeOutTime;
        pLastUpdateObject->m_bKeepCorpse = pPlaceable->m_bKeepCorpse;
    }
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (nUpdateMask & OBJECT_UPDATE_ANIMATION)
            pLastUpdateObject->m_nPlayerPathNumber =
                pCreature->m_pPathfindInformation->m_nMovementRate;
        if (nUpdateMask & OBJECT_UPDATE_AI_STATE)
        {
            pLastUpdateObject->m_nAIStateFlags = pCreature->m_nAIStateFlags;
            pLastUpdateObject->m_nAIState = pCreature->m_nAIState;
            pLastUpdateObject->m_nActivity = pCreature->m_nActivity;
            pLastUpdateObject->m_oidAITarget = pCreature->m_oidAIStateActee;
            pLastUpdateObject->m_bCombatState = pCreature->m_bCombatState;
            pLastUpdateObject->m_nStealthMode = pCreature->m_nStealthMode;
            if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
                pPlayer->GetGameObject()->AsSWSCreature() != NULL)
                pLastUpdateObject->m_nAIStateReputation =
                    pPlayer->GetGameObject()->AsSWSCreature()->GetAIStateReputation(pCreature->GetId());
            else
                pLastUpdateObject->m_nAIStateReputation = CSWSObject::AI_STATE_REPUTATION_DEFAULT;
        }
        if ((nUpdateMask & OBJECT_UPDATE_ANIMATION) &&
            !pCreature->AnimationStationary(pLastUpdateObject->m_nAnimation))
        {
            CPathfindInformation* pPath = pCreature->m_pPathfindInformation;
            unsigned short nPoints = pPath->m_nWayPointCount / 2;
            if (pPath->m_pWayPoints != NULL && nPoints != 0)
                pLastUpdateObject->m_vWalkTo = Vector(
                    pPath->m_pWayPoints[(nPoints - 1) * 2],
                    pPath->m_pWayPoints[(nPoints - 1) * 2 + 1], 0.0f);
        }
        if (nUpdateMask & OBJECT_UPDATE_MOVEMENT_RATES)
        {
            pLastUpdateObject->m_fWalkRate = pCreature->GetWalkRate();
            pLastUpdateObject->m_fRunRate = pCreature->GetRunRate();
        }
        if (nUpdateMask & OBJECT_UPDATE_DAMAGE_LEVEL)
            pLastUpdateObject->m_nDamageLevel = pCreature->GetDamageLevel();
        if (nUpdateMask & OBJECT_UPDATE_HIT_POINTS)
        {
            pLastUpdateObject->m_nCurrentHitPoints = pCreature->GetCurrentHitPoints(1);
            pLastUpdateObject->m_nBaseMaxHitPoints = pCreature->m_nMaxHitPoints;
            pLastUpdateObject->m_nTemporaryHitPoints = pCreature->m_nTemporaryHitPoints;
            pLastUpdateObject->m_nMaxHitPoints = pCreature->GetMaxHitPoints(1);
        }
        if (nUpdateMask & OBJECT_UPDATE_FORCE_POINTS)
        {
            pLastUpdateObject->m_nCurrentForcePoints = pCreature->m_pStats->m_nCurrentForcePoints;
            pLastUpdateObject->m_nForcePoints = pCreature->m_pStats->m_nForcePoints;
            pLastUpdateObject->m_nTemporaryForcePoints = pCreature->m_pStats->m_nTemporaryForcePoints;
            pLastUpdateObject->m_nMaxForcePoints = pCreature->GetMaxForcePoints();
        }
        if (nUpdateMask & OBJECT_UPDATE_PARTY_STATE)
        {
            pLastUpdateObject->m_nAreaWaitState = pCreature->m_nAreaWaitState;
            pLastUpdateObject->m_bFreeWill =
                (pCreature->m_nAIStateFlags & CSWSCreature::AI_STATE_CAN_USE_MIND) == CSWSCreature::AI_STATE_CAN_USE_MIND;
            pLastUpdateObject->m_bSingletonParty = pCreature->GetFaction()->GetSingletonParty();
            pLastUpdateObject->m_bPartyLeader = pCreature->GetFaction()->GetLeader() == pCreature->GetId();
            pLastUpdateObject->m_bInvitedToParty = pCreature->m_bInvitedToParty;
        }
        if (nUpdateMask & OBJECT_UPDATE_PERCEPTION)
        {
            CSWSCreature* pPlayerCreature = pPlayer->GetGameObject()->AsSWSCreature();
            if (pPlayerCreature != NULL)
            {
                if (pPlayerCreature->GetId() == pCreature->GetId())
                {
                    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
                    if (pModule != NULL)
                        pLastUpdateObject->m_bInvisible = pModule->m_pInvisibleCreaturesList.Contains(pCreature->GetId());
                }
                else
                {
                    CSWVisibilityNode* pNode = pCreature->GetVisibleListElement(pPlayerCreature->GetId());
                    if (pNode != NULL)
                    {
                        pLastUpdateObject->m_bHeard = pNode->m_bHeard;
                        pLastUpdateObject->m_bSeen = pNode->m_bSeen;
                        pLastUpdateObject->m_bInvisible = pNode->m_bInvisible;
                    }
                    else
                    {
                        pLastUpdateObject->m_bHeard = 0;
                        pLastUpdateObject->m_bSeen = 0;
                        pLastUpdateObject->m_bInvisible = 0;
                    }
                }
            }
        }
        if (nUpdateMask & OBJECT_UPDATE_ASSOCIATE_STATE)
            pLastUpdateObject->m_nAssociateState = ComputeLastUpdate_AssociateState(pCreature);
        if (nUpdateMask & OBJECT_UPDATE_CHARACTER_DETAILS)
        {
            pLastUpdateObject->m_nRace = pCreature->m_pStats->m_nRace;
            pLastUpdateObject->m_sTag = pCreature->m_pStats->m_sSubrace;
            pLastUpdateObject->m_nSubraceIndex = pCreature->m_pStats->m_nSubraceIndex;
            pLastUpdateObject->m_nGender = pCreature->m_pStats->m_nGender;
            pLastUpdateObject->m_nGoodEvilAlignment = pCreature->m_pStats->m_nGoodEvilAlignment;
            pLastUpdateObject->m_nBaseCNPCAlignment = pCreature->m_pStats->m_nBaseCNPCAlignment;
            pLastUpdateObject->m_nForm = pCreature->m_nCurrentForm;
            pLastUpdateObject->m_sCreatureTag = pCreature->m_sTag;
            pLastUpdateObject->m_bDeadSelectable = pCreature->m_bDeadSelectable;
            for (int i = 0; i < pCreature->m_pStats->GetNumClasses(); i++)
            {
                pLastUpdateObject->m_nClass[i] = pCreature->m_pStats->GetClass(i);
                pLastUpdateObject->m_nClassLevel[i] = pCreature->m_pStats->GetClassLevel(i, 0);
            }
        }
        if (nUpdateMask & OBJECT_UPDATE_CORPSE)
        {
            pLastUpdateObject->m_bDeleteNoFade = pCreature->m_bDeleteNoFade;
            pLastUpdateObject->m_nFadeOutTime = pCreature->m_nFadeOutTime;
            pLastUpdateObject->m_bKeepCorpse = pCreature->m_bKeepCorpse;
        }
    }
}
#include "nwsmoduleinl.h"
// PC 0x0059B440 GOG 0x0059B4B0 Xbox 0x00275AA0
BOOL CSWSMessage::SendServerToPlayerCharList(CSWSPlayer* pPlayer)
{
    CExoString sCharacter;
    CExoArrayList<CExoString> lstFiles;
    unsigned long nMessageSize = 2;
    CExoString sPlayerName;
    CExoString sDirectory;
    CExoArrayList<NWPlayerCharacterList_st*> lstCharacters;
    CResStruct cCharacterStruct;
    CResStruct cClassStruct;
    CResList cClassList;
    NWPlayerCharacterListClass_st cClass;
    BOOL bSuccess;
    unsigned char* pMessage;
    int i;
    unsigned long nClassCount;
    unsigned long j;

    CreateWriteMessage(nMessageSize, RECIPIENT_UNSPECIFIED, 1);
    g_pAppManager->GetServerExoApp()->GetNetLayer()->GetPlayerInfo(
        pPlayer->GetPlayerId());
    sPlayerName = pPlayer->GetPlayerName();
    g_pExoBase->GetDirectoryList(&lstFiles, "SERVERVAULT:", RESTYPE_INVALID, 1, 0);
    if (lstFiles.Contains(sPlayerName))
    {
        lstFiles.SetSize(0);
        sDirectory.Format("SERVERVAULT:%s", sPlayerName.CStr());
        g_pExoBase->GetDirectoryList(&lstFiles, sDirectory, RESTYPE_BIC, 0, 0);
        if (lstFiles.num != 0)
        {
            g_pExoResMan->AddResourceDirectory(sDirectory);
            for (i = 0; i < lstFiles.num; i++)
            {
                sCharacter = lstFiles[i];
                sCharacter = sCharacter.SubString(0, sCharacter.GetLength() - 4);
                CResGFF* pGFF = new CResGFF(RESTYPE_BIC, "BIC ", sCharacter);
                if (pGFF->m_bLoaded)
                {
                    pGFF->GetTopLevelStruct(&cCharacterStruct);
                    NWPlayerCharacterList_st* pCharacter = new NWPlayerCharacterList_st;
                    pCharacter->m_lsFirstName = pGFF->ReadFieldCExoLocString(
                        &cCharacterStruct, "FirstName", bSuccess, CExoLocString());
                    pCharacter->m_lsLastName = pGFF->ReadFieldCExoLocString(
                        &cCharacterStruct, "LastName", bSuccess, CExoLocString());
                    pCharacter->m_cCharacter = sCharacter;
                    pCharacter->m_bCharacterExists = NWPlayerCharacterList_st::CHARACTER_LIST_PLAYER_VAULT;
                    pCharacter->m_nPortraitId = pGFF->ReadFieldWORD(
                        &cCharacterStruct, "PortraitId", bSuccess, PORTRAIT_ID_CUSTOM);
                    pCharacter->m_cPortrait = pGFF->ReadFieldCResRef(
                        &cCharacterStruct, "Portrait", bSuccess, "");
                    if (pGFF->GetList(&cClassList, &cCharacterStruct, "ClassList"))
                    {
                        nClassCount = pGFF->GetListCount(&cClassList);
                        for (j = 0; j < nClassCount; j++)
                        {
                            if (pGFF->GetListElement(&cClassStruct, &cClassList, j))
                            {
                                cClass.m_nClass = pGFF->ReadFieldINT(
                                    &cClassStruct, "Class", bSuccess, -1);
                                cClass.m_nClassLevel = pGFF->ReadFieldSHORT(
                                    &cClassStruct, "ClassLevel", bSuccess, 0);
                                pCharacter->m_ClassList.Add(cClass);
                            }
                        }
                    }
                    if (!lstCharacters.DerefContains(pCharacter))
                        lstCharacters.AddUnique(pCharacter);
                    else
                        delete pCharacter;
                }
                delete pGFF;
            }
            g_pExoResMan->RemoveResourceDirectory(sDirectory);
        }
    }
    g_pExoBase->GetDirectoryList(&lstFiles, "SERVERVAULT:", RESTYPE_BIC, 0, 0);
    if (lstFiles.num != 0)
    {
        for (i = 0; i < lstFiles.num; i++)
        {
            sCharacter = lstFiles[i];
            sCharacter = sCharacter.SubString(0, sCharacter.GetLength() - 4);
            CResGFF* pGFF = new CResGFF(RESTYPE_BIC, "BIC ", sCharacter);
            if (pGFF->m_bLoaded)
            {
                pGFF->GetTopLevelStruct(&cCharacterStruct);
                NWPlayerCharacterList_st* pCharacter = new NWPlayerCharacterList_st;
                pCharacter->m_lsFirstName = pGFF->ReadFieldCExoLocString(
                    &cCharacterStruct, "FirstName", bSuccess, CExoLocString());
                pCharacter->m_lsLastName = pGFF->ReadFieldCExoLocString(
                    &cCharacterStruct, "LastName", bSuccess, CExoLocString());
                pCharacter->m_cCharacter = sCharacter;
                pCharacter->m_bCharacterExists = NWPlayerCharacterList_st::CHARACTER_LIST_SERVER_VAULT;
                pCharacter->m_nPortraitId = pGFF->ReadFieldWORD(
                    &cCharacterStruct, "PortraitId", bSuccess, PORTRAIT_ID_CUSTOM);
                pCharacter->m_cPortrait = pGFF->ReadFieldCResRef(
                    &cCharacterStruct, "Portrait", bSuccess, "");
                if (pGFF->GetList(&cClassList, &cCharacterStruct, "ClassList"))
                {
                    nClassCount = pGFF->GetListCount(&cClassList);
                    for (j = 0; j < nClassCount; j++)
                    {
                        if (pGFF->GetListElement(&cClassStruct, &cClassList, j))
                        {
                            cClass.m_nClass = pGFF->ReadFieldINT(
                                &cClassStruct, "Class", bSuccess, -1);
                            cClass.m_nClassLevel = pGFF->ReadFieldSHORT(
                                &cClassStruct, "ClassLevel", bSuccess, 0);
                            pCharacter->m_ClassList.Add(cClass);
                        }
                    }
                }
                if (!lstCharacters.DerefContains(pCharacter))
                    lstCharacters.AddUnique(pCharacter);
                else
                    delete pCharacter;
            }
            delete pGFF;
        }
    }
    if (g_pAppManager->GetServerExoApp()->GetModule()->m_bIsSaveGame)
        g_pAppManager->GetServerExoApp()->GetModule()->PackPlayerCharacterListIntoMessage(
            pPlayer, lstCharacters);
    WriteWORD(lstCharacters.num, 16);
    for (i = 0; i < lstCharacters.num; i++)
    {
        NWPlayerCharacterList_st* pCharacter = lstCharacters[i];
        WriteCExoLocStringServer(pCharacter->m_lsFirstName, 0);
        WriteCExoLocStringServer(pCharacter->m_lsLastName, 0);
        WriteCResRef(pCharacter->m_cCharacter, 16);
        WriteBYTE(pCharacter->m_bCharacterExists, 8);
        WriteWORD(pCharacter->m_nPortraitId, 16);
        WriteCResRef(pCharacter->m_cPortrait, 16);
        nClassCount = pCharacter->m_ClassList.num;
        WriteBYTE(nClassCount, 8);
        for (j = 0; j < nClassCount; j++)
        {
            WriteINT(pCharacter->m_ClassList[j].m_nClass, 32);
            WriteBYTE(pCharacter->m_ClassList[j].m_nClassLevel, 8);
        }
        delete pCharacter;
    }
    if (!GetWriteMessage(&pMessage, &nMessageSize))
        return FALSE;
    return SendServerToPlayerMessage(pPlayer->GetPlayerId(), MESSAGE_CHARACTER_LIST, CHAR_LIST_REPLY, pMessage, nMessageSize);
}
// PC 0x0059CC00 GOG 0x0059CC70 Xbox 0x00277860
BOOL CSWSMessage::SendServerToPlayerJournalFullUpdate(CSWSPlayer* pPlayer)
{
    int bFullUpdate = FALSE;
    CExoArrayList<CSWSPlayerJournalQuestUpdates>* pUpdates = NULL;
    if (pPlayer->GetGameObject() == NULL)
        return SendServerToPlayerJournalFullUpdateNotNeeded(pPlayer, 1);
    CSWSCreature* pCreature = pPlayer->GetGameObject()->AsSWSCreature();
    if (pCreature == NULL)
        return SendServerToPlayerJournalFullUpdateNotNeeded(pPlayer, 1);
    CSWSJournal* pJournal = pCreature->GetJournal();
    if (pJournal == NULL)
        return SendServerToPlayerJournalFullUpdateNotNeeded(pPlayer, 1);

    int nUpdates;
    int nEntries;
    if (pPlayer->m_pJournalGUI->m_bUpdateRequired != FALSE)
    {
        nUpdates = pJournal->m_lstEntries.num;
        bFullUpdate = TRUE;
    }
    else
    {
        if (pPlayer->m_pJournalGUI->m_lstQuestUpdates.num <= 0)
            return SendServerToPlayerJournalFullUpdateNotNeeded(pPlayer, 0);
        pUpdates = &pPlayer->m_pJournalGUI->m_lstQuestUpdates;
        if (pUpdates == NULL)
            return SendServerToPlayerJournalFullUpdateNotNeeded(pPlayer, 0);
        nUpdates = pUpdates->num;
        nEntries = pJournal->m_lstEntries.num;
    }

    unsigned long nMessageSize = 30 * nUpdates + 12;
    unsigned char* pMessage;
    CreateWriteMessage(nMessageSize, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(1);
    WriteBOOL(bFullUpdate);
    WriteINT(nUpdates, 32);
    if (bFullUpdate)
    {
        for (int nEntry = 0; nEntry < nUpdates; nEntry++)
        {
            unsigned short nFlags = CSWSPlayerJournalQuestUpdates::QUEST_NEW;
            if (!pJournal->m_lstEntries[nEntry].m_bNew)
                nFlags |= CSWSPlayerJournalQuestUpdates::QUEST_QUIET;
            WriteWORD(nFlags, 16);
            WriteCExoString(pJournal->m_lstEntries[nEntry].m_sPlotID, 32);
            WriteCExoLocStringServer(pJournal->m_lstEntries[nEntry].m_lsName, 0);
            WriteCExoLocStringServer(pJournal->m_lstEntries[nEntry].m_lsText, 0);
            WriteDWORD(pJournal->m_lstEntries[nEntry].m_nDate, 32);
            WriteDWORD(pJournal->m_lstEntries[nEntry].m_nTime, 32);
            WriteINT(pJournal->m_lstEntries[nEntry].m_nState, 32);
            WriteDWORD(pJournal->m_lstEntries[nEntry].m_nPriority, 32);
            WriteWORD(pJournal->m_lstEntries[nEntry].m_nPicture, 16);
            WriteBOOL(pJournal->m_lstEntries[nEntry].m_bCompleted);
            WriteINT(pJournal->m_lstEntries[nEntry].m_nPlotIndex, 32);
            WriteINT(pJournal->m_lstEntries[nEntry].m_nPlanetID, 32);
            WriteINT(pJournal->m_lstEntries[nEntry].m_nXP, 32);
            pJournal->m_lstEntries[nEntry].m_bNew = 0;
        }
    }
    else
    {
        for (int nUpdate = 0; nUpdate < nUpdates; nUpdate++)
        {
            unsigned short nFlags = (*pUpdates)[nUpdate].m_nQuest;
            if (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_REMOVED)
            {
                WriteWORD(nFlags, 16);
                WriteCExoString((*pUpdates)[nUpdate].m_sTag, 32);
            }
            else
            {
                for (int nEntry = 0; nEntry < nEntries; nEntry++)
                {
                    if (pJournal->m_lstEntries[nEntry].m_sPlotID == (*pUpdates)[nUpdate].m_sTag)
                    {
                        WriteWORD(nFlags, 16);
                        WriteCExoString(pJournal->m_lstEntries[nEntry].m_sPlotID, 32);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_NAME | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteCExoLocStringServer(pJournal->m_lstEntries[nEntry].m_lsName, 0);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_TEXT | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteCExoLocStringServer(pJournal->m_lstEntries[nEntry].m_lsText, 0);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_DATE | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteDWORD(pJournal->m_lstEntries[nEntry].m_nDate, 32);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_TIME | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteDWORD(pJournal->m_lstEntries[nEntry].m_nTime, 32);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_STATE | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteINT(pJournal->m_lstEntries[nEntry].m_nState, 32);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_PRIORITY | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteDWORD(pJournal->m_lstEntries[nEntry].m_nPriority, 32);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_PICTURE | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteWORD(pJournal->m_lstEntries[nEntry].m_nPicture, 16);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_COMPLETED | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteBOOL(pJournal->m_lstEntries[nEntry].m_bCompleted);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_PLOTINDEX | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteINT(pJournal->m_lstEntries[nEntry].m_nPlotIndex, 32);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_PLANETID | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteINT(pJournal->m_lstEntries[nEntry].m_nPlanetID, 32);
                        if (nFlags & (CSWSPlayerJournalQuestUpdates::QUEST_XP | CSWSPlayerJournalQuestUpdates::QUEST_NEW))
                            WriteINT(pJournal->m_lstEntries[nEntry].m_nXP, 32);
                        break;
                    }
                }
            }
        }
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
        return FALSE;
    if (pUpdates != NULL)
        pUpdates->SetSize(0);
    pPlayer->m_pJournalGUI->m_bUpdateRequired = FALSE;
    unsigned long nPlayerId = pPlayer->m_nPlayerId;
    return SendServerToPlayerMessage(nPlayerId, MESSAGE_JOURNAL, MESSAGE_JOURNAL_FULL_UPDATE, pMessage, nMessageSize);
}
// PC 0x0059D040 GOG 0x0059D0B0 Xbox 0x00277CD0
void CSWSMessage::TestObjectUpdateDifferences(CSWSPlayer* pPlayer,
    CSWSObject* pObject, CLastUpdateObject** ppLastUpdateObject,
    unsigned long* pnUpdateMask, unsigned long* pnAppearanceMask)
{
    CSWSObject* pPlayerObject = pPlayer->GetGameObject();
    CExoLinkedListNode* pPosition =
        pPlayer->m_pActiveObjectsLastUpdate->GetHeadPos();
    while (pPosition != NULL)
    {
        *ppLastUpdateObject =
            pPlayer->m_pActiveObjectsLastUpdate->GetAtPos(pPosition);
        if ((*ppLastUpdateObject)->m_oidObject == pObject->m_nId)
        {
            (*ppLastUpdateObject)->m_bUpdated = TRUE;
            *pnUpdateMask = ComputeUpdateRequired(pPlayer, pObject,
                *ppLastUpdateObject, pObject->GetId() == pPlayerObject->GetId());
            *pnAppearanceMask = ComputeAppearanceUpdateRequired(pObject,
                *ppLastUpdateObject);
            return;
        }
        pPlayer->m_pActiveObjectsLastUpdate->GetNext(pPosition);
    }
    *ppLastUpdateObject = CreateNewLastUpdateObject(pPlayer, pObject,
        pnUpdateMask, pnAppearanceMask);
}
// PC 0x0059D100 GOG 0x0059D170 Xbox 0x00277D90
void CSWSMessage::ComputeGameObjectUpdateForObject(CSWSPlayer* pPlayer,
    CSWSObject* pPlayerObject, CGameObjectArray* pObjectArray,
    unsigned long oidObject)
{
    CGameObject* pGameObject;

    if (pObjectArray->GetGameObject(oidObject, &pGameObject) ==
            CGameObjectArray::SUCCESS && pGameObject != NULL)
    {
        CSWSObject* pObject = pGameObject->AsSWSObject();
        BOOL bVisible = TestObjectVisible(pObject, pPlayerObject);
        if (pObject->m_bForceAlwaysUpdate != FALSE)
        {
            bVisible = TRUE;
        }
        pObject->m_nClientState = bVisible;
        if (bVisible == TRUE)
        {
            CLastUpdateObject* pLastUpdateObject = NULL;
            unsigned long nUpdateMask;
            unsigned long nAppearanceMask;

            TestObjectUpdateDifferences(pPlayer, pObject, &pLastUpdateObject,
                &nUpdateMask, &nAppearanceMask);
            if (nAppearanceMask != 0 || nUpdateMask != 0)
            {
                WriteGameObjUpdate_UpdateObject(pPlayer, pObject,
                    pLastUpdateObject, nUpdateMask, nAppearanceMask);
            }
            StoreValuesInLastUpdateObject(pPlayer, pLastUpdateObject, pObject,
                nUpdateMask, nAppearanceMask);
        }
        else
        {
            DeleteLastUpdateObjectsForObject(pPlayer, pObject->GetId());
        }
    }
}
// PC 0x0059D1E0 GOG 0x0059D250 Xbox 0x00277E70
BOOL CSWSMessage::ComputeGameObjectUpdateForCategory(unsigned long nCategory,
    unsigned long nMessageSizeLimit, CSWSPlayer* pPlayer,
    CSWSObject* pPlayerObject, CGameObjectArray* pObjectArray,
    CSWSPlayerLUOSortedObjectList* pObjects, int nObjectCount)
{
    CGameObject* pGameObject = NULL;

    CSWSArea* pArea = NULL;
    if (pPlayerObject != NULL)
        pArea = pPlayerObject->GetArea();

    if (pArea == NULL)
    {
        CSWSCreature* pCreature = pPlayerObject->AsSWSCreature();
        if (pCreature != NULL)
        {
            CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
            if (pModule != NULL)
                pArea = pModule->GetArea();
        }
    }
    if (pArea != NULL)
    {
        for (int nObject = 0; nObject < nObjectCount; ++nObject)
        {
            if (pObjects[nObject].m_nCategory == nCategory)
            {
                unsigned long oidObject = pObjects[nObject].m_oidObject;
                if (pObjectArray->GetGameObject(oidObject, &pGameObject) ==
                    CGameObjectArray::SUCCESS)
                {
                    ComputeGameObjectUpdateForObject(pPlayer, pPlayerObject,
                        pObjectArray, oidObject);
                    if (PeekAtWriteMessageSize() >= nMessageSizeLimit)
                        return TRUE;
                }
            }
        }
    }
    return FALSE;
}
// PC 0x0059D2B0 GOG 0x0059D320 Xbox 0x00277F40
BOOL CSWSMessage::SendServerToPlayerGameObjUpdate(CSWSPlayer* pPlayer,
    unsigned long oidObject)
{
    CSWSObject* pPlayerObject;
    int nStage;
    CGameObjectArray* pObjectArray;
    BOOL bMessageFull;
    CSWSArea* pArea;
    int nObjectCount;
    CSWSPlayerLUOSortedObjectList* pObjects;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    pPlayerObject = pPlayer->GetGameObject();
    pArea = NULL;
    if (pPlayerObject != NULL)
    {
        pArea = pPlayerObject->GetArea();
    }
    pObjectArray = g_pAppManager->GetServerExoApp()->GetObjectArray();
    if (pObjectArray == NULL)
    {
        return FALSE;
    }
    nStage = GAME_OBJECT_STAGE_DELETE_OTHER_AREAS;
    CreateWriteMessage(GAME_OBJECT_UPDATE_BUFFER_SIZE, pPlayer->GetPlayerId(), 1);
    bMessageFull = FALSE;
    DeleteLastUpdateObjectsInOtherAreas(pPlayer);
    g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    if (PeekAtWriteMessageSize() < GAME_OBJECT_UPDATE_SIZE_LIMIT)
    {
        nStage = GAME_OBJECT_STAGE_PLAYER;
        if (pArea != NULL && pPlayerObject != NULL)
        {
            ComputeGameObjectUpdateForObject(pPlayer, pPlayerObject, pObjectArray,
                pPlayerObject->GetId());
        }
        if (PeekAtWriteMessageSize() < GAME_OBJECT_UPDATE_SIZE_LIMIT)
        {
            nStage = GAME_OBJECT_STAGE_MAJOR_GUI;
            if (pArea != NULL && pPlayerObject != NULL)
            {
                WriteGameObjUpdate_MajorGUIPanels(pPlayer);
            }
            if (PeekAtWriteMessageSize() >= GAME_OBJECT_UPDATE_SIZE_LIMIT)
            {
                bMessageFull = TRUE;
            }
        }
        else
        {
            bMessageFull = TRUE;
        }
    }
    else
    {
        bMessageFull = TRUE;
    }
    pObjects = SortObjectsForGameObjectUpdate(pPlayer, pPlayerObject,
        pObjectArray, &nObjectCount);
    if (bMessageFull == FALSE)
    {
        nStage = GAME_OBJECT_STAGE_COMBAT;
        if (ComputeGameObjectUpdateForCategory(GAME_OBJECT_CATEGORY_CREATURE_COMBAT,
                GAME_OBJECT_UPDATE_SIZE_LIMIT, pPlayer, pPlayerObject,
                pObjectArray, pObjects, nObjectCount) == 0)
        {
            nStage = GAME_OBJECT_STAGE_MINOR_GUI;
            WriteGameObjUpdate_MinorGUIPanels(pPlayer);
            if (PeekAtWriteMessageSize() < GAME_OBJECT_UPDATE_SIZE_LIMIT)
            {
                nStage = GAME_OBJECT_STAGE_RESERVED_CATEGORY;
                if (ComputeGameObjectUpdateForCategory(GAME_OBJECT_CATEGORY_RESERVED_3,
                        GAME_OBJECT_UPDATE_SIZE_LIMIT, pPlayer, pPlayerObject,
                        pObjectArray, pObjects, nObjectCount) == 0)
                {
                    nStage = GAME_OBJECT_STAGE_CREATURES;
                    if (ComputeGameObjectUpdateForCategory(GAME_OBJECT_CATEGORY_CREATURE,
                            GAME_OBJECT_UPDATE_SIZE_LIMIT, pPlayer, pPlayerObject,
                            pObjectArray, pObjects, nObjectCount) == 0)
                    {
                        nStage = GAME_OBJECT_STAGE_PARTY_AI;
                        WriteGameObjUpdate_PartyAIState(pPlayer);
                        if (PeekAtWriteMessageSize() < GAME_OBJECT_UPDATE_SIZE_LIMIT)
                        {
                            nStage = GAME_OBJECT_STAGE_TRIGGERS;
                            if (ComputeGameObjectUpdateForCategory(GAME_OBJECT_CATEGORY_TRIGGER,
                                    GAME_OBJECT_UPDATE_SIZE_LIMIT, pPlayer, pPlayerObject,
                                    pObjectArray, pObjects, nObjectCount) == 0)
                            {
                                nStage = GAME_OBJECT_STAGE_DOORS;
                                if (ComputeGameObjectUpdateForCategory(GAME_OBJECT_CATEGORY_DOOR,
                                        GAME_OBJECT_UPDATE_SIZE_LIMIT, pPlayer, pPlayerObject,
                                        pObjectArray, pObjects, nObjectCount) == 0)
                                {
                                    nStage = GAME_OBJECT_STAGE_ITEMS;
                                    if (ComputeGameObjectUpdateForCategory(GAME_OBJECT_CATEGORY_ITEM,
                                            GAME_OBJECT_UPDATE_SIZE_LIMIT, pPlayer, pPlayerObject,
                                            pObjectArray, pObjects, nObjectCount) == 0)
                                    {
                                        nStage = GAME_OBJECT_STAGE_PLACEABLES;
                                        if (ComputeGameObjectUpdateForCategory(GAME_OBJECT_CATEGORY_PLACEABLE,
                                                GAME_OBJECT_UPDATE_SIZE_LIMIT, pPlayer, pPlayerObject,
                                                pObjectArray, pObjects, nObjectCount) == 0)
                                        {
                                            nStage = GAME_OBJECT_STAGE_AREA_EFFECTS;
                                            if (ComputeGameObjectUpdateForCategory(GAME_OBJECT_CATEGORY_AREA_OF_EFFECT,
                                                    GAME_OBJECT_UPDATE_SIZE_LIMIT, pPlayer, pPlayerObject,
                                                    pObjectArray, pObjects, nObjectCount) == 0)
                                            {
                                                nStage = GAME_OBJECT_STAGE_COMPLETE;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    WriteGameObjUpdate_WorkRemaining(pPlayerObject, pArea, nStage,
        GAME_OBJECT_STAGE_COMPLETE);
    if (pObjects != NULL)
    {
        delete[] pObjects;
    }
    if (GetWriteMessage(&pMessage, &nMessageSize) != 0)
    {
        if (nMessageSize != 0)
        {
            return SendServerToPlayerMessage(pPlayer->GetPlayerId(),
                MESSAGE_GAME_OBJECT_UPDATE, GAME_OBJECT_UPDATE_RECORDS,
                pMessage, nMessageSize);
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x0059D5D0 GOG 0x0059D640 Xbox 0x00278260
BOOL CSWSMessage::SendServerToPlayerGameObjUpdate(CSWSPlayer* pPlayer)
{
    return SendServerToPlayerGameObjUpdate(pPlayer, OBJECT_INVALID);
}

#ifdef _XBOX

BOOL CSWSMessage::SendServerToPlayerModule_Info(unsigned long nPlayerId)  // Xbox 0x00267DF0
{
    CSWSModule* pModule;
    unsigned long nMessageSize;
    unsigned char* pMessage;

    pModule = g_pAppManager->m_pServerExoApp->GetModule();
    if ((g_pAppManager->m_pServerExoApp->GetServerMode() == 1 ||
         g_pAppManager->m_pServerExoApp->GetServerMode() == 2) &&
        pModule != NULL)
    {
        CreateWriteMessage(128, RECIPIENT_UNSPECIFIED, 1);
        pModule->PackModuleIntoMessage(nPlayerId);
        if (GetWriteMessage(&pMessage, &nMessageSize) == 0)
        {
            return FALSE;
        }
        return SendServerToPlayerMessage(nPlayerId, MESSAGE_MODULE, MODULE_LOAD, pMessage,
                                         nMessageSize);
    }
    return FALSE;
}
#endif
