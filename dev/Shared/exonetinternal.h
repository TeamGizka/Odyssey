#ifndef EXONETINTERNAL_H
#define EXONETINTERNAL_H

#include <winsock2.h>
#include <string>
#include "../include/exonet.h"
#include "BaseClasses/ECString.h"
#include "Synchronization/CriticalSection.h"
#include "Synchronization/Task.h"
#include "ITimer.h"

class INetLayer;

class CClientExoApp;
class CExoNetExtendableBuffer;

#define CEXONETINTERNAL_MAX_SOCKETS 8
#define CEXONETINTERNAL_MAX_LOCAL_ADDRESSES 128
#define CEXONETINTERNAL_ADDRESS_TRANSLATION_BUFFER MAXGETHOSTSTRUCT

class CExoNetInternal
{
public:
    static const unsigned long MAX_SOCKETS;
    static const unsigned long SOCKET_RECEIVEUDP;
    static const unsigned long SOCKET_SENDUDP;
    static const unsigned long SOCKET_UNRESERVED;
    static const unsigned char ADDRESSTYPE_NONE;
    static const unsigned char ADDRESSTYPE_UDP;
    static const unsigned long TCP_CONNECTIONS = 8;

    CExoNetInternal(CClientExoApp* pExoApp);
    ~CExoNetInternal();

    BOOL GetProtocolInitialized(unsigned long nProtocol);
    unsigned long GetProtocolReceivePort(unsigned long nProtocol);
    BOOL SendMessage(unsigned long nConnectionId, unsigned char* pData, unsigned long nSize, unsigned long nProtocol,
                     unsigned long nPort);
    BOOL StartIncomingMessageProcessing();
    BOOL FetchIncomingMessage(unsigned long* pConnectionId, unsigned char** pData, unsigned long* pSize);
    BOOL RemoveIncomingMessage();
    BOOL EndIncomingMessageProcessing();
    BOOL TranslateAddressFromString(char* pString, unsigned long* pProtocol, unsigned char* pAddress,
                                    unsigned char* pAddressExtra, unsigned long* pPort);
    unsigned long SetNetworkAddressData(unsigned long nProtocol, unsigned char* pAddress, unsigned char* pAddressExtra,
                                        unsigned long nPort);
    unsigned long GetNetworkAddressPort(unsigned long nConnectionId);
    BOOL GetNetworkAddressData(unsigned long nConnectionId, unsigned long* pProtocol, unsigned char** pAddress,
                               unsigned char** pAddressExtra, unsigned long* pPort);
    BOOL CompareToLocalAddress(unsigned long nProtocol, unsigned char* pAddress, unsigned char* pAddressExtra);
    unsigned long GetNumberLocalAdapters(unsigned long nProtocol);
    BOOL SetConnectionIdTimer(unsigned long nConnectionId);
    void ClearNetworkAddressProtect();
    BOOL SetNetworkAddressProtect(unsigned long nConnectionId, BOOL bProtect);
    void ClearUnusedNetworkAddresses(unsigned long nSeconds);
    void ShutDown();
    void StoreMessage(unsigned char* pData, unsigned long nSize, unsigned long nConnectionId);
    BOOL IsLocalConnection(unsigned long nConnectionId);
    BOOL ShutDownProtocol(unsigned long nProtocol);
    void WinSockInitialize();
    BOOL MessageArrived(unsigned long nProtocol, unsigned long nSocket, unsigned long nEvent, BOOL bRemoveMessage);
    BOOL EnumerateLocalAddresses(unsigned long nProtocol);
    unsigned long AddressTranslationAvailable();
    void GetAddressTranslation(unsigned char* pAddress);
    void EndAddressTranslation();
    int GetTCPMessage(int* pConnection, char** pData, int* pSize);
    BOOL SendTCPMessage(unsigned long nConnection, char* pData, int nSize);
    BOOL CloseTCPConnection(unsigned long nConnection);
    BOOL InitializeProtocol(unsigned long nProtocol, unsigned long nSendPort, unsigned long nReceivePort,
                            unsigned long nProtocolOptions);
    const ECBase::ECString& GetNetworkAddressString(unsigned long nConnectionId);
    const ECBase::ECString& GetLocalHostAddressString();
    const ECBase::ECString& GetLocalAdapterString(unsigned long nProtocol, unsigned long nAdapter);
    void StartAddressTranslation(const ECBase::ECString& sInternetAddress);
    static void ReportWinSockError();
    BOOL OpenTCPConnection(unsigned long nConnection, const ECBase::ECString& sAddress, int nPort);
    void SetAddressTranslationResult(hostent* pHost);
    SOCKET GetSendUDPSocket();

    BOOL m_bWinSockInitialized;
    SOCKET m_aSockets[CEXONETINTERNAL_MAX_SOCKETS];
    unsigned long m_nReceivePort;
    unsigned long m_nSendPort;
    unsigned long m_nMaxNetworkAddressInUse;
    unsigned long m_nNetworkAddresses;
    unsigned char* m_pNetworkAddressInUse;
    DWORD* m_pNetworkAddressTimers;
    sockaddr_in* m_pNetworkAddresses;
    BOOL* m_pNetworkAddressProtected;
    BOOL m_bLocalAddressesEnumerated;
    int m_nLocalAddresses;
    sockaddr_in m_aLocalAddresses[CEXONETINTERNAL_MAX_LOCAL_ADDRESSES];
    Multithreading::CriticalSection m_csNetworkAddresses;
    CExoNetExtendableBuffer* m_pExtendableBuffer;
    BOOL m_bIncomingMessageProcessing;
    unsigned short m_nCurrentFrame;
    unsigned short m_nNextFrame;
    Multithreading::CriticalSection m_csAddressTranslation;
    HANDLE m_hAddressTranslation;
    char m_pAddressTranslationBuffer[CEXONETINTERNAL_ADDRESS_TRANSLATION_BUFFER];
    BOOL m_bAddressTranslationStarted;
    BOOL m_bAddressTranslationComplete;
    BOOL m_bAddressTranslationSucceeded;
    sockaddr_in m_cTranslatedAddress;
    sockaddr_in m_cSpecificInternetAddress;
    unsigned short m_nSpecificInternetPort;
    CClientExoApp* m_pExoApp;
    SOCKET m_aTCPSockets[TCP_CONNECTIONS];
    BOOL m_aTCPConnected[TCP_CONNECTIONS];
    unsigned long m_nProtocolOptions;
};

class ReceiveUDPTask : public Multithreading::Task
{
public:
    ReceiveUDPTask(SOCKET nSocket, CClientExoApp* pExoApp);
    virtual ~ReceiveUDPTask();

    virtual int Execute(float fTimeSlice);

    EC::ITimer* m_pTimer;
    CClientExoApp* m_pExoApp;
    SOCKET m_nSocket;
};

class AddressTranslationTask : public Multithreading::Task
{
public:
    AddressTranslationTask(CClientExoApp* pExoApp, const std::string& sHostName);

    virtual int Execute(float fTimeSlice);

    CClientExoApp* m_pExoApp;
    std::string m_sHostName;
};

#endif
