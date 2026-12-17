#ifndef NETLAYER_H
#define NETLAYER_H

#include "../Shared/BaseClasses/ECString.h"

typedef int BOOL;

class CClientExoApp;
class CNetLayerSessionInfo;
class CExtendedServerInfo;
struct hostent;

class CNetLayerPlayerInfo
{
public:
    CNetLayerPlayerInfo();
    void Initialize();

    BOOL m_bPlayerInUse;
    ECBase::ECString m_sPlayerName;
    int m_nPlayerLanguage;
    unsigned long m_nSlidingWindowId;
    BOOL m_bPlayerPrivileges;
    BOOL m_bGameMasterPrivileges;
    ECBase::ECString m_szMstServerChallenge;
    unsigned __int64 m_nMstServerTimeout;
    unsigned __int64 m_nMstServerTimeStamp;
    ECBase::ECString m_sGamePasswordChallenge;
    ECBase::ECString m_sCDKeyChallenge;
    ECBase::ECString m_sMstPasswordChallenge;
    unsigned char m_nConnectionType;
    BOOL m_bIsPrimaryPlayer;
    ECBase::ECString m_sCDKey;
    ECBase::ECString m_sMstPasswordResponse;
    BOOL m_bCDKeyAuthorized;
    BOOL m_bMstPasswordAuthorized;
    unsigned short m_nExpansionPacks;
};

class INetLayer
{
public:
    virtual ~INetLayer()
    {
    }

    virtual BOOL Initialize(CClientExoApp* pExoApp) = 0;
    virtual CClientExoApp* GetExoApp() = 0;
    virtual BOOL ShutDown() = 0;
    virtual BOOL StartProtocol(unsigned long nProtocol, unsigned long nSendPort, unsigned long nReceivePort,
                               unsigned long nProtocolOptions) = 0;
    virtual BOOL EndProtocol(unsigned long nProtocol) = 0;
    virtual BOOL StartServerMode(const ECBase::ECString& sSessionName, unsigned long nMaxPlayers) = 0;
    virtual BOOL GetPasswordRequired() = 0;
    virtual const ECBase::ECString& GetPlayerPassword() = 0;
    virtual BOOL SetPlayerPassword(const ECBase::ECString& sPassword) = 0;
    virtual const ECBase::ECString& GetGameMasterPassword() = 0;
    virtual BOOL SetGameMasterPassword(const ECBase::ECString& sPassword) = 0;
    virtual BOOL EndServerMode() = 0;
    virtual BOOL GetServerConnected() = 0;
    virtual CNetLayerPlayerInfo* GetPlayerInfo(unsigned long nPlayerId) = 0;
    virtual const ECBase::ECString& GetPlayerAddress(unsigned long nPlayerId) = 0;
    virtual BOOL DisconnectPlayer(unsigned long nPlayerId, unsigned long nStrRef, BOOL bNotifyPlayer,
                                  BOOL bRemoveImmediately) = 0;
    virtual unsigned long GetDisconnectStrref() = 0;
    virtual void SetDisconnectStrref(unsigned long nStrRef) = 0;
    virtual BOOL SetUpPlayBackConnection() = 0;
    virtual BOOL StartInternetAddressTranslation(const ECBase::ECString& sInternetAddress, unsigned long nTimeOut) = 0;
    virtual unsigned long GetInternetAddressTranslationStatus(unsigned char* pAddress) = 0;
    virtual BOOL EndInternetAddressTranslation() = 0;
    virtual BOOL StartEnumerateSessions(unsigned long nNumSessions, BOOL bEnumerateSpecific, unsigned char* pAddress,
                                        unsigned short nPort, BOOL bEnumerateLAN, unsigned short nNumFavorites,
                                        ECBase::ECString* pFavoriteAddresses, unsigned short nNumHistory,
                                        ECBase::ECString* pHistoryAddresses, unsigned short nNumBuddies,
                                        ECBase::ECString* pBuddyAddresses) = 0;
    virtual BOOL EnumerateSessionsLoop() = 0;
    virtual BOOL EnumerateSessionsList(unsigned char nSessionType) = 0;
    virtual BOOL GetAnySessionsEnumerated() = 0;
    virtual BOOL EndEnumerateSessions() = 0;
    virtual void CleanUpEnumerateSpecific() = 0;
    virtual BOOL StartConnectToSession(unsigned long nSessionId, const ECBase::ECString& sPlayerName,
                                       int nPlayerLanguage, BOOL bPlayBack, const ECBase::ECString& sPassword,
                                       unsigned long nTimeOut, unsigned long nConnectionType,
                                       const ECBase::ECString& sCDKey) = 0;
    virtual BOOL StartPing(unsigned long nSessionId) = 0;
    virtual BOOL EndPing(unsigned long nSessionId) = 0;
    virtual unsigned long GetNumberLocalAdapters(unsigned long nProtocol) = 0;
    virtual const ECBase::ECString& GetLocalAdapterString(unsigned long nProtocol, unsigned long nAdapter) = 0;
    virtual unsigned long GetPlayerAveragePing(unsigned long nPlayerId) = 0;
    virtual void SetSessionInfoChanged(unsigned long nPlayerId, BOOL bChanged) = 0;
    virtual BOOL GetSessionInfoChanged(unsigned long nPlayerId) = 0;
    virtual void ClearSessionInfoChanged(unsigned long nPlayerId) = 0;
    virtual unsigned long GetSessionMaxPlayers() = 0;
    virtual void SetSessionMaxPlayers(unsigned long nMaxPlayers) = 0;
    virtual const ECBase::ECString& GetSessionName() = 0;
    virtual void SetSessionName(const ECBase::ECString& sSessionName) = 0;
    virtual unsigned long GetUDPRecievePort() = 0;
    virtual unsigned long GetPortBySessionId(unsigned long nSessionId) = 0;
    virtual unsigned long SetNetworkAddressData(unsigned long nProtocol, unsigned char* pAddress,
                                                unsigned char* pAddressExtra, unsigned long nPort) = 0;
    virtual CNetLayerSessionInfo* GetSessionInfo(unsigned long nSessionId) = 0;
    virtual BOOL EndConnectToSession() = 0;
    virtual unsigned long GetConnectionError() = 0;
    virtual BOOL GetClientConnected() = 0;
    virtual unsigned long GetLocalPrivileges(unsigned long nPlayerId) = 0;
    virtual BOOL DisconnectFromSession() = 0;
    virtual BOOL DropConnectionToServer() = 0;
    virtual BOOL IsConnectedToLocalhost() = 0;
    virtual void ProcessReceivedFrames(BOOL bFrameTimeout) = 0;
    virtual BOOL SendMessageToPlayer(unsigned long nPlayerId, unsigned char* pData, unsigned long nSize,
                                     unsigned long nFlags) = 0;
    virtual BOOL SendMessageToAddress(unsigned long nConnectionId, unsigned char* pData, unsigned long nSize,
                                      unsigned long nProtocol, unsigned long nPort) = 0;
    virtual BOOL UpdateStatusLoop(unsigned long nTimeOut) = 0;
    virtual BOOL GetPlayerAddressData(unsigned long nConnectionId, unsigned long* pProtocol, unsigned char** pAddress,
                                      unsigned char** pAddressExtra, unsigned long* pPort) = 0;
    virtual void StoreMessage(unsigned char* pData, unsigned long nSize) = 0;
    virtual BOOL GetGameMasterPermision() = 0;
    virtual BOOL TranslateAddressFromString(char* pString, unsigned long* pProtocol, unsigned char* pAddress,
                                            unsigned char* pAddressExtra, unsigned long* pPort) = 0;
    virtual const ECBase::ECString& GetServerNetworkAddress() = 0;
    virtual const ECBase::ECString& GetLocalHostAddress() = 0;
    virtual unsigned long GetSendUDPSocket() = 0;
    virtual void ShutDownClientInterfaceWithReason(unsigned long nStrRef) = 0;
    virtual void SetServerLanguage(int nLanguage)
    {
    }
    virtual void SetExpansionPackReqd(unsigned short nExpansionPack) = 0;
    virtual unsigned short GetExpansionPackReqd() = 0;
    virtual BOOL PlayerIdToConnectionId(unsigned long nPlayerId, unsigned long* pConnectionId) = 0;
    virtual BOOL GetAnyWindowBehind() = 0;
    virtual BOOL OpenStandardConnection(int nConnection, const ECBase::ECString& sAddress, int nPort) = 0;
    virtual int GetMessageFromStandardConnection(int* pConnection, char** pData, int* pSize) = 0;
    virtual BOOL SendMessageToStandardConnection(int nConnection, char* pData, int nSize) = 0;
    virtual BOOL CloseStandardConnection(int nConnection) = 0;
    virtual BOOL GetIPBySessionId(unsigned long nSessionId, ECBase::ECString* psAddress) = 0;
    virtual CExtendedServerInfo* GetExtendedServerInfo() = 0;
    virtual BOOL InitializeProtocol(unsigned long nProtocol, unsigned long nSendPort, unsigned long nReceivePort,
                                    unsigned long nProtocolOptions) = 0;
    virtual BOOL ShutDownProtocol(unsigned long nProtocol) = 0;
    virtual BOOL MessageArrived(unsigned long nProtocol, unsigned long nSocket, unsigned long nEvent,
                                BOOL bRemoveMessage) = 0;
    virtual void SetAddressTranslationResult(hostent* pHost) = 0;
};

#endif
