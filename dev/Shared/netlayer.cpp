#include "../include/netlayerinternal.h"
#include "../include/exonet.h"
#include "exonetinternal.h"
#include "exonetextbuffer.h"
#include "../game/clientcore/include/cclientexoapp.h"
#include "../../3rdparty/zlib-1.2.3/zlib.h"

using ECBase::ECString;

const unsigned long CNetLayer::SEND_COMPRESSED_DATA = 1;
const unsigned long CNetLayer::SEND_FLUSH_CACHE = 2;
const unsigned long CNetLayer::SEND_LOW_PRIORITY = 4;
const unsigned long CNetLayer::SEND_COMPRESSED_BY_NETLAYER = 16;
const unsigned long CNetLayer::SEND_SINGLE_RECIPIENT = 32;
const unsigned long CNetLayer::PLAYERID_ALL_CLIENTS = 0xFFFFFFFF;
const unsigned long CNetLayer::PLAYERID_INVALIDID = 0xFFFFFFFE;
const unsigned long CNetLayer::PLAYERID_SERVER = 0xFFFFFFFD;
const unsigned long CNetLayer::PLAYERID_ALL_PLAYERS = 0xFFFFFFF7;
const unsigned long CNetLayer::APPLICATION_CLIENT = 0x400000;
const unsigned long CNetLayer::APPLICATION_SERVER = 0x800000;
const unsigned long CNetLayer::COMPRESS_BUFFERSIZE = NETLAYER_COMPRESS_BUFFER_SIZE;
const unsigned long CNetLayer::MESSAGE_MINIMUM_COMPRESS_SIZE = 128;
const int CNetLayer::MESSAGE_COMPRESSION_LEVEL = NETLAYER_COMPRESSION_LEVEL;
const unsigned long CNetLayer::ENUM_SESSIONS_INTERVAL = 3000;
const unsigned long CNetLayer::ENUM_SESSIONS_LIST_INTERVAL = 10000;
const unsigned long CNetLayer::PURGE_CONNECTIONS_INTERVAL = 30000;
const unsigned long CNetLayer::CONNECTION_PENDING = 2;
const unsigned long CNetLayer::SLIDING_WINDOW_INVALIDID = 0xFFFFFFFF;
const unsigned long CNetLayer::TIME_PURGE_ADDRESSES = 30;

const unsigned long CNetLayer::PROTOCOL_UDP = CExoNet::PROTOCOL_UDP;
const unsigned long CNetLayer::PROTOCOL_ADDRTRANSLATE = CExoNet::PROTOCOL_ADDRTRANSLATE;
const unsigned long CNetLayer::INSTANCE_CLIENT = CExoNet::INSTANCE_CLIENT;
const unsigned long CNetLayer::INSTANCE_SERVER = CExoNet::INSTANCE_SERVER;

// PC 0x00A32B50
CExtendedServerInfo::CExtendedServerInfo()
{
    m_bPasswordRequired = FALSE;
    m_nMinLevel = 255;
    m_nMaxLevel = 255;
    m_nPlayerCount = 0;
    m_nMaxPlayers = 0;
    m_bAllowLocalVaultChars = TRUE;
    m_bPauseAndPlay = FALSE;
    m_bMultiplayerEnabled = FALSE;
    m_nPVPSetting = 1;
    m_nGameType = 0;
}

// PC 0x00A32BE0
CNetLayerSessionInfo::CNetLayerSessionInfo()
{
    m_nConnectionId = CExoNet::CONNECTIONID_INVALIDID;
    m_nSendConnectionId = CExoNet::CONNECTIONID_INVALIDID;
    m_nPort = 0;
    memset(m_nPingPacketSent, 0, sizeof(m_nPingPacketSent));
    memset(m_nPingPacketReceived, 0, sizeof(m_nPingPacketReceived));
    m_nPingTotalTime = 0;
    m_nPingNumPackets = 0;
    m_bPingActive = FALSE;
    m_nPingPacketTimeout = 0xFFFFFFFF;
    m_pExtendedInfo = new CExtendedServerInfo();
    m_bHasChanged = FALSE;
    m_bRecievedBNXR = FALSE;
    m_nLastUpdate = 0;
}

// PC 0x00A32CB0
CExtendedServerInfo::~CExtendedServerInfo()
{
}

// PC 0x00A32D20
CExtendedServerInfo* CExtendedServerInfo::operator=(CNetLayerSessionInfo& pIn)
{
    m_bPasswordRequired = pIn.m_pExtendedInfo->m_bPasswordRequired;
    m_nMinLevel = pIn.m_pExtendedInfo->m_nMinLevel;
    m_nMaxLevel = pIn.m_pExtendedInfo->m_nMaxLevel;
    m_nPlayerCount = pIn.m_pExtendedInfo->m_nPlayerCount;
    m_nMaxPlayers = pIn.m_pExtendedInfo->m_nMaxPlayers;
    m_sModuleName = pIn.m_pExtendedInfo->m_sModuleName;
    m_bAllowLocalVaultChars = pIn.m_pExtendedInfo->m_bAllowLocalVaultChars;
    m_bPauseAndPlay = pIn.m_pExtendedInfo->m_bPauseAndPlay;
    m_bMultiplayerEnabled = pIn.m_pExtendedInfo->m_bMultiplayerEnabled;
    m_nPVPSetting = pIn.m_pExtendedInfo->m_nPVPSetting;
    m_sModuleDescription = pIn.m_pExtendedInfo->m_sModuleDescription;
    m_sBuild = pIn.m_pExtendedInfo->m_sBuild;
    m_nGameType = pIn.m_pExtendedInfo->m_nGameType;
    m_bOnePartyOnly = pIn.m_pExtendedInfo->m_bOnePartyOnly;
    m_bLegalChars = pIn.m_pExtendedInfo->m_bLegalChars;
    m_nGameLanguage = pIn.m_pExtendedInfo->m_nGameLanguage;
    return this;
}

// PC 0x00A32E90
BOOL CNetLayer::Initialize(CClientExoApp* pExoApp)
{
    if (m_bInitialized == TRUE)
    {
        return FALSE;
    }
    m_bClientConnected = FALSE;
    m_bPlayerPermission = FALSE;
    m_bGameMasterPermission = FALSE;
    m_pcExoApp = pExoApp;
    m_nServerSlidingWindowId = SLIDING_WINDOW_INVALIDID;
    m_bServerMode = FALSE;
    m_nSessionMaxPlayers = 0;
    m_bEnumeratingSessions = FALSE;
    m_nPurgeConnectionsTime = 0;
    m_pcExoNet = new CExoNetInternal(pExoApp);
    m_pebFrameStorage = new CExoNetExtendableBuffer();
    for (unsigned long nPlayer = 0; nPlayer < NETLAYER_MAX_PLAYERS; nPlayer++)
    {
        m_aWindows[nPlayer].Initialize(this);
        m_pcPlayerInfo[nPlayer].Initialize();
    }
    m_nHighestSlidingWindow = 0;
    m_bInitialized = TRUE;
    m_bEnumeratingSessions = FALSE;
    m_bEnumerateSpecific = FALSE;
    m_bEnumerateLAN = FALSE;
    m_nEnumerateSessionsTime = 0;
    m_nEnumerateSessionsListTime = 0;
    m_nPurgeConnectionsTime = 0;
    m_pcSessionInfo = NULL;
    m_nSessionSectionLimit[0] = 0;
    m_nSessionSectionLimit[1] = 0;
    m_nSessionSectionLimit[2] = 0;
    m_nSessionSectionLimit[3] = 0;
    m_nNumSessions = 0;
    m_bConnectPending = FALSE;
    m_nConnectType = 0;
    m_nConnectState = 0;
    m_nConnectResult = 0;
    m_nConnectionError = 0;
    m_nConnectSendConnectionId = 0;
    m_nConnectConnectionId = 0;
    m_nConnectTimeout = 0;
    m_bAddressTranslationStarted = FALSE;
    m_bAddressTranslationComplete = FALSE;
    m_nAddressTranslationResult = 0;
    m_nAddressTranslationTimeout = 0;
    m_bPlayerPermission = FALSE;
    m_bGameMasterPermission = FALSE;
    m_nDisconnectStrref = 0;
    m_EnumerateListSection2.m_nNumAddresses = 0;
    m_EnumerateListSection2.m_pAddresses = NULL;
    m_EnumerateListSection1.m_nNumAddresses = 0;
    m_EnumerateListSection1.m_pAddresses = NULL;
    m_EnumerateListSection3.m_nNumAddresses = 0;
    m_EnumerateListSection3.m_pAddresses = NULL;
    m_nExpansionPackReqd = 0;
    m_nConnectSlidingWindowId = SLIDING_WINDOW_INVALIDID;
    m_bAnyWindowBehind = FALSE;
    return TRUE;
}

// PC 0x00A330A0
BOOL CNetLayer::MessageArrived(unsigned long nProtocol, unsigned long nSocket, unsigned long nEvent,
                               BOOL bRemoveMessage)
{
    if (m_bInitialized == TRUE)
    {
        return m_pcExoNet->MessageArrived(nProtocol, nSocket, nEvent, bRemoveMessage);
    }
    return FALSE;
}

// PC 0x00A330C0
void CNetLayer::SetAddressTranslationResult(hostent* pHost)
{
    m_pcExoNet->SetAddressTranslationResult(pHost);
}

// PC 0x00A330D0
BOOL CNetLayer::UncompressMessage(unsigned long nPlayerId, unsigned char* pData, unsigned long nSize)
{
    if (nSize < CExoNet::FRAME_HEADER_LENGTH)
    {
        return FALSE;
    }
    if (!(pData[7] & NETLAYER_FRAME_FLAG_COMPRESSED))
    {
        return m_pcExoApp->HandleMessage(nPlayerId, pData + CExoNet::FRAME_HEADER_LENGTH,
                                         nSize - CExoNet::FRAME_HEADER_LENGTH, FALSE);
    }
    if (nSize < CExoNet::FRAME_HEADER_LENGTH + sizeof(unsigned long))
    {
        return FALSE;
    }
    uLongf nUncompressedSize = pData[CExoNet::FRAME_HEADER_LENGTH];
    nUncompressedSize += pData[CExoNet::FRAME_HEADER_LENGTH + 1] << 8;
    nUncompressedSize += pData[CExoNet::FRAME_HEADER_LENGTH + 2] << 16;
    nUncompressedSize += pData[CExoNet::FRAME_HEADER_LENGTH + 3] << 24;
    unsigned long nBufferSize = nUncompressedSize;
    if (nBufferSize > NETLAYER_MAX_UNCOMPRESSED_SIZE)
    {
        return FALSE;
    }
    unsigned char* pBuffer;
    if (nBufferSize < COMPRESS_BUFFERSIZE)
    {
        pBuffer = m_pDecompressionBuffer;
    }
    else
    {
        pBuffer = new unsigned char[nBufferSize];
    }
    if (pBuffer == NULL)
    {
        return FALSE;
    }
    z_stream* pStream = NULL;
    BOOL bDeflated = FALSE;
    int nResult;
    if (!(pData[7] & NETLAYER_FRAME_FLAG_DEFLATED))
    {
        nResult = uncompress(pBuffer, &nUncompressedSize, pData + CExoNet::FRAME_HEADER_LENGTH + sizeof(unsigned long),
                             nSize - CExoNet::FRAME_HEADER_LENGTH - sizeof(unsigned long));
    }
    else
    {
        if (nPlayerId == PLAYERID_INVALIDID)
        {
            goto HandleMessage;
        }
        unsigned long nWindow;
        for (nWindow = 0; nWindow <= m_nHighestSlidingWindow; nWindow++)
        {
            if (m_aWindows[nWindow].GetWindowInUse() == TRUE && m_aWindows[nWindow].GetPlayerId() == nPlayerId &&
                m_aWindows[nWindow].m_pDecompressionStream)
            {
                break;
            }
        }
        if (nWindow > m_nHighestSlidingWindow)
        {
            goto HandleMessage;
        }
        pStream = m_aWindows[nWindow].m_pDecompressionStream;
        pStream->next_in = pData + CExoNet::FRAME_HEADER_LENGTH + sizeof(unsigned long);
        pStream->avail_in = nSize - CExoNet::FRAME_HEADER_LENGTH - sizeof(unsigned long);
        bDeflated = TRUE;
        pStream->total_in = 0;
        pStream->next_out = pBuffer;
        pStream->avail_out = nBufferSize;
        pStream->total_out = 0;
        nResult = inflate(pStream, Z_SYNC_FLUSH);
        nBufferSize -= pStream->avail_out;
    }
    if (nResult != Z_OK)
    {
        if (nBufferSize >= COMPRESS_BUFFERSIZE)
        {
            delete[] pBuffer;
        }
        nBufferSize *= 2;
        nUncompressedSize = nBufferSize;
        if (nBufferSize < COMPRESS_BUFFERSIZE)
        {
            pBuffer = m_pDecompressionBuffer;
        }
        else
        {
            pBuffer = new unsigned char[nBufferSize];
        }
        if (pBuffer == NULL)
        {
            return FALSE;
        }
        if (bDeflated)
        {
            pStream->next_in = pData + CExoNet::FRAME_HEADER_LENGTH + sizeof(unsigned long);
            pStream->avail_in = nSize - CExoNet::FRAME_HEADER_LENGTH - sizeof(unsigned long);
            pStream->total_in = 0;
            pStream->next_out = pBuffer;
            pStream->avail_out = nBufferSize;
            pStream->total_out = 0;
            nResult = inflate(pStream, Z_SYNC_FLUSH);
            nBufferSize -= pStream->avail_out;
        }
        else
        {
            nResult = uncompress(pBuffer, &nUncompressedSize,
                                 pData + CExoNet::FRAME_HEADER_LENGTH + sizeof(unsigned long),
                                 nSize - CExoNet::FRAME_HEADER_LENGTH - sizeof(unsigned long));
        }
        if (nResult != Z_OK)
        {
            if (nBufferSize >= COMPRESS_BUFFERSIZE)
            {
                delete[] pBuffer;
            }
            return FALSE;
        }
    }
HandleMessage:
    BOOL bResult = m_pcExoApp->HandleMessage(nPlayerId, pBuffer, nUncompressedSize, FALSE);
    if (nBufferSize >= COMPRESS_BUFFERSIZE)
    {
        delete[] pBuffer;
    }
    return bResult;
}

// PC 0x00A33370
BOOL CNetLayer::PlacePacketInSendQueues(unsigned long nSlidingWindow, BOOL bHighPriority, unsigned char* pData,
                                        unsigned long nSize, BOOL bReserved)
{
    if (nSize == 0)
    {
        return FALSE;
    }
    unsigned short nUnusedFrame = m_pebFrameStorage->GetUnusedFrame(TRUE);
    if (nUnusedFrame == CExoNetExtendableBuffer::INVALID_FRAME)
    {
        return FALSE;
    }
    if (!m_pebFrameStorage->SetFrameData(nUnusedFrame, pData, nSize, 0, TRUE, FALSE))
    {
        return FALSE;
    }
    m_pebFrameStorage->ChangeFrameReference(nUnusedFrame, 1, TRUE);
    if (bHighPriority == TRUE)
    {
        m_aWindows[nSlidingWindow].AddToHighOutgoingQueue(nUnusedFrame);
    }
    else
    {
        m_aWindows[nSlidingWindow].AddToLowOutgoingQueue(nUnusedFrame);
    }
    return TRUE;
}

// PC 0x00A33420
BOOL CNetLayer::PacketizeSmallMessageToPlayer(unsigned long nPlayerId, unsigned char* pData, unsigned long nSize,
                                              unsigned long nFlags)
{
    for (unsigned long nWindow = 0; nWindow < NETLAYER_MAX_PLAYERS; nWindow++)
    {
        BOOL bSend = FALSE;
        unsigned long nWindowPlayerId = m_aWindows[nWindow].GetPlayerId();
        if (nWindowPlayerId == nPlayerId)
        {
            bSend = TRUE;
        }
        else if (nWindowPlayerId != PLAYERID_INVALIDID)
        {
            if (m_aWindows[nWindow].GetWindowInUse() == TRUE && nPlayerId == PLAYERID_ALL_CLIENTS)
            {
                bSend = TRUE;
            }
            else if (nPlayerId == PLAYERID_ALL_PLAYERS && GetPlayerInfo(nWindowPlayerId)->m_bPlayerPrivileges == TRUE)
            {
                bSend = TRUE;
            }
        }
        if (bSend)
        {
            unsigned char* pBuffer;
            unsigned long nBufferSize;
            BOOL bHighPriority;
            if (nFlags & SEND_LOW_PRIORITY)
            {
                bHighPriority = FALSE;
                pBuffer = m_aWindows[nWindow].m_pLowPriorityHoldBuffer;
                nBufferSize = m_aWindows[nWindow].m_nLowPriorityHoldBufferSize;
            }
            else
            {
                bHighPriority = TRUE;
                pBuffer = m_aWindows[nWindow].m_pHighPriorityHoldBuffer;
                nBufferSize = m_aWindows[nWindow].m_nHighPriorityHoldBufferSize;
            }
            BOOL bBufferSent = FALSE;
            if ((nFlags & SEND_FLUSH_CACHE) && nBufferSize != 0)
            {
                PlacePacketInSendQueues(nWindow, bHighPriority, pBuffer, nBufferSize, TRUE);
                bBufferSent = TRUE;
                nBufferSize = 0;
                memset(pBuffer, 0, NETLAYER_HOLD_BUFFER_SIZE);
            }
            unsigned long nPacket = 0;
            unsigned long nBytesLeft = nSize;
            while (nBytesLeft > 0 || nPacket == 0)
            {
                if (nBytesLeft + nBufferSize + CExoNet::FRAME_HEADER_LENGTH > CExoNet::MAX_MESSAGE_LENGTH)
                {
                    PlacePacketInSendQueues(nWindow, bHighPriority, pBuffer, nBufferSize, TRUE);
                    bBufferSent = TRUE;
                    nBufferSize = 0;
                    memset(pBuffer, 0, NETLAYER_HOLD_BUFFER_SIZE);
                }
                unsigned char* pHeader = pBuffer + nBufferSize;
                nBufferSize += CExoNet::FRAME_HEADER_LENGTH;
                memset(pHeader, 0, CExoNet::FRAME_HEADER_LENGTH);
                if (nPacket == 0)
                {
                    if (nFlags & SEND_COMPRESSED_BY_NETLAYER)
                    {
                        pHeader[7] |= NETLAYER_FRAME_FLAG_COMPRESSED;
                    }
                    if (nFlags & SEND_SINGLE_RECIPIENT)
                    {
                        pHeader[7] |= NETLAYER_FRAME_FLAG_DEFLATED;
                    }
                    pHeader[7] |= NETLAYER_FRAME_FLAG_MULTIPART;
                    pHeader[8] = 0;
                    pHeader[9] = 1;
                    if (nSize > 0xFFFF)
                    {
                        pHeader[7] |= NETLAYER_FRAME_FLAG_LARGE_SIZE;
                        pHeader[10] = (unsigned char)(nSize >> 8);
                        pHeader[11] = (unsigned char)nSize;
                        pHeader[12] = (unsigned char)(nSize >> 24);
                        pHeader[13] = (unsigned char)(nSize >> 16);
                    }
                    else
                    {
                        pHeader[7] &= ~NETLAYER_FRAME_FLAG_LARGE_SIZE;
                        pHeader[10] = (unsigned char)(nSize >> 8);
                        pHeader[11] = (unsigned char)nSize;
                        pHeader[12] = 0;
                        pHeader[13] = 0;
                    }
                }
                if (bHighPriority == TRUE)
                {
                    pHeader[7] |= NETLAYER_FRAME_FLAG_HIGH_PRIORITY;
                }
                nPacket++;
                unsigned long nCopySize = CExoNet::MAX_MESSAGE_LENGTH - nBufferSize;
                if (nCopySize > nBytesLeft)
                {
                    nCopySize = nBytesLeft;
                }
                if (nCopySize != 0)
                {
                    memcpy(pBuffer + nBufferSize, pData + nSize - nBytesLeft, nCopySize);
                }
                nBufferSize += nCopySize;
                nBytesLeft -= nCopySize;
            }
            if ((nFlags & SEND_FLUSH_CACHE) || nBufferSize >= CExoNet::MIN_DESIRED_MESSAGE_LENGTH)
            {
                PlacePacketInSendQueues(nWindow, bHighPriority, pBuffer, nBufferSize, TRUE);
                nBufferSize = 0;
                memset(pBuffer, 0, NETLAYER_HOLD_BUFFER_SIZE);
                bBufferSent = TRUE;
            }
            if (bBufferSent == TRUE || nBufferSize == 0)
            {
                m_aWindows[nWindow].SetFauxNagleTimer();
            }
            if (bHighPriority == TRUE)
            {
                m_aWindows[nWindow].m_nHighPriorityHoldBufferSize = nBufferSize;
            }
            else
            {
                m_aWindows[nWindow].m_nLowPriorityHoldBufferSize = nBufferSize;
            }
        }
    }
    return TRUE;
}

// PC 0x00A336D0
BOOL CNetLayer::PurgeConnections()
{
    m_pcExoNet->ClearNetworkAddressProtect();
    for (unsigned long nWindow = 0; nWindow < NETLAYER_MAX_PLAYERS; nWindow++)
    {
        CNetLayerWindow* pWindow = &m_aWindows[nWindow];
        if (pWindow->m_bWindowInUse == TRUE)
        {
            m_pcExoNet->SetNetworkAddressProtect(pWindow->m_nConnectionId, TRUE);
            m_pcExoNet->SetNetworkAddressProtect(pWindow->m_nSendConnectionId, TRUE);
        }
    }
    m_pcExoNet->ClearUnusedNetworkAddresses(TIME_PURGE_ADDRESSES);
    return TRUE;
}

// PC 0x00A33730
BOOL CNetLayer::ConnectionIdToSlidingWindow(unsigned long nConnectionId, unsigned long* pSlidingWindow)
{
    for (unsigned long nWindow = 0; nWindow < NETLAYER_MAX_PLAYERS; nWindow++)
    {
        BOOL bWindowInUse = m_aWindows[nWindow].GetWindowInUse();
        if (bWindowInUse == TRUE && m_aWindows[nWindow].GetConnectionId() == nConnectionId)
        {
            *pSlidingWindow = nWindow;
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00A33770
BOOL CNetLayer::PlayerIdToSlidingWindow(unsigned long nPlayerId, unsigned long* pSlidingWindow)
{
    for (unsigned long nWindow = 0; nWindow < NETLAYER_MAX_PLAYERS; nWindow++)
    {
        BOOL bWindowInUse = m_aWindows[nWindow].GetWindowInUse();
        if (bWindowInUse == TRUE && m_aWindows[nWindow].GetPlayerId() == nPlayerId)
        {
            *pSlidingWindow = nWindow;
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00A337B0
BOOL CNetLayer::PlayerIdToConnectionId(unsigned long nPlayerId, unsigned long* pConnectionId)
{
    if (m_pcPlayerInfo[nPlayerId].m_bPlayerInUse)
    {
        unsigned long nSlidingWindow = m_pcPlayerInfo[nPlayerId].m_nSlidingWindowId;
        if (m_aWindows[nSlidingWindow].m_bWindowInUse)
        {
            *pConnectionId = m_aWindows[nSlidingWindow].m_nConnectionId;
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00A337F0
BOOL CNetLayer::SetSlidingWindow(unsigned long nSendConnectionId, unsigned long nConnectionId,
                                 unsigned long* pSlidingWindow)
{
    unsigned long nFreeWindow = SLIDING_WINDOW_INVALIDID;
    for (unsigned long nWindow = 0; nWindow < NETLAYER_MAX_PLAYERS; nWindow++)
    {
        if (m_aWindows[nWindow].GetWindowInUse() == TRUE && m_aWindows[nWindow].m_nConnectionId == nConnectionId &&
            m_aWindows[nWindow].m_nSendConnectionId == nSendConnectionId)
        {
            *pSlidingWindow = nWindow;
            return TRUE;
        }
        if (nFreeWindow == SLIDING_WINDOW_INVALIDID && m_aWindows[nWindow].GetWindowInUse() == FALSE)
        {
            nFreeWindow = nWindow;
        }
    }
    if (nFreeWindow != SLIDING_WINDOW_INVALIDID)
    {
        (m_aWindows + nFreeWindow)->m_bWindowInUse = TRUE;
        (m_aWindows + nFreeWindow)->m_nPlayerId = nFreeWindow;
        (m_aWindows + nFreeWindow)->m_nConnectionId = nConnectionId;
        (m_aWindows + nFreeWindow)->m_nSendConnectionId = nSendConnectionId;
        (m_aWindows + nFreeWindow)->SetFauxNagleTimer();
        (m_aWindows + nFreeWindow)->SetAckTimer();
        (m_aWindows + nFreeWindow)->SetInFrameTimer();
        (m_aWindows + nFreeWindow)->InitializeCompressionBuffers();
        if (m_nHighestSlidingWindow < nFreeWindow)
        {
            m_nHighestSlidingWindow = nFreeWindow;
        }
        *pSlidingWindow = nFreeWindow;
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A338B0
BOOL CNetLayer::StartProtocol(unsigned long nProtocol, unsigned long nSendPort, unsigned long nReceivePort,
                              unsigned long nProtocolOptions)
{
    return m_pcExoNet->InitializeProtocol(nProtocol, nSendPort, nReceivePort, nProtocolOptions);
}

// PC 0x00A338C0
BOOL CNetLayer::EndProtocol(unsigned long nProtocol)
{
    return m_pcExoNet->ShutDownProtocol(nProtocol);
}

// PC 0x00A338D0
unsigned long CNetLayer::GetNumberLocalAdapters(unsigned long nProtocol)
{
    return m_pcExoNet->GetNumberLocalAdapters(nProtocol);
}

// PC 0x00A338E0
const ECString& CNetLayer::GetLocalAdapterString(unsigned long nProtocol, unsigned long nAdapter)
{
    return m_pcExoNet->GetLocalAdapterString(nProtocol, nAdapter);
}

// PC 0x00A338F0
unsigned long CNetLayer::GetPlayerAveragePing(unsigned long nPlayerId)
{
    if (nPlayerId < NETLAYER_MAX_PLAYERS)
    {
        return m_aWindows[nPlayerId].m_nAveragePing;
    }
    return 0;
}

// PC 0x00A33910
BOOL CNetLayer::StartServerMode(const ECString& sSessionName, unsigned long nMaxPlayers)
{
    if (m_bServerMode == TRUE)
    {
        return FALSE;
    }
    m_bServerMode = TRUE;
    m_sSessionName = sSessionName;
    m_sPlayerPassword = L"";
    m_sGameMasterPassword = L"";
    m_nSessionMaxPlayers = nMaxPlayers;
    if (nMaxPlayers > NETLAYER_MAX_PLAYERS)
    {
        m_nSessionMaxPlayers = NETLAYER_MAX_PLAYERS;
    }
    return TRUE;
}

// PC 0x00A33980
BOOL CNetLayer::GetPasswordRequired()
{
    if (m_sPlayerPassword != "")
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A33A00
BOOL CNetLayer::SetPlayerPassword(const ECString& sPassword)
{
    if (!m_bServerMode)
    {
        return FALSE;
    }
    m_sPlayerPassword = sPassword;
    return TRUE;
}

// PC 0x00A33A30
BOOL CNetLayer::SetGameMasterPassword(const ECString& sPassword)
{
    if (!m_bServerMode)
    {
        return FALSE;
    }
    m_sGameMasterPassword = sPassword;
    return TRUE;
}

// PC 0x00A33A60
BOOL CNetLayer::EndServerMode()
{
    if (!m_bServerMode)
    {
        return FALSE;
    }
    m_bServerMode = FALSE;
    return TRUE;
}

// PC 0x00A33A80
unsigned long CNetLayer::GetLocalPrivileges(unsigned long nConnectType)
{
    if (nConnectType == NETLAYER_CONNECTTYPE_GAMEMASTER)
    {
        return m_bGameMasterPermission;
    }
    if (nConnectType == NETLAYER_CONNECTTYPE_PLAYER)
    {
        return m_bPlayerPermission;
    }
    return 0;
}

// PC 0x00A33AB0
BOOL CNetLayer::EnumerateSessionsLoop()
{
    if (ECBase::GetTickCount() - m_nEnumerateSessionsTime >= ENUM_SESSIONS_INTERVAL)
    {
        if (!m_bConnectPending)
        {
            unsigned char pAddress[16];
            if (m_bEnumerateSpecific == TRUE)
            {
                *(unsigned long*)pAddress = m_pcExoNet->m_cSpecificInternetAddress.sin_addr.s_addr;
                SetNetworkAddressData(CExoNet::PROTOCOL_UDP, pAddress, NULL, m_pcExoNet->m_nSpecificInternetPort);
            }
            else
            {
                m_pcExoNet->GetProtocolInitialized(CExoNet::PROTOCOL_UDP);
            }
        }
        m_nEnumerateSessionsTime = ECBase::GetTickCount();
    }
    return TRUE;
}

// PC 0x00A33B50
BOOL CNetLayer::StartPing(unsigned long nSessionId)
{
    if (m_bEnumeratingSessions == FALSE)
    {
        return FALSE;
    }
    if (m_pcSessionInfo[nSessionId].m_bPingActive == FALSE)
    {
        m_pcSessionInfo[nSessionId].m_bPingActive = TRUE;
        for (unsigned long nPing = 0; nPing < 4; nPing++)
        {
            m_pcSessionInfo[nSessionId].SetPingPacketSent(nPing, 0xFFFFFFFF);
            m_pcSessionInfo[nSessionId].SetPingPacketReceived(nPing, 0xFFFFFFFF);
        }
        m_pcSessionInfo[nSessionId].m_nPingPacketTimeout = 0xFFFFFFFF;
    }
    else
    {
        unsigned long nTime = ECBase::GetTickCount();
        for (unsigned long nPing = 0; nPing < 4; nPing++)
        {
            if (nTime > m_pcSessionInfo[nSessionId].GetPingPacketTimeout())
            {
                m_pcSessionInfo[nSessionId].SetPingPacketReceived(nPing, 0xFFFFFFFF);
                EndPing(nSessionId);
                StartPing(nSessionId);
            }
        }
    }
    return TRUE;
}

// PC 0x00A33C30
BOOL CNetLayer::EndPing(unsigned long nSessionId)
{
    BOOL bPacketLost = FALSE;
    for (int nPing = 3; nPing >= 0; nPing--)
    {
        if (m_pcSessionInfo[nSessionId].GetPingPacketReceived(nPing) == 0xFFFFFFFF)
        {
            bPacketLost = TRUE;
            break;
        }
    }
    if (!bPacketLost)
    {
        for (int nPing = 3; nPing >= 0; nPing--)
        {
            CNetLayerSessionInfo* pSessionInfo = &m_pcSessionInfo[nSessionId];
            unsigned long nDelta;
            if (pSessionInfo->GetPingPacketReceived(nPing) < m_pcSessionInfo[nSessionId].GetPingPacketSent(nPing))
            {
                nDelta = 10;
            }
            else
            {
                nDelta = pSessionInfo->GetPingPacketReceived(nPing) -
                         m_pcSessionInfo[nSessionId].GetPingPacketSent(nPing);
            }
            pSessionInfo->m_nPingTotalTime += nDelta;
            pSessionInfo->m_nPingNumPackets++;
            SetSessionInfoChanged(nSessionId, TRUE);
        }
    }
    for (unsigned long nPing = 0; nPing < 4; nPing++)
    {
        m_pcSessionInfo[nSessionId].SetPingPacketSent(nPing, 0xFFFFFFFF);
        m_pcSessionInfo[nSessionId].SetPingPacketReceived(nPing, 0xFFFFFFFF);
    }
    m_pcSessionInfo[nSessionId].m_nPingPacketTimeout = 0xFFFFFFFF;
    m_pcSessionInfo[nSessionId].m_bPingActive = FALSE;
    return TRUE;
}

// PC 0x00A33D90
void CNetLayer::ClearSessionInfoChanged(unsigned long nSessionSection)
{
    for (unsigned long nSession = nSessionSection * m_nSessionSectionSize;
         nSession <= m_nSessionSectionLimit[nSessionSection]; nSession++)
    {
        if (m_pcSessionInfo[nSession].m_nConnectionId != CExoNet::CONNECTIONID_INVALIDID)
        {
            m_pcSessionInfo[nSession].m_bHasChanged = FALSE;
        }
    }
    m_bSessionInfoChanged[nSessionSection] = FALSE;
}

// PC 0x00A33DF0
BOOL CNetLayer::GetPlayerAddressData(unsigned long nConnectionId, unsigned long* pProtocol, unsigned char** pAddress,
                                     unsigned char** pAddressExtra, unsigned long* pPort)
{
    return m_pcExoNet->GetNetworkAddressData(nConnectionId, pProtocol, pAddress, pAddressExtra, pPort);
}

// PC 0x00A33E00
unsigned long CNetLayer::SetNetworkAddressData(unsigned long nProtocol, unsigned char* pAddress,
                                               unsigned char* pAddressExtra, unsigned long nPort)
{
    unsigned long nConnectionId = m_pcExoNet->SetNetworkAddressData(nProtocol, pAddress, pAddressExtra, nPort);
    if (nConnectionId == CExoNet::CONNECTIONID_INVALIDID)
    {
        PurgeConnections();
        nConnectionId = m_pcExoNet->SetNetworkAddressData(nProtocol, pAddress, pAddressExtra, nPort);
    }
    return nConnectionId;
}

// PC 0x00A33E50
BOOL CNetLayer::TranslateAddressFromString(char* pString, unsigned long* pProtocol, unsigned char* pAddress,
                                           unsigned char* pAddressExtra, unsigned long* pPort)
{
    return m_pcExoNet->TranslateAddressFromString(pString, pProtocol, pAddress, pAddressExtra, pPort);
}

// PC 0x00A33E60
void CNetLayer::StoreMessage(unsigned char* pData, unsigned long nSize)
{
    m_pcExoNet->StoreMessage(pData, nSize, 0);
}

// PC 0x00A33E80
unsigned long CNetLayer::GetSessionMaxPlayers()
{
    return m_nSessionMaxPlayers;
}

// PC 0x00A33E90
void CNetLayer::SetSessionMaxPlayers(unsigned long nMaxPlayers)
{
    m_nSessionMaxPlayers = (nMaxPlayers >= NETLAYER_MAX_SLIDING_WINDOWS) ? NETLAYER_MAX_SLIDING_WINDOWS : nMaxPlayers;
}

// PC 0x00A33EB0
const ECString& CNetLayer::GetSessionName()
{
    return m_sSessionName;
}

// PC 0x00A33EC0
void CNetLayer::SetSessionName(const ECString& sSessionName)
{
    m_sSessionName = sSessionName;
}

// PC 0x00A33ED0
unsigned long CNetLayer::GetUDPRecievePort()
{
    return m_pcExoNet->GetProtocolReceivePort(CExoNet::PROTOCOL_UDP);
}

// PC 0x00A33EE0
unsigned long CNetLayer::GetPortBySessionId(unsigned long nSessionId)
{
    return m_pcExoNet->GetNetworkAddressPort(m_pcSessionInfo[nSessionId].m_nSendConnectionId);
}

// PC 0x00A33F00
CNetLayerSessionInfo* CNetLayer::GetSessionInfo(unsigned long nSessionId)
{
    if (nSessionId < m_nNumSessions && m_pcSessionInfo[nSessionId].m_nConnectionId != CExoNet::CONNECTIONID_INVALIDID)
    {
        return &m_pcSessionInfo[nSessionId];
    }
    return NULL;
}

// PC 0x00A33F30
BOOL CNetLayer::StartConnectToSession(unsigned long nSessionId, const ECString& sPlayerName, int nPlayerLanguage,
                                      BOOL bPlayBack, const ECString& sPassword, unsigned long nTimeOut,
                                      unsigned long nConnectionType, const ECString& sCDKey)
{
    if (m_bConnectPending == TRUE || nSessionId >= m_nNumSessions)
    {
        return FALSE;
    }
    m_pcExoApp->m_bApplicationIdsMatch = FALSE;
    m_bConnectPending = TRUE;
    m_bClientConnected = FALSE;
    m_bPlayerPermission = FALSE;
    m_bGameMasterPermission = FALSE;
    m_nConnectSlidingWindowId = SLIDING_WINDOW_INVALIDID;
    m_sConnectPassword = sPassword;
    m_nConnectType = nConnectionType;
    m_nConnectState = 0;
    m_nConnectResult = 0;
    m_nConnectionError = 0;
    m_nConnectSendConnectionId = 0;
    m_nConnectConnectionId = m_pcSessionInfo[nSessionId].m_nConnectionId;
    m_nConnectTimeout = ECBase::GetTickCount() + nTimeOut * 1000;
    if (m_pServerInfo == NULL)
    {
        m_pServerInfo = new CExtendedServerInfo();
    }
    *m_pServerInfo = m_pcSessionInfo[nSessionId];
    return TRUE;
}

// PC 0x00A34080
BOOL CNetLayer::EndConnectToSession()
{
    if (!m_bConnectPending)
    {
        return FALSE;
    }
    m_bClientConnected = FALSE;
    m_bConnectPending = FALSE;
    m_nConnectState = 0;
    m_nConnectResult = 0;
    m_nConnectSendConnectionId = CExoNet::CONNECTIONID_INVALIDID;
    m_nConnectConnectionId = CExoNet::CONNECTIONID_INVALIDID;
    m_nConnectTimeout = 0;
    return TRUE;
}

// PC 0x00A340D0
unsigned long CNetLayer::GetConnectionError()
{
    if (!GetClientConnected() && !m_bConnectPending)
    {
        return m_nConnectionError;
    }
    return 0;
}

// PC 0x00A34100
unsigned long CNetLayer::ConnectToSessionLoop()
{
    if (!m_bConnectPending)
    {
        return 0;
    }
    if (m_nConnectState == 1)
    {
        return m_nConnectResult;
    }
    if (m_nConnectTimeout <= ECBase::GetTickCount())
    {
        m_nConnectState = 0;
        m_nConnectResult = 0;
        m_nConnectionError = NETLAYER_CONNECT_ERR_REPLY_TIMEOUT;
        return 0;
    }
    return CONNECTION_PENDING;
}

// PC 0x00A34160
BOOL CNetLayer::DisconnectFromSession()
{
    BOOL bResult = GetClientConnected();
    if (!bResult)
    {
        return bResult;
    }
    DropConnectionToServer();
    return TRUE;
}

// PC 0x00A34190
BOOL CNetLayer::DropConnectionToServer()
{
    if (GetClientConnected())
    {
        m_pcExoApp->m_bApplicationIdsMatch = FALSE;
        m_aWindows[m_nServerSlidingWindowId].ShutDown();
        m_nServerSlidingWindowId = SLIDING_WINDOW_INVALIDID;
    }
    return TRUE;
}

// PC 0x00A341E0
BOOL CNetLayer::IsConnectedToLocalhost()
{
    return m_pcExoNet->IsLocalConnection(m_aWindows[m_nServerSlidingWindowId].m_nSendConnectionId);
}

// PC 0x00A34200
const ECString& CNetLayer::GetPlayerAddress(unsigned long nPlayerId)
{
    for (unsigned long nWindow = 0; nWindow < NETLAYER_MAX_PLAYERS; nWindow++)
    {
        if (m_aWindows[nWindow].GetWindowInUse() == TRUE && m_aWindows[nWindow].GetPlayerId() == nPlayerId)
        {
            return m_pcExoNet->GetNetworkAddressString(m_aWindows[nWindow].m_nSendConnectionId);
        }
    }
    return ECString::s_sEmptyString;
}

// PC 0x00A34250
BOOL CNetLayer::DisconnectPlayer(unsigned long nPlayerId, unsigned long nStrRef, BOOL bNotifyPlayer,
                                 BOOL bRemoveImmediately)
{
    if (!m_bServerMode)
    {
        return FALSE;
    }
    m_pcPlayerInfo[nPlayerId].Initialize();
    unsigned long nSlidingWindow;
    if (PlayerIdToSlidingWindow(nPlayerId, &nSlidingWindow) == TRUE)
    {
        m_aWindows[nSlidingWindow].ShutDown();
    }
    return TRUE;
}

// PC 0x00A342B0
BOOL CNetLayer::StartInternetAddressTranslation(const ECString& sInternetAddress, unsigned long nTimeOut)
{
    if (m_bAddressTranslationStarted == TRUE)
    {
        return FALSE;
    }
    m_bAddressTranslationStarted = TRUE;
    m_bAddressTranslationComplete = FALSE;
    m_nAddressTranslationResult = 0;
    m_nAddressTranslationTimeout = ECBase::GetTickCount() + nTimeOut * 1000;
    int nPortSeparator = sInternetAddress.Find(L':', 0);
    if (nPortSeparator != -1)
    {
        m_pcExoNet->StartAddressTranslation(sInternetAddress.Left(nPortSeparator));
    }
    else
    {
        m_pcExoNet->StartAddressTranslation(sInternetAddress);
    }
    return TRUE;
}

// PC 0x00A343A0
unsigned long CNetLayer::GetInternetAddressTranslationStatus(unsigned char* pAddress)
{
    if (!m_bAddressTranslationStarted)
    {
        return 0;
    }
    if (m_nAddressTranslationTimeout <= ECBase::GetTickCount())
    {
        m_bAddressTranslationComplete = TRUE;
        m_nAddressTranslationResult = 0;
    }
    if (m_bAddressTranslationComplete != TRUE)
    {
        if (m_pcExoNet->AddressTranslationAvailable() == CExoNet::ADDRESS_TRANSLATION_PENDING)
        {
            return CONNECTION_PENDING;
        }
        m_bAddressTranslationComplete = TRUE;
        m_nAddressTranslationResult = m_pcExoNet->AddressTranslationAvailable();
        if (m_nAddressTranslationResult == 1)
        {
            m_pcExoNet->GetAddressTranslation(pAddress);
        }
    }
    return m_nAddressTranslationResult;
}

// PC 0x00A34430
BOOL CNetLayer::EndInternetAddressTranslation()
{
    m_pcExoNet->EndAddressTranslation();
    if (!m_bAddressTranslationStarted)
    {
        return FALSE;
    }
    m_bAddressTranslationStarted = FALSE;
    m_bAddressTranslationComplete = FALSE;
    m_nAddressTranslationResult = 0;
    m_nAddressTranslationTimeout = 0;
    return TRUE;
}

// PC 0x00A34470
BOOL CNetLayer::UpdateStatusLoop(unsigned long nApplicationType)
{
    if (nApplicationType == APPLICATION_CLIENT)
    {
        if (m_bEnumeratingSessions == TRUE)
        {
            EnumerateSessionsLoop();
            if (ECBase::GetTickCount() - m_nEnumerateSessionsListTime >= ENUM_SESSIONS_LIST_INTERVAL)
            {
                m_nEnumerateSessionsListTime = ECBase::GetTickCount();
                if (m_EnumerateListSection1.m_nNumAddresses > 0 && m_EnumerateListSection1.m_pAddresses)
                {
                    EnumerateSessionsList(NETLAYER_ENUMERATE_SECTION_HISTORY);
                }
                if (m_EnumerateListSection2.m_nNumAddresses > 0 && m_EnumerateListSection2.m_pAddresses)
                {
                    EnumerateSessionsList(NETLAYER_ENUMERATE_SECTION_FAVORITE);
                }
                if (m_EnumerateListSection3.m_nNumAddresses > 0 && m_EnumerateListSection3.m_pAddresses)
                {
                    EnumerateSessionsList(NETLAYER_ENUMERATE_SECTION_BUDDY);
                }
            }
        }
        if (m_bConnectPending == TRUE && ConnectToSessionLoop() == 0)
        {
            EndConnectToSession();
        }
    }
    else if (nApplicationType == APPLICATION_SERVER &&
             ECBase::GetTickCount() - m_nPurgeConnectionsTime >= PURGE_CONNECTIONS_INTERVAL)
    {
        m_nPurgeConnectionsTime = ECBase::GetTickCount();
        PurgeConnections();
    }
    m_bAnyWindowBehind = FALSE;
    for (unsigned long nWindow = 0; nWindow <= m_nHighestSlidingWindow; nWindow++)
    {
        if (m_aWindows[nWindow].GetWindowInUse() == TRUE)
        {
            if (m_aWindows[nWindow].GetWindowBehind() == TRUE)
            {
                m_bAnyWindowBehind = TRUE;
            }
            m_aWindows[nWindow].FrameTimeout(nApplicationType);
        }
    }
    return TRUE;
}

// PC 0x00A345A0
BOOL CNetLayer::GetServerConnected()
{
    for (unsigned long nWindow = 0; nWindow < NETLAYER_MAX_PLAYERS; nWindow++)
    {
        if (m_aWindows[nWindow].GetWindowInUse() == TRUE)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00A345D0
const ECString& CNetLayer::GetLocalHostAddress()
{
    return m_pcExoNet->GetLocalHostAddressString();
}

// PC 0x00A345E0
unsigned long CNetLayer::GetSendUDPSocket()
{
    return m_pcExoNet->GetSendUDPSocket();
}

// PC 0x00A345F0
void CNetLayer::ShutDownClientInterfaceWithReason(unsigned long nStrRef)
{
    m_nDisconnectStrref = nStrRef;
    m_pcExoApp->ShutDownToMainMenu(FALSE);
}

// PC 0x00A34610
void CNetLayer::CRCBuildTable()
{
    for (unsigned long i = 0; i <= NETLAYER_CRC_TABLE_SIZE - 1; i++)
    {
        unsigned long nCrc = i;
        for (unsigned long j = 8; j > 0; j--)
        {
            if (nCrc & 1)
            {
                nCrc = (nCrc >> 1) ^ NETLAYER_CRC32_POLYNOMIAL;
            }
            else
            {
                nCrc >>= 1;
            }
        }
        m_pCRCTable[i] = nCrc;
    }
}

// PC 0x00A34650
unsigned long CNetLayer::CRCBlock(unsigned char* pData, unsigned long nSize)
{
    unsigned long nCrc = 0;
    unsigned long i = 0;
    while (i < nSize)
    {
        unsigned long nShifted = nCrc >> 8;
        unsigned long nEntry = m_pCRCTable[(nCrc ^ pData[i++]) & 0xFF];
        nCrc = nShifted ^ nEntry;
    }
    return nCrc;
}

// PC 0x00A346A0
void CNetLayer::CRCEncodeFrame(unsigned char* pData, unsigned long nSize)
{
    if (nSize >= CExoNet::FRAME_HEADER_LENGTH)
    {
        unsigned short nCrcValue = (unsigned short)CRCBlock(pData + CExoNet::FRAME_CRC_INCREMENT,
                                                            nSize - CExoNet::FRAME_CRC_INCREMENT);
        pData[1] = (unsigned char)(nCrcValue >> 8);
        pData[2] = (unsigned char)nCrcValue;
    }
}

// PC 0x00A346D0
BOOL CNetLayer::CRCVerifyFrame(unsigned char* pData, unsigned long nSize)
{
    if (nSize < CExoNet::FRAME_HEADER_LENGTH)
    {
        return FALSE;
    }
    unsigned short wCrcValue = (unsigned short)CRCBlock(pData + CExoNet::FRAME_CRC_INCREMENT,
                                                        nSize - CExoNet::FRAME_CRC_INCREMENT);
    unsigned short wCrcInMessage = (pData[1] << 8) + pData[2];
    if (wCrcInMessage == wCrcValue && pData[0] == NETLAYER_FRAME_HEADER_CRC)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A34730
BOOL CNetLayer::SendDirectMessage(unsigned long nConnectionId, unsigned char* pData, unsigned long nSize,
                                  unsigned long nProtocol, unsigned long nPort)
{
    if (nConnectionId != NETLAYER_CONNECTIONID_BROADCAST)
    {
        return m_pcExoNet->SendMessage(nConnectionId, pData, nSize, nProtocol, nPort);
    }
    return FALSE;
}

// PC 0x00A34750
BOOL CNetLayer::OpenStandardConnection(int nConnection, const ECString& sAddress, int nPort)
{
    return m_pcExoNet->OpenTCPConnection(nConnection, sAddress, nPort);
}

// PC 0x00A34760
int CNetLayer::GetMessageFromStandardConnection(int* pConnection, char** pData, int* pSize)
{
    return m_pcExoNet->GetTCPMessage(pConnection, pData, pSize);
}

// PC 0x00A34770
BOOL CNetLayer::SendMessageToStandardConnection(int nConnection, char* pData, int nSize)
{
    return m_pcExoNet->SendTCPMessage(nConnection, pData, nSize);
}

// PC 0x00A34780
BOOL CNetLayer::CloseStandardConnection(int nConnection)
{
    return m_pcExoNet->CloseTCPConnection(nConnection);
}

// PC 0x00A34790
BOOL CNetLayer::InitializeProtocol(unsigned long nProtocol, unsigned long nSendPort, unsigned long nReceivePort,
                                   unsigned long nProtocolOptions)
{
    if (m_pcExoNet)
    {
        return m_pcExoNet->InitializeProtocol(nProtocol, nSendPort, nReceivePort, nProtocolOptions);
    }
    return FALSE;
}

// PC 0x00A347B0
BOOL CNetLayer::ShutDownProtocol(unsigned long nProtocol)
{
    if (m_pcExoNet)
    {
        return m_pcExoNet->ShutDownProtocol(nProtocol);
    }
    return FALSE;
}

// PC 0x00A347D0
BOOL CNetLayer::NonWindowMessages(unsigned long nConnectionId, unsigned char* pData, unsigned long nSize)
{
    return m_pcExoApp->HandleMessage(nConnectionId, pData, nSize, TRUE);
}

// PC 0x00A347F0
BOOL CNetLayer::SetUpPlayBackConnection()
{
    return SetSlidingWindow(NETLAYER_PLAYBACK_SEND_CONNECTIONID, NETLAYER_PLAYBACK_CONNECTIONID,
                            &m_nServerSlidingWindowId);
}

// PC 0x00A34810
void CNetLayer::ProcessReceivedFrames(BOOL bProcessMessages)
{
    unsigned long nConnectionId;
    unsigned char* pData;
    unsigned long nSize = 0;
    if (!m_bInitialized)
    {
        return;
    }
    m_pcExoNet->StartIncomingMessageProcessing();
    while (m_pcExoNet->FetchIncomingMessage(&nConnectionId, &pData, &nSize) == TRUE)
    {
        unsigned long nSlidingWindow;
        if (ConnectionIdToSlidingWindow(nConnectionId, &nSlidingWindow) == TRUE && CRCVerifyFrame(pData, nSize) == TRUE)
        {
            m_aWindows[nSlidingWindow].FrameReceive(pData, nSize);
        }
        else
        {
            NonWindowMessages(nConnectionId, pData, nSize);
        }
        m_pcExoNet->RemoveIncomingMessage();
    }
    m_pcExoNet->EndIncomingMessageProcessing();
    for (unsigned long nWindow = 0; nWindow <= m_nHighestSlidingWindow; nWindow++)
    {
        if (m_aWindows[nWindow].GetWindowInUse() == TRUE)
        {
            if (bProcessMessages == TRUE && m_aWindows[nWindow].m_bReceivedPacket == TRUE)
            {
                while (m_aWindows[nWindow].UnpacketizeFullMessages(TRUE) == TRUE)
                {
                }
                while (m_aWindows[nWindow].UnpacketizeFullMessages(FALSE) == TRUE)
                {
                }
                m_aWindows[nWindow].m_bReceivedPacket = FALSE;
            }
            if (m_aWindows[nWindow].m_bAcknowledgeImmediately == TRUE)
            {
                m_aWindows[nWindow].FrameSend(CExoNet::MESSAGETYPE_ACK, 0, 0);
                m_aWindows[nWindow].m_bAcknowledgeImmediately = FALSE;
            }
        }
    }
}

// PC 0x00A34950
BOOL CNetLayer::ShutDown()
{
    if (!m_bInitialized)
    {
        return FALSE;
    }
    if (m_bServerMode == TRUE)
    {
        EndServerMode();
    }
    for (unsigned long nWindow = 0; nWindow < NETLAYER_MAX_PLAYERS; nWindow++)
    {
        m_aWindows[nWindow].ShutDown();
    }
    delete m_pebFrameStorage;
    delete m_pcExoNet;
    m_bInitialized = FALSE;
    return TRUE;
}

// PC 0x00A349D0
BOOL CNetLayer::PacketizeSendMessageToPlayer(unsigned long nPlayerId, unsigned char* pData, unsigned long nSize,
                                             unsigned long nFlags)
{
    unsigned long nNumPackets = 1;
    unsigned long nBytesLeft = nSize;
    while (nBytesLeft > CExoNet::MAX_MESSAGE_LENGTH - CExoNet::FRAME_HEADER_LENGTH)
    {
        nNumPackets++;
        nBytesLeft -= CExoNet::MAX_MESSAGE_LENGTH - CExoNet::FRAME_HEADER_LENGTH;
    }
    if (nNumPackets == 1)
    {
        return PacketizeSmallMessageToPlayer(nPlayerId, pData, nSize, nFlags);
    }
    BOOL bHighPriority = !(nFlags & SEND_LOW_PRIORITY);
    unsigned char* pPacket = m_pPacketBuffer;
    unsigned long nPacket = 0;
    nBytesLeft = nSize;
    while (nBytesLeft > 0)
    {
        unsigned long nPacketSize = CExoNet::FRAME_HEADER_LENGTH;
        memset(pPacket, 0, CExoNet::FRAME_HEADER_LENGTH);
        if (nPacket == 0)
        {
            if (nFlags & SEND_COMPRESSED_BY_NETLAYER)
            {
                pPacket[7] |= NETLAYER_FRAME_FLAG_COMPRESSED;
            }
            if (nFlags & SEND_SINGLE_RECIPIENT)
            {
                pPacket[7] |= NETLAYER_FRAME_FLAG_DEFLATED;
            }
            pPacket[7] |= NETLAYER_FRAME_FLAG_MULTIPART;
            pPacket[8] = (unsigned char)(nNumPackets >> 8);
            pPacket[9] = (unsigned char)nNumPackets;
        }
        if (bHighPriority == TRUE)
        {
            pPacket[7] |= NETLAYER_FRAME_FLAG_HIGH_PRIORITY;
        }
        unsigned long nCopySize = CExoNet::MAX_MESSAGE_LENGTH - nPacketSize;
        if (nCopySize > nBytesLeft)
        {
            nCopySize = nBytesLeft;
        }
        if (nCopySize > 0)
        {
            memcpy(pPacket + nPacketSize, pData + nSize - nBytesLeft, nCopySize);
        }
        nPacketSize += nCopySize;
        nBytesLeft -= nCopySize;
        for (unsigned long nWindow = 0; nWindow < NETLAYER_MAX_PLAYERS; nWindow++)
        {
            BOOL bSend = FALSE;
            unsigned long nWindowPlayerId = m_aWindows[nWindow].GetPlayerId();
            if (nWindowPlayerId == nPlayerId)
            {
                bSend = TRUE;
            }
            else if (nWindowPlayerId != PLAYERID_INVALIDID)
            {
                if (m_aWindows[nWindow].GetWindowInUse() == TRUE && nPlayerId == PLAYERID_ALL_CLIENTS)
                {
                    bSend = TRUE;
                }
                else if (nPlayerId == PLAYERID_ALL_PLAYERS &&
                         GetPlayerInfo(nWindowPlayerId)->m_bPlayerPrivileges == TRUE)
                {
                    bSend = TRUE;
                }
            }
            if (bSend)
            {
                if (nPacket == 0)
                {
                    if (bHighPriority == TRUE)
                    {
                        PlacePacketInSendQueues(nWindow, TRUE, m_aWindows[nWindow].m_pHighPriorityHoldBuffer,
                                                m_aWindows[nWindow].m_nHighPriorityHoldBufferSize, TRUE);
                        m_aWindows[nWindow].m_nHighPriorityHoldBufferSize = 0;
                    }
                    else
                    {
                        PlacePacketInSendQueues(nWindow, bHighPriority, m_aWindows[nWindow].m_pLowPriorityHoldBuffer,
                                                m_aWindows[nWindow].m_nLowPriorityHoldBufferSize, TRUE);
                        m_aWindows[nWindow].m_nLowPriorityHoldBufferSize = 0;
                    }
                    m_aWindows[nWindow].SetFauxNagleTimer();
                }
                PlacePacketInSendQueues(nWindow, bHighPriority, pPacket, nPacketSize, TRUE);
            }
        }
        memset(pPacket, 0, sizeof(m_pPacketBuffer));
        nPacket++;
    }
    return TRUE;
}

// PC 0x00A34BE0
BOOL CNetLayer::SendMessageToAddress(unsigned long nConnectionId, unsigned char* pData, unsigned long nSize,
                                     unsigned long nProtocol, unsigned long nPort)
{
    if (nSize <= CExoNet::MAX_MESSAGE_LENGTH)
    {
        return SendDirectMessage(nConnectionId, pData, nSize, nProtocol, nPort);
    }
    return FALSE;
}

// PC 0x00A34C00
const ECString& CNetLayer::GetPlayerPassword()
{
    if (!m_bServerMode)
    {
        return ECString::s_sEmptyString;
    }
    return m_sPlayerPassword;
}

// PC 0x00A34C20
const ECString& CNetLayer::GetGameMasterPassword()
{
    if (!m_bServerMode)
    {
        return ECString::s_sEmptyString;
    }
    return m_sGameMasterPassword;
}

// PC 0x00A34C40
CNetLayerSessionInfo::~CNetLayerSessionInfo()
{
    if (m_pExtendedInfo)
    {
        delete m_pExtendedInfo;
        m_pExtendedInfo = NULL;
    }
}

// PC 0x00A34CC0
BOOL CNetLayer::SendMessageToPlayer(unsigned long nPlayerId, unsigned char* pData, unsigned long nSize,
                                    unsigned long nFlags)
{
    unsigned long nSendPlayerId = nPlayerId;
    if (nPlayerId == PLAYERID_SERVER)
    {
        if (m_nServerSlidingWindowId == SLIDING_WINDOW_INVALIDID)
        {
            return FALSE;
        }
        nSendPlayerId = m_aWindows[m_nServerSlidingWindowId].GetPlayerId();
    }
    if ((nFlags & SEND_COMPRESSED_DATA) || nSize < MESSAGE_MINIMUM_COMPRESS_SIZE)
    {
        return PacketizeSendMessageToPlayer(nSendPlayerId, pData, nSize, nFlags);
    }
    z_stream* pStream = NULL;
    BOOL bDeflated = FALSE;
    unsigned long nBufferSize = nSize + NETLAYER_COMPRESS_SLACK;
    uLongf nCompressedSize = nSize + NETLAYER_COMPRESS_SLACK;
    unsigned char* pBuffer;
    if (nSize + NETLAYER_COMPRESS_SLACK < COMPRESS_BUFFERSIZE)
    {
        pBuffer = m_pCompressionBuffer;
    }
    else
    {
        pBuffer = new unsigned char[nSize + NETLAYER_COMPRESS_SLACK];
    }
    int nResult;
    if (nPlayerId != PLAYERID_INVALIDID)
    {
        for (unsigned long nWindow = 0; nWindow <= m_nHighestSlidingWindow; nWindow++)
        {
            if (m_aWindows[nWindow].GetWindowInUse() == TRUE && m_aWindows[nWindow].GetPlayerId() == nPlayerId &&
                m_aWindows[nWindow].m_pCompressionStream)
            {
                nFlags |= SEND_SINGLE_RECIPIENT;
                pStream = m_aWindows[nWindow].m_pCompressionStream;
                pStream->next_in = pData;
                pStream->avail_in = nSize;
                pStream->total_in = 0;
                pStream->next_out = pBuffer + sizeof(unsigned long);
                bDeflated = TRUE;
                pStream->avail_out = nCompressedSize;
                pStream->total_out = 0;
                nResult = deflate(pStream, Z_SYNC_FLUSH);
                nCompressedSize -= pStream->avail_out;
                break;
            }
        }
    }
    if (!bDeflated)
    {
        nResult = compress2(pBuffer + sizeof(unsigned long), &nCompressedSize, pData, nSize, MESSAGE_COMPRESSION_LEVEL);
    }
    BOOL bResult;
    if (nResult != Z_OK)
    {
        if (nBufferSize >= COMPRESS_BUFFERSIZE)
        {
            delete[] pBuffer;
        }
        nBufferSize *= 2;
        nCompressedSize = nBufferSize;
        if (nBufferSize < COMPRESS_BUFFERSIZE)
        {
            pBuffer = m_pCompressionBuffer;
        }
        else
        {
            pBuffer = new unsigned char[nBufferSize];
        }
        if (bDeflated)
        {
            pStream->next_in = pData;
            pStream->avail_in = nSize;
            pStream->total_in = 0;
            pStream->next_out = pBuffer + sizeof(unsigned long);
            pStream->avail_out = nCompressedSize;
            pStream->total_out = 0;
            nResult = deflate(pStream, Z_SYNC_FLUSH);
            nCompressedSize -= pStream->avail_out;
        }
        else
        {
            nResult = compress2(pBuffer + sizeof(unsigned long), &nCompressedSize, pData, nSize,
                                MESSAGE_COMPRESSION_LEVEL);
        }
    }
    if (nResult == Z_OK)
    {
        pBuffer[0] = (unsigned char)nSize;
        pBuffer[1] = (unsigned char)(nSize >> 8);
        pBuffer[2] = (unsigned char)(nSize >> 16);
        pBuffer[3] = (unsigned char)(nSize >> 24);
        bResult = PacketizeSendMessageToPlayer(nSendPlayerId, pBuffer, nCompressedSize + sizeof(unsigned long),
                                               nFlags | SEND_COMPRESSED_BY_NETLAYER);
    }
    else
    {
        bResult = FALSE;
    }
    if (nBufferSize >= COMPRESS_BUFFERSIZE)
    {
        delete[] pBuffer;
    }
    return bResult;
}

// PC 0x00A34F00
BOOL CNetLayer::EndEnumerateSessions()
{
    if (!m_bEnumeratingSessions)
    {
        return FALSE;
    }
    m_bEnumeratingSessions = FALSE;
    delete[] m_pcSessionInfo;
    m_pcSessionInfo = NULL;
    m_nNumSessions = 0;
    return TRUE;
}

// PC 0x00A34F70
void CNetLayer::CleanUpEnumerateSpecific()
{
    delete[] m_pcSessionInfo;
    m_pcSessionInfo = NULL;
    m_nNumSessions = 0;
    m_bEnumerateSpecific = FALSE;
}

// PC 0x00A34FC0
const ECString& CNetLayer::GetServerNetworkAddress()
{
    if (m_nServerSlidingWindowId != SLIDING_WINDOW_INVALIDID)
    {
        if (m_aWindows[m_nServerSlidingWindowId].m_bWindowInUse)
        {
            unsigned long nConnectionId = m_aWindows[m_nServerSlidingWindowId].m_nConnectionId;
            if (nConnectionId != CExoNet::CONNECTIONID_INVALIDID)
            {
                static ECString s_sAddress;
                s_sAddress = m_pcExoNet->GetNetworkAddressString(nConnectionId);
                s_sAddress.Format(L"%ls:%u", s_sAddress.c_str(), m_pcExoNet->GetNetworkAddressPort(nConnectionId));
            }
        }
    }
    return ECString::s_sEmptyString;
}

// PC 0x00A350B0
BOOL CNetLayer::GetIPBySessionId(unsigned long nSessionId, ECString* psAddress)
{
    CNetLayerSessionInfo* pSessionInfo = GetSessionInfo(nSessionId);
    if (pSessionInfo != NULL)
    {
        psAddress->Format(L"%ls", pSessionInfo->m_sVisibleAddress.c_str());
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A35100
BOOL CNetLayer::StartEnumerateSessions(unsigned long nNumSessions, BOOL bEnumerateSpecific, unsigned char* pAddress,
                                       unsigned short nPort, BOOL bEnumerateLAN, unsigned short nNumFavorites,
                                       ECString* pFavoriteAddresses, unsigned short nNumHistory,
                                       ECString* pHistoryAddresses, unsigned short nNumBuddies,
                                       ECString* pBuddyAddresses)
{
    if (m_bEnumeratingSessions == TRUE)
    {
        return FALSE;
    }
    m_nEnumerateSessionsTime = 0;
    m_nEnumerateSessionsListTime = 0;
    m_bEnumeratingSessions = TRUE;
    m_bEnumerateSpecific = bEnumerateSpecific;
    if (bEnumerateSpecific == TRUE)
    {
        if (pAddress == NULL)
        {
            return FALSE;
        }
        m_pcExoNet->m_cSpecificInternetAddress.sin_addr.s_addr = *(unsigned long*)pAddress;
        m_pcExoNet->m_nSpecificInternetPort = nPort;
    }
    m_bEnumerateLAN = bEnumerateLAN;
    m_nSessionSectionSize = nNumSessions;
    m_nNumSessions = nNumSessions * NETLAYER_NUM_SESSION_SECTIONS;
    delete[] m_pcSessionInfo;
    m_pcSessionInfo = new CNetLayerSessionInfo[m_nNumSessions];
    m_EnumerateListSection2.m_nNumAddresses = nNumFavorites;
    m_EnumerateListSection2.m_pAddresses = pFavoriteAddresses;
    m_EnumerateListSection1.m_nNumAddresses = nNumHistory;
    m_EnumerateListSection1.m_pAddresses = pHistoryAddresses;
    m_bSessionInfoChanged[0] = FALSE;
    m_bSessionInfoChanged[1] = FALSE;
    m_bSessionInfoChanged[2] = FALSE;
    m_bSessionInfoChanged[3] = FALSE;
    m_nSessionSectionLimit[0] = 1;
    m_nSessionSectionLimit[1] = 1;
    m_nSessionSectionLimit[2] = 1;
    m_nSessionSectionLimit[3] = 1;
    m_EnumerateListSection3.m_nNumAddresses = nNumBuddies;
    m_EnumerateListSection3.m_pAddresses = pBuddyAddresses;
    PurgeConnections();
    return TRUE;
}

// PC 0x00A352D0
BOOL CNetLayer::EnumerateSessionsList(unsigned char nSection)
{
    BOOL bFound = FALSE;
    ECString sSectionName;
    unsigned short nNumAddresses;
    ECString* pAddresses;
    if (nSection == NETLAYER_ENUMERATE_SECTION_HISTORY)
    {
        if (!m_EnumerateListSection1.m_nNumAddresses)
        {
            return bFound;
        }
        sSectionName = "History";
        nNumAddresses = m_EnumerateListSection1.m_nNumAddresses;
        pAddresses = m_EnumerateListSection1.m_pAddresses;
    }
    else if (nSection == NETLAYER_ENUMERATE_SECTION_FAVORITE)
    {
        if (!m_EnumerateListSection2.m_nNumAddresses)
        {
            return bFound;
        }
        sSectionName = "Favorite";
        nNumAddresses = m_EnumerateListSection2.m_nNumAddresses;
        pAddresses = m_EnumerateListSection2.m_pAddresses;
    }
    else if (nSection == NETLAYER_ENUMERATE_SECTION_BUDDY && m_EnumerateListSection3.m_nNumAddresses)
    {
        sSectionName = "Buddy";
        nNumAddresses = m_EnumerateListSection3.m_nNumAddresses;
        pAddresses = m_EnumerateListSection3.m_pAddresses;
    }
    else
    {
        return bFound;
    }
    bFound = TRUE;
    if (!m_bConnectPending)
    {
        for (unsigned short nAddress = 0; nAddress < nNumAddresses; nAddress++)
        {
            unsigned long nProtocol;
            unsigned long nPort;
            unsigned char* pAddress = new unsigned char[16];
            unsigned char* pAddressExtra = new unsigned char[16];
            if (m_pcExoNet->TranslateAddressFromString((char*)pAddresses[nAddress].ToAnsi().c_str(), &nProtocol,
                                                       pAddress, pAddressExtra, &nPort))
            {
                SetNetworkAddressData(nProtocol, pAddress, pAddressExtra, nPort);
                delete[] pAddress;
                delete[] pAddressExtra;
            }
        }
    }
    return bFound;
}

// PC 0x00A35520
CNetLayer::CNetLayer()
    : m_lstPendingAddresses(NULL)
{
    m_pServerInfo = NULL;
    m_bInitialized = FALSE;
    m_pcSessionInfo = NULL;
    m_nNumSessions = 0;
    memset(m_pCompressionBuffer, 0, sizeof(m_pCompressionBuffer));
    memset(m_pDecompressionBuffer, 0, sizeof(m_pDecompressionBuffer));
    CRCBuildTable();
}

// PC 0x00A35640
CNetLayerPlayerInfo* CNetLayer::GetPlayerInfo(unsigned long nPlayerId)
{
    if (nPlayerId <= NETLAYER_MAX_PLAYERS)
    {
        return &m_pcPlayerInfo[nPlayerId];
    }
    return NULL;
}

// PC 0x00A35660
BOOL CNetLayer::GetAnySessionsEnumerated()
{
    return m_pcSessionInfo != NULL && m_pcSessionInfo[0].m_nConnectionId != CExoNet::CONNECTIONID_INVALIDID;
}

// PC 0x00A35680
BOOL CNetLayer::GetClientConnected()
{
    return m_nServerSlidingWindowId != SLIDING_WINDOW_INVALIDID && m_bClientConnected;
}

// PC 0x00A356A0
unsigned long CNetLayer::GetDisconnectStrref()
{
    return m_nDisconnectStrref;
}

// PC 0x00A356B0
void CNetLayer::SetDisconnectStrref(unsigned long nStrRef)
{
    m_nDisconnectStrref = nStrRef;
}

// PC 0x00A356C0
void CNetLayer::SetSessionInfoChanged(unsigned long nSessionId, BOOL bHasChanged)
{
    if (bHasChanged == TRUE)
    {
        m_bSessionInfoChanged[nSessionId / m_nSessionSectionSize] = TRUE;
    }
    m_pcSessionInfo[nSessionId].m_bHasChanged = bHasChanged;
}

// PC 0x00A35700
BOOL CNetLayer::GetSessionInfoChanged(unsigned long nSessionSection)
{
    return m_bSessionInfoChanged[nSessionSection];
}

// PC 0x00A35710
BOOL CNetLayer::GetGameMasterPermision()
{
    return m_bGameMasterPermission;
}

// PC 0x00A35720
void CNetLayer::SetExpansionPackReqd(unsigned short nExpansionPack)
{
    m_nExpansionPackReqd = nExpansionPack;
}

// PC 0x00A35730
unsigned short CNetLayer::GetExpansionPackReqd()
{
    return m_nExpansionPackReqd;
}

// PC 0x00A35740
BOOL CNetLayer::GetAnyWindowBehind()
{
    return m_bAnyWindowBehind;
}

// PC 0x00A35750
CExtendedServerInfo* CNetLayer::GetExtendedServerInfo()
{
    return m_pServerInfo;
}

// PC 0x00A35760
CNetLayer::~CNetLayer()
{
    if (m_bInitialized == TRUE)
    {
        ShutDown();
    }
    if (m_pServerInfo)
    {
        delete m_pServerInfo;
        m_pServerInfo = NULL;
    }
}

// PC 0x00A35860
INetLayer* CreateNetLayer()
{
    return new CNetLayer();
}
