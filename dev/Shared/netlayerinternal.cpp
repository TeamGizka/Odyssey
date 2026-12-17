#include "../include/netlayerinternal.h"
#include "../include/exonet.h"
#include "exonetextbuffer.h"
#include "Synchronization/CriticalSection.h"
#include "../../3rdparty/zlib-1.2.3/zlib.h"

const unsigned long CNetLayerWindow::MAX_SEQUENCE = 0xFFFF;
const unsigned long CNetLayerWindow::NUM_BUFFERS = 16;
const unsigned long CNetLayerWindow::MAX_TIMEOUT_LOWRES_COUNT = 0xFFFFDFFF;
const unsigned long CNetLayerWindow::DEFAULT_PACKET_TIMEOUT = 3500;
const unsigned long CNetLayerWindow::DEFAULT_ACK_TIMEOUT = 2000;
const unsigned long CNetLayerWindow::DEFAULT_FAUX_NAGLE_TIMEOUT = 500;
const unsigned long CNetLayerWindow::FAUX_NAGLE_SIZE_FIRST_SPLIT = 150;
const unsigned long CNetLayerWindow::FAUX_NAGLE_SIZE_SECOND_SPLIT = 300;
const unsigned long CNetLayerWindow::DEFAULT_PLAYER_TIMEOUT = 60000;
const unsigned long CNetLayerWindow::PACKETS_TIMEDOUT_BEFORE_CUT = 2;
const unsigned long CNetLayerWindow::PACKETS_SENT_BEFORE_DOUBLE = 100;

// PC 0x00A41680
void CNetLayerPlayerInfo::Initialize()
{
    m_bPlayerInUse = FALSE;
    m_sPlayerName = L"";
    m_nPlayerLanguage = 0;
    m_bPlayerPrivileges = FALSE;
    m_bGameMasterPrivileges = FALSE;
    m_nMstServerTimeout = 0;
    m_nMstServerTimeStamp = 0;
    m_sGamePasswordChallenge = L"";
    m_sMstPasswordChallenge = L"";
    m_sMstPasswordResponse = L"";
    m_bMstPasswordAuthorized = FALSE;
    m_sCDKeyChallenge = L"";
    m_bCDKeyAuthorized = FALSE;
    m_nConnectionType = 0;
    m_bIsPrimaryPlayer = FALSE;
    m_nExpansionPacks = 0;
}

// PC 0x00A41710
CNetLayerPlayerInfo::CNetLayerPlayerInfo()
{
    Initialize();
}

// PC 0x00A417C0
void CNetLayerWindow::InitializeCompressionBuffers()
{
    if (!m_pCompressionStream)
    {
        m_pCompressionStream = new z_stream;
        m_pCompressionStream->next_in = Z_NULL;
        m_pCompressionStream->zalloc = Z_NULL;
        m_pCompressionStream->zfree = Z_NULL;
        if (deflateInit(m_pCompressionStream, CNetLayer::MESSAGE_COMPRESSION_LEVEL) != Z_OK)
        {
            delete m_pCompressionStream;
            m_pCompressionStream = NULL;
        }
    }
    else
    {
        if (deflateReset(m_pCompressionStream) != Z_OK)
        {
            delete m_pCompressionStream;
            m_pCompressionStream = NULL;
        }
    }
    if (!m_pDecompressionStream)
    {
        m_pDecompressionStream = new z_stream;
        m_pDecompressionStream->next_in = Z_NULL;
        m_pDecompressionStream->zalloc = Z_NULL;
        m_pDecompressionStream->zfree = Z_NULL;
        if (inflateInit(m_pDecompressionStream) != Z_OK)
        {
            delete m_pDecompressionStream;
            m_pDecompressionStream = NULL;
        }
    }
    else
    {
        if (inflateReset(m_pDecompressionStream) != Z_OK)
        {
            delete m_pDecompressionStream;
            m_pDecompressionStream = NULL;
        }
    }
}

// PC 0x00A418C0
BOOL CNetLayerWindow::FrameNumberBetween(unsigned long a, unsigned long b, unsigned long c)
{
    if (((a <= b) && (b < c)) || ((c < a) && (a <= b)) || ((b < c) && (c < a)))
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A41900
void CNetLayerWindow::SetInFrameTimer()
{
    m_bInFrameTimerSet = TRUE;
    m_nInFrameBaseTime = ECBase::GetTickCount();
    if ((unsigned __int64)m_nInFrameBaseTime + m_nInFrameTimeOut > MAX_TIMEOUT_LOWRES_COUNT)
    {
        m_nInFrameTimer = 0xFFFFFFFF;
    }
    else
    {
        m_nInFrameTimer = m_nInFrameBaseTime + m_nInFrameTimeOut;
    }
}

// PC 0x00A41950
BOOL CNetLayerWindow::TestInFrameTimer(unsigned long nCurrentTime)
{
    if (m_bInFrameTimerSet == FALSE)
    {
        return TRUE;
    }
    return nCurrentTime < m_nInFrameTimer;
}

// PC 0x00A41970
void CNetLayerWindow::SetAckTimer()
{
    m_bAckTimerSet = TRUE;
    m_nAckTimer = ECBase::GetTickCount() + m_nAckTimeOut;
    if (m_nAckTimer > MAX_TIMEOUT_LOWRES_COUNT)
    {
        m_nAckTimer = 0;
    }
}

// PC 0x00A419A0
BOOL CNetLayerWindow::TestAckTimer(unsigned long nCurrentTime)
{
    if (m_bAckTimerSet == TRUE && nCurrentTime > m_nAckTimer)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A419C0
void CNetLayerWindow::SetFauxNagleTimer()
{
    m_bFauxNagleTimerSet = TRUE;
    m_nFauxNagleTimer = ECBase::GetTickCount() + m_nFauxNagleTimeOut;
    if (m_nFauxNagleTimer > MAX_TIMEOUT_LOWRES_COUNT)
    {
        m_nFauxNagleTimer = 0;
    }
}

// PC 0x00A419F0
void CNetLayerWindow::SetOutFrameTimer(unsigned long nBuffer)
{
    if (nBuffer < m_nOutgoingNumBuffers)
    {
        m_pbTimeOutSet[nBuffer] = TRUE;
        m_pnTimeOut[nBuffer] = ECBase::GetTickCount() + m_nPacketTimeOut;
        if (m_pnTimeOut[nBuffer] > MAX_TIMEOUT_LOWRES_COUNT)
        {
            m_pnTimeOut[nBuffer] = 0;
        }
    }
}

// PC 0x00A41A40
BOOL CNetLayerWindow::TestOutFrameTimer(unsigned long nBuffer, unsigned long nCurrentTime)
{
    if (nBuffer < m_nOutgoingNumBuffers && m_pbTimeOutSet[nBuffer] == TRUE && nCurrentTime > m_pnTimeOut[nBuffer])
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A41A70
void CNetLayerWindow::CutOutgoingBufferSize()
{
    if (m_nOutgoingNumBuffers <= 4)
    {
        if (m_bCutOutgoingNumBuffers == TRUE)
        {
            m_bCutOutgoingNumBuffers = FALSE;
        }
    }
    if (m_nOutgoingNumBuffers > 4 && m_bCutOutgoingNumBuffers == TRUE)
    {
        unsigned long nFrame = m_nAckExpected;
        unsigned long nNumInBuffer = 0;
        while (nFrame != m_nNextFrameToSend)
        {
            nNumInBuffer++;
            nFrame++;
            if (nFrame > MAX_SEQUENCE)
            {
                nFrame = 0;
            }
        }
        if (nNumInBuffer <= m_nOutgoingNumBuffers / 2)
        {
            nFrame = m_nAckExpected;
            while (nFrame != m_nNextFrameToSend)
            {
                unsigned long nBuffer = nFrame % m_nOutgoingNumBuffers;
                if (nBuffer >= m_nOutgoingNumBuffers / 2)
                {
                    m_pOutgoingBuffers[nBuffer - m_nOutgoingNumBuffers / 2] = m_pOutgoingBuffers[nBuffer];
                    m_pbTimeOutSet[nBuffer - m_nOutgoingNumBuffers / 2] = m_pbTimeOutSet[nBuffer];
                    m_pnTimeOut[nBuffer - m_nOutgoingNumBuffers / 2] = m_pnTimeOut[nBuffer];
                    m_pOutgoingBuffers[nBuffer] = 0;
                    m_pbTimeOutSet[nBuffer] = FALSE;
                    m_pnTimeOut[nBuffer] = 0;
                }
                nFrame++;
                if (nFrame > MAX_SEQUENCE)
                {
                    nFrame = 0;
                }
            }
            m_nOutgoingNumBuffers = m_nOutgoingNumBuffers / 2;
            m_bCutOutgoingNumBuffers = FALSE;
        }
    }
}

// PC 0x00A41B70
void CNetLayerWindow::DoubleOutgoingBufferSize()
{
    if (m_nOutgoingNumBuffers < NUM_BUFFERS)
    {
        m_nOutgoingNumBuffers *= 2;
    }
}

// PC 0x00A41B90
void CNetLayerWindow::Initialize(CNetLayer* pNetLayer)
{
    m_pNetLayer = pNetLayer;
    m_bWindowInUse = FALSE;
    m_nAveragePing = 100;
    m_nPlayerId = CNetLayer::PLAYERID_INVALIDID;
    m_nConnectionId = CExoNet::CONNECTIONID_INVALIDID;
    m_nSendConnectionId = CExoNet::CONNECTIONID_INVALIDID;
    m_nNextFrameToSend = 0;
    m_nTooFar = NUM_BUFFERS;
    m_nAckExpected = 0;
    m_nNumBuffered = 0;
    m_nFrameExpected = 0;
    m_bNoNak = TRUE;
    m_nPacketTimeOut = DEFAULT_PACKET_TIMEOUT;
    m_nAckTimeOut = DEFAULT_ACK_TIMEOUT;
    m_nFauxNagleTimeOut = DEFAULT_FAUX_NAGLE_TIMEOUT;
    m_nInFrameTimeOut = DEFAULT_PLAYER_TIMEOUT;
    m_bReceivedPacket = FALSE;
    m_bAcknowledgeImmediately = FALSE;
    for (unsigned long nBuffer = 0; nBuffer < NUM_BUFFERS; nBuffer++)
    {
        m_pOutgoingBuffers[nBuffer] = 0;
        m_pbTimeOutSet[nBuffer] = FALSE;
        m_pnTimeOut[nBuffer] = 0;
        m_pIncomingBuffers[nBuffer] = 0;
        m_pbArrived[nBuffer] = FALSE;
    }
    m_nLowPriorityHoldBufferSize = 0;
    m_nHighPriorityHoldBufferSize = 0;
    m_nFauxNagleRuns = 0;
    SetFauxNagleTimer();
    SetAckTimer();
    SetInFrameTimer();
    m_nOutgoingNumBuffers = NUM_BUFFERS;
    m_nIncomingNumBuffers = NUM_BUFFERS;
    m_nOutgoingPacketsSinceResend = 0;
    m_nOutgoingPacketsTimedOut = 0;
    m_bCutOutgoingNumBuffers = FALSE;
    m_bInitialized = TRUE;
}

// PC 0x00A41C90
BOOL CNetLayerWindow::FauxNagle()
{
    m_pNetLayer->PlacePacketInSendQueues(m_nPlayerId, TRUE, m_pHighPriorityHoldBuffer, m_nHighPriorityHoldBufferSize, TRUE);
    m_nHighPriorityHoldBufferSize = 0;
    if ((m_nFauxNagleRuns & 7) == 0)
    {
        m_pNetLayer->PlacePacketInSendQueues(m_nPlayerId, FALSE, m_pLowPriorityHoldBuffer, m_nLowPriorityHoldBufferSize, TRUE);
        m_nLowPriorityHoldBufferSize = 0;
    }
    m_nFauxNagleRuns++;
    SetFauxNagleTimer();
    return TRUE;
}

static inline void SetFrameMore(unsigned char* pData, BOOL bMore)
{
    pData[7] = (pData[7] & ~0x40) | ((bMore << 6) & 0x40);
}

static inline void SetFrameWord(unsigned char* pData, unsigned long nOffset, unsigned short nValue)
{
    pData[nOffset] = (nValue & 0xFF00) >> 8;
    pData[nOffset + 1] = nValue & 0xFF;
}

static inline unsigned short GetFrameWord(unsigned char* pData, unsigned long nOffset)
{
    return (pData[nOffset] << 8) + pData[nOffset + 1];
}

// PC 0x00A41D00
void CNetLayerWindow::FrameSend(unsigned char nMessageType, unsigned short nFrameWindowNumber, unsigned short nFrameReference)
{
    unsigned char* pData;
    unsigned long nSize = 0;
    unsigned long nFrameConnectionId;
    if (nMessageType == CExoNet::MESSAGETYPE_DATA)
    {
        unsigned short nNextFrame;
        m_pNetLayer->m_pebFrameStorage->GetFrameData(nFrameReference, &pData, &nSize, &nFrameConnectionId, &nNextFrame, TRUE);
    }
    else
    {
        pData = new unsigned char[CExoNet::FRAME_HEADER_LENGTH];
        if (pData == NULL)
        {
            return;
        }
        nSize = CExoNet::FRAME_HEADER_LENGTH;
        memset(pData, 0, nSize);
    }
    if (pData != NULL && nSize > 0)
    {
        SetFrameMore(pData, m_lQueueOutgoingHiFrames.GetCount() != 0);
        pData[7] = (pData[7] & ~0x30) | ((nMessageType << 4) & 0x30);
        SetFrameWord(pData, 3, nFrameWindowNumber);
        SetFrameWord(pData, 5, (unsigned short)(m_nFrameExpected - 1));
        m_pNetLayer->CRCEncodeFrame(pData, nSize);
        pData[0] = 'R';
        if (nMessageType == CExoNet::MESSAGETYPE_NAK)
        {
            m_bNoNak = FALSE;
        }
        m_pNetLayer->SendDirectMessage(m_nSendConnectionId, pData, nSize, 0, 0);
        SetAckTimer();
        if (nMessageType == CExoNet::MESSAGETYPE_DATA)
        {
            SetOutFrameTimer(nFrameWindowNumber % m_nOutgoingNumBuffers);
        }
        else
        {
            delete[] pData;
        }
    }
}

// PC 0x00A41E60
BOOL CNetLayerWindow::TestFauxNagleTimer(unsigned long nCurrentTime)
{
    if (m_lQueueOutgoingHiFrames.GetCount() == 0 && m_nNumBuffered < m_nOutgoingNumBuffers && !m_bCutOutgoingNumBuffers)
    {
        return TRUE;
    }
    unsigned long nTimer = m_nFauxNagleTimer;
    if (m_nHighPriorityHoldBufferSize > FAUX_NAGLE_SIZE_FIRST_SPLIT)
    {
        if (nTimer >= m_nFauxNagleTimeOut / 2)
        {
            nTimer -= m_nFauxNagleTimeOut / 2;
        }
        if (m_nHighPriorityHoldBufferSize > FAUX_NAGLE_SIZE_SECOND_SPLIT)
        {
            if (nTimer >= m_nFauxNagleTimeOut / 4)
            {
                nTimer -= m_nFauxNagleTimeOut / 4;
            }
        }
    }
    if (m_bFauxNagleTimerSet == TRUE && nCurrentTime > nTimer)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A41ED0
BOOL CNetLayerWindow::GetWindowBehind()
{
    return m_lQueueOutgoingHiFrames.GetCount() != 0 || m_lQueueOutgoingLoFrames.GetCount() != 0;
}

// PC 0x00A41F30
void CNetLayerWindow::PlaceFrameInOutgoingBuffers(unsigned short nFrame)
{
    m_nNumBuffered++;
    m_pOutgoingBuffers[m_nNextFrameToSend % m_nOutgoingNumBuffers] = nFrame;
    FrameSend((unsigned char)CExoNet::MESSAGETYPE_DATA, (unsigned short)m_nNextFrameToSend, nFrame);
    m_nNextFrameToSend++;
    if (m_nNextFrameToSend > MAX_SEQUENCE)
    {
        m_nNextFrameToSend = 0;
    }
}

// PC 0x00A42060
CNetLayerWindow::CNetLayerWindow()
    : m_lQueueOutgoingHiFrames(0),
      m_lQueueOutgoingLoFrames(0),
      m_lQueueIncomingHiFrames(0),
      m_lQueueIncomingLoFrames(0)
{
    m_pCompressionStream = NULL;
    m_pDecompressionStream = NULL;
    m_bInitialized = TRUE;
    Initialize(NULL);
}

// PC 0x00A42110
void CNetLayerWindow::ShutDown()
{
    while (m_lQueueIncomingHiFrames.GetCount() != 0)
    {
        unsigned short nFrame = m_lQueueIncomingHiFrames.PopHead();
        m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(nFrame, -1, TRUE);
    }
    while (m_lQueueIncomingLoFrames.GetCount() != 0)
    {
        unsigned short nFrame = m_lQueueIncomingLoFrames.PopHead();
        m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(nFrame, -1, TRUE);
    }
    while (m_lQueueOutgoingHiFrames.GetCount() != 0)
    {
        unsigned short nFrame = m_lQueueOutgoingHiFrames.PopHead();
        m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(nFrame, -1, TRUE);
    }
    while (m_lQueueOutgoingLoFrames.GetCount() != 0)
    {
        unsigned short nFrame = m_lQueueOutgoingLoFrames.PopHead();
        m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(nFrame, -1, TRUE);
    }
    for (unsigned long nBuffer = 0; nBuffer < NUM_BUFFERS; nBuffer++)
    {
        if (m_pbArrived[nBuffer] == TRUE)
        {
            m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(m_pIncomingBuffers[nBuffer], -1, TRUE);
        }
        if (m_pbTimeOutSet[nBuffer] == TRUE)
        {
            m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(m_pOutgoingBuffers[nBuffer], -1, TRUE);
        }
    }
    if (m_pCompressionStream)
    {
        deflateEnd(m_pCompressionStream);
        delete m_pCompressionStream;
        m_pCompressionStream = NULL;
    }
    if (m_pDecompressionStream)
    {
        inflateEnd(m_pDecompressionStream);
        delete m_pDecompressionStream;
        m_pDecompressionStream = NULL;
    }
    Initialize(m_pNetLayer);
}

// PC 0x00A422B0
void CNetLayerWindow::LoadWindowWithFrames()
{
    if (m_nNumBuffered >= m_nOutgoingNumBuffers || m_bCutOutgoingNumBuffers)
    {
        return;
    }
    if (m_nNextFrameToSend % m_nOutgoingNumBuffers == 0 && m_lQueueOutgoingLoFrames.GetCount() != 0)
    {
        unsigned short nFrame = m_lQueueOutgoingLoFrames.PopHead();
        PlaceFrameInOutgoingBuffers(nFrame);
    }
    while (m_lQueueOutgoingHiFrames.GetCount() != 0 && m_nNumBuffered < m_nOutgoingNumBuffers && !m_bCutOutgoingNumBuffers)
    {
        unsigned short nFrame = m_lQueueOutgoingHiFrames.PopHead();
        PlaceFrameInOutgoingBuffers(nFrame);
    }
    while (m_lQueueOutgoingLoFrames.GetCount() != 0 && m_nNumBuffered < m_nOutgoingNumBuffers && !m_bCutOutgoingNumBuffers)
    {
        unsigned short nFrame = m_lQueueOutgoingLoFrames.PopHead();
        PlaceFrameInOutgoingBuffers(nFrame);
    }
}

// PC 0x00A42380
BOOL CNetLayerWindow::FrameTimeout(unsigned long nApplicationType)
{
    unsigned long nOldestTimeOut = 0;
    unsigned short nFrameWindowNumber = 0;
    unsigned short nFrameReference = 0;
    unsigned long nCurrentTime = ECBase::GetTickCount();
    unsigned long nBuffer;
    BOOL bResend = FALSE;
    for (nBuffer = 0; nBuffer < m_nOutgoingNumBuffers; nBuffer++)
    {
        if (TestOutFrameTimer(nBuffer, nCurrentTime) == TRUE)
        {
            unsigned char* pData;
            unsigned long nSize;
            unsigned long nConnectionId;
            unsigned short nNextFrame;
            if (bResend == FALSE || (bResend == TRUE && nOldestTimeOut > m_pnTimeOut[nBuffer]))
            {
                bResend = TRUE;
                nOldestTimeOut = m_pnTimeOut[nBuffer];
                nFrameReference = m_pOutgoingBuffers[nBuffer];
                m_pNetLayer->m_pebFrameStorage->GetFrameData(nFrameReference, &pData, &nSize, &nConnectionId, &nNextFrame, TRUE);
                nFrameWindowNumber = (pData[3] << 8) + pData[4];
            }
        }
    }
    if (bResend == TRUE)
    {
        m_nOutgoingPacketsTimedOut++;
        m_nOutgoingPacketsSinceResend = 0;
        if (m_nOutgoingPacketsTimedOut > PACKETS_TIMEDOUT_BEFORE_CUT && m_nOutgoingNumBuffers > 1)
        {
            m_bCutOutgoingNumBuffers = TRUE;
        }
        FrameSend((unsigned char)CExoNet::MESSAGETYPE_DATA, nFrameWindowNumber, nFrameReference);
    }
    if (TestFauxNagleTimer(nCurrentTime) == TRUE)
    {
        FauxNagle();
    }
    if (TestAckTimer(nCurrentTime) == TRUE)
    {
        FrameSend((unsigned char)CExoNet::MESSAGETYPE_ACK, 0, 0);
    }
    if (TestInFrameTimer(nCurrentTime) == FALSE)
    {
        if (nApplicationType == CNetLayer::APPLICATION_SERVER)
        {
            m_pNetLayer->DisconnectPlayer(m_nPlayerId, 0xFFFFFFFF, TRUE, TRUE);
        }
        if (nApplicationType == CNetLayer::APPLICATION_CLIENT)
        {
            m_pNetLayer->m_nServerSlidingWindowId = CNetLayer::SLIDING_WINDOW_INVALIDID;
            m_pNetLayer->ShutDownClientInterfaceWithReason(NETLAYER_STRREF_SERVER_TIMED_OUT);
        }
        ShutDown();
    }
    if (m_bCutOutgoingNumBuffers == TRUE)
    {
        CutOutgoingBufferSize();
    }
    if (m_nOutgoingPacketsSinceResend >= PACKETS_SENT_BEFORE_DOUBLE && m_nOutgoingNumBuffers < NUM_BUFFERS)
    {
        DoubleOutgoingBufferSize();
        m_nOutgoingPacketsSinceResend = 0;
    }
    return TRUE;
}

// PC 0x00A42570
BOOL CNetLayerWindow::UnpacketizeFullMessages(BOOL bHighPriority)
{
    unsigned char* pData;
    unsigned long nSize;
    unsigned char* pMessage;
    unsigned long nConnectionId;
    unsigned short nNextFrame;
    unsigned short nFrame;
    ECBase::ECLinkedList<unsigned short>::Position position;
    if (bHighPriority == TRUE && m_lQueueIncomingHiFrames.GetCount() != 0)
    {
        nFrame = m_lQueueIncomingHiFrames.First(position);
    }
    else if (bHighPriority == FALSE && m_lQueueIncomingLoFrames.GetCount() != 0)
    {
        nFrame = m_lQueueIncomingLoFrames.First(position);
    }
    else
    {
        return FALSE;
    }
    if (nFrame == CExoNetExtendableBuffer::INVALID_FRAME)
    {
        return FALSE;
    }
    pData = NULL;
    m_pNetLayer->m_pebFrameStorage->GetFrameData(nFrame, &pData, &nSize, &nConnectionId, &nNextFrame, TRUE);
    if (pData == NULL)
    {
        return FALSE;
    }
    unsigned short nPacketsRequired = (pData[8] << 8) + pData[9];
    BOOL bFullMessage = FALSE;
    if (nPacketsRequired == 1)
    {
        bFullMessage = TRUE;
    }
    else
    {
        ECBase::ECLinkedList<unsigned short>::Position queuePosition;
        if (bHighPriority == TRUE)
        {
            m_lQueueIncomingHiFrames.First(queuePosition);
        }
        else
        {
            m_lQueueIncomingLoFrames.First(queuePosition);
        }
        unsigned short nFramesInQueue = 1;
        while (queuePosition.m_bValid && nFramesInQueue < nPacketsRequired)
        {
            if (bHighPriority == TRUE)
            {
                m_lQueueIncomingHiFrames.Next(queuePosition);
            }
            else
            {
                m_lQueueIncomingLoFrames.Next(queuePosition);
            }
            if (queuePosition.m_bValid)
            {
                nFramesInQueue++;
            }
        }
        if (nPacketsRequired <= nFramesInQueue)
        {
            bFullMessage = TRUE;
        }
    }
    if (!bFullMessage)
    {
        return FALSE;
    }
    if (nPacketsRequired == 1)
    {
        unsigned long nRemaining = nSize;
        while (nRemaining > 0)
        {
            unsigned char* pHeader = pData + nSize - nRemaining;
            unsigned long nMessageSize;
            if (pHeader[7] & 0x80)
            {
                nMessageSize = (pHeader[10] << 8) + pHeader[11] + (pHeader[12] << 24) + (pHeader[13] << 16);
            }
            else
            {
                nMessageSize = (pHeader[10] << 8) + pHeader[11];
            }
            nMessageSize += CExoNet::FRAME_HEADER_LENGTH;
            m_pNetLayer->UncompressMessage(m_nPlayerId, pHeader, nMessageSize);
            nRemaining -= nMessageSize;
        }
        if (bHighPriority == TRUE)
        {
            nFrame = m_lQueueIncomingHiFrames.PopHead();
        }
        else
        {
            nFrame = m_lQueueIncomingLoFrames.PopHead();
        }
        m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(nFrame, -1, TRUE);
    }
    else
    {
        pMessage = new unsigned char[CExoNet::MAX_MESSAGE_LENGTH * nPacketsRequired + CExoNet::FRAME_HEADER_LENGTH];
        unsigned short nPacket = 1;
        unsigned long nFullMessageSize = 0;
        while (nPacket <= nPacketsRequired)
        {
            if (nPacket == 1)
            {
                memcpy(pMessage, pData, nSize);
                nFullMessageSize += nSize;
                if (bHighPriority == TRUE)
                {
                    nFrame = m_lQueueIncomingHiFrames.PopHead();
                }
                else
                {
                    nFrame = m_lQueueIncomingLoFrames.PopHead();
                }
                m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(nFrame, -1, TRUE);
            }
            else
            {
                nFrame = CExoNetExtendableBuffer::INVALID_FRAME;
                if (bHighPriority == TRUE && m_lQueueIncomingHiFrames.GetCount() != 0)
                {
                    nFrame = m_lQueueIncomingHiFrames.PopHead();
                }
                else if (bHighPriority == FALSE && m_lQueueIncomingLoFrames.GetCount() != 0)
                {
                    nFrame = m_lQueueIncomingLoFrames.PopHead();
                }
                pData = NULL;
                m_pNetLayer->m_pebFrameStorage->GetFrameData(nFrame, &pData, &nSize, &nConnectionId, &nNextFrame, TRUE);
                pData += CExoNet::FRAME_HEADER_LENGTH;
                nSize -= CExoNet::FRAME_HEADER_LENGTH;
                memcpy(pMessage + nFullMessageSize, pData, nSize);
                nFullMessageSize += nSize;
                m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(nFrame, -1, TRUE);
            }
            nPacket++;
        }
        m_pNetLayer->UncompressMessage(m_nPlayerId, pMessage, nFullMessageSize);
        delete[] pMessage;
    }
    return TRUE;
}

// PC 0x00A428F0
CNetLayerWindow::~CNetLayerWindow()
{
    ShutDown();
    m_bInitialized = FALSE;
}

// PC 0x00A42A50
BOOL CNetLayerWindow::AddToHighOutgoingQueue(unsigned short nFrame)
{
    if (m_lQueueOutgoingHiFrames.GetCount() == 0 && m_nNumBuffered < m_nOutgoingNumBuffers && !m_bCutOutgoingNumBuffers)
    {
        PlaceFrameInOutgoingBuffers(nFrame);
    }
    else
    {
        m_lQueueOutgoingHiFrames.AddTail(nFrame);
        LoadWindowWithFrames();
    }
    return TRUE;
}

// PC 0x00A42AB0
BOOL CNetLayerWindow::AddToLowOutgoingQueue(unsigned short nFrame)
{
    if (m_lQueueOutgoingLoFrames.GetCount() == 0 && m_lQueueOutgoingHiFrames.GetCount() == 0 &&
        m_nNumBuffered < m_nOutgoingNumBuffers && !m_bCutOutgoingNumBuffers)
    {
        PlaceFrameInOutgoingBuffers(nFrame);
    }
    m_lQueueOutgoingLoFrames.AddTail(nFrame);
    LoadWindowWithFrames();
    return TRUE;
}

// PC 0x00A42B10
BOOL CNetLayerWindow::FrameReceive(unsigned char* pData, unsigned long nSize)
{
    SetInFrameTimer();
    unsigned long nFrame = (unsigned short)(pData[3] << 8 | pData[4]);
    unsigned char nFlags = pData[7];
    unsigned long nAck = GetFrameWord(pData, 5);
    unsigned char nMessageType = (nFlags >> 4) & 0x03;
    BOOL bMore = (nFlags >> 6) & 0x01;
    if (nMessageType == CExoNet::MESSAGETYPE_DATA)
    {
        if (FrameNumberBetween(m_nFrameExpected, nFrame, m_nTooFar) == TRUE && nFrame != m_nFrameExpected && m_bNoNak == TRUE)
        {
            FrameSend((unsigned char)CExoNet::MESSAGETYPE_NAK, 0, 0);
        }
        if (FrameNumberBetween(m_nFrameExpected, nFrame, m_nTooFar) == TRUE)
        {
            if (m_pbArrived[nFrame % m_nIncomingNumBuffers] == FALSE)
            {
                m_pbArrived[nFrame % m_nIncomingNumBuffers] = TRUE;
                unsigned short nUnusedFrame = m_pNetLayer->m_pebFrameStorage->GetUnusedFrame(TRUE);
                if (nUnusedFrame == CExoNetExtendableBuffer::INVALID_FRAME)
                {
                    return FALSE;
                }
                if (m_pNetLayer->m_pebFrameStorage->SetFrameData(nUnusedFrame, pData, nSize, 0, 1, FALSE) == TRUE)
                {
                    m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(nUnusedFrame, 1, TRUE);
                }
                m_pIncomingBuffers[nFrame % m_nIncomingNumBuffers] = nUnusedFrame;
                if (bMore != TRUE || m_pbArrived[m_nFrameExpected % m_nIncomingNumBuffers])
                {
                    m_bAcknowledgeImmediately = TRUE;
                }
                while (m_pbArrived[m_nFrameExpected % m_nIncomingNumBuffers] == TRUE)
                {
                    unsigned short nIncomingFrame = m_pIncomingBuffers[m_nFrameExpected % m_nIncomingNumBuffers];
                    unsigned char* pFrame = m_pNetLayer->m_pebFrameStorage->GetFramePointer(nIncomingFrame, TRUE);
                    if (pFrame != NULL && (pFrame[7] & NETLAYER_FRAME_FLAG_HIGH_PRIORITY))
                    {
                        m_lQueueIncomingHiFrames.AddTail(nIncomingFrame);
                    }
                    else
                    {
                        m_lQueueIncomingLoFrames.AddTail(nIncomingFrame);
                    }
                    m_bReceivedPacket = TRUE;
                    m_bNoNak = TRUE;
                    m_pbArrived[m_nFrameExpected % m_nIncomingNumBuffers] = FALSE;
                    m_pIncomingBuffers[m_nFrameExpected % m_nIncomingNumBuffers] = 0;
                    m_nFrameExpected++;
                    if (m_nFrameExpected > MAX_SEQUENCE)
                    {
                        m_nFrameExpected = 0;
                    }
                    m_nTooFar++;
                    if (m_nTooFar > MAX_SEQUENCE)
                    {
                        m_nTooFar = 0;
                    }
                }
            }
        }
    }
    else if (nMessageType == CExoNet::MESSAGETYPE_NAK)
    {
        unsigned long nResendFrame = (nAck + 1) & 0xFFFF;
        if (FrameNumberBetween(m_nAckExpected, nResendFrame, m_nNextFrameToSend))
        {
            FrameSend((unsigned char)CExoNet::MESSAGETYPE_DATA, (unsigned short)nResendFrame, m_pOutgoingBuffers[nResendFrame % GetOutgoingNumBuffers()]);
        }
    }
    unsigned long nAckTime = ECBase::GetTickCount() + m_nPacketTimeOut;
    unsigned long nTotalPing = 0;
    unsigned long nPings = 0;
    while (FrameNumberBetween(m_nAckExpected, nAck, m_nNextFrameToSend))
    {
        unsigned long nBuffer = m_nAckExpected % GetOutgoingNumBuffers();
        m_nOutgoingPacketsSinceResend++;
        m_nNumBuffered--;
        m_nOutgoingPacketsTimedOut = 0;
        nPings++;
        nTotalPing += nAckTime - m_pnTimeOut[nBuffer];
        m_pbTimeOutSet[nBuffer] = FALSE;
        m_pnTimeOut[nBuffer] = 0;
        m_pNetLayer->m_pebFrameStorage->ChangeFrameReference(m_pOutgoingBuffers[nBuffer], -1, TRUE);
        m_nAckExpected++;
        if (m_nAckExpected > MAX_SEQUENCE)
        {
            m_nAckExpected = 0;
        }
    }
    if (m_nNumBuffered < GetOutgoingNumBuffers() && m_bCutOutgoingNumBuffers == FALSE)
    {
        LoadWindowWithFrames();
    }
    if (nTotalPing > 0)
    {
        m_nAveragePing = (9 * m_nAveragePing + nTotalPing / nPings) / 10;
    }
    return TRUE;
}
