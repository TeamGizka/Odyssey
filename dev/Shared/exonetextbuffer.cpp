#include <string.h>
#include "exonetextbuffer.h"

const unsigned short CExoNetExtendableBuffer::INVALID_FRAME = 0xFFFF;
const unsigned char CExoNetFrameBuffer::INVALID_FRAME = 0xFF;
const unsigned long CExoNetExtendableBuffer::FRAME_BUFFERS = 256;
const unsigned long CExoNetFrameBuffer::SUB_BUFFERS = 64;

// PC 0x00A42E70
BOOL CExoNetExtendableBuffer::LockExtBufferInstance()
{
    m_cCriticalSection.Lock(INFINITE);
    return TRUE;
}

// PC 0x00A42E90
BOOL CExoNetExtendableBuffer::UnlockExtBufferInstance()
{
    m_cCriticalSection.Unlock();
    return TRUE;
}

// PC 0x00A42EB0
unsigned short CExoNetExtendableBuffer::GetFirstUsedFrame(BOOL bAlreadyLocked)
{
    if (!bAlreadyLocked)
    {
        LockExtBufferInstance();
    }
    unsigned short nFrame = INVALID_FRAME;
    if (m_nCurrentFrames != 0)
    {
        nFrame = m_nFirstUsedFrame;
    }
    if (!bAlreadyLocked)
    {
        UnlockExtBufferInstance();
    }
    return nFrame;
}

// PC 0x00A42EF0
CExoNetFrameBuffer::CExoNetFrameBuffer()
{
    m_nFirstUnusedFrame = 0;
    m_nUsedFrames = 0;
    for (int i = 0; i < SUB_BUFFERS; i++)
    {
        m_aConnectionId[i] = CExoNet::CONNECTIONID_INVALIDID;
        m_aRefCount[i] = 0;
        m_aFrameSize[i] = 0;
    }
    m_pFrameData = new unsigned char[CExoNet::MAX_MESSAGE_LENGTH * SUB_BUFFERS];
}

// PC 0x00A42F50
CExoNetFrameBuffer::~CExoNetFrameBuffer() throw()
{
    delete[] m_pFrameData;
}

// PC 0x00A42F60
unsigned char CExoNetFrameBuffer::GetUnusedFrame()
{
    if (m_nFirstUnusedFrame < SUB_BUFFERS)
    {
        return m_nFirstUnusedFrame;
    }
    return INVALID_FRAME;
}

// PC 0x00A42F70
unsigned char CExoNetFrameBuffer::GetUsedFrame()
{
    for (unsigned char i = 0; i < SUB_BUFFERS; i++)
    {
        if (m_aRefCount[i] > 0)
        {
            return i;
        }
    }
    return INVALID_FRAME;
}

// PC 0x00A42F90
unsigned long CExoNetFrameBuffer::GetRefCount(unsigned char nFrame)
{
    if (nFrame < SUB_BUFFERS)
    {
        return m_aRefCount[nFrame];
    }
    return 0;
}

// PC 0x00A42FB0
unsigned long CExoNetFrameBuffer::ChangeRefCount(unsigned char nFrame, int nChange)
{
    if (nFrame < SUB_BUFFERS)
    {
        int nNewCount = m_aRefCount[nFrame];
        int nOldCount = nNewCount;
        if (nChange < 0 && -nChange > nOldCount)
        {
            nNewCount = 0;
        }
        else
        {
            nNewCount += nChange;
            if (nNewCount > CExoNet::CONNECTIONS_MAXIMUM)
            {
                nNewCount = CExoNet::CONNECTIONS_MAXIMUM;
            }
        }
        m_aRefCount[nFrame] = nNewCount;
        if (nOldCount != 0 && nNewCount == 0)
        {
            m_nUsedFrames--;
            if (m_nFirstUnusedFrame > nFrame)
            {
                m_nFirstUnusedFrame = nFrame;
            }
        }
        if (nNewCount != 0 && nOldCount == 0)
        {
            m_nUsedFrames++;
            if (m_nFirstUnusedFrame == nFrame)
            {
                do
                {
                    m_nFirstUnusedFrame++;
                } while (m_nFirstUnusedFrame < SUB_BUFFERS && m_aRefCount[m_nFirstUnusedFrame] != 0);
            }
        }
        return nNewCount;
    }
    return 0;
}

// PC 0x00A43040
unsigned char* CExoNetFrameBuffer::GetFramePointer(unsigned char nFrame)
{
    if (nFrame < SUB_BUFFERS)
    {
        return m_pFrameData + nFrame * CExoNet::MAX_MESSAGE_LENGTH;
    }
    return NULL;
}

// PC 0x00A43060
BOOL CExoNetFrameBuffer::GetFrameData(unsigned char nFrame, unsigned char** pData, unsigned long* pSize,
                                      unsigned long* pConnectionId, unsigned char* pNextFrame)
{
    BOOL bResult;
    if (nFrame < SUB_BUFFERS)
    {
        *pData = m_pFrameData + nFrame * CExoNet::MAX_MESSAGE_LENGTH;
        *pSize = m_aFrameSize[nFrame];
        *pConnectionId = m_aConnectionId[nFrame];
        bResult = TRUE;
    }
    else
    {
        bResult = FALSE;
    }
    *pNextFrame = INVALID_FRAME;
    for (unsigned int i = nFrame + 1; i < SUB_BUFFERS && *pNextFrame == INVALID_FRAME; i++)
    {
        if (m_aRefCount[i] > 0)
        {
            *pNextFrame = i;
        }
    }
    return bResult;
}

// PC 0x00A430E0
BOOL CExoNetFrameBuffer::SetFrameData(unsigned char nFrame, unsigned char* pData, unsigned long nSize,
                                      unsigned long nConnectionId, unsigned long nProtocol)
{
    if (nFrame < SUB_BUFFERS && nSize <= CExoNet::MAX_MESSAGE_LENGTH)
    {
        memcpy(m_pFrameData + nFrame * CExoNet::MAX_MESSAGE_LENGTH, pData, nSize);
        m_aFrameSize[nFrame] = nSize;
        m_aConnectionId[nFrame] = nConnectionId;
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A43140
CExoNetExtendableBuffer::CExoNetExtendableBuffer()
    : m_cCriticalSection(true, 0)
{
    m_nCurrentFrames = 0;
    m_nMaximumFrames = 0;
    m_nFirstUsedFrame = INVALID_FRAME;
    for (int i = 0; i < FRAME_BUFFERS; i++)
    {
        m_pFrameBuffers[i] = NULL;
    }
    m_nCurrentFrameBuffers = 1;
    m_nMaximumFrameBuffers = 1;
    m_pFrameBuffers[0] = new CExoNetFrameBuffer();
    m_nCurrentFrameBuffer = 0;
}

// PC 0x00A431F0
unsigned short CExoNetExtendableBuffer::GetUnusedFrame(BOOL bAlreadyLocked)
{
    if (!bAlreadyLocked)
    {
        LockExtBufferInstance();
    }

    if (m_nCurrentFrameBuffer < FRAME_BUFFERS && m_pFrameBuffers[m_nCurrentFrameBuffer] != NULL)
    {
        unsigned char nFrame = m_pFrameBuffers[m_nCurrentFrameBuffer]->GetUnusedFrame();
        if (nFrame != CExoNetFrameBuffer::INVALID_FRAME)
        {
            if (!bAlreadyLocked)
            {
                UnlockExtBufferInstance();
            }
            return (unsigned char)m_nCurrentFrameBuffer * 256 + nFrame;
        }
    }

    for (m_nCurrentFrameBuffer = 0; m_nCurrentFrameBuffer < FRAME_BUFFERS; m_nCurrentFrameBuffer++)
    {
        if (m_pFrameBuffers[m_nCurrentFrameBuffer] != NULL)
        {
            unsigned char nFrame = m_pFrameBuffers[m_nCurrentFrameBuffer]->GetUnusedFrame();
            if (nFrame != CExoNetFrameBuffer::INVALID_FRAME)
            {
                if (!bAlreadyLocked)
                {
                    UnlockExtBufferInstance();
                }
                return (unsigned char)m_nCurrentFrameBuffer * 256 + nFrame;
            }
        }
    }

    for (m_nCurrentFrameBuffer = 0; m_nCurrentFrameBuffer < FRAME_BUFFERS; m_nCurrentFrameBuffer++)
    {
        if (m_pFrameBuffers[m_nCurrentFrameBuffer] == NULL)
        {
            m_pFrameBuffers[m_nCurrentFrameBuffer] = new CExoNetFrameBuffer();
            if (m_pFrameBuffers[m_nCurrentFrameBuffer] != NULL)
            {
                if (!bAlreadyLocked)
                {
                    UnlockExtBufferInstance();
                }
                return (unsigned char)m_nCurrentFrameBuffer * 256;
            }
        }
    }

    if (!bAlreadyLocked)
    {
        UnlockExtBufferInstance();
    }
    return INVALID_FRAME;
}

// PC 0x00A43370
BOOL CExoNetExtendableBuffer::SetFrameData(unsigned short nFrame, unsigned char* pData, unsigned long nSize,
                                           unsigned long nConnectionId, unsigned long nProtocol, BOOL bAlreadyLocked)
{
    if (!bAlreadyLocked)
    {
        LockExtBufferInstance();
    }
    unsigned char nBuffer = nFrame / 256;
    if (m_pFrameBuffers[nBuffer] != NULL)
    {
        BOOL bResult = m_pFrameBuffers[nBuffer]->SetFrameData((unsigned char)nFrame, pData, nSize, nConnectionId,
                                                                  nProtocol);
        if (!bAlreadyLocked)
        {
            UnlockExtBufferInstance();
        }
        return bResult;
    }
    if (!bAlreadyLocked)
    {
        UnlockExtBufferInstance();
    }
    return FALSE;
}

// PC 0x00A433E0
BOOL CExoNetExtendableBuffer::GetFrameData(unsigned short nFrame, unsigned char** pData, unsigned long* pSize,
                                           unsigned long* pConnectionId, unsigned short* pNextFrame,
                                           BOOL bAlreadyLocked)
{
    unsigned char nBuffer = nFrame / 256;
    if (!bAlreadyLocked)
    {
        LockExtBufferInstance();
    }

    BOOL bResult;
    unsigned char nNextFrame;
    *pNextFrame = INVALID_FRAME;
    if (m_pFrameBuffers[nBuffer] != NULL)
    {
        bResult = m_pFrameBuffers[nBuffer]->GetFrameData((unsigned char)nFrame, pData, pSize, pConnectionId,
                                                         &nNextFrame);
        if (nNextFrame != CExoNetFrameBuffer::INVALID_FRAME)
        {
            *pNextFrame = (nBuffer << 8) + nNextFrame;
            if (!bAlreadyLocked)
            {
                UnlockExtBufferInstance();
            }
            return bResult;
        }
    }
    else
    {
        bResult = FALSE;
    }

    for (unsigned int i = nBuffer + 1; i < FRAME_BUFFERS; i++)
    {
        if (m_pFrameBuffers[i] != NULL)
        {
            nNextFrame = m_pFrameBuffers[i]->GetUsedFrame();
            if (nNextFrame != CExoNetFrameBuffer::INVALID_FRAME)
            {
                *pNextFrame = (unsigned char)i * 256 + nNextFrame;
                if (!bAlreadyLocked)
                {
                    UnlockExtBufferInstance();
                }
                return bResult;
            }
        }
    }

    *pNextFrame = INVALID_FRAME;
    if (!bAlreadyLocked)
    {
        UnlockExtBufferInstance();
    }
    return bResult;
}

// PC 0x00A434B0
unsigned char* CExoNetExtendableBuffer::GetFramePointer(unsigned short nFrame, BOOL bAlreadyLocked)
{
    unsigned char nBuffer = nFrame / 256;
    if (!bAlreadyLocked)
    {
        LockExtBufferInstance();
    }
    unsigned char* pFrame;
    if (m_pFrameBuffers[nBuffer] != NULL)
    {
        pFrame = m_pFrameBuffers[nBuffer]->GetFramePointer((unsigned char)nFrame);
    }
    else
    {
        pFrame = NULL;
    }
    if (!bAlreadyLocked)
    {
        UnlockExtBufferInstance();
    }
    return pFrame;
}

// PC 0x00A43500
unsigned long CExoNetExtendableBuffer::ChangeFrameReference(unsigned short nFrame, int nChange, BOOL bAlreadyLocked)
{
    if (!bAlreadyLocked)
    {
        LockExtBufferInstance();
    }

    unsigned char nBuffer = nFrame / 256;
    unsigned long nResult;
    if (m_pFrameBuffers[nBuffer] != NULL)
    {
        int nOldCount = m_pFrameBuffers[nBuffer]->GetRefCount((unsigned char)nFrame);
        int nNewCount = m_pFrameBuffers[nBuffer]->ChangeRefCount((unsigned char)nFrame, nChange);
        nResult = nNewCount;
        if (nOldCount != 0)
        {
            if (nNewCount == 0)
            {
                m_nCurrentFrames--;
                if (m_pFrameBuffers[nBuffer]->m_nUsedFrames == 0)
                {
                    if (nBuffer != 0)
                    {
                        delete m_pFrameBuffers[nBuffer];
                        m_pFrameBuffers[nBuffer] = NULL;
                        m_nCurrentFrameBuffers--;
                    }
                    if (nBuffer == m_nCurrentFrameBuffer)
                    {
                        m_nCurrentFrameBuffer = 0xFFFFFFFF;
                        for (unsigned int i = 0; i < FRAME_BUFFERS && m_nCurrentFrameBuffer >= FRAME_BUFFERS; i++)
                        {
                            if (m_pFrameBuffers[i] != NULL &&
                                m_pFrameBuffers[i]->GetUnusedFrame() != CExoNetFrameBuffer::INVALID_FRAME)
                            {
                                m_nCurrentFrameBuffer = i;
                            }
                        }
                    }
                }
                m_nFirstUsedFrame = INVALID_FRAME;
                for (unsigned int i = 0; i < FRAME_BUFFERS && m_nFirstUsedFrame == INVALID_FRAME; i++)
                {
                    if (m_pFrameBuffers[i] != NULL)
                    {
                        unsigned short nUsedFrame = m_pFrameBuffers[i]->GetUsedFrame();
                        if (nUsedFrame != CExoNetFrameBuffer::INVALID_FRAME)
                        {
                            m_nFirstUsedFrame = (unsigned char)i * 256 + nUsedFrame;
                        }
                    }
                }
            }
        }
        else if (nNewCount != 0)
        {
            m_nCurrentFrames++;
            if (m_nMaximumFrames < m_nCurrentFrames)
            {
                m_nMaximumFrames = m_nCurrentFrames;
            }
            if (m_nFirstUsedFrame > nFrame)
            {
                m_nFirstUsedFrame = nFrame;
            }
            if (m_pFrameBuffers[nBuffer]->m_nUsedFrames == CExoNetFrameBuffer::SUB_BUFFERS &&
                nBuffer == m_nCurrentFrameBuffer)
            {
                m_nCurrentFrameBuffer = 0xFFFFFFFF;
                unsigned int nEmptyBuffer = 0xFFFFFFFF;
                for (unsigned int i = 0; i < FRAME_BUFFERS && m_nCurrentFrameBuffer >= FRAME_BUFFERS; i++)
                {
                    if (m_pFrameBuffers[i] == NULL)
                    {
                        if (nEmptyBuffer == 0xFFFFFFFF)
                        {
                            nEmptyBuffer = i;
                        }
                    }
                    else if (m_pFrameBuffers[i]->GetUnusedFrame() != CExoNetFrameBuffer::INVALID_FRAME)
                    {
                        m_nCurrentFrameBuffer = i;
                    }
                }
                if (m_nCurrentFrameBuffer == 0xFFFFFFFF && nEmptyBuffer != 0xFFFFFFFF)
                {
                    m_pFrameBuffers[nEmptyBuffer] = new CExoNetFrameBuffer();
                    m_nCurrentFrameBuffers++;
                    if (m_nMaximumFrameBuffers < m_nCurrentFrameBuffers)
                    {
                        m_nMaximumFrameBuffers = m_nCurrentFrameBuffers;
                    }
                }
            }
        }
    }
    else
    {
        nResult = 0;
    }

    if (!bAlreadyLocked)
    {
        UnlockExtBufferInstance();
    }
    return nResult;
}

// PC 0x00A43720
CExoNetExtendableBuffer::~CExoNetExtendableBuffer()
{
    for (int i = 0; i < FRAME_BUFFERS; i++)
    {
        if (m_pFrameBuffers[i] != NULL)
        {
            delete m_pFrameBuffers[i];
        }
    }
}
