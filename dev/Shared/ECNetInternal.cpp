#include "ECNetInternal.h"
#include "ECNetExtendableBuffer.h"
#include "Utilities.h"
#include "Synchronization/ThreadManager.h"
#include "BaseClasses/ECRandInternal.h"
#include "../include/netlayerinternal.h"
#include "../game/clientcore/include/cclientexoapp.h"

const unsigned long ECNetInternal::MAX_SOCKETS = 8;
const unsigned long ECNetInternal::SOCKET_RECEIVEUDP = 1;
const unsigned long ECNetInternal::SOCKET_SENDUDP = 3;
const unsigned long ECNetInternal::SOCKET_UNRESERVED = 4;
const unsigned char ECNetInternal::ADDRESSTYPE_NONE = 0;
const unsigned char ECNetInternal::ADDRESSTYPE_UDP = 1;

const unsigned long ECNet::CONNECTIONID_INVALIDID = 0xFFFFFFFD;
const unsigned long ECNet::CONNECTIONID_BROADCAST = 0xFFFFFFFF;
const int ECNet::CONNECTIONS_MAXIMUM = 1024;
const unsigned long ECNet::PROTOCOL_UDP = 1;
const unsigned long ECNet::PROTOCOL_ADDRTRANSLATE = 8;
const unsigned long ECNet::MAX_MESSAGE_LENGTH = 960;
const unsigned long ECNet::MIN_DESIRED_MESSAGE_LENGTH = 512;
const unsigned long ECNet::FRAME_HEADER_LENGTH = 12;
const unsigned long ECNet::FRAME_CRC_INCREMENT = 3;
const unsigned long ECNet::MESSAGETYPE_DATA = 0;
const unsigned long ECNet::MESSAGETYPE_ACK = 1;
const unsigned long ECNet::MESSAGETYPE_NAK = 2;
const unsigned long ECNet::MAX_NETADDRESS_CLEARTIME = 900;
const unsigned long ECNet::PORT_INVALIDPORT = 0xFFFFFFFF;
const unsigned long ECNet::ADDRESS_TRANSLATION_PENDING = 2;
const unsigned long ECNet::INSTANCE_CLIENT = 0;
const unsigned long ECNet::INSTANCE_SERVER = 1;

// PC 0x00A40740
ECNetInternal::ECNetInternal(CClientExoApp* pExoApp)
    : m_csNetworkAddresses(true, 0),
      m_csAddressTranslation(true, 0)
{
    m_nNetworkAddresses = 8;
    m_pExoApp = pExoApp;
    m_nMaxNetworkAddressInUse = 0;
    m_bLocalAddressesEnumerated = FALSE;
    m_nLocalAddresses = 0;

    for (unsigned long nSocket = 0; nSocket < MAX_SOCKETS; nSocket++)
    {
        m_aSockets[nSocket] = INVALID_SOCKET;
    }

    m_pNetworkAddressInUse = new unsigned char[m_nNetworkAddresses];
    m_pNetworkAddressTimers = new DWORD[m_nNetworkAddresses];
    m_pNetworkAddressProtected = new BOOL[m_nNetworkAddresses];
    m_pNetworkAddresses = new sockaddr_in[m_nNetworkAddresses];

    for (unsigned long nAddress = 0; nAddress < m_nNetworkAddresses; nAddress++)
    {
        m_pNetworkAddressInUse[nAddress] = ADDRESSTYPE_NONE;
        m_pNetworkAddressTimers[nAddress] = 0;
        m_pNetworkAddressProtected[nAddress] = FALSE;
        memset(&m_pNetworkAddresses[nAddress], 0, sizeof(sockaddr_in));
    }
    m_nMaxNetworkAddressInUse = 0;

    WinSockInitialize();

    m_pExtendableBuffer = new ECNetExtendableBuffer();
    m_bIncomingMessageProcessing = FALSE;
    m_nCurrentFrame = ECNetExtendableBuffer::INVALID_FRAME;
    m_nNextFrame = ECNetExtendableBuffer::INVALID_FRAME;
    m_nProtocolOptions = 0xFFFFFFFF;
}

// PC 0x00A408E0
BOOL ECNetInternal::GetProtocolInitialized(unsigned long nProtocol)
{
    if (nProtocol == ECNet::PROTOCOL_UDP && m_aSockets[SOCKET_RECEIVEUDP] != INVALID_SOCKET)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A40900
unsigned long ECNetInternal::GetProtocolReceivePort(unsigned long nProtocol)
{
    if (nProtocol == ECNet::PROTOCOL_UDP && m_aSockets[SOCKET_RECEIVEUDP] != INVALID_SOCKET)
    {
        return m_nReceivePort;
    }
    return ECNet::PORT_INVALIDPORT;
}

// PC 0x00A40920
BOOL ECNetInternal::SendMessage(unsigned long nConnectionId, unsigned char* pData, unsigned long nSize,
                                  unsigned long nProtocol, unsigned long nPort)
{
    sockaddr_in cAddress;

    if (nConnectionId == ECNet::CONNECTIONID_BROADCAST && nProtocol == ECNet::PROTOCOL_UDP)
    {
        cAddress.sin_family = AF_INET;
        cAddress.sin_port = htons((u_short)nPort);
        cAddress.sin_addr.s_addr = htonl(INADDR_BROADCAST);
        return sendto(m_aSockets[SOCKET_SENDUDP], (char*)pData, nSize, 0, (sockaddr*)&cAddress, sizeof(cAddress)) !=
               SOCKET_ERROR;
    }

    if (nConnectionId < m_nNetworkAddresses && m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_UDP)
    {
        cAddress.sin_family = AF_INET;
        cAddress.sin_port = htons(m_pNetworkAddresses[nConnectionId].sin_port);
        cAddress.sin_addr.s_addr = m_pNetworkAddresses[nConnectionId].sin_addr.s_addr;
        return sendto(m_aSockets[SOCKET_SENDUDP], (char*)pData, nSize, 0, (sockaddr*)&cAddress, sizeof(cAddress)) !=
               SOCKET_ERROR;
    }

    return FALSE;
}

// PC 0x00A40A30
BOOL ECNetInternal::StartIncomingMessageProcessing()
{
    m_bIncomingMessageProcessing = TRUE;
    m_pExtendableBuffer->LockExtBufferInstance();
    m_nCurrentFrame = m_pExtendableBuffer->GetFirstUsedFrame(TRUE);
    m_nNextFrame = ECNetExtendableBuffer::INVALID_FRAME;
    return TRUE;
}

// PC 0x00A40A70
BOOL ECNetInternal::FetchIncomingMessage(unsigned long* pConnectionId, unsigned char** pData, unsigned long* pSize)
{
    BOOL bResult = m_pExtendableBuffer->GetFrameData(m_nCurrentFrame, pData, pSize, pConnectionId, &m_nNextFrame,
                                                     m_bIncomingMessageProcessing);
    if (bResult == TRUE)
    {
        m_pExtendableBuffer->UnlockExtBufferInstance();
    }
    return bResult;
}

// PC 0x00A40AC0
BOOL ECNetInternal::RemoveIncomingMessage()
{
    m_pExtendableBuffer->LockExtBufferInstance();
    m_pExtendableBuffer->ChangeFrameReference(m_nCurrentFrame, -1, m_bIncomingMessageProcessing);
    m_nCurrentFrame = m_nNextFrame;
    return TRUE;
}

// PC 0x00A40B00
BOOL ECNetInternal::EndIncomingMessageProcessing()
{
    m_bIncomingMessageProcessing = FALSE;
    m_nCurrentFrame = ECNetExtendableBuffer::INVALID_FRAME;
    m_nNextFrame = ECNetExtendableBuffer::INVALID_FRAME;
    m_pExtendableBuffer->UnlockExtBufferInstance();
    return TRUE;
}

// PC 0x00A40B40
BOOL ECNetInternal::TranslateAddressFromString(char* pString, unsigned long* pProtocol, unsigned char* pAddress,
                                                 unsigned char* pAddressExtra, unsigned long* pPort)
{
    unsigned long nAddress1;
    unsigned long nAddress2;
    unsigned long nAddress3;
    unsigned long nAddress4;
    char szAddress[32];

    int nFields = sscanf(pString, "%lu.%lu.%lu.%lu:%lu", &nAddress1, &nAddress2, &nAddress3, &nAddress4, pPort);
    strcpy(szAddress, pString);
    char* pHost = strtok(szAddress, ":");
    if (nFields == 5)
    {
        *pProtocol = ECNet::PROTOCOL_UDP;
        *(unsigned long*)pAddress = inet_addr(pHost);
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A40C00
unsigned long ECNetInternal::SetNetworkAddressData(unsigned long nProtocol, unsigned char* pAddress,
                                                     unsigned char* pAddressExtra, unsigned long nPort)
{
    unsigned long nFreeConnectionId = ECNet::CONNECTIONID_INVALIDID;

    m_csNetworkAddresses.Lock(INFINITE);

    for (unsigned long nConnectionId = 0; nConnectionId <= m_nMaxNetworkAddressInUse; nConnectionId++)
    {
        if (nFreeConnectionId == ECNet::CONNECTIONID_INVALIDID &&
            m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_NONE)
        {
            nFreeConnectionId = nConnectionId;
        }

        if (m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_UDP && nProtocol == ECNet::PROTOCOL_UDP)
        {
            if (memcmp(pAddress, &m_pNetworkAddresses[nConnectionId].sin_addr, 4) == 0 &&
                nPort == m_pNetworkAddresses[nConnectionId].sin_port)
            {
                m_csNetworkAddresses.Unlock();
                return nConnectionId;
            }
        }
    }

    if (nFreeConnectionId == ECNet::CONNECTIONID_INVALIDID)
    {
        unsigned long nNewSize = m_nNetworkAddresses + 4;
        unsigned char* pNewInUse = new unsigned char[nNewSize];
        DWORD* pNewTimers = new DWORD[nNewSize];
        BOOL* pNewProtected = new BOOL[nNewSize];
        sockaddr_in* pNewAddresses = new sockaddr_in[nNewSize];

        memcpy(pNewInUse, m_pNetworkAddressInUse, m_nNetworkAddresses);
        memcpy(pNewTimers, m_pNetworkAddressTimers, m_nNetworkAddresses * sizeof(DWORD));
        memcpy(pNewProtected, m_pNetworkAddressProtected, m_nNetworkAddresses * sizeof(BOOL));
        memcpy(pNewAddresses, m_pNetworkAddresses, m_nNetworkAddresses * sizeof(sockaddr_in));

        for (unsigned long nAddress = m_nNetworkAddresses; nAddress < nNewSize; nAddress++)
        {
            pNewInUse[nAddress] = ADDRESSTYPE_NONE;
            pNewTimers[nAddress] = 0;
            pNewProtected[nAddress] = FALSE;
            memset(&pNewAddresses[nAddress], 0, sizeof(sockaddr_in));
        }

        delete[] m_pNetworkAddressInUse;
        m_pNetworkAddressInUse = pNewInUse;
        delete[] m_pNetworkAddressTimers;
        m_pNetworkAddressTimers = pNewTimers;
        delete[] m_pNetworkAddressProtected;
        m_pNetworkAddressProtected = pNewProtected;
        delete[] m_pNetworkAddresses;
        m_pNetworkAddresses = pNewAddresses;

        nFreeConnectionId = m_nNetworkAddresses;
        m_nNetworkAddresses = nNewSize;
    }

    if (nFreeConnectionId != ECNet::CONNECTIONID_INVALIDID)
    {
        if (nProtocol == ECNet::PROTOCOL_UDP)
        {
            m_pNetworkAddressInUse[nFreeConnectionId] = ADDRESSTYPE_UDP;
            m_pNetworkAddresses[nFreeConnectionId].sin_addr.s_addr = *(unsigned long*)pAddress;
            m_pNetworkAddresses[nFreeConnectionId].sin_port = (u_short)nPort;
        }

        for (unsigned long nConnectionId = nFreeConnectionId; nConnectionId < m_nNetworkAddresses; nConnectionId++)
        {
            if (m_nMaxNetworkAddressInUse < nConnectionId)
            {
                m_nMaxNetworkAddressInUse = nConnectionId;
            }
            if (m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_NONE)
            {
                break;
            }
        }

        m_csNetworkAddresses.Unlock();
        return nFreeConnectionId;
    }

    m_csNetworkAddresses.Unlock();
    return ECNet::CONNECTIONID_INVALIDID;
}

// PC 0x00A40F10
unsigned long ECNetInternal::GetNetworkAddressPort(unsigned long nConnectionId)
{
    if (nConnectionId < m_nNetworkAddresses)
    {
        return m_pNetworkAddresses[nConnectionId].sin_port;
    }
    return ECNet::PORT_INVALIDPORT;
}

// PC 0x00A40F30
BOOL ECNetInternal::GetNetworkAddressData(unsigned long nConnectionId, unsigned long* pProtocol,
                                            unsigned char** pAddress, unsigned char** pAddressExtra,
                                            unsigned long* pPort)
{
    if (nConnectionId >= m_nNetworkAddresses || m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_NONE)
    {
        return FALSE;
    }

    if (m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_UDP)
    {
        *pProtocol = ECNet::PROTOCOL_UDP;
        *(unsigned long*)*pAddress = m_pNetworkAddresses[nConnectionId].sin_addr.s_addr;
        *pPort = m_pNetworkAddresses[nConnectionId].sin_port;
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A40F90
BOOL ECNetInternal::CompareToLocalAddress(unsigned long nProtocol, unsigned char* pAddress,
                                            unsigned char* pAddressExtra)
{
    if (nProtocol == ECNet::PROTOCOL_UDP)
    {
        if (m_bLocalAddressesEnumerated == FALSE)
        {
            EnumerateLocalAddresses(ECNet::PROTOCOL_UDP);
            if (m_bLocalAddressesEnumerated == FALSE)
            {
                return FALSE;
            }
        }

        for (int nAddress = 0; nAddress < m_nLocalAddresses; nAddress++)
        {
            if (memcmp(pAddress, &m_aLocalAddresses[nAddress].sin_addr, 4) == 0)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// PC 0x00A41080
unsigned long ECNetInternal::GetNumberLocalAdapters(unsigned long nProtocol)
{
    if (nProtocol == ECNet::PROTOCOL_UDP)
    {
        if (m_bLocalAddressesEnumerated == FALSE)
        {
            EnumerateLocalAddresses(ECNet::PROTOCOL_UDP);
            if (m_bLocalAddressesEnumerated == FALSE)
            {
                return 0;
            }
        }
        return m_nLocalAddresses;
    }
    return 0;
}

// PC 0x00A410B0
BOOL ECNetInternal::SetConnectionIdTimer(unsigned long nConnectionId)
{
    if (nConnectionId < m_nNetworkAddresses && m_pNetworkAddressInUse[nConnectionId] != ADDRESSTYPE_NONE)
    {
        m_pNetworkAddressTimers[nConnectionId] = ECBase::GetTickCount();
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A410F0
void ECNetInternal::ClearNetworkAddressProtect()
{
    for (unsigned long nConnectionId = 0; nConnectionId < m_nNetworkAddresses; nConnectionId++)
    {
        m_pNetworkAddressProtected[nConnectionId] = FALSE;
    }
}

// PC 0x00A41120
BOOL ECNetInternal::SetNetworkAddressProtect(unsigned long nConnectionId, BOOL bProtect)
{
    if (nConnectionId >= m_nNetworkAddresses)
    {
        return FALSE;
    }

    if (m_pNetworkAddressInUse[nConnectionId] != ADDRESSTYPE_NONE && bProtect == TRUE)
    {
        m_pNetworkAddressProtected[nConnectionId] = TRUE;
        return TRUE;
    }

    if (bProtect == FALSE)
    {
        m_pNetworkAddressProtected[nConnectionId] = FALSE;
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A41170
void ECNetInternal::ClearUnusedNetworkAddresses(unsigned long nSeconds)
{
    unsigned long nMilliseconds = nSeconds * 1000;

    for (unsigned long nConnectionId = 0; nConnectionId < m_nNetworkAddresses; nConnectionId++)
    {
        if (m_pNetworkAddressInUse[nConnectionId] != ADDRESSTYPE_NONE &&
            m_pNetworkAddressProtected[nConnectionId] == FALSE &&
            ECBase::GetTickCount() - m_pNetworkAddressTimers[nConnectionId] >= nMilliseconds)
        {
            m_pNetworkAddressInUse[nConnectionId] = ADDRESSTYPE_NONE;
            m_pNetworkAddressTimers[nConnectionId] = 0;
            memset(&m_pNetworkAddresses[nConnectionId], 0, sizeof(sockaddr_in));
        }
    }
}

// PC 0x00A411F0
ReceiveUDPTask::ReceiveUDPTask(SOCKET nSocket, CClientExoApp* pExoApp)
    : Multithreading::Task(4)
{
    m_pTimer = new EC::ITimer();
    m_nSocket = nSocket;
    m_pExoApp = pExoApp;
}

// PC 0x00A41280
ReceiveUDPTask::~ReceiveUDPTask()
{
    if (m_pTimer != NULL)
    {
        delete m_pTimer;
    }
}

// PC 0x00A412E0
int ReceiveUDPTask::Execute(float fTimeSlice)
{
    if (Multithreading::ThreadManager::GetInstance()->IsShutdown())
    {
        return TASK_RESULT_SHUTDOWN;
    }

    m_pTimer->Update(0.0f);

    INetLayer* pNetLayer = m_pExoApp->m_pNetLayer;
    int nResult;
    if (pNetLayer != NULL)
    {
        timeval cTimeOut;
        fd_set cReadSet;
        int nReady;

        float fMicroseconds = fTimeSlice * 1000000.0;
        cTimeOut.tv_sec = 0;
        cTimeOut.tv_usec = (long)fMicroseconds;
        do
        {
            FD_ZERO(&cReadSet);
            FD_SET(m_nSocket, &cReadSet);
            nReady = select(m_nSocket + 1, &cReadSet, NULL, NULL, &cTimeOut);
            if (nReady > 0)
            {
                Utilities::GetRandom()->SignalEvent();
                pNetLayer->MessageArrived(CNetLayer::PROTOCOL_UDP, m_nSocket, 0, TRUE);
            }
            fMicroseconds = m_pTimer->GetTimeSinceUpdate() * 1000000.0;
            cTimeOut.tv_usec -= (long)fMicroseconds;
        } while (nReady > 0 && cTimeOut.tv_usec > 0);

        if (nReady != SOCKET_ERROR)
        {
            return TASK_RESULT_FAILED;
        }
        nResult = TASK_RESULT_SHUTDOWN;
    }
    else
    {
        nResult = TASK_RESULT_ABORTED;
    }

    delete this;
    return nResult;
}

// PC 0x00A41410
void ECNetInternal::ShutDown()
{
    if (m_pExtendableBuffer != NULL)
    {
        delete m_pExtendableBuffer;
    }
    if (m_pNetworkAddressInUse != NULL)
    {
        delete[] m_pNetworkAddressInUse;
    }
    if (m_pNetworkAddressTimers != NULL)
    {
        delete[] m_pNetworkAddressTimers;
    }
    if (m_pNetworkAddressProtected != NULL)
    {
        delete[] m_pNetworkAddressProtected;
    }
    if (m_pNetworkAddresses != NULL)
    {
        delete[] m_pNetworkAddresses;
    }
    m_nMaxNetworkAddressInUse = 0;
}

// PC 0x00A41480
void ECNetInternal::StoreMessage(unsigned char* pData, unsigned long nSize, unsigned long nConnectionId)
{
    m_pExtendableBuffer->LockExtBufferInstance();
    SetConnectionIdTimer(nConnectionId);
    unsigned short nFrame = m_pExtendableBuffer->GetUnusedFrame(TRUE);
    if (nFrame != ECNetExtendableBuffer::INVALID_FRAME &&
        m_pExtendableBuffer->SetFrameData(nFrame, pData, nSize, nConnectionId, 0, TRUE) == TRUE)
    {
        m_pExtendableBuffer->ChangeFrameReference(nFrame, 1, TRUE);
    }
    m_pExtendableBuffer->UnlockExtBufferInstance();
}

// PC 0x00A41500
BOOL ECNetInternal::IsLocalConnection(unsigned long nConnectionId)
{
    if (nConnectionId >= m_nNetworkAddresses || m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_NONE)
    {
        return FALSE;
    }

    if (m_pNetworkAddressInUse[nConnectionId] == ADDRESSTYPE_UDP)
    {
        return CompareToLocalAddress(ECNet::PROTOCOL_UDP,
                                     (unsigned char*)&m_pNetworkAddresses[nConnectionId].sin_addr, NULL);
    }
    return FALSE;
}

// PC 0x00A41560
int AddressTranslationTask::Execute(float fTimeSlice)
{
    INetLayer* pNetLayer = m_pExoApp->m_pNetLayer;
    hostent* pHost = gethostbyname(m_sHostName.c_str());
    int nResult;
    if (pNetLayer != NULL)
    {
        pNetLayer->SetAddressTranslationResult(pHost);
        nResult = TASK_RESULT_COMPLETE;
    }
    else
    {
        nResult = TASK_RESULT_ABORTED;
    }
    delete this;
    return nResult;
}

// PC 0x00A415C0
AddressTranslationTask::AddressTranslationTask(CClientExoApp* pExoApp, const std::string& sHostName)
    : Multithreading::Task(4)
{
    m_pExoApp = pExoApp;
    m_sHostName = sHostName;
}

SOCKET ECNetInternal::GetSendUDPSocket()
{
    return m_aSockets[SOCKET_SENDUDP];
}
