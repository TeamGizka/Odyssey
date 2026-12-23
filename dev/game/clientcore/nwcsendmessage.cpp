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
#include "nwcarea.h"
#include "clientexoappinternal.h"

char cheatreturnvalue[256];

static BOOL s_bPlayAnimByIndex = TRUE;
CExoString g_returnCode;

#ifndef _XBOX
// Dead code: not in the PC executable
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
            (float)cDevMode.dmDisplayFrequency <=
                (float)CClientExoAppInternal::VIDEO_MAX_STANDARD_REFRESH_RATE)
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
// PC 0x006CCAE0 GOG 0x006CC7E0 Xbox 0x00050F90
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
    BOOL bResult =
        g_pAppManager->m_pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, pMessage, nLength, 0);
    if (nSize == 0)
    {
        delete[] pMessage;
    }
    return bResult;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerChat_Party(const CExoString& sMessage)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sMessage.GetLength() + 4, RECIPIENT_UNSPECIFIED);
    WriteCExoString(sMessage);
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

    CreateWriteMessage(sMessage.GetLength() + 4, RECIPIENT_UNSPECIFIED);
    WriteCExoString(sMessage);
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

    CreateWriteMessage(sMessage.GetLength() + 4, RECIPIENT_UNSPECIFIED);
    WriteCExoString(sMessage);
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

    CreateWriteMessage(sMessage.GetLength() + 12, RECIPIENT_UNSPECIFIED);
    WriteBOOL(FALSE);
    WriteDWORD(nPlayerId);
    WriteCExoString(sMessage);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHAT, CHAT_TELL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerChat_TellName(const CExoString& sName,
                                                  const CExoString& sMessage)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sName.GetLength() + sMessage.GetLength() + 12, RECIPIENT_UNSPECIFIED);
    WriteBOOL(TRUE);
    WriteCExoString(sName);
    WriteCExoString(sMessage);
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

    CreateWriteMessage(sMessage.GetLength() + 4, RECIPIENT_UNSPECIFIED);
    WriteCExoString(sMessage);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHAT, CHAT_WHISPER, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_MoveToArea(const CExoString& sArea,
                                                     const Vector& vPosition)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(64, RECIPIENT_UNSPECIFIED);
    WriteCExoString(sArea);
    WriteFLOAT(vPosition.m_fX);
    WriteFLOAT(vPosition.m_fY);
    WriteFLOAT(vPosition.m_fZ);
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

    CreateWriteMessage(64, RECIPIENT_UNSPECIFIED);
    WriteBYTE(nRule, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_PLAYER_PATHFIND_RULE, pBuffer, nSize);
}
// PC 0x006CCB60 GOG 0x006CC860 Xbox 0x00051010
BOOL CSWCMessage::SendPlayerToServerModule_ModuleLoaded()
{
    return SendPlayerToServerMessage(MESSAGE_MODULE, CSWSMessage::MODULE_LOADED, NULL, 0);
}
// PC 0x006CCBB0 GOG 0x006CC8B0
#ifdef _XBOX
BOOL CSWCMessage::SendPlayerToServerModule_SaveGame(unsigned long nSlot,  // Xbox 0x00051060
                                                   const CExoString& sName)
#else
BOOL CSWCMessage::SendPlayerToServerModule_SaveGame(unsigned long nSlot,
                                                    const CExoString& sName,
                                                    const CExoString& sPath)
#endif
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(0x80, RECIPIENT_UNSPECIFIED);
    WriteDWORD(nSlot);
    WriteCExoString(sName);
#ifndef _XBOX
    WriteCExoString(sPath);
#endif
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_MODULE, CSWSMessage::MODULE_SAVE_GAME, pBuffer, nSize);
}
// PC 0x006CCC30 GOG 0x006CC930 Xbox 0x000510D0
BOOL CSWCMessage::SendPlayerToServerModule_LoadGame(unsigned long nSlot,
                                                    const CExoString& sName,
                                                    const CExoString& sPath)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(0x80, RECIPIENT_UNSPECIFIED);
    WriteDWORD(nSlot);
    WriteCExoString(sName);
    WriteCExoString(sPath);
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
// PC 0x006CCCB0 GOG 0x006CC9B0 Xbox 0x00051150
BOOL CSWCMessage::SendPlayerToServerStatus_RequestStatus()
{
    return SendPlayerToServerMessage(MESSAGE_SERVER_STATUS, MESSAGE_SERVER_STATUS_STATUS, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearancePartVariation(OBJECT_ID oidObject,
                                                                   unsigned char nPart,
                                                                   unsigned char nVariation)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(3, RECIPIENT_UNSPECIFIED);
    WriteCHAR('V');
    WriteOBJECTIDClient(oidObject);
    WriteBYTE(nPart, 8);
    WriteBYTE(nVariation, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearanceHeadVariation(OBJECT_ID oidObject,
                                                                   unsigned char nHeadVariation)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(2, RECIPIENT_UNSPECIFIED);
    WriteCHAR('H');
    WriteOBJECTIDClient(oidObject);
    WriteBYTE(nHeadVariation, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearanceGender(OBJECT_ID oidObject,
                                                            unsigned char nGender)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(2, RECIPIENT_UNSPECIFIED);
    WriteCHAR('G');
    WriteOBJECTIDClient(oidObject);
    WriteBYTE(nGender, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}
// PC 0x006CCD00 GOG 0x006CCA00 Xbox 0x000511A0
BOOL CSWCMessage::SendPlayerToServerGuiContainer_Close(
    OBJECT_ID oidContainer, BOOL bTakeAll)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidContainer);
    WriteBOOL(bTakeAll);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_CONTAINER, MESSAGE_GUI_CONTAINER_CLOSE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_AssociateCommand(OBJECT_ID oidObject, int nCommand)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
    WriteINT(nCommand);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_ASSOCIATE_COMMAND, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerSpellMemorize(unsigned char nA, OBJECT_ID oidObject,
                                                  unsigned char nB, unsigned char nC,
                                                  unsigned char nD)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteBYTE(nA, 8);
    WriteDWORD(oidObject);
    WriteBYTE(nB, 8);
    WriteBYTE(nC, 8);
    WriteBYTE(nD, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_MEMORIZE_SPELL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInventory_LearnScroll(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;
    unsigned long nSize = 20;

    CreateWriteMessage(20, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, MESSAGE_INVENTORY_LEARN_SCROLL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerSpellUnMemorize(unsigned char nA, unsigned char nB,
                                                    unsigned char nC)
{
    unsigned char* pBuffer;
    unsigned long nSize = 3;

    CreateWriteMessage(3, RECIPIENT_UNSPECIFIED);
    WriteBYTE(nA, 8);
    WriteBYTE(nB, 8);
    WriteBYTE(nC, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_UNMEMORIZE_SPELL, pBuffer, nSize);
}
// PC 0x006CCD70 GOG 0x006CCA70 Xbox 0x00051210
BOOL CSWCMessage::SendPlayerToServerInput_CastSpell(
    unsigned long nSpell, unsigned char nMultiClass, unsigned char nDomainLevel,
    unsigned char nMetaMagic, BOOL bCheat, const Vector& vTarget,
    OBJECT_ID oidTarget)
{
    float fLength;
    unsigned char nFlags = 0;
    unsigned long nSize = 4;
    unsigned char* pBuffer;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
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
    WriteDWORD(nSpell);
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
        WriteFLOAT(vTarget.m_fX);
        WriteFLOAT(vTarget.m_fY);
        WriteFLOAT(vTarget.m_fZ + 0.3f);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CAST_SPELL, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_CastSpellLikeAbility(OBJECT_ID oidObject,
                                                               unsigned char nA,
                                                               const Vector& vPosition,
                                                               OBJECT_ID oidTarget)
{
    float fLength;
    unsigned char nFlags = 0;
    unsigned long nSize = 4;
    unsigned char* pBuffer;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    if (oidTarget != OBJECT_INVALID)
    {
        nFlags = 1;
    }
    fLength = vPosition.m_fX * vPosition.m_fX + vPosition.m_fY * vPosition.m_fY +
              vPosition.m_fZ * vPosition.m_fZ;
    if (fLength >= 0.00001f)
    {
        nFlags += 2;
    }
    WriteDWORD(oidObject);
    WriteBYTE(nA, 8);
    WriteBYTE(nFlags, 8);
    if (oidTarget != OBJECT_INVALID)
    {
        WriteOBJECTIDClient(oidTarget);
    }
    if (fLength >= 0.00001f)
    {
        WriteFLOAT(vPosition.m_fX);
        WriteFLOAT(vPosition.m_fY);
        WriteFLOAT(vPosition.m_fZ + 0.3f);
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

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteWORD(nGroupId);
    WriteWORD(nActionId);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CANCEL_ACTION, pBuffer, nSize);
}
// PC 0x006CCED0 GOG 0x006CCBD0 Xbox 0x00051380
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

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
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

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED);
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

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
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
BOOL CSWCMessage::SendPlayerToServerInput_MergeItem(OBJECT_ID oidObject, OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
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

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidItem);
    WriteWORD(nCount);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_SPLIT_ITEM, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_CancelDisguise(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CANCEL_DISGUISE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGold_TransferGold(OBJECT_ID oidTarget,
                                                      const Vector& vPosition, int nAmount)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    if (oidTarget == OBJECT_INVALID)
    {
        nSize = 22;
    }
    else
    {
        nSize = 10;
    }
    CreateWriteMessage(nSize, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidTarget);
    WriteINT(nAmount);
    if (oidTarget == OBJECT_INVALID)
    {
        WriteFLOAT(vPosition.m_fX);
        WriteFLOAT(vPosition.m_fY);
        WriteFLOAT(vPosition.m_fZ);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GOLD_MAJOR, MESSAGE_GOLD_GIVE, pBuffer, nSize);
}
// PC 0x006CCEF0 GOG 0x006CCBF0 Xbox 0x000513A0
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
    BOOL bResult =
        g_pAppManager->m_pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, pMessage, 3, 0);
    delete[] pMessage;
    return bResult;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerJournalMessage_QuestScreenClosed()
{
    unsigned char* pMessage = new unsigned char[3];
    if (pMessage == NULL)
    {
        return FALSE;
    }
    pMessage[0] = 112;
    pMessage[1] = 28;
    pMessage[2] = 11;
    BOOL bResult =
        g_pAppManager->m_pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, pMessage, 3, 0);
    delete[] pMessage;
    return bResult;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerJournalMessage_RequestAdd(const CExoString& sString,
                                                              const CExoString& sStringB)
{
    unsigned char* pBuffer;
    unsigned long nSize = sString.GetLength() + sStringB.GetLength() + 4;

    CreateWriteMessage(nSize, RECIPIENT_UNSPECIFIED);
    WriteCExoString(sString);
    WriteCExoString(sStringB);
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

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteINT(nIndex);
    WriteBOOL(bStrRef);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_JOURNAL, CSWSMessage::JOURNAL_DELETE_WORLD_ENTRY, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGuiQuickbar_SetButton_Item(unsigned char nA,
                                                               OBJECT_ID oidObject, int nB,
                                                               OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(10, RECIPIENT_UNSPECIFIED);
    WriteBYTE(nA, 8);
    WriteBYTE(1, 8);
    WriteOBJECTIDClient(oidObject);
    WriteINT(nB);
    if (oidTarget == CGameObjectArray::INVALIDOBJID)
    {
        WriteBOOL(FALSE);
    }
    else
    {
        WriteBOOL(TRUE);
        WriteOBJECTIDClient(oidTarget);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_QUICKBAR, MESSAGE_GUI_QUICKBAR_SET_BUTTON, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGuiQuickbar_SetButton_Spell(unsigned char nA, unsigned char nB,
                                                                OBJECT_ID oidObject,
                                                                unsigned char nC, unsigned char nD)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteBYTE(nA, 8);
    WriteBYTE(2, 8);
    WriteBYTE(nB, 8);
    WriteDWORD(oidObject);
    WriteBYTE(nD, 8);
    WriteBYTE(nC, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_QUICKBAR, MESSAGE_GUI_QUICKBAR_SET_BUTTON, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerGuiQuickbar_SetButton_SpellLikeAbility(unsigned char nA,
                                                                           OBJECT_ID oidObject,
                                                                           unsigned char nB)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(7, RECIPIENT_UNSPECIFIED);
    WriteBYTE(nA, 8);
    WriteBYTE(44, 8);
    WriteDWORD(oidObject);
    WriteBYTE(nB, 8);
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
BOOL CSWCMessage::SendPlayerToServerMapPinAdded(const Vector& vPosition, const CExoString& sString)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sString.GetLength() + 12, RECIPIENT_UNSPECIFIED);
    WriteFLOAT(vPosition.m_fX);
    WriteFLOAT(vPosition.m_fY);
    WriteFLOAT(vPosition.m_fZ);
    WriteCExoString(sString);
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

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteINT(nMapPin);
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

    CreateWriteMessage(sNote.GetLength() + 16, RECIPIENT_UNSPECIFIED);
    WriteFLOAT(vPosition.m_fX);
    WriteFLOAT(vPosition.m_fY);
    WriteFLOAT(vPosition.m_fZ);
    WriteCExoString(sNote);
    WriteINT(nMapPin);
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

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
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
    return SendPlayerToServerMessage(MESSAGE_CHARACTER_DOWNLOAD, MESSAGE_CHARACTER_DOWNLOAD_REQUEST, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerShutDownServer(BOOL bSave)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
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
    return SendPlayerToServerMessage(MESSAGE_PLAY_MODULE_CHARACTER_LIST, MESSAGE_PLAY_MODULE_CHARACTER_LIST_START, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerPlayModuleCharacterList_Stop()
{
    return SendPlayerToServerMessage(MESSAGE_PLAY_MODULE_CHARACTER_LIST, MESSAGE_PLAY_MODULE_CHARACTER_LIST_STOP, NULL, 0);
}
// PC 0x006CCF40 GOG 0x006CCC40 Xbox 0x000513F0
BOOL CSWCMessage::SendPlayerToServerInput_GiveItem(OBJECT_ID oidItem,
                                                   OBJECT_ID oidTarget,
                                                   OBJECT_ID oidOwner,
                                                   int nStack)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(0x10, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidItem);
    WriteOBJECTIDClient(oidTarget);
    WriteOBJECTIDClient(oidOwner);
    WriteINT(nStack);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_GIVE_ITEM, pBuffer, nSize);
}
// PC 0x006CCFC0 GOG 0x006CCCC0 Xbox 0x00051470
BOOL CSWCMessage::SendPlayerToServerArea_AreaLoaded()
{
    return SendPlayerToServerMessage(MESSAGE_AREA, MESSAGE_AREA_LOADED, NULL, 0);
}
#ifndef _XBOX
BOOL CSWCMessage::SendPlayerToServerCheat_Resurrect()  // PC 0x006CD010 GOG 0x006CCD10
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

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_Kill(OBJECT_ID oidTarget, OBJECT_ID oidKiller)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidTarget);
    WriteOBJECTIDClient(oidKiller);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_KILL, pBuffer, nSize);
}
#if !defined(_XBOX) || defined(_DEBUG)
BOOL CSWCMessage::SendPlayerToServerCheat_Invulnerability()  // PC 0x006CD0A0 GOG 0x006CCDA0
{
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_INVULNERABILITY, NULL, 0);
}
#endif

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_ToggleCombatDebugging(BOOL bEnable)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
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

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteBOOL(bEnable);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_TOGGLE_MOVEMENT_SPEED_DEBUGGING, pBuffer, nSize);
}
// PC 0x006CD0F0 GOG 0x006CCDF0 Xbox 0x000514C0
BOOL CSWCMessage::SendPlayerToServerGuiInventory_Status(int nStatus)
{
    unsigned char* pBuffer;
    unsigned long nSize = 1;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED);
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

    CreateWriteMessage(5, RECIPIENT_UNSPECIFIED);
    WriteCHAR(nPanel);
    WriteOBJECTIDClient(oidCreature);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GUI_CHARACTER_SHEET, MESSAGE_GUI_CHARACTER_SHEET_STATUS, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_AlwaysRun(BOOL bAlwaysRun)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteBOOL(bAlwaysRun);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_ALWAYS_RUN, pBuffer, nSize);
}
// PC 0x006CD160 GOG 0x006CCE60 Xbox 0x00051530
BOOL CSWCMessage::SendPlayerToServerInput_Attack(OBJECT_ID oidTarget,
                                                 unsigned short nAction)
{
    unsigned char* pBuffer = NULL;
    unsigned long nSize = 6;

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidTarget);
    WriteWORD(nAction);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_ATTACK, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_UseFeat(unsigned short nFeat, unsigned short nAction,
                                                  OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 18;

    CreateWriteMessage(18, RECIPIENT_UNSPECIFIED);
    WriteWORD(nFeat);
    WriteWORD(nAction);
    WriteOBJECTIDClient(oidTarget);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_USE_FEAT, pBuffer, nSize);
}
// PC 0x006CD1E0 GOG 0x006CCEE0 Xbox 0x000515B0
BOOL CSWCMessage::SendPlayerToServerInput_UseSkill(unsigned char nSkill,
                                                   unsigned char nUseType,
                                                   OBJECT_ID oidTarget,
                                                   const Vector& vTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 18;

    CreateWriteMessage(18, RECIPIENT_UNSPECIFIED);
    WriteBYTE(nSkill, 8);
    WriteBYTE(nUseType, 8);
    WriteOBJECTIDClient(oidTarget);
    WriteFLOAT(vTarget.m_fX);
    WriteFLOAT(vTarget.m_fY);
    WriteFLOAT(vTarget.m_fZ);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_USE_SKILL, pBuffer, nSize);
}
// PC 0x006CD2A0 GOG 0x006CCFA0 Xbox 0x00051670
BOOL CSWCMessage::SendPlayerToServerInput_UseItem(OBJECT_ID oidItem,
                                                  unsigned char nPropertyIndex,
                                                  unsigned char nSubIndex,
                                                  OBJECT_ID oidTarget,
                                                  const Vector& vTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 21;

    CreateWriteMessage(21, RECIPIENT_UNSPECIFIED);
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
        WriteFLOAT(vTarget.m_fX);
        WriteFLOAT(vTarget.m_fY);
        WriteFLOAT(vTarget.m_fZ);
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
// PC 0x006CD3E0 GOG 0x006CD0E0 Xbox 0x000517A0
BOOL CSWCMessage::SendPlayerToServerInput_SwitchWeapons(OBJECT_ID oidCreature,
                                                        BOOL bInstant)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidCreature);
    WriteOBJECTIDClient(bInstant);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_SWITCH_WEAPONS, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_Stance(char nStance, OBJECT_ID oidObject)
{
    unsigned char* pBuffer;
    unsigned long nSize = 5;

    CreateWriteMessage(5, RECIPIENT_UNSPECIFIED);
    WriteCHAR(nStance);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_STANCE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_ToggleMode(unsigned char nMode, OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 1;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED);
    WriteBYTE(nMode, 8);
    if (nMode == 5)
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

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_EXAMINE, pBuffer, nSize);
}
// PC 0x006CD450 GOG 0x006CD150 Xbox 0x00051810
BOOL CSWCMessage::SendPlayerToServerInput_UseObject(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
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

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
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
// PC 0x006CD4B0 GOG 0x006CD1B0 Xbox 0x00051870
BOOL CSWCMessage::SendPlayerToServerInput_ChangeDoorState(OBJECT_ID oidDoor,
                                                          unsigned short nState)
{
    unsigned char* pBuffer;
    unsigned long nSize = 6;

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidDoor);
    WriteWORD(nState);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CHANGE_DOOR_STATE, pBuffer, nSize);
}
// PC 0x006CD520 GOG 0x006CD220 Xbox 0x000518E0
BOOL CSWCMessage::SendPlayerToServerInput_UnlockObject(OBJECT_ID oidObject,
                                                       OBJECT_ID oidKey)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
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

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_LOCK_OBJECT, pBuffer, nSize);
}
// PC 0x006CD590 GOG 0x006CD290 Xbox 0x00051950
BOOL CSWCMessage::SendPlayerToServerInput_DoorSaber(OBJECT_ID oidDoor)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidDoor);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_DOOR_SABER, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_PlayAnimation(OBJECT_ID oidObject,
                                                        const Vector& vPosition,
                                                        unsigned short nAnimation)
{
    unsigned char* pBuffer;
    unsigned long nSize = 18;

    CreateWriteMessage(18, RECIPIENT_UNSPECIFIED);
    WriteWORD(nAnimation);
    WriteOBJECTIDClient(oidObject);
    WriteFLOAT(vPosition.m_fX);
    WriteFLOAT(vPosition.m_fY);
    WriteFLOAT(vPosition.m_fZ);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_PLAY_ANIMATION, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_DriveControl(const Vector& vPosition,
                                                       unsigned short nDirection,
                                                       unsigned char nDriveMode,
                                                       unsigned char nFlags)
{
    unsigned char* pBuffer;
    unsigned long nSize = 11;

    CreateWriteMessage(11, RECIPIENT_UNSPECIFIED);
    WriteFLOAT(vPosition.m_fX);
    WriteFLOAT(vPosition.m_fY);
    WriteWORD(nDirection, 12);
    WriteBYTE(nDriveMode, 8);
    WriteBYTE(nFlags, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_DRIVE_CONTROL, pBuffer, nSize);
}
// PC 0x006CD5F0 GOG 0x006CD2F0 Xbox 0x000519B0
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
    BOOL bResult =
        g_pAppManager->m_pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, pMessage, 3, 0);
    delete[] pMessage;
    return bResult;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_CancelGuiTimingEvent()
{
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CANCEL_GUI_TIMING_EVENT, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_WalkToWayPoint(OBJECT_ID oidArea, float fPositionX,
                                                         float fPositionY, float fPositionZ,
                                                         unsigned char nMovementRate, BOOL bRun,
                                                         BOOL bUsePath, unsigned char nClientMoving,
                                                         OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 18;

    CreateWriteMessage(18, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidArea);
    WriteFLOAT(fPositionX);
    WriteFLOAT(fPositionY);
    WriteFLOAT(fPositionZ);
    WriteBYTE(nMovementRate, 8);
    WriteBOOL(bRun);
    WriteBOOL(bUsePath);
    WriteBYTE(nClientMoving, 8);
    WriteOBJECTIDClient(oidTarget);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_WALK_TO_WAYPOINT, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInput_TurnOnSpot(const Vector& vPosition)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteFLOAT(vPosition.m_fX);
    WriteFLOAT(vPosition.m_fY);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INPUT_MAJOR, MESSAGE_INPUT_CHANGE_FACING, pBuffer, nSize);
}
// PC 0x006CD640 GOG 0x006CD340 Xbox 0x00051A00
BOOL CSWCMessage::SendPlayerToServerInput_Dialog(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;

    if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nGlobalDialogState ==
        0)
    {
        unsigned long nSize = 4;
        CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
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
BOOL CSWCMessage::SendPlayerToServerInventory_Drop(OBJECT_ID oidItem, float fPositionX,
                                                   float fPositionY, float fPositionZ)
{
    unsigned char* pBuffer;
    unsigned long nSize = 16;

    CreateWriteMessage(16, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidItem);
    WriteFLOAT(fPositionX);
    WriteFLOAT(fPositionY);
    WriteFLOAT(fPositionZ);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, INVENTORY_DROP, pBuffer, nSize);
}
// PC 0x006CD6D0 GOG 0x006CD3D0 Xbox 0x00051A90
BOOL CSWCMessage::SendPlayerToServerInventory_Equip(OBJECT_ID oidItem,
                                                    unsigned long nSlot)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidItem);
    WriteDWORD(nSlot);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, INVENTORY_EQUIP, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInventory_EquipToggle(OBJECT_ID oidObject,
                                                          OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
    if (oidTarget == CGameObjectArray::INVALIDOBJID)
    {
        WriteBOOL(FALSE);
    }
    else
    {
        WriteBOOL(TRUE);
        WriteOBJECTIDClient(oidTarget);
    }
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, MESSAGE_INVENTORY_EQUIP_PAIR, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInventory_Pickup(OBJECT_ID oidObject,
                                                     OBJECT_ID oidTarget)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
    WriteOBJECTIDClient(oidTarget);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, INVENTORY_PICKUP, pBuffer, nSize);
}
extern BOOL g_bDemoMode;

// PC 0x006CD740 GOG 0x006CD440 Xbox 0x00051B70
BOOL CSWCMessage::SendPlayerToServerLogin_LoginLocalCharacter(
    unsigned char* pData, unsigned long nSize, BOOL bNewCharacter)
{
    unsigned long nLength;
    unsigned char* pBuffer;
    BOOL bResult;

    nLength = nSize;
    CreateWriteMessage(nSize + 4, RECIPIENT_UNSPECIFIED);
    WriteDWORD(nLength);
    WriteVOIDPtr(pData, nLength);
    bResult = GetWriteMessage(&pBuffer, &nSize);
    if (!bResult)
    {
        return bResult;
    }
    if (!bNewCharacter)
    {
        return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_LOCAL_CHARACTER, pBuffer, nSize);
    }
    return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_LOCAL_CHARACTER_DATA, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerLogin_LoginServerCharacter(const CResRef& cResRef, int nA,
                                                               int nB)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(16, RECIPIENT_UNSPECIFIED);
    WriteCResRef(cResRef);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    if (nA != 0)
    {
        return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_MODULE_CHARACTER, pBuffer, nSize);
    }
    if (nB != 0)
    {
        return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_SERVER_PLAYER_CHARACTER, pBuffer, nSize);
    }
    return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_SERVER_CHARACTER, pBuffer, nSize);
}
// PC 0x006CD7D0 GOG 0x006CD4D0 Xbox 0x00051C00
BOOL CSWCMessage::SendPlayerToServerLogin_LoginIFOCharacter()
{
    return SendPlayerToServerMessage(MESSAGE_LOGIN, CSWSMessage::LOGIN_DEFAULT_MODULE_CHARACTER, NULL, 0);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerLogin_CharacterResponse(BOOL bSuccess)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED);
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
BOOL CSWCMessage::SendPlayerToServer_RequestCharacterListUpdate(unsigned char nResponse,
                                                                const CResRef& cResRef)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(17, RECIPIENT_UNSPECIFIED);
    WriteBYTE(nResponse, 8);
    WriteCResRef(cResRef);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHARACTER_LIST, MESSAGE_CHARLIST_UPDATE_CHAR, pBuffer, nSize);
}
// PC 0x006CD820 GOG 0x006CD520 Xbox 0x00051C50
BOOL CSWCMessage::SendPlayerToServerLogin_LoginLocalCharacter(
    const CResRef& cResRef, BOOL bNewCharacter)
{
    BOOL bResult;
    CExoString sFileName;

    cResRef.CopyToString(sFileName);
    if (sFileName.CompareNoCase("test") || g_bDemoMode)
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
    bResult = SendPlayerToServerLogin_LoginLocalCharacter(pData, nSize,
                                                          bNewCharacter);
    delete[] pData;
    return bResult;
}

static inline unsigned char LevelUpAbilityScore(CSWCLevelUpStats* pStats, int nAbility)
{
    return pStats->m_aAbilities[nAbility];
}
// PC 0x006CDA30 GOG 0x006CD730 Xbox 0x00051DF0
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

    CreateWriteMessage(100, RECIPIENT_UNSPECIFIED);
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
    WriteDWORD(nSkillMask);
    for (nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
    {
        if ((1 << nSkill) & nSkillMask)
        {
            WriteCHAR(pNewStats->GetSkillRank(nSkill) -
                          pOldStats->GetSkillRank(nSkill));
        }
    }

    WriteWORD(pNewStats->GetSkillPoints());
    WriteBYTE(pNewStats->GetNumFeats() - pOldStats->GetNumFeats(), 8);
    for (unsigned short j = 0; j < (unsigned short)pNewStats->GetNumFeats(); j++)
    {
        unsigned short nFeat = pNewStats->GetFeat(j);
        BOOL bAcquired = pOldStats->FeatAcquired(nFeat, NULL);
        if (!bAcquired)
        {
            WriteWORD(nFeat);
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
            WriteDWORD(lstGained.element[i]);
        }
        WriteBYTE(lstLost.num, 8);
        for (i = 0; i < lstLost.num; i++)
        {
            WriteDWORD(lstLost.element[i]);
        }
    }

    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_LEVEL_UP, MESSAGE_LEVEL_UP_CONFIRM, pBuffer, nSize);
}

// Dead code: not in the PC executable  Xbox 0x00051B00
BOOL CSWCMessage::SendPlayerToServerInventory_Unequip(OBJECT_ID oidItem, OBJECT_ID oidRepository)
{
    unsigned char* pBuffer;
    unsigned long nSize = 8;

    CreateWriteMessage(8, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidItem);
    WriteOBJECTIDClient(oidRepository);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, INVENTORY_UNEQUIP, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerInventory_Use(OBJECT_ID oidObject)
{
    unsigned char* pBuffer;
    unsigned long nSize = 4;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_INVENTORY, MESSAGE_INVENTORY_ITEM_USE, pBuffer, nSize);
}

#ifdef _XBOX

#include "aurconsole.h"
#include "nwrules.h"
#endif
#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* NetProfile(char* szArgs)
{
    if (g_pAppManager->GetClientExoApp()->GetSWCMessage() == NULL)
        sprintf(cheatreturnvalue, "Failure");
    return cheatreturnvalue;
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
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
XBOX_DICE_COMMAND(2)
XBOX_DICE_COMMAND(3)
XBOX_DICE_COMMAND(4)
XBOX_DICE_COMMAND(6)
XBOX_DICE_COMMAND(8)
XBOX_DICE_COMMAND(10)
XBOX_DICE_COMMAND(12)
XBOX_DICE_COMMAND(20)
XBOX_DICE_COMMAND(100)
#else
// Dead code: not in the PC executable
char* RollDice(char* szArgs, int nSides)
{
    int nDice = atoi(szArgs);
    if (nDice < 1)
    {
        nDice = 1;
    }
    int nRoll = g_pRules->RollDice((unsigned char)nDice, (unsigned char)nSides);
    sprintf(cheatreturnvalue, "Roll Dice %dd%d: %d", nDice, nSides, nRoll);
    return cheatreturnvalue;
}
// Dead code: not in the PC executable
char* d2(char* szArgs)
{
    return RollDice(szArgs, 2);
}
// Dead code: not in the PC executable
char* d3(char* szArgs)
{
    return RollDice(szArgs, 3);
}
// Dead code: not in the PC executable
char* d4(char* szArgs)
{
    return RollDice(szArgs, 4);
}
// Dead code: not in the PC executable
char* d6(char* szArgs)
{
    return RollDice(szArgs, 6);
}
// Dead code: not in the PC executable
char* d8(char* szArgs)
{
    return RollDice(szArgs, 8);
}
// Dead code: not in the PC executable
char* d10(char* szArgs)
{
    return RollDice(szArgs, 10);
}
// Dead code: not in the PC executable
char* d12(char* szArgs)
{
    return RollDice(szArgs, 12);
}
// Dead code: not in the PC executable
char* d20(char* szArgs)
{
    return RollDice(szArgs, 20);
}
// Dead code: not in the PC executable
char* d100(char* szArgs)
{
    return RollDice(szArgs, 100);
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
int CSWCMessage::SendPlayerToServerCheat_ComputeSafeLocation()
{
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_COMPUTE_SAFE_LOCATION, NULL, 0);
}
#endif

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_PlayVisualEffect(OBJECT_ID oidTarget,
                                                           unsigned short nVisualEffect,
                                                           float fDuration,
                                                           OBJECT_ID oidSource,
                                                           unsigned char nType)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(15, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidTarget);
    WriteSHORT(nVisualEffect);
    WriteFLOAT(fDuration);
    WriteOBJECTIDClient(oidSource);
    WriteCHAR(nType);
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

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED);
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

    CreateWriteMessage(1, RECIPIENT_UNSPECIFIED);
    WriteBOOL(TRUE);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_RAIN_OF_COWS, pBuffer, nSize);
}
#if !defined(_XBOX) || defined(_DEBUG)

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_DebugMode(BOOL bDebugMode)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(4, RECIPIENT_UNSPECIFIED);
    WriteBOOL(bDebugMode);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, CHEAT_DEBUG_MODE, pBuffer, nSize);
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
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
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFdm_heal("dm_heal", dm_heal);

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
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
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFmakesafe("makesafe", makesafe);

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* DebugMode(char* szArgs)
{
    BOOL bDebugMode = atoi(szArgs);
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    pMessage->SendPlayerToServerCheat_DebugMode(bDebugMode);
    sprintf(cheatreturnvalue, "Success");
    return cheatreturnvalue;
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFDebugMode("DebugMode", DebugMode);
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

    CreateWriteMessage(21, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidArea);
    WriteBYTE(nCount, 8);
    WriteCResRef(cResRef);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_SUMMON_NASTY, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCheat_CastSpell(unsigned long nSpellId, const Vector& vTarget,
                                                    OBJECT_ID oidTarget)
{
    float fLength;
    unsigned char nFlags = 0;
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(20, RECIPIENT_UNSPECIFIED);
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
    WriteDWORD(nSpellId);
    WriteBYTE(nFlags, 8);
    if (oidTarget != OBJECT_INVALID)
    {
        WriteOBJECTIDClient(oidTarget);
    }
    if (fLength >= 0.00001f)
    {
        WriteFLOAT(vTarget.m_fX);
        WriteFLOAT(vTarget.m_fY);
        WriteFLOAT(vTarget.m_fZ);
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

    CreateWriteMessage(sScript.GetLength() + 4, RECIPIENT_UNSPECIFIED);
    WriteCExoString(sScript);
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

    CreateWriteMessage(9, RECIPIENT_UNSPECIFIED);
    WriteOBJECTIDClient(oidObject);
    WriteDWORD(nReplyIndex);
    WriteBYTE(bEscape, 8);
    WriteDWORD(nEntryId);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_DIALOG, MESSAGE_DIALOG_REPLY, pBuffer, nSize);
}
// Dead code: not in the PC executable
char* playerpathfindrule(char* szArgs)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
        return cheatreturnvalue;
    }
    pMessage->SendPlayerToServerCheat_PlayerPathfindRule(atoi(szArgs));
    sprintf(cheatreturnvalue, "Success");
    return cheatreturnvalue;
}
// Dead code: not in the PC executable
char* showeffects(char* szArgs)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    pMessage->SendPlayerToServerCheat_ToggleFloatyEffects();
    sprintf(cheatreturnvalue, "Success");
    return cheatreturnvalue;
}
// Dead code: not in the PC executable
char* spawnnasty(char* szArgs)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pCreature == NULL || pMessage == NULL || pCreature->GetArea() == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
        return cheatreturnvalue;
    }
    char sResRef[256];
    int nCount = 6;
    strcpy(sResRef, "dagger");
    char* pSpace = strchr(szArgs, ' ');
    if (pSpace != NULL)
    {
        *pSpace = '\0';
        nCount = atoi(szArgs);
        char* sName = pSpace + 1;
        pSpace = strchr(sName, ' ');
        if (pSpace != NULL)
        {
            *pSpace = '\0';
        }
        strcpy(sResRef, sName);
    }
    pMessage->SendPlayerToServerCheat_SummonNasty(pCreature->GetArea()->m_nId, nCount, CResRef(sResRef));
    sprintf(cheatreturnvalue, "Success");
    return cheatreturnvalue;
}
// Dead code: not in the PC executable
char* setphenotype(char* szArgs)
{
    unsigned char nPhenoType;
    if (stricmp(szArgs, "normal") == 0)
    {
        nPhenoType = 0;
    }
    else if (stricmp(szArgs, "skinny") == 0)
    {
        nPhenoType = 1;
    }
    else if (stricmp(szArgs, "fat") == 0)
    {
        nPhenoType = 2;
    }
    else
    {
        return "Failure";
    }
    OBJECT_ID oidCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_nId;
    if (g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerUpdate_AppearancePhenoType(oidCreature, nPhenoType))
    {
        return "Success";
    }
    return "Failure";
}
// Dead code: not in the PC executable
char* setgender(char* szArgs)
{
    unsigned char nGender;
    if (stricmp(szArgs, "male") == 0)
    {
        nGender = 0;
    }
    else if (stricmp(szArgs, "female") == 0)
    {
        nGender = 1;
    }
    else
    {
        return "Failure";
    }
    OBJECT_ID oidCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_nId;
    if (g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerUpdate_AppearanceGender(oidCreature, nGender))
    {
        return "Success";
    }
    return "Failure";
}
// Dead code: not in the PC executable
char* setpltcolor(char* szArgs)
{
    char* pSpace = strchr(szArgs, ' ');
    if (pSpace == NULL)
    {
        return "Failure";
    }
    *pSpace = '\0';
    unsigned char nColor = atoi(pSpace + 1);
    unsigned char nLayer;
    if (stricmp(szArgs, "skin") == 0)
    {
        nLayer = 0;
    }
    else if (stricmp(szArgs, "hair") == 0)
    {
        nLayer = 1;
    }
    else if (stricmp(szArgs, "tattoo1") == 0)
    {
        nLayer = 8;
    }
    else if (stricmp(szArgs, "tattoo2") == 0)
    {
        nLayer = 9;
    }
    else
    {
        return "Failure";
    }
    OBJECT_ID oidCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_nId;
    if (g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerUpdate_AppearancePLTColor(oidCreature, nLayer, nColor))
    {
        return "Success";
    }
    return "Failure";
}
// Dead code: not in the PC executable
char* setheadvariation(char* szArgs)
{
    unsigned char nHead = atoi(szArgs);
    OBJECT_ID oidCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_nId;
    if (g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerUpdate_AppearanceHeadVariation(oidCreature, nHead))
    {
        return "Success";
    }
    return "Failure";
}
#ifndef _XBOX
// Dead code: not in the PC executable
char* setalwaysrun(char* szArgs)
{
    BOOL bAlwaysRun = atoi(szArgs);
    g_pAppManager->GetClientExoApp()->GetClientOptions()->SetAlwaysRun(bAlwaysRun);
    return "Success";
}
#endif

// Dead code: not in the PC executable
char* visualeffect(char* szArgs)
{
    CGuiInGame* pGui = g_pAppManager->m_pClientExoApp->GetInGameGui();
    CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();
    if (pGui == NULL || pMessage == NULL)
    {
        return "Failure: NULL pointers";
    }
    OBJECT_ID oidSource = g_pAppManager->m_pClientExoApp->GetPlayerCreatureId();
    OBJECT_ID oidTarget = g_pAppManager->m_pClientExoApp->GetLastTarget();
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

#if !defined(_XBOX) || defined(_DEBUG)

#include "nwcarea.h"
#include "nwcmodule.h"
#include "nwsobject.h"
#include "nwscreaturestats.h"
#include "exotlktable.h"
#endif

#if defined(_XBOX) && defined(_DEBUG)

BOOL CSWCMessage::SendPlayerToServerCheat_Resurrect()
{
    g_pExoSound->PlayOneShotSound("HEAL_PLAYER", CExoSound::PRIORITY_GROUP_POWERED_ITEM, 0, 0, 0.0f, 0.0f);
    return SendPlayerToServerMessage(MESSAGE_CHEAT, MESSAGE_CHEAT_RESURRECT, NULL, 0);
}

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearanceRace(OBJECT_ID oidCreature, unsigned short nRace)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(3, RECIPIENT_UNSPECIFIED);
    WriteCHAR('R');
    WriteOBJECTIDClient(oidCreature);
    WriteWORD(nRace);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerItem_Add(OBJECT_ID oidArea, const Vector& vPosition,
                                             const CResRef& cResRef, unsigned char nA,
                                             unsigned char nB, unsigned char nC)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(0x24, RECIPIENT_UNSPECIFIED);
    WriteCHAR('A');
    WriteOBJECTIDClient(oidArea);
    WriteFLOAT(vPosition.m_fX);
    WriteFLOAT(vPosition.m_fY);
    WriteFLOAT(vPosition.m_fZ);
    WriteBYTE(nA, 8);
    WriteBYTE(nB, 8);
    WriteBYTE(nC, 8);
    WriteCResRef(cResRef);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerParty_Add(OBJECT_ID oidArea, const Vector& vPosition,
                                              const CExoString& sTemplate)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sTemplate.GetLength() + 0x11, RECIPIENT_UNSPECIFIED);
    WriteCHAR('M');
    WriteOBJECTIDClient(oidArea);
    WriteFLOAT(vPosition.m_fX);
    WriteFLOAT(vPosition.m_fY);
    WriteFLOAT(vPosition.m_fZ);
    WriteCExoString(sTemplate);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}
#endif

#if defined(_XBOX) && defined(_DEBUG)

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
        nRace = atoi(szArgs);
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

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* dm_gettime(char* szArgs)
{
    char szLine[128];

    if (g_pAppManager->GetClientExoApp()->GetModule() != NULL)
    {
        unsigned char nMinutesPerHour = g_pAppManager->GetClientExoApp()->GetModule()->m_nMinutesPerHour;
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

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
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
        BOOL bRead = cIni.ReadIniEntry(sValue, "d:\\forcepowers.ini", "Force Powers", sKey);
        if (bRead != TRUE)
        {
            break;
        }
        bFound = TRUE;
        unsigned long nSpell = sValue.AsINT();
        if (!pCreature->m_pStats->HasSpell(0, nSpell, TRUE))
        {
            pCreature->AddSpellWithPrerequisites(nSpell);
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
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* spawnitem(char* szArgs)
{
    char szResRef[256];

    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pPlayer == NULL)
    {
        sprintf(cheatreturnvalue, "Failure");
        return cheatreturnvalue;
    }
    CSWCArea* pArea = pPlayer->GetArea();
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
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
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
            nA = atoi(szArgs);
            szArgs = pSpace + 1;
            pSpace = strchr(szArgs, ' ');
            if (pSpace != NULL)
            {
                *pSpace = 0;
                nB = atoi(szArgs);
                nC = atoi(pSpace + 1);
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

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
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
        g_pTlkTable->Fetch(nStrRef, strRes, nGender);
        pGui->AppendToMsgBuffer(strRes.m_sString, 0x10000000, 0);
    }
    g_pExoSound->PlayOneShotSound(strRes.m_resSound, 0, 0, 0, 0.0f, 0.0f);
    return g_returnCode.CStr();
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* addpartymember(char* szArgs)
{
    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pPlayer == NULL)
    {
        sprintf(cheatreturnvalue, "Failure - Player creture is NULL");
        return cheatreturnvalue;
    }
    CSWCArea* pArea = pPlayer->GetArea();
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
#endif

#if defined(_XBOX) && defined(_DEBUG)

ConsoleFunc ConFspawnitem("spawnitem", spawnitem);
ConsoleFunc ConFspawnweapon("spawnweapon", spawnweapon);
ConsoleFunc ConFdm_setrace("dm_setrace", dm_setrace);
ConsoleFunc ConFdm_gettime("dm_gettime", dm_gettime);
ConsoleFunc ConFdisplaystrref("displaystrref", displaystrref);
ConsoleFunc ConFaddpartymember("addpartymember", addpartymember);
ConsoleFunc ConFgiveforcepowers("giveforcepowers", giveforcepowers);
#endif

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearancePhenoType(OBJECT_ID oidObject,
                                                               unsigned char nPhenoType)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(2, RECIPIENT_UNSPECIFIED);
    WriteCHAR('T');
    WriteOBJECTIDClient(oidObject);
    WriteBYTE(nPhenoType, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerUpdate_AppearancePLTColor(OBJECT_ID oidObject,
                                                              unsigned char nLayer,
                                                              unsigned char nColor)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(3, RECIPIENT_UNSPECIFIED);
    WriteCHAR('L');
    WriteOBJECTIDClient(oidObject);
    WriteBYTE(nLayer, 8);
    WriteBYTE(nColor, 8);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerQuickChat(unsigned short nQuickChat)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(6, RECIPIENT_UNSPECIFIED);
    WriteWORD(nQuickChat);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_QUICK_CHAT, 0, pBuffer, nSize);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::SendPlayerToServerCreature_Add(OBJECT_ID oidObject, const Vector& vPosition,
                                                 const CExoString& sString)
{
    unsigned char* pBuffer;
    unsigned long nSize;

    CreateWriteMessage(sString.GetLength() + 17, RECIPIENT_UNSPECIFIED);
    WriteCHAR('C');
    WriteOBJECTIDClient(oidObject);
    WriteFLOAT(vPosition.m_fX);
    WriteFLOAT(vPosition.m_fY);
    WriteFLOAT(vPosition.m_fZ);
    WriteCExoString(sString);
    if (!GetWriteMessage(&pBuffer, &nSize))
    {
        return FALSE;
    }
    return SendPlayerToServerMessage(MESSAGE_GAME_OBJECT_UPDATE, PLAYER_OBJECT_UPDATE, pBuffer, nSize);
}
