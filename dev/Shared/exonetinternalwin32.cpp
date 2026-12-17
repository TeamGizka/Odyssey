#include "exonetinternal.h"
#include "exonetextbuffer.h"
#include "Synchronization/Task.h"

using ECBase::ECString;

#define CEXONETINTERNAL_MAX_HOSTNAME 256

// PC 0x00A43760
CExoNetInternal::~CExoNetInternal()
{
    for (unsigned long nSocket = 0; nSocket < MAX_SOCKETS; nSocket++)
    {
        if (m_aSockets[nSocket] != INVALID_SOCKET)
        {
            closesocket(m_aSockets[nSocket]);
            m_aSockets[nSocket] = INVALID_SOCKET;
        }
    }

    ShutDown();

    if (m_bWinSockInitialized)
    {
        WSACleanup();
    }
}

// PC 0x00A43810
BOOL CExoNetInternal::ShutDownProtocol(unsigned long nProtocol)
{
    if (nProtocol == CExoNet::PROTOCOL_UDP)
    {
        if (m_aSockets[SOCKET_RECEIVEUDP] != INVALID_SOCKET)
        {
            closesocket(m_aSockets[SOCKET_RECEIVEUDP]);
            m_aSockets[SOCKET_RECEIVEUDP] = INVALID_SOCKET;
        }
        if (m_aSockets[SOCKET_SENDUDP] != INVALID_SOCKET)
        {
            closesocket(m_aSockets[SOCKET_SENDUDP]);
            m_aSockets[SOCKET_SENDUDP] = INVALID_SOCKET;
        }
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A43880
void CExoNetInternal::WinSockInitialize()
{
    WSADATA cWSAData;

    if (WSAStartup(MAKEWORD(2, 0), &cWSAData) == 0)
    {
        if (LOBYTE(cWSAData.wVersion) == 2 && HIBYTE(cWSAData.wVersion) == 0)
        {
            m_bWinSockInitialized = TRUE;
            return;
        }
        WSACleanup();
    }
    m_bWinSockInitialized = FALSE;
}

// PC 0x00A43900
BOOL CExoNetInternal::MessageArrived(unsigned long nProtocol, unsigned long nSocket, unsigned long nEvent,
                                     BOOL bRemoveMessage)
{
    char pData[CEXONET_MAX_MESSAGE_LENGTH];
    sockaddr_in cAddress;
    int nAddressLength;

    cAddress.sin_family = 0;
    cAddress.sin_port = 0;

    if (nProtocol == CExoNet::PROTOCOL_UDP)
    {
        nAddressLength = sizeof(cAddress);
        int nSize = recvfrom(nSocket, pData, CExoNet::MAX_MESSAGE_LENGTH, bRemoveMessage ? 0 : MSG_PEEK,
                             (sockaddr*)&cAddress, &nAddressLength);
        if (nSize == SOCKET_ERROR)
        {
            return FALSE;
        }

        if (nProtocol == CExoNet::PROTOCOL_UDP)
        {
            unsigned long nConnectionId = SetNetworkAddressData(nProtocol, (unsigned char*)&cAddress.sin_addr, NULL,
                                                                ntohs(cAddress.sin_port));
            if (nConnectionId != CExoNet::CONNECTIONID_INVALIDID)
            {
                StoreMessage((unsigned char*)pData, nSize, nConnectionId);
            }
        }
    }
    return FALSE;
}

// PC 0x00A439E0
BOOL CExoNetInternal::EnumerateLocalAddresses(unsigned long nProtocol)
{
    char szHostName[CEXONETINTERNAL_MAX_HOSTNAME];

    if (nProtocol == CExoNet::PROTOCOL_UDP)
    {
        m_nLocalAddresses = 0;
        m_aLocalAddresses[0].sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        m_nLocalAddresses++;

        int nAddress = 1;
        gethostname(szHostName, CEXONETINTERNAL_MAX_HOSTNAME - 1);
        hostent* pHost = gethostbyname(szHostName);
        for (; pHost->h_addr_list[nAddress] != NULL; nAddress++)
        {
            m_aLocalAddresses[nAddress].sin_addr.s_addr = *(unsigned long*)pHost->h_addr_list[nAddress];
            m_nLocalAddresses++;
        }
        m_bLocalAddressesEnumerated = TRUE;
    }
    return TRUE;
}

// PC 0x00A43AB0
unsigned long CExoNetInternal::AddressTranslationAvailable()
{
    unsigned long nResult;

    m_csAddressTranslation.Lock(INFINITE);
    if (m_bAddressTranslationStarted == FALSE)
    {
        nResult = FALSE;
    }
    else if (m_bAddressTranslationComplete == FALSE)
    {
        nResult = CExoNet::ADDRESS_TRANSLATION_PENDING;
    }
    else
    {
        nResult = m_bAddressTranslationSucceeded;
    }
    m_csAddressTranslation.Unlock();
    return nResult;
}

// PC 0x00A43B10
void CExoNetInternal::GetAddressTranslation(unsigned char* pAddress)
{
    m_csAddressTranslation.Lock(INFINITE);
    if (m_bAddressTranslationComplete == TRUE && m_bAddressTranslationSucceeded == TRUE)
    {
        *(unsigned long*)pAddress = m_cTranslatedAddress.sin_addr.s_addr;
    }
    m_csAddressTranslation.Unlock();
}

// PC 0x00A43B50
void CExoNetInternal::EndAddressTranslation()
{
    m_csAddressTranslation.Lock(INFINITE);
    if (m_bAddressTranslationComplete == FALSE)
    {
        WSACancelAsyncRequest(m_hAddressTranslation);
    }
    m_bAddressTranslationStarted = FALSE;
    m_bAddressTranslationComplete = FALSE;
    m_bAddressTranslationSucceeded = FALSE;
    m_csAddressTranslation.Unlock();
}

// PC 0x00A43BA0
int CExoNetInternal::GetTCPMessage(int* pConnection, char** pData, int* pSize)
{
    fd_set cReadSet;
    FD_ZERO(&cReadSet);
    if (m_aTCPConnected[*pConnection] == TRUE)
    {
        FD_SET(m_aTCPSockets[*pConnection], &cReadSet);
    }

    int nReady = select(*pConnection + 1, &cReadSet, NULL, NULL, NULL);
    if (nReady == SOCKET_ERROR)
    {
        return nReady;
    }
    if (FD_ISSET(m_aTCPSockets[*pConnection], &cReadSet) == TRUE)
    {
        int nReceived = recv(m_aTCPSockets[*pConnection], *pData, *pSize, 0);
        if (nReceived == 0 || nReceived == SOCKET_ERROR)
        {
            return -1;
        }
        if (nReceived > 0)
        {
            *pSize = nReceived;
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00A43C80
BOOL CExoNetInternal::SendTCPMessage(unsigned long nConnection, char* pData, int nSize)
{
    if (m_aTCPConnected[nConnection] && nConnection <= TCP_CONNECTIONS - 1)
    {
        return send(m_aTCPSockets[nConnection], pData, nSize, 0) == nSize;
    }
    return FALSE;
}

// PC 0x00A43CC0
BOOL CExoNetInternal::CloseTCPConnection(unsigned long nConnection)
{
    if (m_aTCPConnected[nConnection] && nConnection <= TCP_CONNECTIONS - 1)
    {
        closesocket(m_aTCPSockets[nConnection]);
        m_aTCPConnected[nConnection] = FALSE;
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A43D10
BOOL CExoNetInternal::InitializeProtocol(unsigned long nProtocol, unsigned long nSendPort, unsigned long nReceivePort,
                                         unsigned long nProtocolOptions)
{
    sockaddr_in cAddress;
    sockaddr_in cSendAddress;
    int nAddressLength;

    m_nProtocolOptions = nProtocolOptions;

    if (nProtocol != CExoNet::PROTOCOL_UDP || m_aSockets[SOCKET_RECEIVEUDP] != INVALID_SOCKET ||
        m_aSockets[SOCKET_SENDUDP] != INVALID_SOCKET)
    {
        return FALSE;
    }

    m_aSockets[SOCKET_RECEIVEUDP] = socket(AF_INET, SOCK_DGRAM, 0);
    m_aSockets[SOCKET_SENDUDP] = m_aSockets[SOCKET_RECEIVEUDP];
    if (m_aSockets[SOCKET_RECEIVEUDP] != INVALID_SOCKET && m_aSockets[SOCKET_SENDUDP] != INVALID_SOCKET)
    {
        memset(&cAddress, 0, sizeof(cAddress));
        cAddress.sin_family = AF_INET;
        cAddress.sin_addr.s_addr = htonl(INADDR_ANY);
        cAddress.sin_port = htons((u_short)nReceivePort);
        if (bind(m_aSockets[SOCKET_RECEIVEUDP], (sockaddr*)&cAddress, sizeof(cAddress)) != SOCKET_ERROR)
        {
            ReceiveUDPTask* pTask = new ReceiveUDPTask(m_aSockets[SOCKET_RECEIVEUDP], m_pExoApp);
            if (Multithreading::ThreadManager::GetInstance()->QueueTask(pTask, 0))
            {
                if (nReceivePort == 0)
                {
                    nAddressLength = sizeof(cAddress);
                    if (getsockname(m_aSockets[SOCKET_RECEIVEUDP], (sockaddr*)&cAddress, &nAddressLength) ==
                        SOCKET_ERROR)
                    {
                        ShutDownProtocol(nProtocol);
                        return FALSE;
                    }
                    nReceivePort = ntohs(cAddress.sin_port);
                }

                BOOL bBroadcast = TRUE;
                if (setsockopt(m_aSockets[SOCKET_SENDUDP], SOL_SOCKET, SO_BROADCAST, (char*)&bBroadcast,
                               sizeof(bBroadcast)) == SOCKET_ERROR)
                {
                    ShutDownProtocol(nProtocol);
                    return FALSE;
                }

                if (nSendPort == 0)
                {
                    nAddressLength = sizeof(cSendAddress);
                    if (getsockname(m_aSockets[SOCKET_SENDUDP], (sockaddr*)&cSendAddress, &nAddressLength) ==
                        SOCKET_ERROR)
                    {
                        ShutDownProtocol(nProtocol);
                        return FALSE;
                    }
                    nSendPort = ntohs(cSendAddress.sin_port);
                }
                m_nSendPort = nSendPort;
                m_nReceivePort = nReceivePort;
                return TRUE;
            }
        }
    }

    ShutDownProtocol(nProtocol);
    return FALSE;
}

// PC 0x00A43F60
const ECString& CExoNetInternal::GetNetworkAddressString(unsigned long nConnectionId)
{
    if (nConnectionId >= m_nNetworkAddresses || m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_NONE)
    {
        return ECString::s_sEmptyString;
    }

    if (m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_UDP)
    {
        static ECString sAddress(inet_ntoa(m_pNetworkAddresses[nConnectionId].sin_addr));
        return sAddress;
    }
    return ECString::s_sEmptyString;
}

// PC 0x00A44020
const ECString& CExoNetInternal::GetLocalHostAddressString()
{
    static ECString sAddress;
    char szHostName[CEXONETINTERNAL_MAX_HOSTNAME];
    WSADATA cWSAData;

    sAddress = L"";
    BOOL bStarted = FALSE;
    if (gethostname(szHostName, CEXONETINTERNAL_MAX_HOSTNAME - 1) == 0 ||
        (WSAStartup(MAKEWORD(2, 0), &cWSAData) == 0 && (bStarted = TRUE, gethostname(szHostName, CEXONETINTERNAL_MAX_HOSTNAME - 1) == 0)))
    {
        hostent* pHost = gethostbyname(szHostName);
        if (pHost != NULL)
        {
            sAddress = inet_ntoa(*(in_addr*)pHost->h_addr_list[0]);
        }
        if (bStarted)
        {
            WSACleanup();
        }
    }
    return sAddress;
}

// PC 0x00A44180
const ECString& CExoNetInternal::GetLocalAdapterString(unsigned long nProtocol, unsigned long nAdapter)
{
    if (nProtocol == CExoNet::PROTOCOL_UDP && m_bLocalAddressesEnumerated && nAdapter < (unsigned long)m_nLocalAddresses)
    {
        unsigned char nAddress1 = m_aLocalAddresses[nAdapter].sin_addr.S_un.S_un_b.s_b1;
        unsigned char nAddress2 = m_aLocalAddresses[nAdapter].sin_addr.S_un.S_un_b.s_b2;
        unsigned char nAddress3 = m_aLocalAddresses[nAdapter].sin_addr.S_un.S_un_b.s_b3;
        unsigned char nAddress4 = m_aLocalAddresses[nAdapter].sin_addr.S_un.S_un_b.s_b4;
        static ECString sAdapter;
        sAdapter.Format(L"%d.%d.%d.%d", nAddress1, nAddress2, nAddress3, nAddress4);
    }
    return ECString::s_sEmptyString;
}

// PC 0x00A44270
void CExoNetInternal::StartAddressTranslation(const ECString& sInternetAddress)
{
    m_csAddressTranslation.Lock(INFINITE);
    memset(&m_cTranslatedAddress, 0, sizeof(m_cTranslatedAddress));
    m_bAddressTranslationStarted = TRUE;
    m_bAddressTranslationComplete = FALSE;
    m_bAddressTranslationSucceeded = FALSE;

    std::string sAddress = sInternetAddress.ToAnsi();
    if ((sAddress.c_str()[0] >= 'A' && sAddress.c_str()[0] <= 'Z') ||
        (sAddress.c_str()[0] >= 'a' && sAddress.c_str()[0] <= 'z'))
    {
        AddressTranslationTask* pTask = new AddressTranslationTask(m_pExoApp, sAddress);
        if (!Multithreading::ThreadManager::GetInstance()->QueueTask(pTask, 0))
        {
            m_bAddressTranslationStarted = FALSE;
        }
    }
    else
    {
        unsigned long nAddress = inet_addr(sAddress.c_str());
        m_bAddressTranslationSucceeded = TRUE;
        m_bAddressTranslationComplete = TRUE;
        memset(&m_cTranslatedAddress, 0, sizeof(m_cTranslatedAddress));
        m_cTranslatedAddress.sin_addr.s_addr = nAddress;
    }
    m_csAddressTranslation.Unlock();
}

// PC 0x00A44410
void CExoNetInternal::ReportWinSockError()
{
    ECString sError("No Error");
    int nError = WSAGetLastError();
    switch (nError)
    {
        case WSAEINTR:
            sError = "WSAEINTR";
            break;
        case WSAEBADF:
            sError = "WSAEBADF";
            break;
        case WSAEACCES:
            sError = "WSAEACCES";
            break;
        case WSAEFAULT:
            sError = "WSAEFAULT";
            break;
        case WSAEINVAL:
            sError = "WSAEINVAL";
            break;
        case WSAEMFILE:
            sError = "WSAEMFILE";
            break;
        case WSAEWOULDBLOCK:
            sError = "WSAEWOULDBLOCK";
            break;
        case WSAEINPROGRESS:
            sError = "WSAEINPROGRESS";
            break;
        case WSAEALREADY:
            sError = "WSAEALREADY";
            break;
        case WSAENOTSOCK:
            sError = "WSAENOTSOCK";
            break;
        case WSAEDESTADDRREQ:
            sError = "WSAEDESTADDRREQ";
            break;
        case WSAEMSGSIZE:
            sError = "WSAEMSGSIZE";
            break;
        case WSAEPROTOTYPE:
            sError = "WSAEPROTOTYPE";
            break;
        case WSAENOPROTOOPT:
            sError = "WSAENOPROTOOPT";
            break;
        case WSAEPROTONOSUPPORT:
            sError = "WSAEPROTONOSUPPORT";
            break;
        case WSAESOCKTNOSUPPORT:
            sError = "WSAESOCKTNOSUPPORT";
            break;
        case WSAEOPNOTSUPP:
            sError = "WSAEOPNOTSUPP";
            break;
        case WSAEPFNOSUPPORT:
            sError = "WSAEPFNOSUPPORT";
            break;
        case WSAEAFNOSUPPORT:
            sError = "WSAEAFNOSUPPORT";
            break;
        case WSAEADDRINUSE:
            sError = "WSAEADDRINUSE";
            break;
        case WSAEADDRNOTAVAIL:
            sError = "WSAEADDRNOTAVAIL";
            break;
        case WSAENETDOWN:
            sError = "WSAENETDOWN";
            break;
        case WSAENETUNREACH:
            sError = "WSAENETUNREACH";
            break;
        case WSAENETRESET:
            sError = "WSAENETRESET";
            break;
        case WSAECONNABORTED:
            sError = "WSAECONNABORTED";
            break;
        case WSAECONNRESET:
            sError = "WSAECONNRESET";
            break;
        case WSAENOBUFS:
            sError = "WSAENOBUFS";
            break;
        case WSAEISCONN:
            sError = "WSAEISCONN";
            break;
        case WSAENOTCONN:
            sError = "WSAENOTCONN";
            break;
        case WSAESHUTDOWN:
            sError = "WSAESHUTDOWN";
            break;
        case WSAETOOMANYREFS:
            sError = "WSAETOOMANYREFS";
            break;
        case WSAETIMEDOUT:
            sError = "WSAETIMEDOUT";
            break;
        case WSAECONNREFUSED:
            sError = "WSAECONNREFUSED";
            break;
        case WSAELOOP:
            sError = "WSAELOOP";
            break;
        case WSAENAMETOOLONG:
            sError = "WSAENAMETOOLONG";
            break;
        case WSAEHOSTDOWN:
            sError = "WSAEHOSTDOWN";
            break;
        case WSAEHOSTUNREACH:
            sError = "WSAEHOSTUNREACH";
            break;
        case WSAENOTEMPTY:
            sError = "WSAENOTEMPTY";
            break;
        case WSAEPROCLIM:
            sError = "WSAEPROCLIM";
            break;
        case WSAEUSERS:
            sError = "WSAEUSERS";
            break;
        case WSAEDQUOT:
            sError = "WSAEDQUOT";
            break;
        case WSAESTALE:
            sError = "WSAESTALE";
            break;
        case WSAEREMOTE:
            sError = "WSAEREMOTE";
            break;
        case WSASYSNOTREADY:
            sError = "WSASYSNOTREADY";
            break;
        case WSAVERNOTSUPPORTED:
            sError = "WSAVERNOTSUPPORTED";
            break;
        case WSANOTINITIALISED:
            sError = "WSANOTINITIALISED";
            break;
        case WSAEDISCON:
            sError = "WSAEDISCON";
            break;
        case WSAENOMORE:
            sError = "WSAENOMORE";
            break;
        case WSAECANCELLED:
            sError = "WSAECANCELLED";
            break;
        case WSAEINVALIDPROCTABLE:
            sError = "WSAEINVALIDPROCTABLE";
            break;
        case WSAEINVALIDPROVIDER:
            sError = "WSAEINVALIDPROVIDER";
            break;
        case WSAEPROVIDERFAILEDINIT:
            sError = "WSAEPROVIDERFAILEDINIT";
            break;
        case WSASYSCALLFAILURE:
            sError = "WSASYSCALLFAILURE";
            break;
        case WSASERVICE_NOT_FOUND:
            sError = "WSASERVICE_NOT_FOUND";
            break;
        case WSATYPE_NOT_FOUND:
            sError = "WSATYPE_NOT_FOUND";
            break;
        case WSA_E_NO_MORE:
            sError = "WSA_E_NO_MORE";
            break;
        case WSA_E_CANCELLED:
            sError = "WSA_E_CANCELLED";
            break;
        case WSAEREFUSED:
            sError = "WSAEREFUSED";
            break;
    }
    sError.Format(L"WinSockError: %i (%ls)", nError, sError.c_str());
}

// PC 0x00A45320
BOOL CExoNetInternal::OpenTCPConnection(unsigned long nConnection, const ECString& sAddress, int nPort)
{
    if (m_aTCPConnected[nConnection] == TRUE || nConnection > TCP_CONNECTIONS)
    {
        return FALSE;
    }

    hostent* pHost = gethostbyname(sAddress.ToAnsi().c_str());
    if (pHost == NULL)
    {
        return FALSE;
    }

    SOCKET nSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (nSocket == INVALID_SOCKET)
    {
        return FALSE;
    }

    sockaddr_in cAddress;
    cAddress.sin_family = AF_INET;
    cAddress.sin_addr.s_addr = *(unsigned long*)pHost->h_addr_list[0];
    cAddress.sin_port = htons((u_short)nPort);

    if (connect(nSocket, (sockaddr*)&cAddress, sizeof(cAddress)) == SOCKET_ERROR)
    {
        return FALSE;
    }

    m_aTCPSockets[nConnection] = nSocket;
    m_aTCPConnected[nConnection] = TRUE;
    return TRUE;
}

// PC 0x00A45440
void CExoNetInternal::SetAddressTranslationResult(hostent* pHost)
{
    m_csAddressTranslation.Lock(INFINITE);
    m_bAddressTranslationComplete = TRUE;
    if (pHost != NULL)
    {
        m_bAddressTranslationSucceeded = TRUE;
        memset(&m_cTranslatedAddress, 0, sizeof(m_cTranslatedAddress));
        memcpy(&m_cTranslatedAddress.sin_addr, pHost->h_addr_list[0], pHost->h_length);
    }
    else
    {
        m_bAddressTranslationSucceeded = FALSE;
        ReportWinSockError();
    }
    m_csAddressTranslation.Unlock();
}
