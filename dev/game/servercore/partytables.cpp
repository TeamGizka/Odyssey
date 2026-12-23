#include "exobase.h"
#include "exoresman.h"
#include "resgff.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "clientexoapp.h"
#include "nwsitem.h"
#include "nwjournal.h"
#include "swparty.h"
#include "nwsobject.h"
#include "nwsplayer.h"
#include "swguiabilitieschargen.h"
#include "nwccreature.h"
#include "clientoptions.h"
#include "gameobjectarray.h"
#include "nwsparty.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "nwclass.h"
#include "nwsarea.h"
#include "nwsmodule.h"
#include "nwmessage.h"
#include "nwitem.h"
#include "swguiingame.h"
#include <math.h>
#include "partytables.h"
#include "swmain.h"

extern __int64 g_nCurrentSessionStartFILETIME;

inline void PartyTableReleaseStorage(CItemRepository* pItems, CSWSJournal* pJournal)
{
    delete pItems;
    delete pJournal;
}
// PC 0x00565130  Xbox 0x001667C0
int CSWPartyTable::SpawnNPC(int nNPC, BOOL bUsePosition, const Vector& vPosition,
                            const Vector& vOrientation, BOOL bResurrect)
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    OBJECT_ID oidNPC = GetNPCObject(nNPC, TRUE, bResurrect);
    CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(oidNPC);
    if (pCreature != NULL)
    {
        int nOldValue = pCreature->m_bCommandable;
        pCreature->m_bCommandable = TRUE;
        pCreature->ClearAllActions(TRUE);
        pCreature->m_bCommandable = nOldValue;

        CSWSArea* pArea = pServerExoApp->GetModule()->GetArea();
        Vector vSpawn;
        Vector vSafe;
        Vector vFacing;
        if (bUsePosition)
        {
            vSpawn = vPosition;
            vFacing = vOrientation;
        }
        else
        {
            vSpawn = pCreature->m_vPosition;
            vFacing = pCreature->m_vOrientation;
        }
        if (pArea->GetRoom(vSpawn, NULL) != NULL)
        {
            pArea->ComputeSafeLocation(
                vSpawn, 20.0f, pCreature->GetPathfindInformation(), TRUE, &vSafe);
        }
        pCreature->AddToArea(pArea, vSafe.m_fX, vSafe.m_fY, vSafe.m_fZ, TRUE, FALSE);
        pCreature->SetOrientation(vFacing);

        float fPercent = 1.0f;
        int nPercentXP;
        BOOL bFound;
        {
            CExoString sColumn("PercentXP");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pNPC);
            C2DA* pNPCTable = p2DArrays->m_pNPC;
            bFound = pNPCTable->GetINTEntry(nNPC, sColumn, &nPercentXP);
        }
        if (bFound && nPercentXP != 0)
        {
            fPercent = nPercentXP * 0.01f;
        }

        int nXP = pCreature->m_pStats->m_nExperience - pCreature->m_nJoiningXP;
        int nPoolXP = m_nXPPool;
        if (nXP < (int)(nPoolXP * fPercent))
        {
            pCreature->ReceiveExperience(
                nPoolXP - (int)((float)nXP / nPercentXP * 100.0f));
            CClientOptions* pClientOptions =
                g_pAppManager->GetClientExoApp()->GetClientOptions();
            if (pClientOptions->m_bAutoLevelUpNPCs != 0 &&
                pCreature->m_pStats->CanLevelUp())
            {
                pCreature->m_pStats->AutoLevelup(TRUE);
            }
        }
    }
    return oidNPC;
}
// PC 0x005653A0  Xbox 0x00166A50
void CSWPartyTable::DistributeExperience(int nExperience, BOOL bFeedback)
{
    if (nExperience > 0)
    {
        int nXPPool = m_nXPPool;
        m_nXPPool = nXPPool + nExperience;
        for (int i = 0; i < m_nNumMembers; i++)
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(
                m_aoidNPC[m_anMembers[i]]);
            if (pCreature != NULL)
            {
                pCreature->m_sTag.CStr();
                pCreature->ReceiveExperience(nExperience);
                if (g_pAppManager->GetClientExoApp()->GetClientOptions()
                            ->m_bAutoLevelUpNPCs != 0 &&
                    pCreature->m_pStats->CanLevelUp())
                {
                    pCreature->m_pStats->AutoLevelup(TRUE);
                }
            }
        }

        CSWSClient* pClient =
            g_pAppManager->GetServerExoApp()->GetPlayerList()
                ->GetHead();
        CSWSPlayer* pPlayer = pClient->AsSWSPlayer();
        OBJECT_ID oidPlayer = pPlayer->m_oidPCObject;
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pPlayerCreature =
            pServerExoApp->GetCreatureByGameObjectID(oidPlayer);
        if (pPlayerCreature != NULL)
        {
            pPlayerCreature->ReceiveExperience(nExperience);
            if (bFeedback)
            {
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetInteger(CSWSMessage::FEEDBACK_INTEGER_EXPERIENCE,
                                  nExperience);
                pPlayerCreature->SendFeedbackMessage(
                    CSWSMessage::FEEDBACK_MESSAGE_EXPERIENCE_GAINED, pData);
            }
        }
    }
}
// PC 0x00565500  Xbox 0x00166BB0
void CSWPartyTable::SetSoloMode(BOOL bSoloMode, BOOL bUnstealth)
{
    if (!bSoloMode && bUnstealth)
    {
        UnstealthParty(0);
    }
    m_bSoloMode = bSoloMode;
}
// PC 0x00565530  Xbox 0x00166BE0
void CSWPartyTable::UpdateMembers(BOOL bClearActions)
{
    for (int i = 0; i < 9; i++)
    {
        SaveMember(i, bClearActions);
    }
}
#ifndef _XBOX
BOOL CSWPartyTable::RemoveMember(int nNPC)  // PC 0x00565560  Xbox 0x00166C10
{
    if (m_nControlledNPC != NPC_PLAYER || m_nNumMembers <= 0 || nNPC < 0 || nNPC >= 9 ||
        !m_abNPCAvailable[nNPC])
    {
        return FALSE;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    OBJECT_ID oidNPC = GetNPCObject(nNPC, FALSE, TRUE);
    CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(oidNPC);
    if (pCreature != NULL)
    {
        pCreature->ClearAllEffects(FALSE);
    }

    for (int i = 0; i < m_nNumMembers; i++)
    {
        if (nNPC == m_anMembers[i])
        {
            for (int j = i + 1; j < m_nNumMembers; j++)
            {
                m_anMembers[j - 1] = m_anMembers[j];
            }
            if (--m_nNumMembers == 0 && m_bSoloMode)
            {
                m_bSoloMode = FALSE;
            }
            return TRUE;
        }
    }
    return FALSE;
}
#endif
BOOL CSWPartyTable::AddMember(int nNPC, OBJECT_ID oidMember)  // PC 0x00565620  Xbox 0x00166CD0
{
    if (m_nControlledNPC == NPC_PLAYER && m_nNumMembers != 2 && nNPC >= 0 && nNPC < 9 &&
        m_abNPCAvailable[nNPC] &&
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidMember) !=
            NULL)
    {
        for (int i = 0; i < m_nNumMembers; i++)
        {
            if (nNPC == m_anMembers[i])
            {
                return FALSE;
            }
        }
        for (int j = 0; j < 9; j++)
        {
            if (j != nNPC && m_aoidNPC[j] == oidMember)
            {
                return FALSE;
            }
        }

        m_anMembers[m_nNumMembers] = nNPC;
        m_aoidNPC[nNPC] = oidMember;

        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pClientCreature =
            pClientExoApp->GetCreatureByGameObjectID(
                pClientExoApp->ServerToClientObjectId(oidMember));
        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                oidMember);
        if (pClientCreature != NULL)
        {
            pClientCreature->SetInParty(TRUE);
        }
        if (pCreature != NULL)
        {
            pCreature->SetInParty(TRUE, TRUE);
            TransferInventory(pCreature);
            pCreature->ForceEquipClothing();
        }
        if (m_nNumMembers == 0)
        {
            CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
            CSWSCreature* pPlayer = pServerExoApp->GetCreatureByGameObjectID(
                pServerExoApp->GetPlayerCreatureId());
            if (pPlayer != NULL && pPlayer->m_nStealthMode == 1)
            {
                m_bSoloMode = TRUE;
            }
        }
        m_nNumMembers++;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00565760  Xbox 0x00166E20
void CSWPartyTable::CreateParty()
{
    if (!m_bInventoryDirty)
    {
        AddGameInProgress();
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        pClientExoApp->GetSWParty();

        CResStruct stTop;
        CResStruct stItem;
        CResList lstItemList;
        if (m_nControlledNPC == NPC_PLAYER)
        {
            for (unsigned int nMember = 0; nMember < m_nNumMembers; nMember++)
            {
                Vector vOrientation;
                Vector vPosition;
                OBJECT_ID oidNPC = SpawnNPC(
                    m_anMembers[nMember], FALSE, vPosition, vOrientation,
                    !g_pAppManager->GetServerExoApp()->GetLoadFromSaveGame());
                CSWCCreature* pClientCreature =
                    pClientExoApp->GetCreatureByGameObjectID(
                        pClientExoApp->ServerToClientObjectId(oidNPC));
                CSWSCreature* pCreature =
                    pServerExoApp->GetCreatureByGameObjectID(oidNPC);
                if (pClientCreature != NULL)
                {
                    pClientCreature->SetInParty(TRUE);
                }
                if (pCreature != NULL)
                {
                    pCreature->SetInParty(TRUE, TRUE);
                }
            }
        }
        else
        {
            m_aoidNPC[m_nControlledNPC] = pServerExoApp->GetPlayerCreatureId();
        }

        CResGFF* pGFF = new CResGFF(0, "INV ", "INVENTORY");
        if (pGFF->GetData() != NULL)
        {
            if (m_pPartyItems == NULL)
            {
                m_pPartyItems = new CItemRepository(
                    pServerExoApp->GetPlayerCreatureId(), TRUE);
            }
            else
            {
                m_pPartyItems->ClearItems();
                m_bInventoryDirty = FALSE;
            }

            pGFF->GetTopLevelStruct(&stTop);
            pGFF->GetList(&lstItemList, &stTop, "ItemList");
            for (unsigned long i = 0; i < pGFF->GetListCount(&lstItemList); i++)
            {
                CSWSItem* pItem = NULL;
                pGFF->GetListElement(&stItem, &lstItemList, i);
                pItem = new CSWSItem(OBJECT_INVALID);
                if (pItem != NULL)
                {
                    if (!pItem->LoadItem(pGFF, &stItem))
                    {
                        delete pItem;
                    }
                    else if (m_pPartyItems->AddItem(&pItem, TRUE, FALSE, FALSE) &&
                             pItem != NULL)
                    {
                        pItem->SetPossessor(
                            pServerExoApp->GetPlayerCreatureId(), FALSE, FALSE,
                            OBJECT_INVALID);
                    }
                }
            }
        }
        if (pGFF != NULL)
        {
            delete pGFF;
        }
        RemoveGameInProgress();

        CSWSCreature* pPlayer = pServerExoApp->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            TransferInventory(pPlayer);
        }
        for (int j = 0; j < 9; j++)
        {
            CSWSCreature* pNPCCreature =
                pServerExoApp->GetCreatureByGameObjectID(m_aoidNPC[j]);
            if (pNPCCreature != NULL)
            {
                TransferInventory(pNPCCreature);
            }
        }

        pPlayer = pServerExoApp->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            pPlayer->ForceEquipClothing();
        }
        for (int k = 0; k < 9; k++)
        {
            CSWSCreature* pNPCCreature =
                pServerExoApp->GetCreatureByGameObjectID(m_aoidNPC[k]);
            if (pNPCCreature != NULL)
            {
                pNPCCreature->ForceEquipClothing();
            }
        }
        m_bInventoryDirty = TRUE;
    }
}
// PC 0x00565B00  Xbox 0x001671B0
void CSWPartyTable::PositionParty()
{
    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pPlayer = pServerExoApp->GetCreatureByGameObjectID(
        pServerExoApp->GetPlayerCreatureId());
    Vector vFacing = pPlayer->m_vOrientation;
    pParty->ResetAllFollowData(pPlayer->m_vPosition, Yaw(vFacing), FALSE);
    if (!m_bSkipPartyPositioning)
    {
        Vector vPosition;
        int nMember = 0;
        if (m_nNumMembers > 0)
        {
            CSWPartyFollowDataArray* pPaths = &pParty->m_cFollowPaths;
            Vector vAxis(0.0f, 0.0f, 1.0f);
            CSWPartyMemberData* pMember = &pParty->m_aPartyMemberData[1];
            int* pNPC = m_anMembers;
            do
            {
                EXOXBOXASSERT(nMember + 1 >= 0 && nMember + 1 < 3);
                Vector vOffset = pMember->m_vFormationOffset;
                EXOXBOXASSERT(nMember + 1 >= 0 && nMember + 1 < 3);
                Vector vFollow = pMember->m_vFormationPosition;
                EXOXBOXASSERT(nMember + 1 >= 0 && nMember + 1 < 3);
                int nPathIndex = pMember->m_nFormationPathIndex;
                float fFacing = pPaths->GetPathData(nPathIndex)->m_fFacing;
                vPosition =
                    vFollow +
                    Quaternion(vAxis, DegToRad(fFacing)) *
                        vOffset;
                OBJECT_ID oidNPC = GetNPCObject(*pNPC, FALSE, TRUE);
                g_pAppManager->GetServerExoApp()->ComputeSafeLocation(
                    vPosition, 10.0f, oidNPC, 0, &vPosition);
                CSWSCreature* pNPCCreature =
                    pServerExoApp->GetCreatureByGameObjectID(oidNPC);
                pNPCCreature->SetPosition(vPosition, TRUE, TRUE, FALSE);
                EXOXBOXASSERT(nMember + 1 >= 0 && nMember + 1 < 3);
                pMember->m_vLastPosition = vPosition;
                pNPCCreature->SetOrientation(vFacing);
                nMember++;
                pMember++;
                pNPC++;
            } while (nMember < m_nNumMembers);
        }
        UnstealthParty(0);
        m_bSoloMode = FALSE;
    }
    m_bSkipPartyPositioning = FALSE;
}
// PC 0x00565D20  Xbox 0x00167450
BOOL CSWPartyTable::LoadTableInfo()
{
    CResGFF* pGFF = new CResGFF(0, "PT  ", "PARTYTABLE");
    if (pGFF != NULL && pGFF->m_bLoaded)
    {
        BOOL bSuccess;
        CResStruct stTop;
        CResStruct stEntry;
        CResList lstItems;
        unsigned char aTutorialDefault[6];

        ClearTable();
        pGFF->GetTopLevelStruct(&stTop);
        pGFF->GetList(&lstItems, &stTop, "PT_MEMBERS");
        m_nGold = pGFF->ReadFieldDWORD(&stTop, "PT_GOLD", bSuccess, 0);
        m_nXPPool = pGFF->ReadFieldINT(&stTop, "PT_XP_POOL", bSuccess, 0);
        bSuccess = TRUE;
        m_nPlayedSeconds =
            pGFF->ReadFieldDWORD(&stTop, "PT_PLAYEDSECONDS", bSuccess, 0);
        if (!bSuccess)
        {
            m_nPlayedSeconds =
                60 *
                pGFF->ReadFieldDWORD(&stTop, "PT_PLAYEDMINUTES", bSuccess, 0);
        }
        m_nControlledNPC =
            pGFF->ReadFieldINT(&stTop, "PT_CONTROLLED_NPC", bSuccess, -1);
        BOOL bSoloMode = m_bSoloMode;
        bSoloMode = pGFF->ReadFieldBYTE(&stTop, "PT_SOLOMODE", bSuccess, bSoloMode);
        if (!bSoloMode)
        {
            UnstealthParty(0);
        }
        m_bSoloMode = bSoloMode;
#ifndef _XBOX
        BOOL bCheatUsed = pGFF->ReadFieldBYTE(&stTop, "PT_CHEAT_USED", bSuccess, 0);
        m_bCheatUsed = bCheatUsed;
#endif
        int nNumMembers = pGFF->ReadFieldBYTE(&stTop, "PT_NUM_MEMBERS", bSuccess, 0);
        m_nNumMembers = nNumMembers;
        if (m_nNumMembers < 0)
        {
            m_nNumMembers = 0;
        }
        else if (pGFF->GetListCount(&lstItems) < (unsigned long)m_nNumMembers)
        {
            m_nNumMembers = pGFF->GetListCount(&lstItems);
        }
        for (int nMember = 0; nMember < m_nNumMembers; nMember++)
        {
            pGFF->GetListElement(&stEntry, &lstItems, nMember);
            m_anMembers[nMember] =
                pGFF->ReadFieldINT(&stEntry, "PT_MEMBER_ID", bSuccess, -1);
            BOOL bLeader = pGFF->ReadFieldBYTE(&stEntry, "PT_IS_LEADER", bSuccess, 0);
            if (bLeader)
            {
                m_nLeader = m_anMembers[nMember];
            }
        }

        pGFF->GetList(&lstItems, &stTop, "PT_AVAIL_NPCS");
        int nNumNPCs;
        if (pGFF->GetListCount(&lstItems) < MAX_NPCS)
        {
            nNumNPCs = pGFF->GetListCount(&lstItems);
        }
        else
        {
            nNumNPCs = MAX_NPCS;
        }
        for (int nNPC = 0; nNPC < nNumNPCs; nNPC++)
        {
            pGFF->GetListElement(&stEntry, &lstItems, nNPC);
            m_abNPCAvailable[nNPC] =
                pGFF->ReadFieldBYTE(&stEntry, "PT_NPC_AVAIL", bSuccess, 0);
            m_anNPCSelectability[nNPC] =
                pGFF->ReadFieldBYTE(&stEntry, "PT_NPC_SELECT", bSuccess, 0);
        }
        m_nAIState = pGFF->ReadFieldINT(&stTop, "PT_AISTATE", bSuccess, 0);
        m_nFollowState =
            pGFF->ReadFieldINT(&stTop, "PT_FOLLOWSTATE", bSuccess, 0);

        if (pGFF->GetStructFromStruct(&stEntry, &stTop, "GlxyMap"))
        {
            unsigned long nNumPlanets =
                pGFF->ReadFieldDWORD(&stEntry, "GlxyMapNumPnts", bSuccess, 0);
            unsigned long nPlanetMask =
                pGFF->ReadFieldDWORD(&stEntry, "GlxyMapPlntMsk", bSuccess, 0);
            m_nSelectedPlanet =
                pGFF->ReadFieldINT(&stEntry, "GlxyMapSelPnt", bSuccess, -1);
            if (nNumPlanets == 16)
            {
                for (int nPlanet = 0; nPlanet < 16; nPlanet++)
                {
                    if ((1 << nPlanet) & nPlanetMask)
                    {
                        m_abPlanetAvailable[nPlanet] = TRUE;
                    }
                    if ((1 << (nPlanet + 16)) & nPlanetMask)
                    {
                        m_abPlanetSelectable[nPlanet] = TRUE;
                    }
                }
            }
        }

        pGFF->GetList(&lstItems, &stTop, "PT_PAZAAKCARDS");
        for (int nCard = 0; nCard < PAZAAK_CARD_COUNT; nCard++)
        {
            pGFF->GetListElement(&stEntry, &lstItems, nCard);
            m_anPazaakCards[nCard] =
                pGFF->ReadFieldINT(&stEntry, "PT_PAZAAKCOUNT", bSuccess, 0);
        }
        pGFF->GetList(&lstItems, &stTop, "PT_PAZSIDELIST");
        for (int nSide = 0; nSide < 10; nSide++)
        {
            pGFF->GetListElement(&stEntry, &lstItems, nSide);
            m_anPazaakSideDeck[nSide] =
                pGFF->ReadFieldINT(&stEntry, "PT_PAZSIDECARD", bSuccess, 0);
        }

        {
            memset(aTutorialDefault, 0, sizeof(aTutorialDefault));
            CGuiInGame* pInGameGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
            pGFF->ReadFieldVOID(&stTop, pInGameGui->m_aTutorialWindowsShown,
                sizeof(aTutorialDefault), "PT_TUT_WND_SHOWN", bSuccess, aTutorialDefault);
        }
        int nLastPanelDefault = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nLastGuiPanel;
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nLastGuiPanel =
            pGFF->ReadFieldINT(&stTop, "PT_LAST_GUI_PNL", bSuccess, nLastPanelDefault);

        CExoString sMessage;
        pGFF->GetList(&lstItems, &stTop, "PT_FB_MSG_LIST");
        for (int nFeedback = 0; nFeedback < (int)pGFF->GetListCount(&lstItems);
             nFeedback++)
        {
            pGFF->GetListElement(&stEntry, &lstItems, nFeedback);
            sMessage = pGFF->ReadFieldCExoString(&stEntry, "PT_FB_MSG_MSG", bSuccess, "");
            unsigned long nType = pGFF->ReadFieldDWORD(
                &stEntry, "PT_FB_MSG_TYPE", bSuccess, 0x10000000);
            unsigned char nColor =
                pGFF->ReadFieldBYTE(&stEntry, "PT_FB_MSG_COLOR", bSuccess, 0);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToMsgBuffer(
                sMessage, nType, nColor);
        }

        CExoString sSpeaker;
        pGFF->GetList(&lstItems, &stTop, "PT_DLG_MSG_LIST");
        for (int nDialog = 0; nDialog < (int)pGFF->GetListCount(&lstItems);
             nDialog++)
        {
            pGFF->GetListElement(&stEntry, &lstItems, nDialog);
            sSpeaker = pGFF->ReadFieldCExoString(&stEntry, "PT_DLG_MSG_SPKR", bSuccess, "");
            sMessage = pGFF->ReadFieldCExoString(&stEntry, "PT_DLG_MSG_MSG", bSuccess, "");
            g_pAppManager->GetClientExoApp()->GetInGameGui()
                ->AppendToDialogBuffer(sMessage, sSpeaker);
        }

        pGFF->GetList(&lstItems, &stTop, "PT_COST_MULT_LIST");
        for (int nBaseItem = 0;
             nBaseItem < g_pRules->m_pBaseItemArray->m_nNumBaseItems; nBaseItem++)
        {
            pGFF->GetListElement(&stEntry, &lstItems, nBaseItem);
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem);
            pBaseItem->m_fCostMultiplier =
                pGFF->ReadFieldFLOAT(&stEntry, "PT_COST_MULT_VALUE", bSuccess,
                                     1.0f);
        }

        LoadJournal(pGFF, &stTop);
        delete pGFF;
        return TRUE;
    }
#ifdef _XBOX
    HandleLoadError(0xA3A8);
#else
    HandleLoadError(0xBC4E);
#endif
    if (pGFF != NULL)
    {
        delete pGFF;
    }
    return FALSE;
}
// PC 0x005665C0  Xbox 0x00167CE0
void CSWPartyTable::Save(const CExoString& sAlias, BOOL bSaveMembers)
{
    if (bSaveMembers)
    {
        for (int i = 0; i < 9; i++)
        {
            SaveMember(i, FALSE);
        }
        UpdateInventory(FALSE);
    }
    SaveTableInfo(sAlias);
}
// PC 0x00563200  Xbox 0x001648F0
void CSWPartyTable::ClearTable()
{
#ifndef _XBOX
    m_nGold = 0;
    m_nGameInProgress = 0;
    m_nControlledNPC = NPC_PLAYER;
    m_nXPPool = 0;
    m_nReturnFlag = 1;
    m_nReturnStrref = 32179;
    m_nReturnTitleStrref = 42120;
    m_nPlayedSeconds = 0;
    m_bSkipPartyPositioning = FALSE;

    for (int i = 0; i < 16; i++)
    {
        m_abPlanetAvailable[i] = FALSE;
        m_abPlanetSelectable[i] = FALSE;
    }

    m_nSelectedPlanet = -1;
    m_bSoloMode = FALSE;
#ifndef _XBOX
    m_bCheatUsed = FALSE;
#endif

    if (m_pPartyItems != NULL)
    {
        delete m_pPartyItems;
        m_pPartyItems = NULL;
    }
#endif

    m_nNumMembers = 0;
    m_nAIState = 0;
    m_nFollowState = 0;
    m_nLeader = -1;
    m_bInventoryDirty = FALSE;

    for (int i = 0; i < 9; i++)
    {
        m_abNPCAvailable[i] = FALSE;
        m_anNPCSelectability[i] = 1;
        m_aoidNPC[i] = OBJECT_INVALID;
    }

#ifdef _XBOX
    for (int i = 0; i < 5; i++)
    {
        m_anPazaakCards[i] = 2;
    }
    for (int i = 5; i < 18; i++)
    {
        m_anPazaakCards[i] = 0;
    }
#else
    m_anPazaakCards[0] = 2;
    m_anPazaakCards[1] = 2;
    m_anPazaakCards[2] = 2;
    m_anPazaakCards[3] = 2;
    m_anPazaakCards[4] = 2;
    for (int i = 5; i < 18; i++)
    {
        m_anPazaakCards[i] = 0;
    }
#endif
    for (int i = 0; i < 10; i++)
    {
        m_anPazaakSideDeck[i] = -1;
    }

    if (m_pPartyJournal != NULL)
    {
        delete m_pPartyJournal;
        m_pPartyJournal = NULL;
    }
}
// PC 0x00563340  Xbox 0x00164A10
CItemRepository* CSWPartyTable::GetPartyItems()
{
    if (m_pPartyItems == NULL)
    {
        m_pPartyItems = new CItemRepository(
            g_pAppManager->GetServerExoApp()->GetPlayerCreatureId(), TRUE);
    }
    return m_pPartyItems;
}
// PC 0x005633C0  Xbox 0x00164A90
CSWSJournal* CSWPartyTable::GetPartyJournal()
{
    if (m_pPartyJournal == NULL)
    {
        m_pPartyJournal = new CSWSJournal;
    }
    return m_pPartyJournal;
}
// PC 0x00563430  Xbox 0x00164B00
void CSWPartyTable::LoadJournal(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResList lstEntries;

    if (GetPartyJournal() != NULL)
    {
        if (pRes->GetList(&lstEntries, pStruct, "JNL_Entries"))
        {
            g_nJournalSortType = pRes->ReadFieldINT(
                pStruct, "JNL_SortOrder", bSuccess, g_nJournalSortType);

            CResStruct stEntry;
            int nCount;
            CExoString sPlotID;
            nCount = pRes->GetListCount(&lstEntries);
            for (int i = 0; i < nCount; i++)
            {
                pRes->GetListElement(&stEntry, &lstEntries, i);
                {
                    CExoString sDefault("");
                    sPlotID = pRes->ReadFieldCExoString(&stEntry, "JNL_PlotID",
                                                        bSuccess, sDefault);
                }
                unsigned long nState =
                    pRes->ReadFieldINT(&stEntry, "JNL_State", bSuccess, 0);
                GetPartyJournal()->SetState(sPlotID, nState, TRUE);
                unsigned long nDate =
                    pRes->ReadFieldDWORD(&stEntry, "JNL_Date", bSuccess, 0);
                GetPartyJournal()->SetDate(sPlotID, nDate, TRUE);
                unsigned long nTime =
                    pRes->ReadFieldDWORD(&stEntry, "JNL_Time", bSuccess, 0);
                GetPartyJournal()->SetTime(sPlotID, nTime, TRUE);
            }
        }
    }
}
// PC 0x00563600  Xbox 0x00164CD0
void CSWPartyTable::ClearInventory()
{
    if (m_pPartyItems != NULL)
    {
        m_pPartyItems->ClearItems();
    }
    m_bInventoryDirty = FALSE;
}
// PC 0x00563620  Xbox 0x00164CF0
CExoString CSWPartyTable::GetFilename(int nNPC)
{
    CExoString sFilename;
    sFilename.Format("AVAILNPC%d", nNPC);
    return sFilename;
}
// PC 0x005636B0  Xbox 0x00164D80
BOOL CSWPartyTable::GetIsNPCAvailable(int nNPC)
{
    if (nNPC >= 0 && nNPC < 9)
    {
        return m_abNPCAvailable[nNPC];
    }
    return FALSE;
}
// PC 0x005636D0
unsigned char CSWPartyTable::GetNumNPCAvailable()
{
    unsigned char nNum = 0;
    int* pAvailable = m_abNPCAvailable;
    for (int i = 9; i != 0; i--)
    {
        if (*pAvailable != 0)
        {
            nNum++;
        }
        pAvailable++;
    }
    return nNum;
}
// PC 0x005636F0  Xbox 0x00164DA0
int CSWPartyTable::SetNPCObject(int nNPC, OBJECT_ID oidNPC)
{
    if (nNPC >= 0 && nNPC < 9 && m_abNPCAvailable[nNPC])
    {
        m_aoidNPC[nNPC] = oidNPC;
    }
    return nNPC;
}
// PC 0x00563710  Xbox 0x00164DC0
BOOL CSWPartyTable::GetIsMember(int nNPC)
{
    for (int i = 0; i < m_nNumMembers; i++)
    {
        if (nNPC == m_anMembers[i])
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00563740  Xbox 0x00164DF0
BOOL CSWPartyTable::GetIsMember(OBJECT_ID oidObject)
{
    for (int nNPC = 0; nNPC < 9; nNPC++)
    {
        if (oidObject == m_aoidNPC[nNPC])
        {
            for (int i = 0; i < m_nNumMembers; i++)
            {
                if (m_anMembers[i] == nNPC)
                {
                    return TRUE;
                }
            }
            return FALSE;
        }
    }
    return FALSE;
}
// PC 0x00563790  Xbox 0x00164E40
BOOL CSWPartyTable::GetIsAvailable(OBJECT_ID oidObject)
{
    for (int i = 0; i < 9; i++)
    {
        if (oidObject == m_aoidNPC[i])
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x005637C0  Xbox 0x00164E70
unsigned char CSWPartyTable::GetNPCSelectability(int nNPC)
{
    if (nNPC >= 0 && nNPC < 9 && m_abNPCAvailable[nNPC])
    {
        return m_anNPCSelectability[nNPC];
    }
    return 0xFF;
}
// PC 0x005637F0  Xbox 0x00164EA0
int CSWPartyTable::SetNPCSelectability(int nNPC, unsigned char nSelectability)
{
    if (nNPC >= 0 && nNPC < 9 && m_abNPCAvailable[nNPC])
    {
        m_anNPCSelectability[nNPC] = nSelectability;
    }
    return nNPC;
}
#ifndef _XBOX
BOOL CSWPartyTable::KillNPCObject(int nNPC, BOOL bFade)  // PC 0x00563810  Xbox 0x00164EC0
{
    if (nNPC < 0 || nNPC >= 9)
    {
        return FALSE;
    }
    if (GetIsMember(nNPC))
    {
        return FALSE;
    }

    CSWSCreature* pCreature =
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            m_aoidNPC[nNPC]);
    m_aoidNPC[nNPC] = OBJECT_INVALID;
    if (pCreature == NULL)
    {
        return FALSE;
    }

    if (bFade)
    {
        CSWCCreature* pClientCreature = pCreature->GetClientCreature();
        if (pClientCreature != NULL)
        {
            pClientCreature->SetFadeState(CSWCObject::FADE_STATE_HIDDEN);
            pClientCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN, TRUE, 0, 0);
            pClientCreature->m_bFadeLocked = TRUE;
        }
    }

    delete pCreature;
    return TRUE;
}
#endif
int CSWPartyTable::GetNPCID(OBJECT_ID oidObject)  // PC 0x005638A0  Xbox 0x00164F60
{
    if (oidObject == OBJECT_INVALID)
    {
        return -1;
    }

    for (int i = 0; i < 9; i++)
    {
        if (m_aoidNPC[i] == oidObject)
        {
            return i;
        }
    }
    return -1;
}
// PC 0x005638D0  Xbox 0x00164F90
int CSWPartyTable::AddGameInProgress()
{
    if (m_nGameInProgress == 0)
    {
        CExoString sAlias("GAMEINPROGRESS:");
        g_pExoResMan->AddResourceDirectory(sAlias);
    }
    return ++m_nGameInProgress;
}
// PC 0x00563950  Xbox 0x00165010
void CSWPartyTable::RemoveGameInProgress()
{
    if (--m_nGameInProgress == 0)
    {
        CExoString sAlias("GAMEINPROGRESS:");
        g_pExoResMan->RemoveResourceDirectory(sAlias);
    }
}
// PC 0x005639C0  Xbox 0x00165080
int CSWPartyTable::ClearMembers()
{
    for (int i = 0; i < 9; i++)
    {
        m_aoidNPC[i] = OBJECT_INVALID;
    }
    return OBJECT_INVALID;
}
// PC 0x005639E0  Xbox 0x001650B0
int CSWPartyTable::ClearMember(int nNPC)
{
    if (nNPC >= 0 && nNPC < 9)
    {
        m_aoidNPC[nNPC] = OBJECT_INVALID;
    }
    return nNPC;
}
// PC 0x00563A00  Xbox 0x001650D0
BOOL CSWPartyTable::GetIsLeader(OBJECT_ID oidObject)
{
    if (oidObject == OBJECT_INVALID)
    {
        return FALSE;
    }

    for (int nNPC = 0; nNPC < 9; nNPC++)
    {
        if (oidObject == m_aoidNPC[nNPC])
        {
            return m_nLeader == nNPC;
        }
    }
    return FALSE;
}
// PC 0x00563A40  Xbox 0x00165110
void CSWPartyTable::SetLeader(OBJECT_ID oidObject)
{
    m_nLeader = -1;
    if (oidObject != OBJECT_INVALID)
    {
        for (int i = 0; i < 9; i++)
        {
            if (oidObject == m_aoidNPC[i])
            {
                m_nLeader = i;
                break;
            }
        }
    }
}
// PC 0x00563A80  Xbox 0x00165150
void CSWPartyTable::SetPartyFollowState(int nFollowState)
{
    m_nFollowState = 0;
    g_pAppManager->GetClientExoApp()->GetSWParty()->FollowStateChanged();
}
// PC 0x00563AB0  Xbox 0x00165180
int CSWPartyTable::SetReturnStrref(int nReturnFlag, unsigned long nStrref,
                                   unsigned long nTitleStrref)
{
    m_nReturnFlag = nReturnFlag;
    m_nReturnStrref = nStrref;
    m_nReturnTitleStrref = nTitleStrref;
    return nTitleStrref;
}
// PC 0x00563AE0  Xbox 0x001651B0
int CSWPartyTable::SetPlanetSelectable(unsigned long nPlanet, BOOL bSelectable)
{
    if (nPlanet < 16)
    {
        m_abPlanetSelectable[nPlanet] = bSelectable;
    }
    return nPlanet;
}
// PC 0x00563B00  Xbox 0x001651D0
BOOL CSWPartyTable::GetPlanetSelectable(unsigned long nPlanet)
{
    if (nPlanet < 16)
    {
        return m_abPlanetSelectable[nPlanet];
    }
    return FALSE;
}
// PC 0x00563B20  Xbox 0x001651F0
int CSWPartyTable::SetPlanetAvailable(unsigned long nPlanet, BOOL bAvailable)
{
    if (nPlanet < 16)
    {
        m_abPlanetAvailable[nPlanet] = bAvailable;
    }
    return nPlanet;
}
// PC 0x00563B40  Xbox 0x00165210
BOOL CSWPartyTable::GetPlanetAvailable(unsigned long nPlanet)
{
    if (nPlanet < 16)
    {
        return m_abPlanetAvailable[nPlanet];
    }
    return FALSE;
}
// PC 0x00563B60  Xbox 0x00165230
int CSWPartyTable::SetSelectedPlanet(int nPlanet)
{
    if (nPlanet >= 0 && nPlanet < 16 && m_abPlanetAvailable[nPlanet] &&
        m_abPlanetSelectable[nPlanet])
    {
        m_nSelectedPlanet = nPlanet;
    }
    return nPlanet;
}
// PC 0x00563B90  Xbox 0x00165260
void CSWPartyTable::AutoLevelUpNPCs()
{
    for (int i = 0; i < m_nNumMembers; i++)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(
            m_aoidNPC[m_anMembers[i]]);
        if (pCreature != NULL && pCreature->m_pStats->CanLevelUp())
        {
            pCreature->m_pStats->AutoLevelup(TRUE);
        }
    }
}
// PC 0x00563BF0  Xbox 0x001652C0
int CSWPartyTable::GetTotalPlayedSeconds()
{
    FILETIME ftNow;
    GetSystemTimeAsFileTime(&ftNow);

    __int64 nNow = ftNow.dwLowDateTime | ((__int64)ftNow.dwHighDateTime << 32);
    __int64 nElapsed = nNow - g_nCurrentSessionStartFILETIME;
    if (nElapsed < 0)
    {
        nElapsed = 0;
    }
    return m_nPlayedSeconds + (nElapsed + 5000000) / 10000000ui64;
}
// PC 0x00563C60  Xbox 0x00165330
void CSWPartyTable::UnstealthParty(int nStealthModeValue)
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSPlayer* pPlayer = pServerExoApp->GetClientObjectByObjectId(
        pServerExoApp->GetPlayerCreatureId());
    if (pPlayer != NULL)
    {
        OBJECT_ID oidCreature = pPlayer->m_oidPCObject;
        CSWSCreature* pCreature =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                oidCreature);
        if (pCreature != NULL)
        {
            pCreature->SetActivity(CSWSCreature::ACTIVITY_STEALTH, FALSE, nStealthModeValue);
        }
    }

    for (unsigned char nMember = 0; nMember < m_nNumMembers; nMember++)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSCreature* pMember = pServer->GetCreatureByGameObjectID(
            m_aoidNPC[m_anMembers[nMember]]);
        if (pMember != NULL)
        {
            pMember->SetActivity(CSWSCreature::ACTIVITY_STEALTH, FALSE, nStealthModeValue);
        }
    }
}
// PC 0x00563CF0  Xbox 0x001653C0
int CSWPartyTable::ResetCurrentSessionStartTime()
{
    FILETIME ftNow;
    GetSystemTimeAsFileTime(&ftNow);
    g_nCurrentSessionStartFILETIME =
        ftNow.dwLowDateTime | ((__int64)ftNow.dwHighDateTime << 32);
    return ftNow.dwLowDateTime;
}
// PC 0x00563D20  Xbox 0x001653F0
CSWPartyTable::CSWPartyTable()
{
    m_pPartyItems = NULL;
    m_pPartyJournal = NULL;
#ifdef _XBOX
    m_nGold = 0;
    m_nGameInProgress = 0;
    m_nControlledNPC = -1;
    m_nXPPool = 0;
    m_nReturnFlag = 1;
    m_nReturnStrref = 32179;
    m_nReturnTitleStrref = 42120;
    m_nPlayedSeconds = 0;
    m_bSkipPartyPositioning = FALSE;

    for (int i = 0; i < 16; i++)
    {
        m_abPlanetAvailable[i] = 0;
        m_abPlanetSelectable[i] = 0;
    }

    m_nSelectedPlanet = -1;
    m_bSoloMode = FALSE;
#endif
    ClearTable();
}
// PC 0x00563D40  Xbox 0x00165480
CSWPartyTable::~CSWPartyTable()
{
    if (m_pPartyItems != NULL)
    {
        delete m_pPartyItems;
        m_pPartyItems = NULL;
    }

    if (m_pPartyJournal != NULL)
    {
        delete m_pPartyJournal;
        m_pPartyJournal = NULL;
    }
}
// PC 0x00563D90  Xbox 0x001654D0
void CSWPartyTable::SaveJournal(CResGFF* pRes, CResStruct* pStruct)
{
    CSWSJournal* pJournal = GetPartyJournal();
    if (pJournal != NULL && pJournal->m_lstEntries.num != 0)
    {
        CResList lstEntries;
        CResStruct stEntry;

        pRes->WriteFieldINT(pStruct, g_nJournalSortType, "JNL_SortOrder");
        pRes->AddList(&lstEntries, pStruct, "JNL_Entries");
        for (int i = 0; i < pJournal->m_lstEntries.num; i++)
        {
            pRes->AddListElement(&stEntry, &lstEntries, 0);
            pRes->WriteFieldCExoString(
                &stEntry, pJournal->m_lstEntries.element[i].m_sPlotID,
                "JNL_PlotID");
            pRes->WriteFieldINT(&stEntry,
                                pJournal->m_lstEntries.element[i].m_nState,
                                "JNL_State");
            pRes->WriteFieldDWORD(&stEntry,
                                  pJournal->m_lstEntries.element[i].m_nDate,
                                  "JNL_Date");
            pRes->WriteFieldDWORD(&stEntry,
                                  pJournal->m_lstEntries.element[i].m_nTime,
                                  "JNL_Time");
        }
    }
}
// PC 0x00563E80  Xbox 0x001655C0
void CSWPartyTable::SaveMember(int nNPC, BOOL bClearActions)
{
    if (nNPC >= 0 && nNPC < 9)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pCreature =
            pServerExoApp->GetCreatureByGameObjectID(m_aoidNPC[nNPC]);
        if (pCreature != NULL)
        {
            if (bClearActions)
            {
                pCreature->ClearAllActions(TRUE);
            }

            CExoString sFilename = GetFilename(nNPC);
            CResGFF* pGFF = NULL;
            pGFF = new CResGFF;
            CResStruct stTop;
            pGFF->CreateGFFFile(&stTop, "UTC ", "V2.0");
            pCreature->SaveCreature(pGFF, &stTop);

            CExoString sPath = CExoString("GAMEINPROGRESS:") + sFilename;
            {
                CExoString sFile(sPath.CStr());
                pGFF->WriteGFFFile(sFile, RESTYPE_UTC);
            }
            delete pGFF;
        }
    }
}
// PC 0x00564030  Xbox 0x00165760
void CSWPartyTable::UpdateInventory(BOOL bClearItems)
{
    if (m_pPartyItems != NULL)
    {
        CResGFF* pGFF = new CResGFF;
        CResStruct stTop;
        CResStruct stItem;
        CResList lstItems;
        pGFF->CreateGFFFile(&stTop, "INV ", "V2.0");
        pGFF->AddList(&lstItems, &stTop, "ItemList");

        for (unsigned long nItem = 0; nItem < m_pPartyItems->m_lstItems.num;
             nItem++)
        {
            CSWSItem* pItem = m_pPartyItems->ItemListGetItem(nItem);
            if (pItem != NULL &&
                pGFF->AddListElement(&stItem, &lstItems, 0))
            {
                pItem->SaveItem(pGFF, &stItem);
            }
        }

        CExoString sPath("GAMEINPROGRESS:INVENTORY");
        pGFF->WriteGFFFile(sPath.CStr(), 0);
        if (bClearItems)
        {
            m_pPartyItems->ClearItems();
        }
        delete pGFF;
    }
}
// PC 0x005641E0  Xbox 0x00165910
void CSWPartyTable::TransferInventory(CSWSCreature* pCreature)
{
    CSWSItem* pItem;
    if (pCreature != NULL)
    {
        int nOldValue = pCreature->m_bInParty;
        pCreature->SetInParty(FALSE, FALSE);
        m_nGold += pCreature->GetGold();
        CItemRepository* pItems = pCreature->GetItemRepository(TRUE);
        pCreature->SetInParty(nOldValue, FALSE);

        if (m_pPartyItems == NULL)
        {
            m_pPartyItems = new CItemRepository(
                g_pAppManager->GetServerExoApp()->GetPlayerCreatureId(), TRUE);
        }
        for (unsigned long i = 0; i < pItems->m_lstItems.num; i++)
        {
            pItem = pItems->ItemListGetItem(i);
            if (pItem != NULL)
            {
                pItem->SetPossessor(CGameObjectArray::MAXCHAROBJID, FALSE, FALSE,
                                    OBJECT_INVALID);
                m_pPartyItems->AddItem(&pItem, TRUE, FALSE, TRUE);
            }
        }
        pItems->ClearItems();
    }
}
#ifndef _XBOX
BOOL CSWPartyTable::AddNPC(int nNPC, CSWSCreature* pCreature)  // PC 0x00564300  Xbox 0x00165A30
{
    if (nNPC < 0 || nNPC >= MAX_NPCS)
    {
        return FALSE;
    }
    if (pCreature == NULL || m_abNPCAvailable[nNPC])
    {
        return FALSE;
    }

    m_abNPCAvailable[nNPC] = TRUE;
    TransferInventory(pCreature);

    int nBaseXP = 0;
    float fPercent = 1.0f;
    int nPercentXP;
    BOOL bFound;
    {
        CExoString sColumn("PercentXP");
        CTwoDimArrays* p2DArrays = g_pRules->Get2DArrays();
        EXOXBOXASSERT(p2DArrays->m_pNPC);
        C2DA* pNPCTable = p2DArrays->m_pNPC;
        bFound = pNPCTable->GetINTEntry(nNPC, sColumn, &nPercentXP);
    }
    if (bFound && nPercentXP != 0)
    {
        fPercent = nPercentXP * 0.01f;
    }
    int nXPPool = m_nXPPool;
    int nPoolXP = (int)(nXPPool * fPercent);

    int nLevel = 1;
    if (pCreature->GetStats()->GetLevel(FALSE) >= 1)
    {
        int nNextLevelXP = 1000;
        do
        {
            nBaseXP += nNextLevelXP - 1000;
            nLevel++;
            nNextLevelXP += 1000;
        } while (nLevel <= pCreature->GetStats()->GetLevel(FALSE));
    }
    if (nBaseXP <= nPoolXP)
    {
        pCreature->m_nJoiningXP = 0;
    }
    else
    {
        pCreature->m_nJoiningXP = nBaseXP - nPoolXP;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pPlayer = pServerExoApp->GetCreatureByGameObjectID(
        pServerExoApp->GetPlayerCreatureId());
    if (pPlayer != NULL && pPlayer->GetFaction() != NULL)
    {
        pPlayer->GetFaction()->AddMember(pCreature->GetId(), FALSE);
    }
    pCreature->GetStats()->SetMovementRate(0);

    CExoString sPath;
    sPath.Format("GAMEINPROGRESS:%s", GetFilename(nNPC));
    CResGFF* pGFF = new CResGFF;
    CResStruct stTop;
    pGFF->CreateGFFFile(&stTop, "UTC ", "V2.0");
    pCreature->SaveCreature(pGFF, &stTop);
    return pGFF->WriteGFFFile(sPath.CStr(), RESTYPE_UTC);
}
#endif
int CSWPartyTable::AddNPC(int nNPC, const CExoString& sTemplate)  // PC 0x005645F0  Xbox 0x00165D40
{
    if (nNPC < 0 || nNPC >= 9 || m_abNPCAvailable[nNPC])
    {
        return 0;
    }

    CSWSCreature* pCreature = new CSWSCreature(OBJECT_INVALID, FALSE);
    CResRef cResRef(sTemplate);
    if (!pCreature->LoadFromTemplate(cResRef, FALSE))
    {
        delete (CSWSObject*)pCreature;
        return 0;
    }

    int nResult = AddNPC(nNPC, pCreature);
    delete (CSWSObject*)pCreature;
    return nResult;
}
// PC 0x005646D0  Xbox 0x00165E40
BOOL CSWPartyTable::RemoveNPC(int nNPC)
{
    if (nNPC < 0)
    {
        return FALSE;
    }

    if (nNPC >= 9)
    {
        return FALSE;
    }

    if (!m_abNPCAvailable[nNPC])
    {
        return FALSE;
    }

    m_abNPCAvailable[nNPC] = FALSE;
    return TRUE;
}
// PC 0x00564700  Xbox 0x00165E70
OBJECT_ID CSWPartyTable::GetNPCObject(int nNPC, BOOL bLoad, BOOL bResurrect)
{
    if (nNPC >= 0 && nNPC < 9 && m_abNPCAvailable[nNPC])
    {
        if (m_aoidNPC[nNPC] != OBJECT_INVALID)
        {
            return m_aoidNPC[nNPC];
        }
        if (bLoad)
        {
            CSWSCreature* pCreature = new CSWSCreature(OBJECT_INVALID, FALSE);
            AddGameInProgress();
            bool bFailed = pCreature->LoadFromTemplate(GetFilename(nNPC), FALSE) == 0;
            if (bFailed)
            {
                delete pCreature;
                return OBJECT_INVALID;
            }
            RemoveGameInProgress();

            if (bResurrect && pCreature->GetCurrentHitPoints(FALSE) <= 0)
            {
                pCreature->m_bRaiseable = TRUE;
                CGameEffect* pEffect = new CGameEffect(TRUE);
                pEffect->m_nType = CSWSEffectListHandler::EFFECT_RESURRECTION;
                pEffect->m_nSubType =
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS |
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
                pCreature->ApplyEffect(pEffect, FALSE, FALSE);
            }
            m_aoidNPC[nNPC] = pCreature->GetId();
            return pCreature->GetId();
        }
    }
    return OBJECT_INVALID;
}
// PC 0x005648C0  Xbox 0x00166040
void CSWPartyTable::SaveTableInfo(const CExoString& sAlias)
{
    CExoString sFile;
    CResGFF* pGFF = NULL;
    unsigned int nPlanetMask = 0;
    pGFF = new CResGFF;
    EXOXBOXASSERT(pGFF);
    CResStruct stEntry;
    CResStruct stTop;
    CResList lstItems;

    BOOL bCreated =
        pGFF->CreateGFFFile(&stTop, "PT  ", "V2.0");
    if (bCreated == TRUE)
    {
        sFile = sAlias + "\\" + "PARTYTABLE";
        m_nPlayedSeconds = GetTotalPlayedSeconds();
        ResetCurrentSessionStartTime();

        pGFF->WriteFieldDWORD(&stTop, m_nGold, "PT_GOLD");
        pGFF->WriteFieldINT(&stTop, m_nXPPool, "PT_XP_POOL");
        pGFF->WriteFieldDWORD(&stTop, m_nPlayedSeconds, "PT_PLAYEDSECONDS");
        pGFF->WriteFieldINT(&stTop, m_nControlledNPC, "PT_CONTROLLED_NPC");
        BOOL bSoloMode = m_bSoloMode;
        pGFF->WriteFieldBYTE(&stTop, bSoloMode, "PT_SOLOMODE");
#ifndef _XBOX
        BOOL bCheatUsed = m_bCheatUsed;
        pGFF->WriteFieldBYTE(&stTop, bCheatUsed, "PT_CHEAT_USED");
#endif
        pGFF->WriteFieldBYTE(&stTop, m_nNumMembers, "PT_NUM_MEMBERS");

        pGFF->AddList(&lstItems, &stTop, "PT_MEMBERS");
        for (int nMember = 0; nMember < m_nNumMembers; nMember++)
        {
            BOOL bLeader = m_anMembers[nMember] == m_nLeader;
            pGFF->AddListElement(&stEntry, &lstItems, 0);
            pGFF->WriteFieldINT(&stEntry, m_anMembers[nMember], "PT_MEMBER_ID");
            pGFF->WriteFieldBYTE(&stEntry, bLeader, "PT_IS_LEADER");
        }

        pGFF->AddList(&lstItems, &stTop, "PT_AVAIL_NPCS");
        for (int nNPC = 0; nNPC < MAX_NPCS; nNPC++)
        {
            pGFF->AddListElement(&stEntry, &lstItems, 0);
            pGFF->WriteFieldBYTE(&stEntry, m_abNPCAvailable[nNPC],
                                 "PT_NPC_AVAIL");
            pGFF->WriteFieldBYTE(&stEntry, m_anNPCSelectability[nNPC],
                                 "PT_NPC_SELECT");
        }
        pGFF->WriteFieldINT(&stTop, m_nAIState, "PT_AISTATE");
        pGFF->WriteFieldINT(&stTop, m_nFollowState, "PT_FOLLOWSTATE");

        for (int nPlanet = 0; nPlanet < GALAXY_MAP_NUM_POINTS; nPlanet++)
        {
            if (m_abPlanetAvailable[nPlanet])
            {
                nPlanetMask |= 1 << nPlanet;
            }
            if (m_abPlanetSelectable[nPlanet])
            {
                nPlanetMask |= 1 << (nPlanet + GALAXY_MAP_SELECTABLE_SHIFT);
            }
        }
        pGFF->AddStructToStruct(&stEntry, &stTop, "GlxyMap", 0);
        pGFF->WriteFieldDWORD(&stEntry, GALAXY_MAP_NUM_POINTS, "GlxyMapNumPnts");
        pGFF->WriteFieldDWORD(&stEntry, nPlanetMask, "GlxyMapPlntMsk");
        pGFF->WriteFieldINT(&stEntry, m_nSelectedPlanet, "GlxyMapSelPnt");

        pGFF->AddList(&lstItems, &stTop, "PT_PAZAAKCARDS");
        for (int nCard = 0; nCard < PAZAAK_CARD_COUNT; nCard++)
        {
            pGFF->AddListElement(&stEntry, &lstItems, 0);
            pGFF->WriteFieldINT(&stEntry, m_anPazaakCards[nCard],
                                "PT_PAZAAKCOUNT");
        }
#ifndef _XBOX
        pGFF->AddListElement(&stEntry, &lstItems, 0);
        BOOL bPazaakCheatUsed = m_bCheatUsed;
        pGFF->WriteFieldBYTE(&stEntry, bPazaakCheatUsed, "PT_PAZAAKCOUNT");
#endif

        pGFF->AddList(&lstItems, &stTop, "PT_PAZSIDELIST");
        for (int nSide = 0; nSide < PAZAAK_SIDE_DECK_SIZE; nSide++)
        {
            pGFF->AddListElement(&stEntry, &lstItems, 0);
            pGFF->WriteFieldINT(&stEntry, m_anPazaakSideDeck[nSide],
                                "PT_PAZSIDECARD");
        }

        CGuiInGame* pInGameGui =
            g_pAppManager->GetClientExoApp()->GetInGameGui();
        pGFF->WriteFieldVOID(&stTop, pInGameGui->m_aTutorialWindowsShown,
                             sizeof(pInGameGui->m_aTutorialWindowsShown),
                             "PT_TUT_WND_SHOWN");
        int nLastGuiPanel =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nLastGuiPanel;
        pGFF->WriteFieldINT(&stTop, nLastGuiPanel, "PT_LAST_GUI_PNL");

        pGFF->AddList(&lstItems, &stTop, "PT_FB_MSG_LIST");
        SFeedbackMessage* pMessages =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->GetMessageBuffer();
        for (int nMessage = 0;
             nMessage < g_pAppManager->GetClientExoApp()->GetInGameGui()
                            ->GetMessageBufferSize();
             nMessage++)
        {
            pGFF->AddListElement(&stEntry, &lstItems, 0);
            pGFF->WriteFieldCExoString(&stEntry, pMessages[nMessage].m_sMessage,
                                       "PT_FB_MSG_MSG");
            pGFF->WriteFieldDWORD(&stEntry, pMessages[nMessage].m_nType,
                                  "PT_FB_MSG_TYPE");
            pGFF->WriteFieldBYTE(&stEntry, pMessages[nMessage].m_nColor,
                                 "PT_FB_MSG_COLOR");
        }

        pGFF->AddList(&lstItems, &stTop, "PT_DLG_MSG_LIST");
        CGuiInGameDialogMessage* pDialog =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pDialogBuffer;
        for (int nDialog = 0;
             nDialog < (int)g_pAppManager->GetClientExoApp()->GetInGameGui()
                           ->m_nDialogBufferSize;
             nDialog++, pDialog++)
        {
            pGFF->AddListElement(&stEntry, &lstItems, 0);
            pGFF->WriteFieldCExoString(&stEntry, pDialog->m_sSpeaker,
                                       "PT_DLG_MSG_SPKR");
            pGFF->WriteFieldCExoString(&stEntry, pDialog->m_sMessage,
                                       "PT_DLG_MSG_MSG");
        }

        pGFF->AddList(&lstItems, &stTop, "PT_COST_MULT_LIST");
        for (int nBaseItem = 0;
             nBaseItem < g_pRules->m_pBaseItemArray->m_nNumBaseItems; nBaseItem++)
        {
            pGFF->AddListElement(&stEntry, &lstItems, 0);
            float fCostMultiplier =
                g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem)->m_fCostMultiplier;
            pGFF->WriteFieldFLOAT(&stEntry, fCostMultiplier, "PT_COST_MULT_VALUE");
        }

        SaveJournal(pGFF, &stTop);
        pGFF->WriteGFFFile(sFile, 0);
    }

    if (sAlias == "REBOOTDATA:")
    {
        g_pExoResMan->CreateSignatureFile(sFile, 0, 0, 0);
    }
    if (pGFF != NULL)
    {
        delete pGFF;
    }
}
// PC 0x00566600  Xbox 0x00167D20
void CSWPartyTable::GivePlotXP(const CExoString& sPlotID, int nPercent)
{
    int nXP = 0;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pPlotXP);
    C2DA* pPlot2DA = p2DArrays->m_pPlotXP;
    if (pPlot2DA != NULL)
    {
        {
            CExoString sColumn("XP");
            pPlot2DA->GetINTEntry(sPlotID, sColumn, &nXP);
        }
        int nGiven = (int)ceil(nPercent * nXP * 0.01f);
        if (nGiven > 0)
        {
            DistributeExperience(nGiven, TRUE);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateStatus(
                2, nGiven);
        }
    }
}

// Dead code: not in the PC executable
int CSWPartyTable::GetTotalPotentialLevels()
{
    int nTotalLevels = 0;
    for (int i = 0; i < m_nNumMembers; i++)
    {
        CSWSCreature* pMember = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            m_aoidNPC[m_anMembers[i]]);
        if (pMember != NULL)
        {
            nTotalLevels += pMember->m_pStats->GetPotentialLevel();
        }
    }
    return nTotalLevels;
}

// Dead code: not in the PC executable
int CSWPartyTable::GetTotalEffectiveCRForPotentialLevels()
{
    int nTotalCR = 0;
    for (int i = 0; i < m_nNumMembers; i++)
    {
        CSWSCreature* pMember = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            m_aoidNPC[m_anMembers[i]]);
        if (pMember != NULL)
        {
            nTotalCR += pMember->m_pStats->GetEffectiveCRForPotentialLevel();
        }
    }
    return nTotalCR;
}
// PC 0x005666E0  Xbox 0x00167E10
void CSWPartyTable::GivePlotXP(unsigned long nPlotIndex, int nPercent)
{
    int nXP = 0;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pPlotXP);
    C2DA* pPlot2DA = p2DArrays->m_pPlotXP;
    if (pPlot2DA != NULL)
    {
        {
            CExoString sColumn("XP");
            pPlot2DA->GetINTEntry(nPlotIndex, sColumn, &nXP);
        }
        int nGiven = (int)ceil(nPercent * nXP * 0.01f);
        if (nGiven > 0)
        {
            DistributeExperience(nGiven, TRUE);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateStatus(
                2, nGiven);
        }
    }
}

inline OBJECT_ID CSWSPlayer::GetPCObject() { return m_oidPCObject; }
// PC 0x005667C0  Xbox 0x00167F00
BOOL CSWPartyTable::SwitchPlayerCharacter(int nNPC)
{
    CExoString sPath;
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSPlayer* pPlayer =
        (CSWSPlayer*)pServerExoApp->GetPlayerList()->GetHead();
    CSWSCreature* pCurrent =
        pServerExoApp->GetCreatureByGameObjectID(pPlayer->GetPCObject());
    CSWSArea* pArea = pCurrent->GetArea();
    BOOL bMoved = TRUE;
    Vector vPosition;
    Vector vOrientation;
    CSWSCreature* pTarget = NULL;
    int nNewControlled;

    if (nNPC == -1)
    {
        if (m_nControlledNPC == NPC_PLAYER)
        {
            return TRUE;
        }

        CSWSCreature* pOldPlayer = pServerExoApp->GetPlayerCreature();
        pOldPlayer->GetStats()->m_bIsPC = FALSE;
        pOldPlayer->m_bPlayerCharacter = FALSE;
        SaveMember(m_nControlledNPC, FALSE);

        pTarget = new CSWSCreature(OBJECT_INVALID, FALSE);
        AddGameInProgress();
        if (!pTarget->LoadFromTemplate("PC", FALSE))
        {
            delete pTarget;
            return FALSE;
        }
        RemoveGameInProgress();
        vPosition = pCurrent->m_vPosition;
        vOrientation = pCurrent->m_vOrientation;
        KillNPCObject(m_nControlledNPC, TRUE);
        nNewControlled = -1;
    }
    else if (GetIsNPCAvailable(nNPC))
    {
        if (m_nControlledNPC == nNPC)
        {
            return TRUE;
        }

        if (m_nControlledNPC == NPC_PLAYER)
        {
            sPath = "GAMEINPROGRESS:PC";
            CResGFF* pGFF;
            {
                CResStruct stTop;
                pGFF = new CResGFF;
                pGFF->CreateGFFFile(&stTop, "UTC ", "V2.0");
                pCurrent->SaveCreature(pGFF, &stTop);
            }
            if (!pGFF->WriteGFFFile(sPath.CStr(), RESTYPE_UTC))
            {
                return FALSE;
            }
        }
        else
        {
            OBJECT_ID oidOldPlayer = pServerExoApp->GetPlayerCreatureId();
            CSWSCreature* pOldPlayer =
                pServerExoApp->GetCreatureByGameObjectID(oidOldPlayer);
            pOldPlayer->GetStats()->m_bIsPC = FALSE;
            pOldPlayer->m_bPlayerCharacter = FALSE;
            SaveMember(m_nControlledNPC, FALSE);
        }

        pTarget = pServerExoApp->GetCreatureByGameObjectID(GetNPCObject(nNPC, FALSE, TRUE));
        if (pTarget == NULL)
        {
            pTarget = pServerExoApp->GetCreatureByGameObjectID(
                GetNPCObject(nNPC, TRUE, TRUE));
            vPosition = pCurrent->m_vPosition;
            vOrientation = pCurrent->m_vOrientation;
        }
        else
        {
            bMoved = FALSE;
        }

        if (m_nControlledNPC == NPC_PLAYER)
        {
            CSWCCreature* pClientCreature = pCurrent->GetClientCreature();
            if (pClientCreature != NULL)
            {
                pClientCreature->SetFadeState(CSWCObject::FADE_STATE_HIDDEN);
                pClientCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN, TRUE, 0, 0);
                pClientCreature->m_bFadeLocked = TRUE;
            }
            if (pCurrent != NULL)
            {
                delete pCurrent;
            }
        }
        else
        {
            KillNPCObject(m_nControlledNPC, TRUE);
        }
        nNewControlled = nNPC;
    }

    if (pTarget != NULL)
    {
        pClientExoApp->GetSWParty()->ClearParty();
        pTarget->SetInParty(TRUE, TRUE);
        pTarget->GetStats()->m_bIsPC = TRUE;
        pTarget->m_bPlayerCharacter = TRUE;
        CItemRepository* pItems = pTarget->GetItemRepository(TRUE);
        if (pItems != NULL)
        {
            for (unsigned long i = 0; i < pItems->GetNumItems(); i++)
            {
                CSWSItem* pItem = m_pPartyItems->ItemListGetItem(i);
                if (pItem != NULL)
                {
                    pItem->SetPossessor(pTarget->GetId(), FALSE, FALSE, OBJECT_INVALID);
                }
            }
        }
        if (bMoved)
        {
            pTarget->AddToArea(pArea, vPosition.m_fX, vPosition.m_fY,
                               vPosition.m_fZ, FALSE, FALSE);
            pTarget->SetOrientation(vOrientation);
        }
        pPlayer->m_oidPCObject = pTarget->m_nId;
        pPlayer->SetGameObject(pTarget);

        int nMember = m_nNumMembers - 1;
        while (nMember >= 0)
        {
            int nMemberNPC = m_anMembers[nMember];
            RemoveMember(nMemberNPC);
            KillNPCObject(nMemberNPC, TRUE);
            nMember--;
        }
        m_nControlledNPC = nNewControlled;
        return TRUE;
    }
    return FALSE;
}

#ifdef _XBOX
// PC 0x00565560  Xbox 0x00166C10
BOOL CSWPartyTable::RemoveMember(int nNPC)
{
    if (m_nControlledNPC == -1 && m_nNumMembers > 0 && nNPC >= 0 && nNPC < 9 &&
        m_abNPCAvailable[nNPC] != 0)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        OBJECT_ID oidNPC = GetNPCObject(nNPC, FALSE, TRUE);
        CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(oidNPC);
        if (pCreature != NULL)
        {
            pCreature->ClearAllEffects(FALSE);
        }

        for (int i = 0; i < m_nNumMembers; i++)
        {
            if (nNPC == m_anMembers[i])
            {
                for (int j = i + 1; j < m_nNumMembers; j++)
                {
                    m_anMembers[j - 1] = m_anMembers[j];
                }
                if (--m_nNumMembers == 0 && m_bSoloMode)
                {
                    m_bSoloMode = FALSE;
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x00563810  Xbox 0x00164EC0
BOOL CSWPartyTable::KillNPCObject(int nNPC, BOOL bFade)
{
    if (nNPC < 0 || nNPC >= 9)
    {
        return FALSE;
    }
    if (GetIsMember(nNPC))
    {
        return FALSE;
    }

    CSWSCreature* pCreature =
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            m_aoidNPC[nNPC]);
    m_aoidNPC[nNPC] = OBJECT_INVALID;
    if (pCreature != NULL)
    {
        if (bFade)
        {
            CSWCCreature* pClientCreature = pCreature->GetClientCreature();
            if (pClientCreature != NULL)
            {
                pClientCreature->SetFadeState(CSWCObject::FADE_STATE_HIDDEN);
                pClientCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN, 1, 0, 0);
                pClientCreature->m_bFadeLocked = TRUE;
            }
        }

        delete pCreature;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00564300  Xbox 0x00165A30
int CSWPartyTable::AddNPC(int nNPC, CSWSCreature* pCreature)
{
    if (nNPC < 0 || nNPC >= MAX_NPCS || pCreature == NULL || m_abNPCAvailable[nNPC] != 0)
    {
        return 0;
    }

    m_abNPCAvailable[nNPC] = 1;
    TransferInventory(pCreature);

    int nBaseXP = 0;
    float fPercent = 1.0f;
    int nPercentXP;
    BOOL bFound;
    {
        CExoString sColumn("PercentXP");
        CTwoDimArrays* p2DArrays = g_pRules->Get2DArrays();
        EXOXBOXASSERT(p2DArrays->m_pNPC);
        C2DA* pNPCTable = p2DArrays->m_pNPC;
        bFound = pNPCTable->GetINTEntry(nNPC, sColumn, &nPercentXP);
    }
    if (bFound && nPercentXP != 0)
    {
        fPercent = nPercentXP * 0.01f;
    }
    int nXPPool = m_nXPPool;
    int nPoolXP = (int)(nXPPool * fPercent);

    int nLevel = 1;
    if (pCreature->GetStats()->GetLevel(FALSE) >= 1)
    {
        int nNextLevelXP = 1000;
        do
        {
            nBaseXP += nNextLevelXP - 1000;
            nLevel++;
            nNextLevelXP += 1000;
        } while (nLevel <= pCreature->GetStats()->GetLevel(FALSE));
    }
    if (nBaseXP <= nPoolXP)
    {
        pCreature->m_nJoiningXP = 0;
    }
    else
    {
        pCreature->m_nJoiningXP = nBaseXP - nPoolXP;
    }

    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pPlayer = pServerExoApp->GetCreatureByGameObjectID(
        pServerExoApp->GetPlayerCreatureId());
    if (pPlayer != NULL && pPlayer->GetFaction() != NULL)
    {
        pPlayer->GetFaction()->AddMember(pCreature->GetId(), FALSE);
    }
    pCreature->GetStats()->SetMovementRate(0);

    CExoString sPath;
    sPath.Format("GAMEINPROGRESS:%s", GetFilename(nNPC));
    CResGFF* pGFF = new CResGFF;
    CResStruct stTop;
    pGFF->CreateGFFFile(&stTop, "UTC ", "V2.0");
    pCreature->SaveCreature(pGFF, &stTop);
    return pGFF->WriteGFFFile(sPath.CStr(), RESTYPE_UTC);
}
#endif
