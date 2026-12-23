#ifndef __NETLAYER_H__
#define __NETLAYER_H__

#include "exobase.h"

class CNetLayer;
class CConnectionLib;

class CBaseExoApp
{
public:
    CBaseExoApp() {}

    virtual void PlayerListChange(unsigned long nPlayerId, BOOL bAdded,
                                  BOOL bGuaranteed = FALSE) = 0;
    virtual int HandleMessage(unsigned long nPlayerId, unsigned char* pData,
                              unsigned long nSize, BOOL bNonWindow) = 0;
    virtual float GetFPS() = 0;
    virtual BOOL ContinueMessageProcessing() = 0;
    virtual CNetLayer* GetNetLayer() = 0;
    virtual void ShutDownToMainMenu() = 0;
    virtual CConnectionLib* GetConnectionLib() = 0;
    virtual CExoLocString* GetModuleDescription() = 0;
    virtual unsigned long GetApplicationId() = 0;
    virtual void SetApplicationIdsMatch(BOOL bMatch) = 0;
};

class CNetLayerPlayerInfo
{
public:
    CNetLayerPlayerInfo();
    void Initialize();

    static const unsigned long MAX_BUFFER_LENGTH;

    int m_nPlayerId;
    CExoString m_sPlayerName;
    unsigned char m_aAddress[16];
    BOOL m_bPlayer;
    BOOL m_bGameMaster;
    BOOL m_bAuthorized;
};

struct CNetLayerBNCSMessage
{
    unsigned char m_aMessageType[7];
    unsigned char m_nClientType;
    unsigned char m_nNameLength;
    char m_szPlayerName[1];
};

class CNetLayer
{
public:

    enum { LOCAL_SESSION_PORT = 10 };

    enum { DEFAULT_SERVER_PORT = 16 };

    static const unsigned long PLAYERID_ALL_CLIENTS;
    static const unsigned long PLAYERID_INVALIDID;
    static const unsigned long PLAYERID_SERVER;
    static const unsigned long PLAYERID_ALL_PLAYERS;
    static const unsigned long PLAYERID_ALL_GAMEMASTERS;
    static const unsigned long PLAYERID_ALL_SERVERADMINS;
    static const unsigned long APPLICATION_CLIENT;
    static const unsigned long APPLICATION_SERVER;
    static const unsigned char CONNECTTYPE_PLAYER;
    static const unsigned char CONNECTTYPE_GAMEMASTER;
    static const unsigned char CONNECTTYPE_SERVERADMIN;
    static const unsigned long INSTANCE_CLIENT;
    static const unsigned long INSTANCE_SERVER;
    static const unsigned long CONNECTION_PENDING;

    CNetLayer();
    ~CNetLayer();

    BOOL SendMessageToPlayer(unsigned long nPlayerId, unsigned char* pData,
                             unsigned long nSize, unsigned long nFlags);
    BOOL StartServerMode(const CExoString& sServerName, unsigned long nPort);
    BOOL EndServerMode();
    BOOL StartConnectToSession(unsigned long nPlayerId,
                               const CExoString& sSessionName,
                               const CExoString& sPlayerName,
                               unsigned long nPort, unsigned long nClientType);
    CNetLayerPlayerInfo* GetPlayerInfo(unsigned long nPlayerId);
    BOOL HandleBNCSMessage(unsigned long nPlayerId, unsigned char* pData,
                           unsigned long nSize);
    BOOL HandleBNCRMessage(unsigned long nPlayerId, unsigned char* pData,
                           unsigned long nSize);
    BOOL Initialize(CBaseExoApp* pExoApp);
    BOOL ShutDown();
    BOOL UpdateStatusLoop(unsigned long nMessage);
    BOOL NonWindowMessages(unsigned long nPlayerId, unsigned char* pData,
                           unsigned long nSize);
    void ProcessReceivedFrames(BOOL bProcess = TRUE);

    BOOL UpdateStatus();
    void SetUpPlayBackConnection();

    unsigned long GetUDPRecievePort();
    BOOL StartProtocol(unsigned long nProtocol, unsigned long nAdapter,
                       unsigned long nPort, BOOL bServer);
    int EndProtocol(unsigned long nProtocol);
    void SetPlayerPassword(CExoString sPassword);
    void SetGameMasterPassword(CExoString sPassword);
    void SetServerAdminPassword(CExoString sPassword);
    void SetSessionMaxPlayers(unsigned long nMaxPlayers);
    unsigned long GetSessionMaxPlayers();
    void SetSessionName(CExoString sSessionName);
    CExoString GetSessionName();
    BOOL DisconnectPlayer(unsigned long nPlayerId, unsigned long nStrRef,
                          BOOL bSendMessage);
    CExoString GetPlayerAddress(unsigned long nPlayerId);
    int ConnectToSessionLoop();
    BOOL EndConnectToSession();
    void SetDestNetLayer(CNetLayer* pNetLayer);

    char m_aBuffer[0x20000];
    unsigned long m_nReadPos;
    unsigned long m_nWritePos;
    CBaseExoApp* m_pExoApp;
    CNetLayer* m_pDestNetLayer;
    BOOL m_bInitialized;
    CNetLayerPlayerInfo m_cPlayerInfo;
    BOOL m_bServerMode;
    CExoString m_sServerName;
    CExoString m_sPlayerPassword;
    CExoString m_sGameMasterPassword;
    CExoString m_sServerAdminPassword;
    BOOL m_bConnecting;
    CExoString m_sSessionName;
    int m_nClientType;
    BOOL m_bConnected;
    int m_nConnectState;
    int m_nReserved;
};

#endif
