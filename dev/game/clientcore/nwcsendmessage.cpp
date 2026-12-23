#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "nwmessage.h"
#include "gameobjectarray.h"

#include "netlayer.h"
#include "exobase.h"
#include "nwclass.h"
#include "swguiingame.h"
#include "nwccreaturestats.h"
#include "nwccreature.h"
#include "nwcitem.h"
#include "clientexoappinternal.h"

char cheatreturnvalue[256];

static BOOL s_bPlayAnimByIndex = TRUE;
CExoString g_returnCode;

#ifndef _XBOX
// Dead code: not in the PC executable
char* dm_setrace(char* szArgs)  // Xbox 0x00050A00
{
    unsigned short nRace;
    if (stricmp(szArgs, "human") == 0)
    {
        nRace = 6;
    }
    else if (stricmp(szArgs, "halforc") == 0)
    {
        nRace = 5;
    }
    else if (stricmp(szArgs, "elf") == 0)
    {
        nRace = 1;
    }
    else if (stricmp(szArgs, "halfling") == 0)
    {
        nRace = 3;
    }
    else if (stricmp(szArgs, "dwarf") == 0)
    {
        nRace = 0;
    }
    else if (stricmp(szArgs, "gnome") == 0)
    {
        nRace = 2;
    }
    else
    {
        nRace = atoi(szArgs);
    }

    CExoString sLabel;
    g_pRules->m_p2DArrays->m_pAppearance->GetCExoStringEntry(nRace, CExoString("LABEL"),
                                                             &sLabel);
    char* szResult = "Failure";
    if (sLabel.GetLength() >= 1)
    {
        CSWCCreature* pCreature = g_pAppManager->m_pClientExoApp->GetPlayerCreature();
        if (pCreature != NULL)
        {
            pCreature->GetStats()->m_nRace = nRace;
            szResult = "Success";
        }
    }
    return szResult;
}
#endif
#ifndef _XBOX
// Dead code: not in the PC executable
char* setvideomode(char* szArgs)
{
    int nWidth = 800;
    int nHeight = 600;
    int nBitsPerPixel = 32;
    int nRefreshRate = 60;
    sscanf(szArgs, "%i %i %i %i", &nWidth, &nHeight, &nBitsPerPixel, &nRefreshRate);

    DEVMODE cDevMode;
    memset(&cDevMode, 0, sizeof(cDevMode));
    cDevMode.dmSize = sizeof(cDevMode);
    for (unsigned long nMode = 0; EnumDisplaySettings(NULL, nMode, &cDevMode); nMode++)
    {
        if (cDevMode.dmPelsWidth == (unsigned long)nWidth &&
            cDevMode.dmPelsHeight == (unsigned long)nHeight &&
            cDevMode.dmBitsPerPel == (unsigned long)nBitsPerPixel &&
            cDevMode.dmDisplayFrequency == (unsigned long)nRefreshRate &&
            (g_pAppManager->m_pClientExoApp->GetAllowHighMonitorFrequency() ||
             (float)cDevMode.dmDisplayFrequency <=
                 (float)CClientExoAppInternal::VIDEO_MAX_STANDARD_REFRESH_RATE))
        {
            g_pAppManager->m_pClientExoApp->SetVideoMode(nMode);
            return "Success";
        }
        memset(&cDevMode, 0, sizeof(cDevMode));
        cDevMode.dmSize = sizeof(cDevMode);
    }
    return "Failure";
}
#endif

int equal(const Vector& vA, const Vector& vB);
// PC 0x00677410  Xbox 0x00050490
BOOL CSWCMessage::SendPlayerToServerMessage(unsigned char nMajor,
                                            unsigned char nMinor,
                                            unsigned char* pData,
                                            unsigned long nSize)
{
    unsigned long nLength;
    unsigned char* pMessage;

    if (nSize != 0)
    {
        nLength = nSize;
        pMessage = pData;
    }
    else
    {
        nLength = 3;
        pMessage = new unsigned char[3];
    }

    if (pMessage == NULL)
    {
        return FALSE;
    }

    pMessage[0] = 'p';
    pMessage[1] = nMajor;
    pMessage[2] = nMinor;
    int nResult =
        g_pAppManager->m_pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, pMessage, nLength, 0);
    if (nSize == 0)
    {
        delete[] pMessage;
    }
    return nResult;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerChat_Party(const CExoString& sMessage)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sMessage.GetLength() + 4, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sMessage, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHAT, CHAT_PARTY, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerChat_Shout(const CExoString& sMessage)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sMessage.GetLength() + 4, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sMessage, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHAT, CHAT_SHOUT, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerChat_Talk(const CExoString& sMessage)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sMessage.GetLength() + 4, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sMessage, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHAT, CHAT_TALK, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerChat_Tell(unsigned long nPlayerId, const CExoString& sMessage)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sMessage.GetLength() + 12, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(FALSE);
    WriteDWORD(nPlayerId, 32);
    WriteCExoString(sMessage, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHAT, CHAT_TELL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerChat_TellName(const CExoString& sName, const CExoString& sMessage)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sName.GetLength() + sMessage.GetLength() + 12, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(TRUE);
    WriteCExoString(sName, 32);
    WriteCExoString(sMessage, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHAT, CHAT_TELL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerChat_Whisper(const CExoString& sMessage)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sMessage.GetLength() + 4, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sMessage, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHAT, CHAT_WHISPER, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_MoveToArea(const CExoString& sArea, const Vector& vPosition)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(64, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sArea, 32);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_MOVE_TO_AREA, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_PlayerPathfindRule(unsigned char nRule)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(64, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nRule, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_PLAYER_PATHFIND_RULE, pBuffer, nSize);
}

// PC 0x00677490  Xbox 0x00050510
BOOL CSWCMessage::SendPlayerToServerModule_ModuleLoaded()
{
    return SendPlayerToServerMessage(MESSAGE_MODULE, CSWSMessage::MODULE_LOADED, NULL, 0);
}
// PC 0x006774E0  Xbox 0x00050560
#ifdef _XBOX
BOOL CSWCMessage::SendPlayerToServerModule_SaveGame(unsigned long nSlot,
                                                   const CExoString& sName)
#else
BOOL CSWCMessage::SendPlayerToServerModule_SaveGame(unsigned long nSlot,
                                                    const CExoString& sName,
                                                    const CExoString& sPath)
#endif
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(0x80, RECIPIENT_UNSPECIFIED, TRUE);
    WriteDWORD(nSlot, 32);
    WriteCExoString(sName, 32);
#ifndef _XBOX
    WriteCExoString(sPath, 32);
#endif
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_MODULE, CSWSMessage::MODULE_SAVE_GAME, pBuffer, nSize);
}
// PC 0x00677560  Xbox 0x000505D0
BOOL CSWCMessage::SendPlayerToServerModule_LoadGame(unsigned long nSlot,
                                                    const CExoString& sName,
                                                    const CExoString& sPath)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(0x80, RECIPIENT_UNSPECIFIED, TRUE);
    WriteDWORD(nSlot, 32);
    WriteCExoString(sName, 32);
    WriteCExoString(sPath, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_MODULE, CSWSMessage::MODULE_LOAD_GAME, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerModule_RunModule()
{
    return SendPlayerToServerMessage(MESSAGE_MODULE, CSWSMessage::MODULE_RUN, NULL, 0);
}

// PC 0x006775E0  Xbox 0x00050650
BOOL CSWCMessage::SendPlayerToServerStatus_RequestStatus()
{
    return SendPlayerToServerMessage(MESSAGE_SERVER_STATUS, MESSAGE_SERVER_STATUS_STATUS, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearancePartVariation(OBJECT_ID oidCreature,
                                                                   unsigned char nPart,
                                                                   unsigned char nVariation)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(3, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR('V', 8);
    WriteOBJECTIDClient(oidCreature);
    WriteBYTE(nPart, 8);
    WriteBYTE(nVariation, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, GAME_OBJECT_UPDATE_RECORDS, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearanceHeadVariation(OBJECT_ID oidCreature,
                                                                   unsigned char nHead)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(2, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR('H', 8);
    WriteOBJECTIDClient(oidCreature);
    WriteBYTE(nHead, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, GAME_OBJECT_UPDATE_RECORDS, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearanceGender(OBJECT_ID oidCreature,
                                                            unsigned char nGender)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(2, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR('G', 8);
    WriteOBJECTIDClient(oidCreature);
    WriteBYTE(nGender, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, GAME_OBJECT_UPDATE_RECORDS, pBuffer, nSize);
}

// PC 0x00677630  Xbox 0x00050710
BOOL CSWCMessage::SendPlayerToServerGuiContainer_Close(
    OBJECT_ID oidContainer, BOOL bTakeAll)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, TRUE);
    WriteOBJECTIDClient(oidContainer);
    WriteBOOL(bTakeAll);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_CONTAINER, MESSAGE_GUI_CONTAINER_CLOSE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_AssociateCommand(OBJECT_ID oidAssociate, int nCommand)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidAssociate);
    WriteINT(nCommand, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_ASSOCIATE_COMMAND, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerSpellMemorize(unsigned char nMultiClass, unsigned long nSpell,
                                                  unsigned char nSpellSlot, unsigned char nDomainLevel,
                                                  unsigned char nMetaMagic)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nMultiClass, 8);
    WriteDWORD(nSpell, 32);
    WriteBYTE(nSpellSlot, 8);
    WriteBYTE(nDomainLevel, 8);
    WriteBYTE(nMetaMagic, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_MEMORIZE_SPELL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInventory_LearnScroll(OBJECT_ID oidItem)
{
    unsigned char* pBuffer;
    unsigned long nSize = 20;

    CreateWriteMessage(20, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, MESSAGE_INVENTORY_LEARN_SCROLL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerSpellUnMemorize(unsigned char nMultiClass,
                                                    unsigned char nSpellLevel,
                                                    unsigned char nSpellSlot)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(3, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nMultiClass, 8);
    WriteBYTE(nSpellLevel, 8);
    WriteBYTE(nSpellSlot, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_UNMEMORIZE_SPELL, pBuffer, nSize);
}

// PC 0x006776A0  Xbox 0x00050780
BOOL CSWCMessage::SendPlayerToServerInput_CastSpell(
    unsigned long nSpell, unsigned char nMultiClass, unsigned char nDomainLevel,
    unsigned char nMetaMagic, BOOL bCheat, const Vector& vTarget,
    OBJECT_ID oidTarget)
{
    float fLength;
    unsigned char nFlags = 0;
    unsigned long nSize = 4;
    unsigned char* pBuffer;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, TRUE);
    if (oidTarget != OBJECT_INVALID)
    {
        nFlags = 1;
    }
    fLength = vTarget.m_fX * vTarget.m_fX + vTarget.m_fY * vTarget.m_fY +
              vTarget.m_fZ * vTarget.m_fZ;
    if (fLength >= 0.00001f)
    {
        nFlags += 2;
    }
    if (bCheat)
    {
        nFlags += 4;
    }
    WriteDWORD(nSpell, 32);
    WriteBYTE(nMultiClass, 8);
    WriteBYTE(nDomainLevel, 8);
    WriteBYTE(nMetaMagic, 8);
    WriteBYTE(nFlags, 8);
    if (oidTarget != OBJECT_INVALID)
    {
        WriteOBJECTIDClient(oidTarget);
    }
    if (fLength >= 0.00001f)
    {
        WriteFLOAT(vTarget.m_fX, 1.0f, 32);
        WriteFLOAT(vTarget.m_fY, 1.0f, 32);
        WriteFLOAT(vTarget.m_fZ + 0.3f, 1.0f, 32);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CAST_SPELL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_CastSpellLikeAbility(unsigned long nSpell, unsigned char nCasterLevel,
                                                                 const Vector& vTarget,
                                                                 OBJECT_ID oidTarget)
{
    float fLength;
    unsigned char nFlags = 0;
    unsigned long nSize = 4;
    unsigned char* pBuffer;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    if (oidTarget != OBJECT_INVALID)
    {
        nFlags = 1;
    }
    fLength = vTarget.m_fX * vTarget.m_fX + vTarget.m_fY * vTarget.m_fY +
              vTarget.m_fZ * vTarget.m_fZ;
    if (fLength >= 0.00001f)
    {
        nFlags += 2;
    }
    WriteDWORD(nSpell, 32);
    WriteBYTE(nCasterLevel, 8);
    WriteBYTE(nFlags, 8);
    if (oidTarget != OBJECT_INVALID)
    {
        WriteOBJECTIDClient(oidTarget);
    }
    if (fLength >= 0.00001f)
    {
        WriteFLOAT(vTarget.m_fX, 1.0f, 32);
        WriteFLOAT(vTarget.m_fY, 1.0f, 32);
        WriteFLOAT(vTarget.m_fZ + 0.3f, 1.0f, 32);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_USE_TALENT, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_CancelAction(unsigned short nGroupId,
                                                       unsigned short nActionId)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteWORD(nGroupId, 16);
    WriteWORD(nActionId, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CANCEL_ACTION, pBuffer, nSize);
}

// PC 0x00677800  Xbox 0x000508F0
BOOL CSWCMessage::SendPlayerToServerInput_TogglePauseRequest()
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;

    if (pServerExoApp != NULL)
    {
        pServerExoApp->TogglePauseState(2);
    }
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_SetPauseRequest(BOOL bPause)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bPause);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_SET_PAUSE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_ExportRequest()
{
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_EXPORT_CHARACTER, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerStore_Close()
{
    return SendPlayerToServerMessage(MESSAGE_STORE, MESSAGE_STORE_CLOSE, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerStore_RequestBuy(OBJECT_ID oidItem, unsigned char nX,
                                                     unsigned char nY)
{
    unsigned char* pBuffer;
    unsigned long nSize = 6;

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    WriteBYTE(nX, 8);
    WriteBYTE(nY, 8);
    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        pItem->m_bAttached = TRUE;
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_STORE, MESSAGE_STORE_REQUEST_BUY, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerStore_RequestSell(OBJECT_ID oidItem)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        pItem->m_bAttached = TRUE;
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_STORE, MESSAGE_STORE_REQUEST_SELL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_MergeItem(OBJECT_ID oidItem, OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    WriteOBJECTIDClient(oidTarget);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_MERGE_ITEM, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_SplitItem(OBJECT_ID oidItem, int nCount)
{
    unsigned char* pBuffer;
    unsigned long nSize = 6;

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    WriteWORD(nCount, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_SPLIT_ITEM, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_CancelDisguise(OBJECT_ID oidCreature)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidCreature);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CANCEL_DISGUISE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGold_TransferGold(OBJECT_ID oidTarget, const Vector& vPosition,
                                                      int nGold)
{
    unsigned char* pBuffer;
    unsigned long nSize = 10;

    if (oidTarget == OBJECT_INVALID)
    {
        nSize = 22;
    }

    CreateWriteMessage(nSize, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidTarget);
    WriteINT(nGold, 32);
    if (oidTarget == OBJECT_INVALID)
    {
        WriteFLOAT(vPosition.m_fX, 1.0f, 32);
        WriteFLOAT(vPosition.m_fY, 1.0f, 32);
        WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GOLD_MAJOR, MESSAGE_GOLD_GIVE, pBuffer, nSize);
}

// PC 0x00677820  Xbox 0x00050910
BOOL CSWCMessage::SendPlayerToServerJournalMessage_QuestScreenOpen()
{
    unsigned char* pMessage = new unsigned char[3];
    if (pMessage == NULL)
    {
        return FALSE;
    }
    pMessage[0] = 112;
    pMessage[1] = 28;
    pMessage[2] = 10;
    int nResult =
        g_pAppManager->m_pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, pMessage, 3, 0);
    delete[] pMessage;
    return nResult;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerJournalMessage_QuestScreenClosed()
{
    return SendPlayerToServerMessage(MESSAGE_JOURNAL, CSWSMessage::JOURNAL_QUEST_SCREEN_CLOSE, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerJournalMessage_RequestAdd(const CExoString& sName,
                                                              const CExoString& sText)
{
    unsigned char* pBuffer;
    unsigned long nSize = sName.GetLength() + sText.GetLength() + 4;

    CreateWriteMessage(nSize, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sName, 32);
    WriteCExoString(sText, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_JOURNAL, CSWSMessage::JOURNAL_ADD_WORLD_ENTRY, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerJournalMessage_RequestDelete(int nIndex, BOOL bStrRef)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteINT(nIndex, 32);
    WriteBOOL(bStrRef);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_JOURNAL,
                                     CSWSMessage::JOURNAL_DELETE_WORLD_ENTRY, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGuiQuickbar_SetButton_Item(unsigned char nButton,
                                                               OBJECT_ID oidItem, int nProperty,
                                                               OBJECT_ID oidSecondaryItem)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(10, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nButton, 8);
    WriteBYTE(1, 8);
    WriteOBJECTIDClient(oidItem);
    WriteINT(nProperty, 32);
    if (oidSecondaryItem == OBJECT_INVALID)
    {
        WriteBOOL(FALSE);
    }
    else
    {
        WriteBOOL(TRUE);
        WriteOBJECTIDClient(oidSecondaryItem);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_QUICKBAR, MESSAGE_GUI_QUICKBAR_SET_BUTTON, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGuiQuickbar_SetButton_Spell(unsigned char nButton,
                                                                unsigned char nMultiClass,
                                                                unsigned long nSpell,
                                                                unsigned char nMetaMagic,
                                                                unsigned char nDomainLevel)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nButton, 8);
    WriteBYTE(QUICKBAR_ACTION_COMPOSITE, 8);
    WriteBYTE(nMultiClass, 8);
    WriteDWORD(nSpell, 32);
    WriteBYTE(nDomainLevel, 8);
    WriteBYTE(nMetaMagic, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_QUICKBAR, MESSAGE_GUI_QUICKBAR_SET_BUTTON, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGuiQuickbar_SetButton_SpellLikeAbility(unsigned char nButton,
                                                                           unsigned long nSpell,
                                                                           unsigned char nCasterLevel)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(7, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nButton, 8);
    WriteBYTE(QUICKBAR_ACTION_DWORD_BYTE, 8);
    WriteDWORD(nSpell, 32);
    WriteBYTE(nCasterLevel, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_QUICKBAR, MESSAGE_GUI_QUICKBAR_SET_BUTTON, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheatLevelUp()
{
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_LEVEL_UP, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerMapPinAdded(const Vector& vPosition, const CExoString& sNote)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sNote.GetLength() + 12, RECIPIENT_UNSPECIFIED, 1);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    WriteCExoString(sNote, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_MAP_PIN, MESSAGE_MAP_PIN_SET_MAP_PIN_AT, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerMapPinRemoved(int nMapPin)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteINT(nMapPin, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_MAP_PIN, MESSAGE_MAP_PIN_DESTROY_MAP_PIN, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerMapPinChanged(const Vector& vPosition, const CExoString& sNote,
                                                  int nMapPin)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sNote.GetLength() + 16, RECIPIENT_UNSPECIFIED, 1);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    WriteCExoString(sNote, 32);
    WriteINT(nMapPin, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_MAP_PIN, MESSAGE_MAP_PIN_CHANGE_PIN, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_GetObjectDebugInfo(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_DEBUG_INFO, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGuiPlayerDeath_Respawn()
{
    return SendPlayerToServerMessage(MESSAGE_DEATH_MAJOR, MESSAGE_DEATH_RESPAWN, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCharacterDownloadGimme()
{
    return SendPlayerToServerMessage(MESSAGE_CHARACTER_DOWNLOAD,
                                     MESSAGE_CHARACTER_DOWNLOAD_REQUEST, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerShutDownServer(BOOL bSave)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bSave);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_SHUTDOWN_SERVER, 0, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerPlayModuleCharacterList_Start()
{
    return SendPlayerToServerMessage(MESSAGE_PLAY_MODULE_CHARACTER_LIST,
                                     MESSAGE_PLAY_MODULE_CHARACTER_LIST_START, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerPlayModuleCharacterList_Stop()
{
    return SendPlayerToServerMessage(MESSAGE_PLAY_MODULE_CHARACTER_LIST,
                                     MESSAGE_PLAY_MODULE_CHARACTER_LIST_STOP, NULL, 0);
}

// PC 0x00677870  Xbox 0x00050960
BOOL CSWCMessage::SendPlayerToServerInput_GiveItem(OBJECT_ID oidItem,
                                                   OBJECT_ID oidTarget,
                                                   OBJECT_ID oidOwner,
                                                   int nStack)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(0x10, RECIPIENT_UNSPECIFIED, TRUE);
    WriteOBJECTIDClient(oidItem);
    WriteOBJECTIDClient(oidTarget);
    WriteOBJECTIDClient(oidOwner);
    WriteINT(nStack, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_GIVE_ITEM, pBuffer, nSize);
}
// PC 0x006778F0  Xbox 0x00051230
BOOL CSWCMessage::SendPlayerToServerArea_AreaLoaded()
{
    return SendPlayerToServerMessage(MESSAGE_AREA, MESSAGE_AREA_LOADED, NULL, 0);
}
#ifndef _XBOX
BOOL CSWCMessage::SendPlayerToServerCheat_Resurrect()  // PC 0x00677940  Xbox 0x000512D0
{
    CResRef cSound("HEAL_PLAYER");

    g_pExoSound->PlayOneShotSound(cSound, CExoSound::PRIORITY_GROUP_POWERED_ITEM, 0, 0, 0.0f, 0.0f);
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_RESURRECT, NULL, 0);
}
#endif
// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_ShowServerMem()
{
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_SHOW_SERVER_MEM, NULL, 0);
}
#ifndef _XBOX

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_Kill(OBJECT_ID oidTarget, OBJECT_ID oidKiller)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidTarget);
    WriteOBJECTIDClient(oidKiller);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_KILL, pBuffer, nSize);
}
#endif
BOOL CSWCMessage::SendPlayerToServerCheat_Invulnerability()  // PC 0x006779D0
{
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_INVULNERABILITY, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_ToggleCombatDebugging(BOOL bEnable)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bEnable);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_TOGGLE_COMBAT_DEBUGGING, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_ToggleMovementSpeedDebugging(BOOL bEnable)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bEnable);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT,
                                     MESSAGE_CHEAT_TOGGLE_MOVEMENT_SPEED_DEBUGGING, pBuffer, nSize);
}

// PC 0x00677A20  Xbox 0x00051450
BOOL CSWCMessage::SendPlayerToServerGuiInventory_Status(int nStatus)
{
    unsigned char* pBuffer;
    unsigned long nSize = 1;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, TRUE);
    WriteBYTE(nStatus == 1, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_INVENTORY, MESSAGE_GUI_INVENTORY_STATUS, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGuiCharacterSheet_Status(char nPanel, OBJECT_ID oidCreature)
{
    unsigned char* pBuffer;
    unsigned long nSize = 5;

    CreateWriteMessage(5, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR(nPanel, 8);
    WriteOBJECTIDClient(oidCreature);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_CHARACTER_SHEET,
                                     MESSAGE_GUI_CHARACTER_SHEET_STATUS, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_AlwaysRun(BOOL bAlwaysRun)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bAlwaysRun);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_ALWAYS_RUN, pBuffer, nSize);
}

// PC 0x00677A90  Xbox 0x000514C0
BOOL CSWCMessage::SendPlayerToServerInput_Attack(OBJECT_ID oidTarget,
                                                 unsigned short nAction)
{
    unsigned char* pBuffer = NULL;
    unsigned long nSize = 6;

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED, TRUE);
    WriteOBJECTIDClient(oidTarget);
    WriteWORD(nAction, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_ATTACK, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_UseFeat(unsigned short nFeat, unsigned short nSubFeat,
                                                  OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 18;

    CreateWriteMessage(18, RECIPIENT_UNSPECIFIED, 1);
    WriteWORD(nFeat, 16);
    WriteWORD(nSubFeat, 16);
    WriteOBJECTIDClient(oidTarget);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_USE_FEAT, pBuffer, nSize);
}

// PC 0x00677B10  Xbox 0x00051540
BOOL CSWCMessage::SendPlayerToServerInput_UseSkill(unsigned char nSkill,
                                                   unsigned char nUseType,
                                                   OBJECT_ID oidTarget,
                                                   const Vector& vTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 18;

    CreateWriteMessage(18, RECIPIENT_UNSPECIFIED, TRUE);
    WriteBYTE(nSkill, 8);
    WriteBYTE(nUseType, 8);
    WriteOBJECTIDClient(oidTarget);
    WriteFLOAT(vTarget.m_fX, 1.0f, 32);
    WriteFLOAT(vTarget.m_fY, 1.0f, 32);
    WriteFLOAT(vTarget.m_fZ, 1.0f, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_USE_SKILL, pBuffer, nSize);
}
// PC 0x00677BD0  Xbox 0x00051600
BOOL CSWCMessage::SendPlayerToServerInput_UseItem(OBJECT_ID oidItem,
                                                  unsigned char nPropertyIndex,
                                                  unsigned char nSubIndex,
                                                  OBJECT_ID oidTarget,
                                                  const Vector& vTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 21;

    CreateWriteMessage(21, RECIPIENT_UNSPECIFIED, TRUE);
    WriteOBJECTIDClient(oidItem);
    WriteBYTE(nPropertyIndex, 8);
    if (nSubIndex != 0xFF)
    {
        WriteBOOL(TRUE);
        WriteBYTE(nSubIndex, 8);
    }
    else
    {
        WriteBOOL(FALSE);
    }
    if (oidTarget != OBJECT_INVALID)
    {
        WriteBOOL(TRUE);
        WriteOBJECTIDClient(oidTarget);
    }
    else
    {
        WriteBOOL(FALSE);
    }
    Vector vZero;
    if (!equal(vTarget, vZero))
    {
        WriteBOOL(TRUE);
        WriteFLOAT(vTarget.m_fX, 1.0f, 32);
        WriteFLOAT(vTarget.m_fY, 1.0f, 32);
        WriteFLOAT(vTarget.m_fZ, 1.0f, 32);
    }
    else
    {
        WriteBOOL(FALSE);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_USE_ITEM, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_ToggleMode(unsigned char nMode, OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 1;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nMode, 8);
    if (nMode == CSWSCreature::MODE_COUNTERSPELL)
    {
        WriteOBJECTIDClient(oidTarget);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_TOGGLE_MODE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_Examine(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_EXAMINE, pBuffer, nSize);
}

// PC 0x00677D10  Xbox 0x00051730
BOOL CSWCMessage::SendPlayerToServerInput_UseObject(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, TRUE);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_USE_OBJECT, pBuffer, nSize);
}
// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerParty_Action(OBJECT_ID oidTarget,
                                                 int nAction)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, TRUE);
    WriteOBJECTIDClient(oidTarget);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    switch (nAction)
    {
    case 0:
        return SendPlayerToServerMessage(MESSAGE_PARTY, MESSAGE_PARTY_LEAVE, pBuffer, nSize);
    case 1:
        return SendPlayerToServerMessage(MESSAGE_PARTY, MESSAGE_PARTY_KICK, pBuffer, nSize);
    case 3:
        return SendPlayerToServerMessage(MESSAGE_PARTY, MESSAGE_PARTY_TRANSFER_LEADERSHIP, pBuffer, nSize);
    case 4:
        return SendPlayerToServerMessage(MESSAGE_PARTY, MESSAGE_PARTY_INVITE, pBuffer, nSize);
    case 5:
        return SendPlayerToServerMessage(MESSAGE_PARTY, MESSAGE_PARTY_IGNORE_INVITATION, pBuffer, nSize);
    case 6:
        return SendPlayerToServerMessage(MESSAGE_PARTY, MESSAGE_PARTY_ACCEPT_INVITATION, pBuffer, nSize);
    case 7:
        return SendPlayerToServerMessage(MESSAGE_PARTY, MESSAGE_PARTY_REJECT_INVITATION, pBuffer, nSize);
    case 8:
        return SendPlayerToServerMessage(MESSAGE_PARTY, MESSAGE_PARTY_GET_LIST, NULL, 0);
    }
    return FALSE;
}
// PC 0x00677D70  Xbox 0x00051790
BOOL CSWCMessage::SendPlayerToServerInput_ChangeDoorState(OBJECT_ID oidDoor,
                                                          unsigned short nState)
{
    unsigned char* pBuffer;
    unsigned long nSize = 6;

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED, TRUE);
    WriteOBJECTIDClient(oidDoor);
    WriteWORD(nState, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CHANGE_DOOR_STATE, pBuffer, nSize);
}
// PC 0x00677DE0  Xbox 0x00051800
BOOL CSWCMessage::SendPlayerToServerInput_UnlockObject(OBJECT_ID oidObject,
                                                       OBJECT_ID oidKey)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, TRUE);
    WriteOBJECTIDClient(oidObject);
    WriteOBJECTIDClient(oidKey);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_UNLOCK_OBJECT, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_LockObject(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_LOCK_OBJECT, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_PlayAnimation(OBJECT_ID oidTarget,
                                                        const Vector& vPosition,
                                                        unsigned short nAnimation)
{
    unsigned char* pBuffer;
    unsigned long nSize = 18;

    CreateWriteMessage(18, RECIPIENT_UNSPECIFIED, 1);
    WriteWORD(nAnimation, 16);
    WriteOBJECTIDClient(oidTarget);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_PLAY_ANIMATION, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_DriveControl(const Vector& vPosition,
                                                       unsigned short nOrientation,
                                                       unsigned char nSequence,
                                                       unsigned char nDirection)
{
    unsigned char* pBuffer;
    unsigned long nSize = 11;

    CreateWriteMessage(11, RECIPIENT_UNSPECIFIED, 1);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteWORD(nOrientation, 12);
    WriteBYTE(nSequence, 8);
    WriteBYTE(nDirection, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_DRIVE_CONTROL, pBuffer, nSize);
}

// PC 0x00677E50  Xbox 0x00051870
BOOL CSWCMessage::SendPlayerToServerInput_AbortDriveControl()
{
    unsigned char* pMessage = new unsigned char[3];
    if (pMessage == NULL)
    {
        return FALSE;
    }
    pMessage[0] = 112;
    pMessage[1] = 6;
    pMessage[2] = 33;
    int nResult =
        g_pAppManager->m_pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, pMessage, 3, 0);
    delete[] pMessage;
    return nResult;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_CancelGuiTimingEvent()
{
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CANCEL_GUI_TIMING_EVENT, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_WalkToWayPoint(OBJECT_ID oidArea, float fX, float fY,
                                                         float fZ, unsigned char nSequence, BOOL bRun,
                                                         BOOL bClientMoving, unsigned char nInputClass,
                                                         OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 18;

    CreateWriteMessage(18, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidArea);
    WriteFLOAT(fX, 1.0f, 32);
    WriteFLOAT(fY, 1.0f, 32);
    WriteFLOAT(fZ, 1.0f, 32);
    WriteBYTE(nSequence, 8);
    WriteBOOL(bRun);
    WriteBOOL(bClientMoving);
    WriteBYTE(nInputClass, 8);
    WriteOBJECTIDClient(oidTarget);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_WALK_TO_WAYPOINT, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_TurnOnSpot(const Vector& vOrientation)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteFLOAT(vOrientation.m_fX, 1.0f, 32);
    WriteFLOAT(vOrientation.m_fY, 1.0f, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CHANGE_FACING, pBuffer, nSize);
}

// PC 0x00677EA0  Xbox 0x000518C0
BOOL CSWCMessage::SendPlayerToServerInput_Dialog(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;

    if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nGlobalDialogState ==
        0)
    {
        unsigned long nSize = 4;
        CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, TRUE);
        WriteOBJECTIDClient(oidObject);
        if (!GetWriteMessage(&pBuffer, &nSize))
        {
            return FALSE;
        }
        return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_DIALOG, pBuffer, nSize);
    }
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_Rest()
{
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_REST, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_StopDragMode()
{
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_STOP_DRAG_MODE, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInventory_Drop(OBJECT_ID oidItem, float fX, float fY, float fZ)
{
    unsigned char* pBuffer;
    unsigned long nSize = 16;

    CreateWriteMessage(16, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    WriteFLOAT(fX, 1.0f, 32);
    WriteFLOAT(fY, 1.0f, 32);
    WriteFLOAT(fZ, 1.0f, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, INVENTORY_DROP, pBuffer, nSize);
}

// PC 0x00677F30  Xbox 0x00051950
BOOL CSWCMessage::SendPlayerToServerInventory_Equip(OBJECT_ID oidItem,
                                                    unsigned long nSlot)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, TRUE);
    WriteOBJECTIDClient(oidItem);
    WriteDWORD(nSlot, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, INVENTORY_EQUIP, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInventory_EquipToggle(OBJECT_ID oidItem,
                                                          OBJECT_ID oidSecondaryItem)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    if (oidSecondaryItem == OBJECT_INVALID)
    {
        WriteBOOL(FALSE);
    }
    else
    {
        WriteBOOL(TRUE);
        WriteOBJECTIDClient(oidSecondaryItem);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, MESSAGE_INVENTORY_EQUIP_PAIR, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInventory_Pickup(OBJECT_ID oidItem, OBJECT_ID oidContainer)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    WriteOBJECTIDClient(oidContainer);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, INVENTORY_PICKUP, pBuffer, nSize);
}

// PC 0x00677FA0  Xbox 0x00051BE0
BOOL CSWCMessage::SendPlayerToServerLogin_LoginLocalCharacter(
    unsigned char* pData, unsigned long nSize, BOOL bNewCharacter)
{
    unsigned long nLength;
    unsigned char* pBuffer;
    int nResult;

    nLength = nSize;
    CreateWriteMessage(nSize + 4, RECIPIENT_UNSPECIFIED, TRUE);
    WriteDWORD(nLength, 32);
    WriteVOIDPtr(pData, nLength);
    nResult = GetWriteMessage(&pBuffer, &nSize);
    if (nResult == 0)
    {
        return nResult;
    }
    if (!bNewCharacter)
    {
        return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_LOCAL_CHARACTER, pBuffer, nSize);
    }
    return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_LOCAL_CHARACTER_DATA, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerLogin_LoginServerCharacter(const CResRef& cResRef, BOOL bModuleCharacter,
                                                              BOOL bPlayModule)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(16, RECIPIENT_UNSPECIFIED, 1);
    WriteCResRef(cResRef, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    if (bModuleCharacter)
    {
        return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_MODULE_CHARACTER, pBuffer, nSize);
    }
    if (bPlayModule)
    {
        return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_SERVER_PLAYER_CHARACTER, pBuffer, nSize);
    }
    return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_SERVER_CHARACTER, pBuffer, nSize);
}

// PC 0x00678030  Xbox 0x00051C70
BOOL CSWCMessage::SendPlayerToServerLogin_LoginIFOCharacter()
{
    return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_DEFAULT_MODULE_CHARACTER, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerLogin_CharacterResponse(BOOL bSuccess)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bSuccess);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_LOGIN, MESSAGE_LOGIN_FINISH, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServer_RequestServerCharacterList()
{
    return SendPlayerToServerMessage(MESSAGE_CHARACTER_LIST, MESSAGE_CHARLIST_REQUEST, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServer_RequestCharacterListUpdate(unsigned char nType,
                                                                const CResRef& cResRef)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(17, RECIPIENT_UNSPECIFIED, 1);
    WriteBYTE(nType, 8);
    WriteCResRef(cResRef, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHARACTER_LIST, MESSAGE_CHARLIST_UPDATE_CHAR, pBuffer, nSize);
}

// PC 0x00678080  Xbox 0x00052760
BOOL CSWCMessage::SendPlayerToServerLogin_LoginLocalCharacter(
    const CResRef& cResRef, BOOL bNewCharacter)
{
    int nResult;
    CExoString sFileName;

    cResRef.CopyToString(sFileName);
    if (sFileName.CompareNoCase("test"))
    {
        sFileName = CExoString("LOCALVAULT:") + sFileName;
    }
    else
    {
        sFileName = CExoString("TEMP:") + sFileName;
    }

    CExoFile* pFile = new CExoFile(sFileName, RESTYPE_BIC, "rb");
    if (!pFile->FileOpened())
    {
        delete pFile;
        return FALSE;
    }

    unsigned long nSize = pFile->GetSize();
    unsigned char* pData = new unsigned char[nSize + 4];
    pFile->Read(pData, 1, nSize);
    delete pFile;
    nResult = SendPlayerToServerLogin_LoginLocalCharacter(pData, nSize,
                                                          bNewCharacter);
    delete[] pData;
    return nResult;
}

static inline unsigned char LevelUpAbilityScore(CSWCLevelUpStats* pStats, int nAbility)
{
    return pStats->m_aAbilities[nAbility];
}
// PC 0x00678280  Xbox 0x00052960
BOOL CSWCMessage::SendPlayerToServer_LevelUp(CSWCLevelUpStats* pOldStats,
                                             CSWCLevelUpStats* pNewStats)
{
    unsigned char* pBuffer;
    unsigned long nSize = 100;
    unsigned char nSkills;
    unsigned char nSkill;
    unsigned char nSpell;
    unsigned char i;
    BOOL bFound;

    CreateWriteMessage(100, RECIPIENT_UNSPECIFIED, TRUE);
    CSWCLevelUpStats& rNewStats = *pNewStats;
    WriteBYTE(rNewStats.GetClass(rNewStats.m_nClassCount - 1), 8);
    int nLevel = pNewStats->GetLevel();
    if (nLevel % 4 == 0)
    {
        if (LevelUpAbilityScore(pNewStats, 0) > pOldStats->m_aAbilities[0])
        {
            WriteBYTE(0, 8);
        }
        else if (LevelUpAbilityScore(pNewStats, 1) > pOldStats->m_aAbilities[1])
        {
            WriteBYTE(1, 8);
        }
        else if (LevelUpAbilityScore(pNewStats, 2) > pOldStats->m_aAbilities[2])
        {
            WriteBYTE(2, 8);
        }
        else if (LevelUpAbilityScore(pNewStats, 3) > pOldStats->m_aAbilities[3])
        {
            WriteBYTE(3, 8);
        }
        else if (LevelUpAbilityScore(pNewStats, 4) > pOldStats->m_aAbilities[4])
        {
            WriteBYTE(4, 8);
        }
        else if (LevelUpAbilityScore(pNewStats, 5) > pOldStats->m_aAbilities[5])
        {
            WriteBYTE(5, 8);
        }
    }

    unsigned long nSkillMask = 0;
    nSkill = 0;
    nSkills = g_pRules->m_nNumSkills;
    while (nSkill < nSkills)
    {
        if (pNewStats->GetSkillRank(nSkill) != pOldStats->GetSkillRank(nSkill))
        {
            nSkillMask |= 1 << nSkill;
            nSkill++;
        }
        else
        {
            nSkill++;
        }
    }
    WriteDWORD(nSkillMask, 32);
    for (nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
    {
        if ((1 << nSkill) & nSkillMask)
        {
            WriteCHAR(pNewStats->GetSkillRank(nSkill) -
                          pOldStats->GetSkillRank(nSkill),
                      8);
        }
    }

    WriteWORD(pNewStats->GetSkillPoints(), 16);
    WriteBYTE(pNewStats->GetNumFeats() - pOldStats->GetNumFeats(), 8);
    for (unsigned short j = 0; j < (unsigned short)pNewStats->GetNumFeats(); j++)
    {
        unsigned short nFeat = pNewStats->GetFeat(j);
        BOOL bAcquired = pOldStats->FeatAcquired(nFeat, NULL);
        if (!bAcquired)
        {
            WriteWORD(nFeat, 16);
        }
    }

    unsigned char nClass = pNewStats->GetNumClasses() - 1;
    {
        CExoArrayList<unsigned long> lstGained;
        CExoArrayList<unsigned long> lstLost;
        for (nSpell = 0; nSpell < pNewStats->GetNumberKnownSpells(nClass, 0); nSpell++)
        {
            unsigned long nKnown = pNewStats->GetKnownSpell(nClass, 0, nSpell);
            bFound = FALSE;
            for (unsigned char nOther = 0; !bFound && nOther < pOldStats->GetNumberKnownSpells(nClass, 0);
                 nOther++)
            {
                if (nKnown == pOldStats->GetKnownSpell(nClass, 0, nOther))
                {
                    bFound = TRUE;
                }
            }
            if (!bFound)
            {
                lstGained.Add(nKnown);
            }
        }

        for (nSpell = 0; nSpell < pOldStats->GetNumberKnownSpells(nClass, 0);
             nSpell++)
        {
            unsigned long nKnown = pOldStats->GetKnownSpell(nClass, 0, nSpell);
            bFound = FALSE;
            for (unsigned char nOther = 0; !bFound; nOther++)
            {
                unsigned short nNewCount = pNewStats->GetNumberKnownSpells(nClass, 0);
                if (nOther >= nNewCount)
                    break;
                if (nKnown == pNewStats->GetKnownSpell(nClass, 0, nOther))
                {
                    bFound = TRUE;
                }
            }
            if (!bFound)
            {
                lstLost.Add(nKnown);
            }
        }

        WriteBYTE(lstGained.num, 8);
        for (i = 0; i < lstGained.num; i++)
        {
            WriteDWORD(lstGained.element[i], 32);
        }
        WriteBYTE(lstLost.num, 8);
        for (i = 0; i < lstLost.num; i++)
        {
            WriteDWORD(lstLost.element[i], 32);
        }
    }

    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_LEVEL_UP, MESSAGE_LEVEL_UP_CONFIRM, pBuffer, nSize);
}

// Dead code: not in the PC executable  Xbox 0x000519C0
BOOL CSWCMessage::SendPlayerToServerInventory_Unequip(OBJECT_ID oidItem, OBJECT_ID oidRepository)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    WriteOBJECTIDClient(oidRepository);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, INVENTORY_UNEQUIP, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInventory_Use(OBJECT_ID oidItem)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidItem);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, MESSAGE_INVENTORY_ITEM_USE, pBuffer, nSize);
}

#ifdef _XBOX

#include "aurconsole.h"
#include "nwrules.h"
// Xbox 0x000509D0
char* NetProfile(char* szArgs)
{
    if (g_pAppManager->GetClientExoApp()->GetSWCMessage() == NULL)
        sprintf(cheatreturnvalue, "Failure");
    return cheatreturnvalue;
}
ConsoleFunc ConFNetProfile("NetProfile", NetProfile);

#define XBOX_DICE_COMMAND(nSides)                                                \
    char* d##nSides(char* szArgs)                                                \
    {                                                                            \
        int nDice = atoi(szArgs);                                                \
        if (nDice < 1)                                                           \
            nDice = 1;                                                           \
        int nRoll = g_pRules->RollDice((unsigned char)nDice, nSides);            \
        sprintf(cheatreturnvalue, "Roll Dice %dd%d: %d", nDice, nSides, nRoll);  \
        return cheatreturnvalue;                                                 \
    }                                                                            \
    ConsoleFunc ConFd##nSides("d" #nSides, d##nSides);
XBOX_DICE_COMMAND(2)  // Xbox 0x00051280
XBOX_DICE_COMMAND(3)
XBOX_DICE_COMMAND(4)
XBOX_DICE_COMMAND(6)
XBOX_DICE_COMMAND(8)
XBOX_DICE_COMMAND(10)
XBOX_DICE_COMMAND(12)
XBOX_DICE_COMMAND(20)
XBOX_DICE_COMMAND(100)

int CSWCMessage::SendPlayerToServerCheat_ComputeSafeLocation()
{
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_COMPUTE_SAFE_LOCATION, NULL, 0);
}
#endif

// Dead code: not in the PC executable
// Xbox 0x00051360
BOOL CSWCMessage::SendPlayerToServerCheat_PlayVisualEffect(OBJECT_ID oidTarget,
                                                           unsigned short nVisualEffect,
                                                           float fDuration,
                                                           OBJECT_ID oidSource,
                                                           unsigned char nType)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(15, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidTarget);
    WriteSHORT(nVisualEffect, 16);
    WriteFLOAT(fDuration, 1.0f, 32);
    WriteOBJECTIDClient(oidSource);
    WriteCHAR(nType, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_PLAY_VISUAL_EFFECT, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_PonyRide()
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(TRUE);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, CHEAT_PONY_RIDE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_RainOfCows()
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(TRUE);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_RAIN_OF_COWS, pBuffer, nSize);
}

#ifdef _XBOX
// Xbox 0x000513F0
BOOL CSWCMessage::SendPlayerToServerCheat_DebugMode(BOOL bDebugMode)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED, 1);
    WriteBOOL(bDebugMode);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, CHEAT_DEBUG_MODE, pBuffer, nSize);
}

#endif

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_ToggleFloatyEffects()
{
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_TOGGLE_FLOATY_EFFECTS, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_SummonNasty(OBJECT_ID oidArea, unsigned char nCount,
                                                      const CResRef& cResRef)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(21, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidArea);
    WriteBYTE(nCount, 8);
    WriteCResRef(cResRef, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_SUMMON_NASTY, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_CastSpell(unsigned long nSpell, const Vector& vTarget,
                                                      OBJECT_ID oidTarget)
{
    float fLength;
    unsigned char nFlags = 0;
    unsigned long nSize;
    unsigned char* pBuffer;

    CreateWriteMessage(20, RECIPIENT_UNSPECIFIED, 1);
    if (oidTarget != OBJECT_INVALID)
    {
        nFlags = 1;
    }
    fLength = vTarget.m_fX * vTarget.m_fX + vTarget.m_fY * vTarget.m_fY +
              vTarget.m_fZ * vTarget.m_fZ;
    if (fLength >= 0.00001f)
    {
        nFlags += 2;
    }
    WriteDWORD(nSpell, 32);
    WriteBYTE(nFlags, 8);
    if (oidTarget != OBJECT_INVALID)
    {
        WriteOBJECTIDClient(oidTarget);
    }
    if (fLength >= 0.00001f)
    {
        WriteFLOAT(vTarget.m_fX, 1.0f, 32);
        WriteFLOAT(vTarget.m_fY, 1.0f, 32);
        WriteFLOAT(vTarget.m_fZ, 1.0f, 32);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_CAST_SPELL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_RunScript(const CExoString& sScript)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sScript.GetLength() + 4, RECIPIENT_UNSPECIFIED, 1);
    WriteCExoString(sScript, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_RUN_SCRIPT, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerDialog_Reply(OBJECT_ID oidObject, unsigned long nReplyIndex,
                                                 unsigned char bEscape, unsigned long nEntryId)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(9, RECIPIENT_UNSPECIFIED, 1);
    WriteOBJECTIDClient(oidObject);
    WriteDWORD(nReplyIndex, 32);
    WriteBYTE(bEscape, 8);
    WriteDWORD(nEntryId, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_DIALOG, MESSAGE_DIALOG_REPLY, pBuffer, nSize);
}

#ifdef _XBOX
// Xbox 0x000522F0
char* dm_heal(char* szArgs)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
        return cheatreturnvalue;
    }
    pMessage->SendPlayerToServerCheat_Resurrect();
    sprintf(cheatreturnvalue, "Success");
    return cheatreturnvalue;
}
ConsoleFunc ConFdm_heal("dm_heal", dm_heal);
// Xbox 0x00052340
char* makesafe(char* szArgs)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
        return cheatreturnvalue;
    }
    pMessage->SendPlayerToServerCheat_ComputeSafeLocation();
    sprintf(cheatreturnvalue, "Success");
    return cheatreturnvalue;
}
ConsoleFunc ConFmakesafe("makesafe", makesafe);
// Xbox 0x00052390
char* DebugMode(char* szArgs)
{
    BOOL bDebugMode = atoi(szArgs);
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    pMessage->SendPlayerToServerCheat_DebugMode(bDebugMode);
    sprintf(cheatreturnvalue, "Success");
    return cheatreturnvalue;
}
ConsoleFunc ConFDebugMode("DebugMode", DebugMode);
#endif

// Dead code: not in the PC executable
// Xbox 0x00052120
char* visualeffect(char* szArgs)
{
    CGuiInGame* pGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pGui == NULL || pMessage == NULL)
    {
        return "Failure: NULL pointers";
    }
    OBJECT_ID oidSource = g_pAppManager->GetClientExoApp()->GetPlayerCreatureId();
    OBJECT_ID oidTarget = g_pAppManager->GetClientExoApp()->GetLastTarget();
    if (oidTarget == OBJECT_INVALID || oidSource == OBJECT_INVALID)
    {
        return "Failure: Missing target or source";
    }
    int nVisualEffect = 0;
    float fDuration = 0.0f;
    sscanf(szArgs, "%i %f", &nVisualEffect, &fDuration);
    CExoString sType;
    g_pRules->Get2DArrays()->GetVisualEffect()->GetCExoStringEntry(CExoString(nVisualEffect), "Type_FD",
                                                               &sType);
    if (sType.CompareNoCase("F"))
    {
        fDuration = 0.0f;
    }
    else if (sType.CompareNoCase("D") && fDuration <= 0.0f)
    {
        fDuration = 1.0f;
    }
    pMessage->SendPlayerToServerCheat_PlayVisualEffect(oidTarget, (unsigned short)nVisualEffect,
                                                       fDuration, oidSource, 0);
    return "Success";
}

#ifdef _XBOX
ConsoleFunc ConFvisualeffect("visualeffect", visualeffect);
#endif

#include "nwcarea.h"
#include "nwcmodule.h"
#include "nwsobject.h"
#include "nwscreaturestats.h"
#include "exotlktable.h"

#ifdef _XBOX
// PC 0x00677940  Xbox 0x000512D0
BOOL CSWCMessage::SendPlayerToServerCheat_Resurrect()
{
    g_pExoSound->PlayOneShotSound("HEAL_PLAYER", CExoSound::PRIORITY_GROUP_POWERED_ITEM, 0, 0, 0.0f, 0.0f);
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_RESURRECT, NULL, 0);
}
// Xbox 0x000506A0
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearanceRace(OBJECT_ID oidCreature, unsigned short nRace)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(3, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR('R', 8);
    WriteOBJECTIDClient(oidCreature);
    WriteWORD(nRace, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}

#endif

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearancePhenoType(OBJECT_ID oidCreature,
                                                               unsigned char nPhenoType)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(2, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR('T', 8);
    WriteOBJECTIDClient(oidCreature);
    WriteBYTE(nPhenoType, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, GAME_OBJECT_UPDATE_RECORDS, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearancePLTColor(OBJECT_ID oidCreature,
                                                              unsigned char nLayer,
                                                              unsigned char nColor)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(3, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR('L', 8);
    WriteOBJECTIDClient(oidCreature);
    WriteBYTE(nLayer, 8);
    WriteBYTE(nColor, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, GAME_OBJECT_UPDATE_RECORDS, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerQuickChat(unsigned short nQuickChat)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED, 1);
    WriteWORD(nQuickChat, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_QUICK_CHAT, 0, pBuffer, nSize);
}

#ifdef _XBOX
// Xbox 0x00051A30
BOOL CSWCMessage::SendPlayerToServerItem_Add(OBJECT_ID oidArea, const Vector& vPosition,
                                             const CResRef& cResRef, unsigned char nA,
                                             unsigned char nB, unsigned char nC)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(0x24, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR('A', 8);
    WriteOBJECTIDClient(oidArea);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    WriteBYTE(nA, 8);
    WriteBYTE(nB, 8);
    WriteBYTE(nC, 8);
    WriteCResRef(cResRef, 16);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}

#endif

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCreature_Add(OBJECT_ID oidObject, const Vector& vPosition,
                                                 const CExoString& sTemplate)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sTemplate.GetLength() + 17, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR('C', 8);
    WriteOBJECTIDClient(oidObject);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    WriteCExoString(sTemplate, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, GAME_OBJECT_UPDATE_RECORDS, pBuffer, nSize);
}

// Dead code: not in the PC executable
// Xbox 0x00051B20
int CSWCMessage::SendPlayerToServerParty_Add(OBJECT_ID oidArea, const Vector& vPosition,
                                             const CExoString& sTemplate)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sTemplate.GetLength() + 0x11, RECIPIENT_UNSPECIFIED, 1);
    WriteCHAR('M', 8);
    WriteOBJECTIDClient(oidArea);
    WriteFLOAT(vPosition.m_fX, 1.0f, 32);
    WriteFLOAT(vPosition.m_fY, 1.0f, 32);
    WriteFLOAT(vPosition.m_fZ, 1.0f, 32);
    WriteCExoString(sTemplate, 32);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return 0;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}

#ifdef _XBOX
// Xbox 0x00050A00
char* dm_setrace(char* szArgs)
{
    unsigned short nRace;
    if (stricmp(szArgs, "human") == 0)
    {
        nRace = 6;
    }
    else if (stricmp(szArgs, "halforc") == 0)
    {
        nRace = 5;
    }
    else if (stricmp(szArgs, "elf") == 0)
    {
        nRace = 1;
    }
    else if (stricmp(szArgs, "halfling") == 0)
    {
        nRace = 3;
    }
    else if (stricmp(szArgs, "dwarf") == 0)
    {
        nRace = 0;
    }
    else if (stricmp(szArgs, "gnome") == 0)
    {
        nRace = 2;
    }
    else if (stricmp(szArgs, "halfelf") == 0)
    {
        nRace = 4;
    }
    else
    {
        nRace = (unsigned short)atoi(szArgs);
    }

    CExoString sLabel;
    g_pRules->Get2DArrays()->GetAppearance()->GetCExoStringEntry(nRace, "LABEL", &sLabel);
    if (sLabel.GetLength() < 1)
    {
        return "Failure";
    }
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (!pMessage->SendPlayerToServerUpdate_AppearanceRace(pCreature->GetId(), nRace))
    {
        return "Failure";
    }
    return "Success";
}
// Xbox 0x00050BC0
char* dm_gettime(char* szArgs)
{
    char szLine[128];

    if (g_pAppManager->GetClientExoApp()->GetModule() != NULL)
    {
        unsigned char nMinutesPerHour = g_pAppManager->GetClientExoApp()->GetModule()->m_nTimeOfDayHour;
        int nYear = g_pAppManager->GetClientExoApp()->GetModule()->m_nTimeYear;
        int nMonth = g_pAppManager->GetClientExoApp()->GetModule()->m_nTimeMonth;
        int nDay = g_pAppManager->GetClientExoApp()->GetModule()->m_nTimeDay;
        int nHour = g_pAppManager->GetClientExoApp()->GetModule()->m_nTimeHour;
        unsigned char nState = g_pAppManager->GetClientExoApp()->GetModule()->m_nTimeOfDayState;

        sprintf(szLine, "MinutesPerHour: %i", nMinutesPerHour);
        AurPostString(szLine, 0, 4, 5.0f);
        sprintf(szLine, "Year: %i", nYear);
        AurPostString(szLine, 0, 5, 5.0f);
        sprintf(szLine, "Month: %i", nMonth);
        AurPostString(szLine, 0, 6, 5.0f);
        sprintf(szLine, "Day: %i", nDay);
        AurPostString(szLine, 0, 7, 5.0f);
        sprintf(szLine, "Hour: %i", nHour);
        AurPostString(szLine, 0, 8, 5.0f);
        switch (nState)
        {
        case 1:
            sprintf(szLine, "TimeOfDayState: Day");
            break;
        case 2:
            sprintf(szLine, "TimeOfDayState: Night");
            break;
        case 3:
            sprintf(szLine, "TimeOfDayState: Dawn");
            break;
        case 4:
            sprintf(szLine, "TimeOfDayState: Dusk");
            break;
        default:
            sprintf(szLine, "TimeOfDayState: Uh oh...");
            break;
        }
        AurPostString(szLine, 0, 9, 5.0f);
        return "Success";
    }
    return "Failure";
}
#endif

// Dead code: not in the PC executable
// Xbox 0x000510A0
char* giveforcepowers(char* szArgs)
{
    CExoIni cIni;
    CExoString sValue;
    CExoString sKey;
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServerExoApp->GetCreatureByGameObjectID(pServerExoApp->GetPlayerCreatureId());
    BOOL bFound = FALSE;

    for (int i = 1; i < 1000; i++)
    {
        sKey.Format("power%d", i);
#ifdef _XBOX
        BOOL bRead = cIni.ReadIniEntry(sValue, "d:\\forcepowers.ini", "Force Powers", sKey);
#else
        BOOL bRead = cIni.ReadIniEntry(sValue, "forcepowers.ini", "Force Powers", sKey);
#endif
        if (bRead != TRUE)
        {
            break;
        }
        bFound = TRUE;
        unsigned long nSpell = sValue.AsINT();
        if (!pCreature->m_pStats->HasSpell(0, nSpell, TRUE))
        {
#ifdef _XBOX
            pCreature->AddPrerequisiteSpells(nSpell);
#else
            pCreature->AddSpellWithPrerequisites(nSpell);
#endif
        }
    }
    if (bFound)
    {
        sprintf(cheatreturnvalue, "Success");
    }
    else
    {
        sprintf(cheatreturnvalue, "Failed: no entries");
    }
    return cheatreturnvalue;
}

#ifdef _XBOX
// Xbox 0x00051CC0
char* spawnitem(char* szArgs)
{
    char szResRef[256];

    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pPlayer == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
        return cheatreturnvalue;
    }
    CSWCArea* pArea = pPlayer->m_pArea;
    if (pArea == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
        return cheatreturnvalue;
    }
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
        return cheatreturnvalue;
    }

    char* pSpace = strchr(szArgs, ' ');
    if (pSpace != NULL)
    {
        *pSpace = 0;
        strcpy(szResRef, szArgs);
        szArgs = pSpace + 1;
    }
    else
    {
        strcpy(szResRef, szArgs);
    }

    Vector vPosition = g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_vPosition;
    Vector vOrientation = g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_vOrientation;
    Vector vSpawn = vPosition + normalize(vOrientation);

    pSpace = strchr(szArgs, ' ');
    if (pSpace != NULL)
    {
        *pSpace = 0;
        vSpawn.m_fX = (float)atof(szArgs);
        szArgs = pSpace + 1;
        pSpace = strchr(szArgs, ' ');
        if (pSpace != NULL)
        {
            *pSpace = 0;
            vSpawn.m_fY = (float)atof(szArgs);
            szArgs = pSpace + 1;
            if (strlen(szArgs) != 0)
            {
                vSpawn.m_fZ = (float)atof(szArgs);
            }
            else
            {
                vSpawn.m_fZ = 0.2f;
            }
        }
    }

    pMessage->SendPlayerToServerItem_Add(pArea->GetId(), vSpawn, szResRef, 0, 0, 0);
    sprintf(cheatreturnvalue, "Success");
    return cheatreturnvalue;
}
// Xbox 0x00051F00
char* spawnweapon(char* szArgs)
{
    char szResRef[256];

    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    CSWCArea* pArea;
    if (pPlayer == NULL || (pArea = pPlayer->GetArea()) == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
        return cheatreturnvalue;
    }
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
    }
    else
    {
        char* pSpace = strchr(szArgs, ' ');
        if (pSpace != NULL)
        {
            *pSpace = 0;
            strcpy(szResRef, szArgs);
            szArgs = pSpace + 1;
        }
        else
        {
            strcpy(szResRef, szArgs);
        }

        Vector vPosition = g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_vPosition;
        Vector vOrientation = g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_vOrientation;
        Vector vSpawn = normalize(vOrientation) + vPosition;

        unsigned char nA = 0;
        unsigned char nB = 0;
        unsigned char nC = 0;
        pSpace = strchr(szArgs, ' ');
        if (pSpace != NULL)
        {
            *pSpace = 0;
            nA = (unsigned char)atoi(szArgs);
            szArgs = pSpace + 1;
            pSpace = strchr(szArgs, ' ');
            if (pSpace != NULL)
            {
                *pSpace = 0;
                nB = (unsigned char)atoi(szArgs);
                nC = (unsigned char)atoi(pSpace + 1);
            }
        }

        pMessage->SendPlayerToServerItem_Add(pArea->GetId(), vSpawn, szResRef, nA, nB, nC);
        sprintf(cheatreturnvalue, "Success");
    }
    return cheatreturnvalue;
}
#endif

// Dead code: not in the PC executable
char* playanim(char* szArgs)
{
    char szAnimation[256];
    szAnimation[0] = 0;
    float fSpeed = 0.0f;
    BOOL bLoop = TRUE;
    sscanf(szArgs, "%s %f %i", szAnimation, &fSpeed, &bLoop);
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (!pCreature || !szAnimation[0])
    {
        return "Failure";
    }
    strlwr(szAnimation);
    if (s_bPlayAnimByIndex)
    {
        unsigned short nAnimation = 0;
        unsigned short i;
        for (i = 0; i < 300; i++)
        {
            nAnimation = i;
            if (pCreature->GetAnimationBase()->GetAnimationName(i).LowerCase() == szAnimation)
            {
                break;
            }
        }
        if (i == 300)
        {
            return "Failure";
        }
        if (fSpeed == 0.0f)
        {
            if (pCreature->AnimationLooping(nAnimation))
            {
                if (!pCreature->SetAnimation(nAnimation, 0, 0))
                {
                    return "Failure";
                }
            }
            else
            {
                pCreature->AddFireForgetAnimation(nAnimation, NULL);
            }
        }
        else
        {
            g_pAppManager->GetClientExoApp()->m_pcExoAppInternal->AddQueuedAnim(
                "", nAnimation, fSpeed, bLoop);
        }
    }
    else
    {
        if (fSpeed == 0.0f)
        {
            if (bLoop)
            {
                pCreature->GetAnimationBase()->GetModel(255)->PlayAnimation(
                    szAnimation, 1.0f, 0, 0.0f);
            }
            else
            {
                pCreature->GetAnimationBase()->GetModel(255)->PlayAnimation(
                    szAnimation, 1.0f, 1, 0.0f);
            }
        }
        else
        {
            g_pAppManager->GetClientExoApp()->m_pcExoAppInternal->AddQueuedAnim(
                szAnimation, 0xFFFF, fSpeed, bLoop);
        }
    }
    return "Oh boy...";
}

// Dead code: not in the PC executable
// Xbox 0x000523D0
char* displaystrref(char* szArgs)
{
    unsigned long nFirst = 0;
    unsigned long nLast = 0;
    unsigned long nGender = (unsigned long)-1;
    STR_RES strRes;
    CGuiInGame* pGui = g_pAppManager->GetClientExoApp()->GetInGameGui();

    sscanf(szArgs, "%u %u %u", &nFirst, &nLast, &nGender);
    if (nGender == (unsigned long)-1)
    {
        return "";
    }
    if (nLast < nFirst)
    {
        nLast = nFirst;
    }
    g_returnCode = szArgs;
    for (unsigned long nStrRef = nFirst; nStrRef <= nLast; nStrRef++)
    {
        g_pTlkTable->Fetch(nStrRef, strRes, (unsigned char)nGender);
        pGui->AppendToMsgBuffer(strRes.m_sString, 0x10000000, 0);
    }
    g_pExoSound->PlayOneShotSound(strRes.m_resSound, 0, 0, 0, 0.0f, 0.0f);
    return g_returnCode.CStr();
}

// Dead code: not in the PC executable
// Xbox 0x00052530
char* addpartymember(char* szArgs)
{
    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pPlayer == NULL)
    {
        sprintf(cheatreturnvalue, "Failure - Player creture is NULL");
        return cheatreturnvalue;
    }
    CSWCArea* pArea = pPlayer->m_pArea;
    if (pArea == NULL)
    {
        sprintf(cheatreturnvalue, "Failure - Area is NULL");
        return cheatreturnvalue;
    }
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage == NULL)
    {
        sprintf(cheatreturnvalue, "Failure - Message is NULL");
        return cheatreturnvalue;
    }

    Vector vPosition = pPlayer->m_vPosition;
    float fX = rand() % 100 < 50 ? (rand() % 100) * 0.01f + 1.0f : -1.0f - (rand() % 100) * 0.01f;
    float fY = rand() % 100 < 50 ? (rand() % 100) * 0.01f + 1.0f : -1.0f - (rand() % 100) * 0.01f;
    vPosition = Vector(vPosition.m_fX + fX, vPosition.m_fY + fY, vPosition.m_fZ);
    vPosition.m_fZ += 0.2f;
    pMessage->SendPlayerToServerParty_Add(pArea->GetId(), vPosition, "PARTYMEMBER");
    sprintf(cheatreturnvalue, "Success");
    return cheatreturnvalue;
}

#ifdef _XBOX

ConsoleFunc ConFspawnitem("spawnitem", spawnitem);
ConsoleFunc ConFspawnweapon("spawnweapon", spawnweapon);
ConsoleFunc ConFdm_setrace("dm_setrace", dm_setrace);
ConsoleFunc ConFdm_gettime("dm_gettime", dm_gettime);
ConsoleFunc ConFdisplaystrref("displaystrref", displaystrref);
ConsoleFunc ConFaddpartymember("addpartymember", addpartymember);
ConsoleFunc ConFgiveforcepowers("giveforcepowers", giveforcepowers);
#endif
