#ifndef NETLAYERINTERNAL_H
#define NETLAYERINTERNAL_H

#include "netlayer.h"
#include "../Shared/BaseClasses/ECLinkedList.h"

#define NETLAYER_HOLD_BUFFER_SIZE 960
#define NETLAYER_COMPRESSION_LEVEL 7
#define NETLAYER_COMPRESS_BUFFER_SIZE 0x20000
#define NETLAYER_CRC_TABLE_SIZE 256
#define NETLAYER_MAX_SLIDING_WINDOWS 4
#define NETLAYER_MAX_PLAYERS 4
#define NETLAYER_NUM_SESSION_SECTIONS 4
#define NETLAYER_STRREF_SERVER_TIMED_OUT 66866
#define NETLAYER_FRAME_FLAG_DEFLATED 0x01
#define NETLAYER_FRAME_FLAG_MULTIPART 0x02
#define NETLAYER_FRAME_FLAG_COMPRESSED 0x04
#define NETLAYER_FRAME_FLAG_HIGH_PRIORITY 0x08
#define NETLAYER_FRAME_FLAG_LARGE_SIZE 0x80
#define NETLAYER_FRAME_HEADER_CRC 'R'
#define NETLAYER_COMPRESS_SLACK 16
#define NETLAYER_MAX_UNCOMPRESSED_SIZE 0x100000
#define NETLAYER_CRC32_POLYNOMIAL 0xEDB88320
#define NETLAYER_CONNECTIONID_BROADCAST 0xFFFFFFFF
#define NETLAYER_CONNECTTYPE_PLAYER 0x10
#define NETLAYER_CONNECTTYPE_GAMEMASTER 0x20
#define NETLAYER_CONNECT_ERR_REPLY_TIMEOUT 7
#define NETLAYER_ENUMERATE_SECTION_HISTORY 1
#define NETLAYER_ENUMERATE_SECTION_FAVORITE 2
#define NETLAYER_ENUMERATE_SECTION_BUDDY 3
#define NETLAYER_ENUMERATE_PURGE_SECTIONS 4
#define NETLAYER_PLAYBACK_SEND_CONNECTIONID 1
#define NETLAYER_PLAYBACK_CONNECTIONID 2

class CNetLayer;
class CExoNetInternal;
class CExoNetExtendableBuffer;
class CNetLayerSessionInfo;
typedef struct z_stream_s z_stream;

class CExtendedServerInfo
{
public:
    CExtendedServerInfo();
    ~CExtendedServerInfo();
    CExtendedServerInfo* operator=(CNetLayerSessionInfo& pIn);

    BOOL m_bPasswordRequired;
    unsigned char m_nMinLevel;
    unsigned char m_nMaxLevel;
    unsigned char m_nPlayerCount;
    unsigned char m_nMaxPlayers;
    ECBase::ECString m_sModuleName;
    BOOL m_bAllowLocalVaultChars;
    BOOL m_bPauseAndPlay;
    BOOL m_bMultiplayerEnabled;
    unsigned char m_nPVPSetting;
    unsigned char m_nGameLanguage;
    ECBase::ECString m_sModuleDescription;
    ECBase::ECString m_sBuild;
    short m_nGameType;
    BOOL m_bOnePartyOnly;
    BOOL m_bLegalChars;
};

class CNetLayerSessionInfo
{
public:
    CNetLayerSessionInfo();
    ~CNetLayerSessionInfo();

    unsigned long GetPingPacketSent(unsigned long nPing)
    {
        if (nPing < 4)
        {
            return m_nPingPacketSent[nPing];
        }
        return 0xFFFFFFFF;
    }
    unsigned long GetPingPacketReceived(unsigned long nPing)
    {
        if (nPing < 4)
        {
            return m_nPingPacketReceived[nPing];
        }
        return 0xFFFFFFFF;
    }
    unsigned long GetPingPacketTimeout()
    {
        return m_nPingPacketTimeout;
    }
    void SetPingPacketSent(unsigned long nPing, unsigned long nTime)
    {
        if (nPing < 4)
        {
            m_nPingPacketSent[nPing] = nTime;
        }
    }
    void SetPingPacketReceived(unsigned long nPing, unsigned long nTime)
    {
        if (nPing < 4)
        {
            m_nPingPacketReceived[nPing] = nTime;
        }
    }

    unsigned long m_nConnectionId;
    unsigned long m_nSendConnectionId;
    ECBase::ECString m_sSessionName;
    unsigned long m_nPort;
    unsigned long m_nUnused;
    unsigned long m_nPingPacketSent[4];
    unsigned long m_nPingPacketReceived[4];
    unsigned long m_nPingTotalTime;
    unsigned long m_nPingNumPackets;
    BOOL m_bPingActive;
    unsigned long m_nPingPacketTimeout;
    CExtendedServerInfo* m_pExtendedInfo;
    BOOL m_bHasChanged;
    BOOL m_bServerDetailsChanged;
    BOOL m_bRecievedBNXR;
    unsigned long m_nLastUpdate;
    ECBase::ECString m_sVisibleAddress;
};

class CNetLayerWindow
{
public:
    static const unsigned long MAX_SEQUENCE;
    static const unsigned long NUM_BUFFERS;
    static const unsigned long MAX_TIMEOUT_LOWRES_COUNT;
    static const unsigned long DEFAULT_PACKET_TIMEOUT;
    static const unsigned long DEFAULT_ACK_TIMEOUT;
    static const unsigned long DEFAULT_FAUX_NAGLE_TIMEOUT;
    static const unsigned long FAUX_NAGLE_SIZE_FIRST_SPLIT;
    static const unsigned long FAUX_NAGLE_SIZE_SECOND_SPLIT;
    static const unsigned long DEFAULT_PLAYER_TIMEOUT;
    static const unsigned long PACKETS_TIMEDOUT_BEFORE_CUT;
    static const unsigned long PACKETS_SENT_BEFORE_DOUBLE;

    CNetLayerWindow();
    ~CNetLayerWindow();

    void InitializeCompressionBuffers();
    BOOL FrameNumberBetween(unsigned long a, unsigned long b, unsigned long c);
    void SetInFrameTimer();
    BOOL TestInFrameTimer(unsigned long nCurrentTime);
    void SetAckTimer();
    BOOL TestAckTimer(unsigned long nCurrentTime);
    void SetFauxNagleTimer();
    void SetOutFrameTimer(unsigned long nBuffer);
    BOOL TestOutFrameTimer(unsigned long nBuffer, unsigned long nCurrentTime);
    void CutOutgoingBufferSize();
    void DoubleOutgoingBufferSize();
    void Initialize(CNetLayer* pNetLayer);
    BOOL FauxNagle();
    void FrameSend(unsigned char nMessageType, unsigned short nFrameWindowNumber, unsigned short nFrameReference);
    BOOL TestFauxNagleTimer(unsigned long nCurrentTime);
    BOOL GetWindowBehind();
    void PlaceFrameInOutgoingBuffers(unsigned short nFrame);
    void ShutDown();
    void LoadWindowWithFrames();
    BOOL FrameTimeout(unsigned long nApplicationType);
    BOOL UnpacketizeFullMessages(BOOL bHighPriority);
    BOOL AddToHighOutgoingQueue(unsigned short nFrame);
    BOOL AddToLowOutgoingQueue(unsigned short nFrame);
    BOOL FrameReceive(unsigned char* pData, unsigned long nSize);

    BOOL GetWindowInUse()
    {
        return m_bWindowInUse;
    }
    unsigned long GetOutgoingNumBuffers()
    {
        return m_nOutgoingNumBuffers;
    }
    unsigned long GetPlayerId()
    {
        return m_nPlayerId;
    }
    unsigned long GetConnectionId()
    {
        return m_nConnectionId;
    }
    CNetLayer* GetNetLayer()
    {
        return m_pNetLayer;
    }

    BOOL m_bInitialized;
    CNetLayer* m_pNetLayer;
    BOOL m_bWindowInUse;
    unsigned long m_nPlayerId;
    unsigned long m_nConnectionId;
    unsigned long m_nSendConnectionId;
    unsigned long m_nAveragePing;
    unsigned long m_nAckExpected;
    unsigned long m_nNextFrameToSend;
    unsigned long m_nFrameExpected;
    unsigned long m_nTooFar;
    unsigned long m_nNumBuffered;
    BOOL m_bNoNak;
    unsigned long m_nPacketTimeOut;
    unsigned long m_nAckTimeOut;
    unsigned long m_nInFrameTimeOut;
    unsigned long m_nFauxNagleTimeOut;
    unsigned long m_nAckTimer;
    BOOL m_bAckTimerSet;
    unsigned long m_nFauxNagleRuns;
    unsigned long m_nFauxNagleTimer;
    BOOL m_bFauxNagleTimerSet;
    unsigned long m_nInFrameBaseTime;
    unsigned long m_nInFrameTimer;
    BOOL m_bInFrameTimerSet;
    unsigned short m_pOutgoingBuffers[16];
    BOOL m_pbTimeOutSet[16];
    unsigned long m_pnTimeOut[16];
    unsigned short m_pIncomingBuffers[16];
    BOOL m_pbArrived[16];
    ECBase::ECLinkedList<unsigned short> m_lQueueOutgoingHiFrames;
    ECBase::ECLinkedList<unsigned short> m_lQueueOutgoingLoFrames;
    ECBase::ECLinkedList<unsigned short> m_lQueueIncomingHiFrames;
    ECBase::ECLinkedList<unsigned short> m_lQueueIncomingLoFrames;
    unsigned char m_pLowPriorityHoldBuffer[NETLAYER_HOLD_BUFFER_SIZE];
    unsigned char m_pHighPriorityHoldBuffer[NETLAYER_HOLD_BUFFER_SIZE];
    unsigned long m_nLowPriorityHoldBufferSize;
    unsigned long m_nHighPriorityHoldBufferSize;
    unsigned long m_nOutgoingNumBuffers;
    unsigned long m_nIncomingNumBuffers;
    unsigned long m_nOutgoingPacketsSinceResend;
    unsigned long m_nOutgoingPacketsTimedOut;
    BOOL m_bCutOutgoingNumBuffers;
    BOOL m_bReceivedPacket;
    BOOL m_bAcknowledgeImmediately;
    z_stream* m_pCompressionStream;
    z_stream* m_pDecompressionStream;
};

struct CNetLayerEnumerateList
{
    unsigned short m_nNumAddresses;
    ECBase::ECString* m_pAddresses;
};

class CNetLayer : public INetLayer
{
public:
    static const unsigned long SEND_COMPRESSED_DATA;
    static const unsigned long SEND_FLUSH_CACHE;
    static const unsigned long SEND_LOW_PRIORITY;
    static const unsigned long SEND_COMPRESSED_BY_NETLAYER;
    static const unsigned long SEND_SINGLE_RECIPIENT;
    static const unsigned long PLAYERID_ALL_CLIENTS;
    static const unsigned long PLAYERID_INVALIDID;
    static const unsigned long PLAYERID_SERVER;
    static const unsigned long PLAYERID_ALL_PLAYERS;
    static const unsigned long APPLICATION_CLIENT;
    static const unsigned long APPLICATION_SERVER;
    static const unsigned long COMPRESS_BUFFERSIZE;
    static const unsigned long MESSAGE_MINIMUM_COMPRESS_SIZE;
    static const int MESSAGE_COMPRESSION_LEVEL;
    static const unsigned long ENUM_SESSIONS_INTERVAL;
    static const unsigned long ENUM_SESSIONS_LIST_INTERVAL;
    static const unsigned long PURGE_CONNECTIONS_INTERVAL;
    static const unsigned long CONNECTION_PENDING;
    static const unsigned long SLIDING_WINDOW_INVALIDID;
    static const unsigned long TIME_PURGE_ADDRESSES;
    static const unsigned long PROTOCOL_UDP;
    static const unsigned long PROTOCOL_ADDRTRANSLATE;
    static const unsigned long INSTANCE_CLIENT;
    static const unsigned long INSTANCE_SERVER;

    CNetLayer();
    virtual ~CNetLayer();

    virtual BOOL Initialize(CClientExoApp* pExoApp);
    virtual CClientExoApp* GetExoApp()
    {
        return m_pcExoApp;
    }
    virtual BOOL ShutDown();
    virtual BOOL StartProtocol(unsigned long nProtocol, unsigned long nSendPort, unsigned long nReceivePort,
                               unsigned long nProtocolOptions);
    virtual BOOL EndProtocol(unsigned long nProtocol);
    virtual BOOL StartServerMode(const ECBase::ECString& sSessionName, unsigned long nMaxPlayers);
    virtual BOOL GetPasswordRequired();
    virtual const ECBase::ECString& GetPlayerPassword();
    virtual BOOL SetPlayerPassword(const ECBase::ECString& sPassword);
    virtual const ECBase::ECString& GetGameMasterPassword();
    virtual BOOL SetGameMasterPassword(const ECBase::ECString& sPassword);
    virtual BOOL EndServerMode();
    virtual BOOL GetServerConnected();
    virtual CNetLayerPlayerInfo* GetPlayerInfo(unsigned long nPlayerId);
    virtual const ECBase::ECString& GetPlayerAddress(unsigned long nPlayerId);
    virtual BOOL DisconnectPlayer(unsigned long nPlayerId, unsigned long nStrRef, BOOL bNotifyPlayer,
                                  BOOL bRemoveImmediately);
    virtual unsigned long GetDisconnectStrref();
    virtual void SetDisconnectStrref(unsigned long nStrRef);
    virtual BOOL SetUpPlayBackConnection();
    virtual BOOL StartInternetAddressTranslation(const ECBase::ECString& sInternetAddress, unsigned long nTimeOut);
    virtual unsigned long GetInternetAddressTranslationStatus(unsigned char* pAddress);
    virtual BOOL EndInternetAddressTranslation();
    virtual BOOL StartEnumerateSessions(unsigned long nNumSessions, BOOL bEnumerateSpecific, unsigned char* pAddress,
                                        unsigned short nPort, BOOL bEnumerateLAN, unsigned short nNumFavorites,
                                        ECBase::ECString* pFavoriteAddresses, unsigned short nNumHistory,
                                        ECBase::ECString* pHistoryAddresses, unsigned short nNumBuddies,
                                        ECBase::ECString* pBuddyAddresses);
    virtual BOOL EnumerateSessionsLoop();
    virtual BOOL EnumerateSessionsList(unsigned char nSection);
    virtual BOOL GetAnySessionsEnumerated();
    virtual BOOL EndEnumerateSessions();
    virtual void CleanUpEnumerateSpecific();
    virtual BOOL StartConnectToSession(unsigned long nSessionId, const ECBase::ECString& sPlayerName,
                                       int nPlayerLanguage, BOOL bPlayBack, const ECBase::ECString& sPassword,
                                       unsigned long nTimeOut, unsigned long nConnectionType,
                                       const ECBase::ECString& sCDKey);
    virtual BOOL StartPing(unsigned long nSessionId);
    virtual BOOL EndPing(unsigned long nSessionId);
    virtual unsigned long GetNumberLocalAdapters(unsigned long nProtocol);
    virtual const ECBase::ECString& GetLocalAdapterString(unsigned long nProtocol, unsigned long nAdapter);
    virtual unsigned long GetPlayerAveragePing(unsigned long nPlayerId);
    virtual void SetSessionInfoChanged(unsigned long nSessionId, BOOL bHasChanged);
    virtual BOOL GetSessionInfoChanged(unsigned long nSessionSection);
    virtual void ClearSessionInfoChanged(unsigned long nSessionSection);
    virtual unsigned long GetSessionMaxPlayers();
    virtual void SetSessionMaxPlayers(unsigned long nMaxPlayers);
    virtual const ECBase::ECString& GetSessionName();
    virtual void SetSessionName(const ECBase::ECString& sSessionName);
    virtual unsigned long GetUDPRecievePort();
    virtual unsigned long GetPortBySessionId(unsigned long nSessionId);
    virtual unsigned long SetNetworkAddressData(unsigned long nProtocol, unsigned char* pAddress,
                                                unsigned char* pAddressExtra, unsigned long nPort);
    virtual CNetLayerSessionInfo* GetSessionInfo(unsigned long nSessionId);
    virtual BOOL EndConnectToSession();
    virtual unsigned long GetConnectionError();
    virtual BOOL GetClientConnected();
    virtual unsigned long GetLocalPrivileges(unsigned long nConnectType);
    virtual BOOL DisconnectFromSession();
    virtual BOOL DropConnectionToServer();
    virtual BOOL IsConnectedToLocalhost();
    virtual void ProcessReceivedFrames(BOOL bProcessMessages);
    virtual BOOL SendMessageToPlayer(unsigned long nPlayerId, unsigned char* pData, unsigned long nSize,
                                     unsigned long nFlags);
    virtual BOOL SendMessageToAddress(unsigned long nConnectionId, unsigned char* pData, unsigned long nSize,
                                      unsigned long nProtocol, unsigned long nPort);
    virtual BOOL UpdateStatusLoop(unsigned long nApplicationType);
    virtual BOOL GetPlayerAddressData(unsigned long nConnectionId, unsigned long* pProtocol, unsigned char** pAddress,
                                      unsigned char** pAddressExtra, unsigned long* pPort);
    virtual void StoreMessage(unsigned char* pData, unsigned long nSize);
    virtual BOOL GetGameMasterPermision();
    virtual BOOL TranslateAddressFromString(char* pString, unsigned long* pProtocol, unsigned char* pAddress,
                                            unsigned char* pAddressExtra, unsigned long* pPort);
    virtual const ECBase::ECString& GetServerNetworkAddress();
    virtual const ECBase::ECString& GetLocalHostAddress();
    virtual unsigned long GetSendUDPSocket();
    virtual void ShutDownClientInterfaceWithReason(unsigned long nStrRef);
    virtual void SetExpansionPackReqd(unsigned short nExpansionPack);
    virtual unsigned short GetExpansionPackReqd();
    virtual BOOL PlayerIdToConnectionId(unsigned long nPlayerId, unsigned long* pConnectionId);
    virtual BOOL GetAnyWindowBehind();
    virtual BOOL OpenStandardConnection(int nConnection, const ECBase::ECString& sAddress, int nPort);
    virtual int GetMessageFromStandardConnection(int* pConnection, char** pData, int* pSize);
    virtual BOOL SendMessageToStandardConnection(int nConnection, char* pData, int nSize);
    virtual BOOL CloseStandardConnection(int nConnection);
    virtual BOOL GetIPBySessionId(unsigned long nSessionId, ECBase::ECString* psAddress);
    virtual CExtendedServerInfo* GetExtendedServerInfo();
    virtual BOOL InitializeProtocol(unsigned long nProtocol, unsigned long nSendPort, unsigned long nReceivePort,
                                    unsigned long nProtocolOptions);
    virtual BOOL ShutDownProtocol(unsigned long nProtocol);
    virtual BOOL MessageArrived(unsigned long nProtocol, unsigned long nSocket, unsigned long nEvent,
                                BOOL bRemoveMessage);
    virtual void SetAddressTranslationResult(hostent* pHost);

    BOOL UncompressMessage(unsigned long nPlayerId, unsigned char* pData, unsigned long nSize);
    BOOL PlacePacketInSendQueues(unsigned long nSlidingWindow, BOOL bHighPriority, unsigned char* pData,
                                 unsigned long nSize, BOOL bReserved);
    BOOL PacketizeSmallMessageToPlayer(unsigned long nPlayerId, unsigned char* pData, unsigned long nSize,
                                       unsigned long nFlags);
    BOOL PurgeConnections();
    BOOL ConnectionIdToSlidingWindow(unsigned long nConnectionId, unsigned long* pSlidingWindow);
    BOOL PlayerIdToSlidingWindow(unsigned long nPlayerId, unsigned long* pSlidingWindow);
    BOOL SetSlidingWindow(unsigned long nSendConnectionId, unsigned long nConnectionId, unsigned long* pSlidingWindow);
    unsigned long ConnectToSessionLoop();
    void CRCBuildTable();
    unsigned long CRCBlock(unsigned char* pData, unsigned long nSize);
    void CRCEncodeFrame(unsigned char* pData, unsigned long nSize);
    BOOL CRCVerifyFrame(unsigned char* pData, unsigned long nSize);
    BOOL SendDirectMessage(unsigned long nConnectionId, unsigned char* pData, unsigned long nSize,
                           unsigned long nProtocol, unsigned long nPort);
    BOOL NonWindowMessages(unsigned long nConnectionId, unsigned char* pData, unsigned long nSize);
    BOOL PacketizeSendMessageToPlayer(unsigned long nPlayerId, unsigned char* pData, unsigned long nSize,
                                      unsigned long nFlags);

    CClientExoApp* m_pcExoApp;
    CExoNetInternal* m_pcExoNet;
    BOOL m_bInitialized;
    CNetLayerWindow m_aWindows[NETLAYER_MAX_SLIDING_WINDOWS];
    CNetLayerPlayerInfo m_pcPlayerInfo[NETLAYER_MAX_PLAYERS];
    CExoNetExtendableBuffer* m_pebFrameStorage;
    unsigned char m_pCompressionBuffer[NETLAYER_COMPRESS_BUFFER_SIZE];
    unsigned char m_pDecompressionBuffer[NETLAYER_COMPRESS_BUFFER_SIZE];
    unsigned long m_pCRCTable[NETLAYER_CRC_TABLE_SIZE];
    unsigned char m_pPacketBuffer[NETLAYER_HOLD_BUFFER_SIZE];
    BOOL m_bServerMode;
    ECBase::ECString m_sSessionName;
    ECBase::ECString m_sPlayerPassword;
    ECBase::ECString m_sGameMasterPassword;
    unsigned long m_nSessionMaxPlayers;
    BOOL m_bEnumeratingSessions;
    BOOL m_bEnumerateSpecific;
    BOOL m_bEnumerateLAN;
    unsigned long m_nEnumerateSessionsTime;
    unsigned long m_nEnumerateSessionsListTime;
    unsigned long m_nPurgeConnectionsTime;
    CNetLayerSessionInfo* m_pcSessionInfo;
    unsigned long m_nSessionSectionLimit[NETLAYER_NUM_SESSION_SECTIONS];
    unsigned long m_nNumSessions;
    unsigned long m_nSessionSectionSize;
    BOOL m_bSessionInfoChanged[NETLAYER_NUM_SESSION_SECTIONS];
    BOOL m_bClientConnected;
    BOOL m_bConnectPending;
    ECBase::ECString m_sConnectPassword;
    unsigned long m_nConnectType;
    unsigned long m_nConnectState;
    unsigned long m_nConnectResult;
    unsigned long m_nConnectionError;
    unsigned long m_nConnectSendConnectionId;
    unsigned long m_nConnectConnectionId;
    unsigned long m_nConnectTimeout;
    BOOL m_bAddressTranslationStarted;
    BOOL m_bAddressTranslationComplete;
    unsigned long m_nAddressTranslationResult;
    unsigned long m_nAddressTranslationTimeout;
    unsigned long m_nServerSlidingWindowId;
    BOOL m_bPlayerPermission;
    BOOL m_bGameMasterPermission;
    ECBase::ECLinkedList<ECBase::ECString*> m_lstPendingAddresses;
    unsigned long m_nDisconnectStrref;
    CNetLayerEnumerateList m_EnumerateListSection2;
    CNetLayerEnumerateList m_EnumerateListSection1;
    CNetLayerEnumerateList m_EnumerateListSection3;
    unsigned long m_nHighestSlidingWindow;
    unsigned short m_nExpansionPackReqd;
    unsigned long m_nConnectSlidingWindowId;
    BOOL m_bAnyWindowBehind;
    CExtendedServerInfo* m_pServerInfo;
};

#endif
