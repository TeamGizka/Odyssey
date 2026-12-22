#include "exobase.h"

#include "appmanager.h"
#include "exoresman.h"
#include "netlayer.h"
#include "resgff.h"
#include "serverexoapp.h"
#include "nwupdatestats.h"
#include "nwsplayerluo.h"
#include "nwsplayer.h"
#include "nwsarea.h"
#include "nwsitem.h"
#include "partytables.h"
#include "nwmessage.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "nwscreaturestats.h"

#define LOCAL_CHARACTER_RESREF "TEMP_CHAR"
// PC 0x0059FBE0 GOG 0x0059FC50 Xbox 0x001E2CA0
CSWSPlayer::~CSWSPlayer()
{
    delete m_pPartyObjectsLastUpdate;
    m_pPartyObjectsLastUpdate = NULL;

    if (m_pActiveObjectsLastUpdate != NULL)
    {
        while (!m_pActiveObjectsLastUpdate->IsEmpty())
        {
            CLastUpdateObject* pLastUpdateObject =
                m_pActiveObjectsLastUpdate->RemoveHead();
            delete pLastUpdateObject;
        }
        delete m_pActiveObjectsLastUpdate;
        m_pActiveObjectsLastUpdate = NULL;
    }

    delete m_pCharSheetGUI;
    m_pCharSheetGUI = NULL;
    delete m_pJournalGUI;
    m_pJournalGUI = NULL;
    delete m_pInventoryGUI;
    m_pInventoryGUI = NULL;
    delete m_pContainerGUI;
    m_pContainerGUI = NULL;
    delete m_pPlayerLUO;
    m_pPlayerLUO = NULL;
}
// PC 0x0059D660 GOG 0x0059D6D0 Xbox 0x001E0B70
void CSWSPlayerCharSheetGUI::SetCreatureDisplayed(OBJECT_ID oidCreature)
{
    if (m_oidCreatureDisplayed != oidCreature)
    {
        if (m_pLastStatsUpdate != NULL)
        {
            delete m_pLastStatsUpdate;
            m_pLastStatsUpdate = new CSWCreatureStatsUpdate;
        }
    }
    m_oidCreatureDisplayed = oidCreature;
}
// PC 0x0059D6E0 GOG 0x0059D750
CSWSPlayerInventoryGUI::CSWSPlayerInventoryGUI()
{
    m_bOpen = FALSE;
    m_pLastUpdateObject = new CSWSPlayerLUOInventory;
}
// PC 0x0059D750 GOG 0x0059D7C0 Xbox 0x001E0BD0
void CSWSPlayerInventoryGUI::SetOpen(BOOL bOpen)
{
    if (!bOpen)
    {
        if (m_bOpen)
        {
            m_pLastUpdateObject->ClearSlots();
            m_pLastUpdateObject->ClearRepository();
        }
    }
    m_bOpen = bOpen;
}

// Dead code: not in the PC executable
void CSWSPlayerContainerGUI::SetOpen(CSWSPlayer* pPlayer, OBJECT_ID oidContainer,
                                     BOOL bOpen)
{
    if (m_oidContainer != oidContainer)
    {
        pPlayer->m_pInventoryGUI->m_pLastUpdateObject->ClearContainer();
    }
    m_oidContainer = oidContainer;
    m_bOpen = bOpen;
}
// PC 0x0059D780 GOG 0x0059D7F0 Xbox 0x001E0C00
BOOL CSWSPlayer::GetIsAllowedToSave()
{
    return m_bIsAllowedToSave != FALSE;
}
// PC 0x0059D790 GOG 0x0059D800 Xbox 0x001E0C10
void CSWSPlayer::SetAreaTransitionBMP(int nState, const CExoString& sBMP)
{
    if (nState == 1)
    {
        m_sAreaTransitionBMP = sBMP;
    }
    m_nAreaTransitionState = nState;
}
// PC 0x0059D7C0 GOG 0x0059D830 Xbox 0x001E0C40
BOOL CSWSPlayer::GetCharacterInfoFromIFO(unsigned char& nClassCount,
                                         int* pnClasses,
                                         unsigned char* pnClassLevels,
                                         unsigned long& nExperience)
{
    CResRef cModule("Module");
    CResGFF* pRes = (CResGFF*)g_pExoResMan->GetResObject(cModule, RESTYPE_IFO);
    CResStruct stTopLevel;
    CResStruct stPlayer;
    CResList lstPlayers;
    CResList lstClasses;
    CResStruct stClass;
    BOOL bSuccess;

    if (pRes == NULL)
    {
        return FALSE;
    }
    ((CRes*)pRes)->Demand();
    pRes->GetTopLevelStruct(&stTopLevel);
    if (!pRes->GetList(&lstPlayers, &stTopLevel, "Mod_PlayerList"))
    {
        g_pExoResMan->ReleaseResObject(pRes);
        return FALSE;
    }
    unsigned long nPlayerIndex = m_nModulePlayerIndex;
    if (!pRes->GetListElement(&stPlayer, &lstPlayers, nPlayerIndex))
    {
        g_pExoResMan->ReleaseResObject(pRes);
        return FALSE;
    }
    nExperience = pRes->ReadFieldDWORD(&stPlayer, "Experience", bSuccess, 0);
    if (pRes->GetList(&lstClasses, &stPlayer, "ClassList") == TRUE)
    {
        nClassCount = (unsigned char)pRes->GetListCount(&lstClasses);
        for (unsigned long i = 0; i < nClassCount; i++)
        {
            pRes->GetListElement(&stClass, &lstClasses, i);
            pnClasses[i] = pRes->ReadFieldINT(&stClass, "Class", bSuccess, -1);
            pnClassLevels[i] = (unsigned char)pRes->ReadFieldSHORT(
                &stClass, "ClassLevel", bSuccess, 0);
        }
    }
    ((CRes*)pRes)->Release();
    g_pExoResMan->ReleaseResObject(pRes);
    return TRUE;
}
// PC 0x0059D920 GOG 0x0059D990 Xbox 0x001E0DA0
unsigned long CSWSPlayer::LoadCreatureData(CResRef cResRef, CSWSCreature* pCreature)
{
    CResGFF* pRes = new CResGFF(RESTYPE_BIC, "BIC ", cResRef);
    if (!pRes->m_bLoaded)
    {
        pRes->Dump(FALSE);
        delete pRes;
        return 0;
    }

    m_cServerCharacter = cResRef;
    CResStruct cStruct;
    pRes->GetTopLevelStruct(&cStruct);
    CSWSCreatureStats* pStats = pCreature->m_pStats;
    int nResult = pStats->ReadStatsFromGff(
        pRes, &cStruct,
        &pCreature->m_cAppearanceInfo);
    if (nResult != 0)
    {
        pRes->Dump(FALSE);
        delete pRes;
        return nResult;
    }

    pCreature->SetCurrentHitPoints(pCreature->GetMaxHitPoints(TRUE));
    BOOL bSuccess;
    pRes->ReadFieldBYTE(&cStruct, "DetectMode", bSuccess, 0);
    pCreature->SetActivity(CSWSCreature::ACTIVITY_DETECT, TRUE, 0);
    int nStealthMode = pRes->ReadFieldBYTE(
        &cStruct, "StealthMode", bSuccess, 0);
    pCreature->SetActivity(CSWSCreature::ACTIVITY_STEALTH, nStealthMode, 0);
    pCreature->m_nCreatureSize = pRes->ReadFieldINT(
        &cStruct, "CreatureSize", bSuccess, CREATURE_SIZE_MEDIUM);
    pCreature->m_bPMIsDisguised = pRes->ReadFieldBYTE(
        &cStruct, "PM_IsDisguised", bSuccess, 0);
    if (pCreature->m_bPMIsDisguised)
    {
        pCreature->m_nPMAppearance = pRes->ReadFieldWORD(
            &cStruct, "PM_Appearance", bSuccess, 0);
    }
    pCreature->ReadScriptsFromGff(pRes, &cStruct);
    pCreature->ReadItemsFromGff(pRes, &cStruct, FALSE, TRUE, FALSE);
    pCreature->m_pStats->ReadSpellsFromGff(pRes, &cStruct);
    pCreature->PostProcess();
    pRes->Dump(FALSE);
    delete pRes;
    return 0;
}
// PC 0x0059DB40 GOG 0x0059DBB0 Xbox 0x001E0F70
CSWSObject* CSWSPlayer::GetGameObject()
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSObject* pGameObject =
        (CSWSObject*)pServerExoApp->GetGameObject(m_oidNWSObject);
    if (pGameObject == NULL ||
        pGameObject->m_nObjectType <= CGameObject::OBJECT_TYPE_AREA)
    {
        return NULL;
    }
    return (CSWSObject*)pGameObject;
}
// PC 0x0059DB70 GOG 0x0059DBE0 Xbox 0x001E0FA0
CExoString CSWSPlayer::GetPlayerName()
{
    CNetLayerPlayerInfo* pPlayerInfo =
        g_pAppManager->m_pServerExoApp->GetNetLayer()->GetPlayerInfo(
            m_nPlayerId);

    if (pPlayerInfo != NULL)
    {
        return pPlayerInfo->m_sPlayerName;
    }
    return CExoString("");
}
// PC 0x0059DBC0 GOG 0x0059DC30 Xbox 0x001E0FF0
CSWSPlayerLastUpdateObject* CSWSPlayer::CreateNewPlayerLastUpdateObject()
{
    CSWSPlayerLastUpdateObject* pLastUpdateObject = m_pPlayerLUO;

    if (pLastUpdateObject != NULL)
    {
        delete pLastUpdateObject;
        m_pPlayerLUO = NULL;
    }
    m_pPlayerLUO = new CSWSPlayerLastUpdateObject;
    m_pPlayerLUO->ClearKnownSpellUsesLeft();
    return m_pPlayerLUO;
}
// PC 0x0059DC50 GOG 0x0059DCC0 Xbox 0x001E1050
BOOL CSWSPlayer::PermittedToDisplayCharacterSheet(OBJECT_ID oidCreature)
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    if (pServerExoApp == NULL)
    {
        return FALSE;
    }
    CSWSCreature* pCreature =
        pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature == NULL)
    {
        return FALSE;
    }
    pServerExoApp = g_pAppManager->m_pServerExoApp;
    CSWSCreature* pPlayerCreature =
        pServerExoApp->GetCreatureByGameObjectID(m_oidNWSObject);
    if (pPlayerCreature == NULL)
    {
        return FALSE;
    }
    return pPlayerCreature->m_nId == pCreature->m_nId;
}
// PC 0x0059DD20 GOG 0x0059DD90 Xbox 0x001E10B0
unsigned long CSWSPlayerCharSheetGUI::ComputeCharacterSheetUpdateRequired(CSWSPlayer* pPlayer)
{
    int nUpdate = 0;
    BOOL bOtherCreature = FALSE;
    OBJECT_ID oidCreature = m_oidCreatureDisplayed;
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreature);
    if (pCreature == NULL)
    {
        return 0;
    }
    if (pPlayer->GetGameObject() != NULL &&
        pPlayer->GetGameObject()->m_nId != m_oidCreatureDisplayed)
    {
        bOtherCreature = TRUE;
    }
    CSWSCreatureStats* pStats = pCreature->m_pStats;
    CSWCreatureStatsUpdate* pUpdate = m_pLastStatsUpdate;
    switch (m_nActivePanel)
    {
    case UPDATE_NONE:
        return 0;
    case UPDATE_STATS:
    {
#ifdef _XBOX
        unsigned char nStrength = pUpdate->m_nStrength;
        unsigned char nDexterity = pUpdate->m_nDexterity;
        unsigned char nConstitution = pUpdate->m_nConstitution;
        unsigned char nIntelligence = pUpdate->m_nIntelligence;
        unsigned char nWisdom = pUpdate->m_nWisdom;
        unsigned char nCharisma = pUpdate->m_nCharisma;
#else
        unsigned char nDexterity = pUpdate->m_nDexterity;
        unsigned char nConstitution = pUpdate->m_nConstitution;
        unsigned char nIntelligence = pUpdate->m_nIntelligence;
        unsigned char nWisdom = pUpdate->m_nWisdom;
        unsigned char nCharisma = pUpdate->m_nCharisma;
        unsigned char nStrength = pUpdate->m_nStrength;
#endif
        nUpdate = (pStats->GetSTRStat() != nStrength) |
                  (pStats->GetDEXStat() != nDexterity) |
                  (pStats->GetCONStat() != nConstitution) |
                  (pStats->GetINTStat() != nIntelligence) |
                  (pStats->GetWISStat() != nWisdom) |
                  (pStats->GetCHAStat() != nCharisma);
        nUpdate |= (pStats->m_nStrengthBase != pUpdate->m_nStrengthBase) |
                   (pStats->m_nDexterityBase != pUpdate->m_nDexterityBase) |
                   (pStats->m_nConstitutionBase != pUpdate->m_nConstitutionBase) |
                   (pStats->m_nIntelligenceBase != pUpdate->m_nIntelligenceBase) |
                   (pStats->m_nWisdomBase != pUpdate->m_nWisdomBase) |
                   (pStats->m_nCharismaBase != pUpdate->m_nCharismaBase);
        char nDexterityModifierBonus = pUpdate->m_nDexterityModifierBonus;
        if (pStats->GetDEXMod(TRUE) - pStats->GetDEXMod(FALSE) !=
            nDexterityModifierBonus)
        {
            nUpdate |= UPDATE_ABILITIES;
        }
        char nStrengthBonus = pUpdate->m_nStrengthBonus;
        char nDexterityBonus = pUpdate->m_nDexterityBonus;
        char nConstitutionBonus = pUpdate->m_nConstitutionBonus;
        char nIntelligenceBonus = pUpdate->m_nIntelligenceBonus;
        char nWisdomBonus = pUpdate->m_nWisdomBonus;
        char nCharismaBonus = pUpdate->m_nCharismaBonus;
        nUpdate |= ((char)pStats->GetTotalSTRBonus() != nStrengthBonus) |
                   ((char)pStats->GetTotalDEXBonus() != nDexterityBonus) |
                   ((char)pStats->GetTotalCONBonus() != nConstitutionBonus) |
                   ((char)pStats->GetTotalINTBonus() != nIntelligenceBonus) |
                   ((char)pStats->GetTotalWISBonus() != nWisdomBonus) |
                   ((char)pStats->GetTotalCHABonus() != nCharismaBonus);
        char nFortitudeSave = pUpdate->m_nFortitudeSave;
        char nWillSave = pUpdate->m_nWillSave;
        char nReflexSave = pUpdate->m_nReflexSave;
        unsigned long nExperience = pStats->m_nExperience;
        long nCachedExperience = pUpdate->m_nExperience;
        nUpdate |= (pStats->GetFortSavingThrow(FALSE) != nFortitudeSave
                        ? UPDATE_FORTITUDE : 0) |
                   (pStats->GetWillSavingThrow(FALSE) != nWillSave
                        ? UPDATE_WILL : 0) |
                   (pStats->GetReflexSavingThrow(FALSE) != nReflexSave
                        ? UPDATE_REFLEX : 0) |
                   (nExperience != nCachedExperience
                        ? UPDATE_EXPERIENCE : 0);
        unsigned char nBaseAttackBonus = pUpdate->m_nBaseAttackBonus;
        if (pStats->GetBaseAttackBonus() != nBaseAttackBonus)
        {
            nUpdate |= UPDATE_ATTACK_BONUS;
        }
        else
        {
            BOOL bUseMonkAttackTables = pUpdate->m_bUseMonkAttackTables;
            if (pStats->GetUseMonkAttackTables(FALSE) != bUseMonkAttackTables)
            {
                nUpdate |= UPDATE_ATTACK_BONUS;
            }
        }
        CCombatInformation* pCachedCombatInformation = pUpdate->m_pCombatInformation;
        CCombatInformation* pCombatInformation = pStats->m_pCombatInformation;
        if (*pCombatInformation != *pCachedCombatInformation)
        {
            nUpdate |= UPDATE_COMBAT_INFORMATION;
        }
        if (bOtherCreature == TRUE)
        {
            short nArmorClass = pUpdate->m_nArmorClass;
            if (pCreature->GetArmorClass() != nArmorClass)
            {
                nUpdate |= UPDATE_ARMOR_CLASS;
            }
        }
        break;
    }
    case UPDATE_SKILLS:
        pUpdate->m_nSkillUpdateFlag = 0;
        for (unsigned char nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
        {
            unsigned char nCachedRank = pUpdate->m_pSkillRanks[nSkill];
            if ((unsigned char)pStats->GetSkillRank(nSkill, NULL, FALSE) != nCachedRank)
            {
                pUpdate->m_nSkillUpdateFlag |= CSWCreatureStatsUpdate::SKILL_UPDATE_BIT << nSkill;
            }
        }
        if (pUpdate->m_nSkillUpdateFlag != 0)
        {
            nUpdate = UPDATE_SKILL_RANKS;
        }
        break;
    case UPDATE_FEATS:
        bOtherCreature = FALSE;
        if (pCreature->m_nId != pUpdate->m_oidCreature)
        {
            bOtherCreature = TRUE;
        }
        if ((unsigned short)pCreature->m_pStats->GetNumFeats() != pUpdate->m_lstFeats.num)
        {
            bOtherCreature = TRUE;
        }
        if ((unsigned short)pStats->m_lstBonusFeats.num != pUpdate->m_lstBonusFeats.num)
        {
            bOtherCreature = TRUE;
        }
        if (!bOtherCreature)
        {
            for (unsigned short nFeat = 0;
                 nFeat < (unsigned short)pCreature->m_pStats->GetNumFeats(); nFeat++)
            {
                unsigned short nCurrentFeat = pCreature->m_pStats->GetFeat(nFeat);
                BOOL bFound = FALSE;
                for (int nCachedFeat = 0; nCachedFeat < pUpdate->m_lstFeats.num; nCachedFeat++)
                {
                    if (pUpdate->m_lstFeats[nCachedFeat] == nCurrentFeat)
                    {
                        bFound = TRUE;
                    }
                }
                if (!bFound)
                {
                    bOtherCreature = TRUE;
                }
            }
            if (!bOtherCreature)
            {
                for (unsigned short nBonusFeat = 0;
                     nBonusFeat < (unsigned short)pCreature->m_pStats->m_lstBonusFeats.num;
                     nBonusFeat++)
                {
                    unsigned short nCurrentBonusFeat = pCreature->m_pStats->GetBonusFeat(nBonusFeat);
                    BOOL bFound = FALSE;
                    for (int nCachedFeat = 0; nCachedFeat < pUpdate->m_lstBonusFeats.num;
                         nCachedFeat++)
                    {
                        if (pUpdate->m_lstBonusFeats[nCachedFeat] == nCurrentBonusFeat)
                        {
                            bFound = TRUE;
                        }
                    }
                    if (!bFound)
                    {
                        bOtherCreature = TRUE;
                    }
                }
            }
        }
        if (bOtherCreature == TRUE)
        {
            OBJECT_ID oidCreature = pCreature->m_nId;
            if (pPlayer->GetGameObject() != NULL &&
                pPlayer->GetGameObject()->m_nId != oidCreature)
            {
                nUpdate = UPDATE_FEAT_LISTS;
            }
        }
        break;
    }
    return nUpdate;
}
// PC 0x0059E2E0 GOG 0x0059E350 Xbox 0x001E1670
CLastUpdateObject* CSWSPlayer::GetLastUpdateObject(OBJECT_ID oidObject)
{
    CExoLinkedListNode* pNode = m_pActiveObjectsLastUpdate->GetHeadPos();

    while (pNode != NULL)
    {
        CLastUpdateObject* pLastUpdateObject =
            m_pActiveObjectsLastUpdate->GetAtPos(pNode);
        if (pLastUpdateObject->m_oidObject == oidObject)
        {
            return pLastUpdateObject;
        }
        m_pActiveObjectsLastUpdate->GetNext(pNode);
    }
    return NULL;
}
// PC 0x0059E330 GOG 0x0059E3A0 Xbox 0x001E16C0
BOOL CSWSPlayer::PackCreatureIntoMessage()
{
    int bSuccess = TRUE;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CResGFF* pGFF = new CResGFF;
    CResStruct* pStruct = new CResStruct;
    BOOL bCreated = pGFF->CreateGFFFile(pStruct, "BIC ", "V2.0");
    if (bCreated)
    {
        CExoString sFileName;
        CExoString sPlayerName;
        CSWSCreature* pCreature = GetGameObject()->AsSWSCreature();
        if (pCreature != NULL)
        {
            if (pCreature->m_bPMIsDisguised == TRUE)
            {
                for (int i = 0; i < pCreature->m_appliedEffects.num; i++)
                {
                    if (pCreature->m_appliedEffects[i]->GetEffectType() ==
                        CSWSEffectListHandler::EFFECT_DISGUISE)
                    {
                        pCreature->m_appliedEffects[i]->SetInteger(2, 1);
                        unsigned __int64 nEffectId =
                            pCreature->m_appliedEffects[i]->m_nID;
                        pCreature->RemoveEffectById(nEffectId);
                        break;
                    }
                }
                pCreature->m_pStats->UpdateCombatInformation();
            }
            pMessage->CreateWriteMessage(CHARACTER_MESSAGE_INITIAL_SIZE,
                                         CSWMessage::RECIPIENT_UNSPECIFIED, 1);
            pCreature->SaveCreature(pGFF, pStruct);
            sFileName = "TEMP:temp_charfile";
            pGFF->WriteGFFFile(sFileName, RESTYPE_BIC);
            g_pExoResMan->AddResourceDirectory("TEMP:");
            CExoFile* pFile = new CExoFile(sFileName, RESTYPE_BIC, "rb");
            if (pFile->FileOpened())
            {
                unsigned long nSize = pFile->GetSize();
                char* pData = new char[nSize];
                pFile->Read(pData, 1, nSize);
                delete pFile;
                pMessage->WriteCExoLocStringServer(pCreature->GetFirstName(), 0);
                pMessage->WriteCExoLocStringServer(pCreature->GetLastName(), 0);
                pMessage->WriteDWORD(nSize, 32);
                pMessage->WriteVOIDPtr(pData, nSize);
                g_pExoResMan->RemoveResourceDirectory("TEMP:");
                g_pExoResMan->RemoveFile(sFileName, RESTYPE_BIC);
                delete [] pData;
            }
            else
            {
                bSuccess = FALSE;
                delete pFile;
            }
        }
        else
        {
            bSuccess = FALSE;
        }
    }
    else
    {
        bSuccess = FALSE;
    }
    delete pStruct;
    delete pGFF;
    return bSuccess;
}
// PC 0x0059E700 GOG 0x0059E770 Xbox 0x001E1A10
void CSWSPlayer::SetGameObject(CSWSObject* pObject)
{
    OBJECT_ID oidOldObject = m_oidNWSObject;
    CSWSArea* pOldArea = NULL;
    CSWSArea* pNewArea = NULL;
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    if (pServer != NULL)
    {
        CGameObject* pOldObject = pServer->GetGameObject(m_oidNWSObject);
        if (pOldObject != NULL &&
            pOldObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
        {
            pOldArea = ((CSWSObject*)pOldObject)->GetArea();
        }
    }
    if (pObject != NULL)
    {
        OBJECT_ID oidNewObject = pObject->m_nId;
        m_oidNWSObject = oidNewObject;
        pServer = g_pAppManager->m_pServerExoApp;
        if (pServer != NULL)
        {
            CGameObject* pNewObject = pServer->GetGameObject(oidNewObject);
            if (pNewObject != NULL &&
                pNewObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
            {
                pNewArea = ((CSWSObject*)pNewObject)->GetArea();
            }
        }
        if (oidOldObject != oidNewObject)
        {
            m_pJournalGUI->m_bUpdateRequired = TRUE;
            ClearPlayerLastUpdateObject();
        }
        if (g_pAppManager->m_pServerExoApp != NULL &&
            g_pAppManager->m_pServerExoApp->GetPartyTable() != NULL &&
            g_pAppManager->m_pServerExoApp->GetPartyTable()->GetPartyItems() != NULL)
        {
            pServer = g_pAppManager->m_pServerExoApp;
            pServer->GetPartyTable()->GetPartyItems()->SetParentId(m_oidNWSObject);
        }
    }
    else
    {
        m_oidNWSObject = OBJECT_INVALID;
    }
    if (pOldArea != pNewArea)
    {
        if (pNewArea != NULL)
            pNewArea->IncrementPlayersInArea();
        if (pOldArea != NULL)
            pOldArea->DecrementPlayersInArea();
    }
}
static inline void SetGlobalNumber(const CExoString& sIdentifier, int nValue)
{
    g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueNumber(sIdentifier, nValue);
}
// PC 0x0059E830 GOG 0x0059E8A0 Xbox 0x001E1C00
unsigned long CSWSPlayer::LoadLocalCharacter()
{
    CSWSObject* pCreature =
        (CSWSObject*)new CSWSCreature(OBJECT_INVALID, TRUE);
    SetGameObject(pCreature);
    m_oidPCObject = pCreature->m_nId;
    m_nCharacterType = CHARACTER_TYPE_LOCAL;

    int nResult = LoadCreatureData(LOCAL_CHARACTER_RESREF,
                                   (CSWSCreature*)pCreature);
    ((CSWSCreature*)pCreature)->SetInParty(TRUE, TRUE);

    int nLevel = 0;
    for (int nClass = 0;
         nClass < ((CSWSCreature*)pCreature)->GetStats()->m_nNumMultiClasses; nClass++)
    {
        int nClassLevel = ((CSWSCreature*)pCreature)->GetStats()->GetClassLevel(nClass, FALSE);
        nLevel += nClassLevel;
    }
    SetGlobalNumber("G_PC_LEVEL", nLevel);
    SetGlobalNumber("G_PC_Align_Val",
        ((CSWSCreature*)pCreature)->GetStats()->m_nGoodEvilAlignment);
    if (nResult != 0)
    {
        SetGameObject((CSWSObject*)NULL);
        m_oidPCObject = OBJECT_INVALID;
        delete pCreature;
    }
    return nResult;
}
// PC 0x0059E9F0 GOG 0x0059EA60 Xbox 0x001E1D80
int CSWSPlayer::LoadCharacterFromIFO(unsigned long nPlayerIndex,
                                      BOOL bLoadModuleCharacter,
                                      BOOL bPostProcess)
{
    Vector vPosition;
    Vector vOrientation;
    BOOL bTemporaryCharacter = FALSE;
    BOOL bCreatedResource = FALSE;
    CResGFF* pRes;
    CResStruct stTopLevel;
    CResStruct stPlayer;
    CResList lstPlayers;
    BOOL bSuccess;

    if (nPlayerIndex == (unsigned long)-1)
    {
        g_pExoResMan->AddResourceDirectory("TEMP:");
        nPlayerIndex = m_nPlayerIndex;
        bTemporaryCharacter = TRUE;
        CResRef cResRef("pifo");
        pRes = (CResGFF*)g_pExoResMan->GetResObject(cResRef, RESTYPE_IFO);
        if (pRes == NULL)
        {
            pRes = new CResGFF;
            g_pExoResMan->SetResObject("pifo", RESTYPE_IFO, pRes);
            strncpy(pRes->m_szFileType, "IFO ", 4);
            bCreatedResource = TRUE;
        }
    }
    else
    {
        CResRef cResRef("Module");
        pRes = (CResGFF*)g_pExoResMan->GetResObject(cResRef, RESTYPE_IFO);
    }

    if (pRes == NULL)
    {
        return 0;
    }
    pRes->Demand();
    pRes->GetTopLevelStruct(&stTopLevel);
    if (!pRes->GetList(&lstPlayers, &stTopLevel, "Mod_PlayerList"))
    {
        pRes->Release();
        g_pExoResMan->ReleaseResObject(pRes);
        return 0;
    }
    if (!pRes->GetListElement(&stPlayer, &lstPlayers, nPlayerIndex))
    {
        pRes->Release();
        g_pExoResMan->ReleaseResObject(pRes);
        return 0;
    }

    OBJECT_ID oidCreature = pRes->ReadFieldDWORD(
        &stPlayer, "ObjectId", bSuccess, OBJECT_INVALID);
    CSWSCreature* pCreature = new CSWSCreature(oidCreature, TRUE);
    SetGameObject((CSWSObject*)pCreature);
    m_oidPCObject = pCreature->GetId();
    OBJECT_ID oidArea = pRes->ReadFieldDWORD(
        &stPlayer, "AreaId", bSuccess, 0);
    pCreature->SetInParty(TRUE, TRUE);
    if (pCreature->m_pStats->ReadStatsFromGff(
            pRes, &stPlayer,
            &pCreature->m_cAppearanceInfo) != 0)
    {
        g_pExoResMan->ReleaseResObject(pRes);
        delete pCreature;
        return 0;
    }

    pCreature->LoadJournal(pRes, &stPlayer);
    pRes->ReadFieldBYTE(&stPlayer, "DetectMode", bSuccess, 0);
    pCreature->SetActivity(CSWSCreature::ACTIVITY_DETECT, TRUE, 0);
    int nStealthMode = pRes->ReadFieldBYTE(
        &stPlayer, "StealthMode", bSuccess, 0);
    pCreature->SetActivity(CSWSCreature::ACTIVITY_STEALTH, nStealthMode, 0);
    pCreature->m_nCreatureSize = pRes->ReadFieldINT(
        &stPlayer, "CreatureSize", bSuccess, CREATURE_SIZE_MEDIUM);
    if (bTemporaryCharacter == TRUE)
    {
        pCreature->ReadItemsFromGff(pRes, &stPlayer, FALSE, TRUE, FALSE);
    }
    else
    {
        pCreature->ReadItemsFromGff(pRes, &stPlayer, TRUE, TRUE, FALSE);
    }
    pCreature->LoadObjectState(pRes, &stPlayer);
    CSWSCreatureStats* pStats = pCreature->m_pStats;
    pStats->ReadSpellsFromGff(pRes, &stPlayer);
    pCreature->m_bPMIsDisguised = pRes->ReadFieldBYTE(
        &stPlayer, "PM_IsDisguised", bSuccess, 0);
    if (pCreature->m_bPMIsDisguised)
    {
        pCreature->m_nPMAppearance = pRes->ReadFieldWORD(
            &stPlayer, "PM_Appearance", bSuccess, 0);
    }
    pCreature->ReadScriptsFromGff(pRes, &stPlayer);
    vPosition.m_fX = pRes->ReadFieldFLOAT(&stPlayer, "XPosition", bSuccess, 0.0f);
    vPosition.m_fY = pRes->ReadFieldFLOAT(&stPlayer, "YPosition", bSuccess, 0.0f);
    vPosition.m_fZ = pRes->ReadFieldFLOAT(&stPlayer, "ZPosition", bSuccess, 0.0f);
    vOrientation.m_fX = pRes->ReadFieldFLOAT(&stPlayer, "XOrientation", bSuccess, 0.0f);
    vOrientation.m_fY = pRes->ReadFieldFLOAT(&stPlayer, "YOrientation", bSuccess, 0.0f);
    vOrientation.m_fZ = pRes->ReadFieldFLOAT(&stPlayer, "ZOrientation", bSuccess, 0.0f);
    pCreature->CSWSObject::SetOrientation(vOrientation);
    if (!bTemporaryCharacter && bLoadModuleCharacter)
    {
        m_bModuleCharacterLoaded = TRUE;
    }
    else
    {
        m_bModuleCharacterLoaded = FALSE;
    }
    if (bPostProcess)
    {
        pCreature->PostProcess();
    }
    pRes->Release();
    g_pExoResMan->ReleaseResObject(pRes);
    if (bCreatedResource == TRUE)
    {
        delete pRes;
    }
    if (bTemporaryCharacter == TRUE)
    {
        g_pExoResMan->RemoveResourceDirectory("TEMP:");
    }
    else
    {
        pCreature->m_oidDesiredArea = oidArea;
        pCreature->m_vDesiredAreaLocation = vPosition;
        pCreature->m_bDesiredAreaUpdateComplete = FALSE;
    }
    return 1;
}
// PC 0x0059EF40 GOG 0x0059EFB0 Xbox 0x001E2250
int CSWSPlayer::LoadServerCharacter(CResRef cResRef)
{
    CSWSObject* pCreature =
        (CSWSObject*)new CSWSCreature(OBJECT_INVALID, TRUE);
    SetGameObject(pCreature);
    OBJECT_ID oidCreature = pCreature->m_nId;
    m_oidPCObject = oidCreature;
    m_nCharacterType = CHARACTER_TYPE_SERVER;

    g_pExoResMan->RemoveResourceDirectory("SERVERVAULT:");
    g_pExoResMan->AddResourceDirectory("SERVERVAULT:");

    int nResult = LoadCreatureData(cResRef, (CSWSCreature*)pCreature);
    if (nResult != 0)
    {
        SetGameObject((CSWSObject*)NULL);
        m_oidPCObject = OBJECT_INVALID;
        delete pCreature;
        return nResult;
    }
    return 0;
}
// PC 0x0059F080 GOG 0x0059F0F0 Xbox 0x001E2530
BOOL CSWSPlayer::SaveServerCharacter()
{
    CExoString sResRef;
    CExoString sFileName;
    CExoString sDirectory;
    CExoString sBaseName;
    int nSuffix = 1;
    CExoString sSuffix;
    CExoArrayList<CExoString> lstFiles;

    if (m_nCharacterType != CHARACTER_TYPE_SERVER &&
        m_nCharacterType != CHARACTER_TYPE_SERVER_PLAYER)
        return FALSE;

    CSWSCreature* pCreature = GetGameObject()->AsSWSCreature();
    if (pCreature == NULL)
        return FALSE;

    if (pCreature->m_bPMIsDisguised == TRUE)
    {
        int i = 0;
        if (pCreature->m_appliedEffects.num > 0)
        {
            do
            {
                if (pCreature->m_appliedEffects[i]->m_nType ==
                    CSWSEffectListHandler::EFFECT_DISGUISE)
                {
                    pCreature->m_appliedEffects[i]->SetInteger(2, 1);
                    unsigned __int64 nEffectId =
                        pCreature->m_appliedEffects[i]->m_nID;
                    pCreature->RemoveEffectById(nEffectId);
                    break;
                }
                i++;
            } while (i < pCreature->m_appliedEffects.num);
        }
    }

    CResGFF* pGFF = new CResGFF;
    CResStruct* pStruct = new CResStruct;
    if (!pGFF->CreateGFFFile(pStruct, "BIC ", "V2.0"))
    {
        delete pGFF;
        delete pStruct;
        return FALSE;
    }

    if (pCreature->m_nInTransit)
    {
        pCreature->m_bPlotObject = FALSE;
        if (!pCreature->SaveCreature(pGFF, pStruct))
        {
            delete pGFF;
            delete pStruct;
            pCreature->m_bPlotObject = TRUE;
            return FALSE;
        }
        pCreature->m_bPlotObject = TRUE;
    }
    else
    {
        if (!pCreature->SaveCreature(pGFF, pStruct))
        {
            delete pGFF;
            delete pStruct;
            return FALSE;
        }
    }
    delete pStruct;

    BOOL bSaved = FALSE;
    if (m_cServerCharacter != "")
    {
        m_cServerCharacter.CopyToString(sResRef);
        if (m_nCharacterType == CHARACTER_TYPE_SERVER_PLAYER)
            sFileName.Format("SERVERVAULT:%s%s%s", GetPlayerName().CStr(),
                             "\\", sResRef.CStr());
        else
            sFileName.Format("SERVERVAULT:%s", sResRef.CStr());
        if (pGFF->WriteGFFFile(sFileName, RESTYPE_BIC))
        {
            CResRef cResRef(sResRef);
            m_cServerCharacter = cResRef;
            bSaved = TRUE;
        }
    }
    if (!bSaved)
    {
        m_nCharacterType = CHARACTER_TYPE_SERVER_PLAYER;
        sDirectory.Format("SERVERVAULT:%s", GetPlayerName().CStr());
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        sBaseName = pStats->GetFullName();
        sBaseName.StripNonAlphaNumeric(TRUE, FALSE, FALSE);
        if (sBaseName[0] == 0)
            sBaseName = "0";
        else
            sBaseName = sBaseName.SubString(0, 16);
        sResRef = sBaseName;
        g_pExoBase->GetDirectoryList(&lstFiles, sDirectory, RESTYPE_BIC, FALSE, 0);
        while (lstFiles.Contains(sResRef + ".bic"))
        {
            sSuffix = CExoString(nSuffix);
            sBaseName = sBaseName.SubString(0, 16 - sSuffix.GetLength());
            sResRef = sBaseName + sSuffix;
            nSuffix++;
        }
        sFileName.Format("%s%s%s", sDirectory.CStr(), "\\", sResRef.CStr());
        if (!pGFF->WriteGFFFile(sFileName, RESTYPE_BIC))
        {
            delete pGFF;
            return FALSE;
        }
        {
            CResRef cResRef(sResRef);
            m_cServerCharacter = cResRef;
        }
    }
    g_pExoResMan->UpdateResourceDirectory("SERVERVAULT:");
    delete pGFF;
    return TRUE;
}
// PC 0x0059F810 GOG 0x0059F880 Xbox 0x001E2380
CSWSPlayer::CSWSPlayer(unsigned long nPlayerId)
    : CSWSClient(nPlayerId)
{
    m_bFloatyEffects = FALSE;
    m_nAreaLoadState = 0;
    m_oidNWSObject = CGameObjectArray::INVALIDOBJID;
    m_anLastGameObjectUpdateTime[0] = 0;
    m_anLastGameObjectUpdateTime[1] = 0;
    m_oidLastControlledObject = CGameObjectArray::INVALIDOBJID;
    m_pActiveObjectsLastUpdate = new CExoLinkedList<CLastUpdateObject>;
    m_pPartyObjectsLastUpdate = new CExoLinkedList<CLastUpdatePartyObject>;
    m_pCharSheetGUI = new CSWSPlayerCharSheetGUI;
    m_nAreaTransitionState = -1;
    m_sAreaTransitionBMP = "";
    m_pJournalGUI = new CSWSPlayerJournalGUI;
    m_pInventoryGUI = new CSWSPlayerInventoryGUI;
    m_pContainerGUI = new CSWSPlayerContainerGUI;
    m_bIsAllowedToSave = TRUE;
    m_bModuleCharacterLoaded = FALSE;
    m_nModulePlayerIndex = -1;
    m_bAlwaysRun = TRUE;
    m_nCharacterType = 0;
    m_cServerCharacter = "";
    m_bModuleInfoSucceeded = FALSE;
    m_oidPCObject = CGameObjectArray::INVALIDOBJID;
    m_pPlayerLUO = NULL;
    m_bPlayModuleListingCharacters = FALSE;
    m_nPlayerIndex = 0;
}

// Dead code: not in the PC executable
void CSWSPlayer::ClearPlayerLastUpdateObject()
{
    if (m_pPlayerLUO != NULL)
    {
        m_pPlayerLUO->ClearActionQueue();
        m_pPlayerLUO->ClearKnownSpells();
        m_pPlayerLUO->ClearKnownSpellUsesLeft();
        m_pPlayerLUO->ClearSpellAddDeleteLists();
        m_pPlayerLUO->ClearFeats();
    }
}
// PC 0x0059F9E0 GOG 0x0059FA50 Xbox 0x001E2AE0
void CSWSPlayer::ClearPlayerOnDestroyGame()
{
    CSWSPlayerInventoryGUI* pInventoryGUI = m_pInventoryGUI;
    if (pInventoryGUI->m_pLastUpdateObject != NULL)
    {
        pInventoryGUI->m_pLastUpdateObject->ClearContainer();
    }

    if (m_pPartyObjectsLastUpdate != NULL)
    {
        delete m_pPartyObjectsLastUpdate;
        m_pPartyObjectsLastUpdate = new CExoLinkedList<CLastUpdatePartyObject>;
    }

    if (m_pActiveObjectsLastUpdate != NULL)
    {
        while (!m_pActiveObjectsLastUpdate->IsEmpty())
        {
            delete m_pActiveObjectsLastUpdate->RemoveHead();
        }
    }

    if (m_pCharSheetGUI != NULL)
    {
        delete m_pCharSheetGUI;
        m_pCharSheetGUI = new CSWSPlayerCharSheetGUI;
    }
    if (m_pContainerGUI != NULL)
    {
        delete m_pContainerGUI;
        m_pContainerGUI = new CSWSPlayerContainerGUI;
    }
    if (m_pJournalGUI != NULL)
    {
        delete m_pJournalGUI;
        m_pJournalGUI = new CSWSPlayerJournalGUI;
    }
    if (m_pInventoryGUI != NULL)
    {
        delete m_pInventoryGUI;
        m_pInventoryGUI = new CSWSPlayerInventoryGUI;
    }
}
